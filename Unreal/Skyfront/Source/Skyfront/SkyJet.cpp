#include "SkyJet.h"
#include "Async/ParallelFor.h"
#include "Combiner.h"
#include "FlightEffects.h"
#include "TerrainTiles.h"
#include "Engine/Texture2D.h"
#include "TextureResource.h"
#include "Components/StaticMeshComponent.h"
#include "Misc/ConfigCacheIni.h"
#include "FlightUI.h"
#include "Misc/FileHelper.h"
#include "Serialization/MemoryReader.h"
#include "Pilot.h"
#include "Archipelago.h"
#include "RunwayChecks.h"
#include "Components/SkyLightComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "UnrealClient.h"
#if WITH_EDITOR
#include "ShaderCompiler.h"
#endif
#include "Misc/CoreDelegates.h"
#include <atomic>

namespace
{
    // One writer on the render thread, window selected by the comparison camera.
    constexpr const TCHAR* SceneNames[]={TEXT("Idle"),TEXT("Runway"),TEXT("Coast"),TEXT("Gear"),TEXT("Flyby"),TEXT("Sea"),TEXT("Hangar"),TEXT("Canopy"),TEXT("Orbit"),TEXT("GroundHUD"),TEXT("AirHUD"),TEXT("LowHUD"),TEXT("GearHalf"),TEXT("GearUp"),TEXT("GearDown"),TEXT("TurnHUD"),TEXT("VerticalHUD"),TEXT("CockpitHUD"),TEXT("OrbitHUD"),TEXT("LoopHUD"),TEXT("LevelHUD"),TEXT("PanelHUD"),TEXT("LookHUD"),TEXT("DiveLeft"),TEXT("DiveRight"),TEXT("BankEntry"),TEXT("BankPush"),TEXT("BankHold"),TEXT("BankRecover"),TEXT("Dawn"),TEXT("Sunset"),TEXT("Overcast"),TEXT("Fog"),TEXT("Rain"),TEXT("Storm"),TEXT("Night"),TEXT("FlyRain"),TEXT("SideRain"),TEXT("Harvest"),TEXT("Hedge"),TEXT("Outcrop"),TEXT("ValleyPass")};
    std::atomic<int> VisualPass{0};
    void MeasureRenderFrames(){
        static int Active=0;
        static double Last=0;
        static TArray<double> Intervals;
        int Current=VisualPass.load();
        const double Now=FPlatformTime::Seconds();
        if(Current!=Active){
            if(Active && Intervals.Num()>0){
                double Elapsed=0;
                int Slow=0,Stalls=0;
                for(double Time:Intervals){
                    Elapsed+=Time;
                    Slow+=Time>1./60.;
                    Stalls+=Time>1./30.;
                }
                Intervals.Sort();
                const int N=Intervals.Num();
                UE_LOG(LogTemp,Display,TEXT("SKYRENDER %s %d frames %.1f FPS median %.2f ms p95 %.2f ms p99 %.2f ms max %.2f ms over16.67=%d over33.33=%d duration=%.3f"),
                    SceneNames[Active],N,N/Elapsed,1000*Intervals[N/2],1000*Intervals[N*95/100],
                    1000*Intervals[N*99/100],1000*Intervals.Last(),Slow,Stalls,Elapsed);
            }
            Intervals.Reset(Current==8?16000:200);
            Active=Current;
        }else if(Active) Intervals.Add(Now-Last);
        Last=Now;
    }
}
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "GameFramework/PlayerInput.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Canvas.h"
#include "Engine/DirectionalLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "Components/SkyAtmosphereComponent.h"

ASkyMode::ASkyMode()
{
    DefaultPawnClass=ASkyJet::StaticClass();
    HUDClass=ASkyHUD::StaticClass();
}

ASkyJet::ASkyJet()
{
    PrimaryActorTick.bCanEverTick=true;
    Body=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("NavalE"));
    SetRootComponent(Body);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    View=CreateDefaultSubobject<UCameraComponent>(TEXT("Chase"));
    View->SetupAttachment(Body);
    View->SetAbsolute(true,true,false);
    View->SetFieldOfView(75);
    auto& Grade=View->PostProcessSettings;
    Grade.bOverride_AutoExposureBias=true;
    Grade.AutoExposureBias=-.52f;
    Grade.bOverride_ColorContrast=true;
    Grade.ColorContrast=FVector4(1.,1.,1.,1.038);
    Grade.bOverride_ColorSaturation=true;
    Grade.ColorSaturation=FVector4(1.,1.,1.,.992);
    Grade.bOverride_VignetteIntensity=true;
    Grade.VignetteIntensity=.34f;
}

void ASkyJet::BeginPlay()
{
    Super::BeginPlay();
    const double BuildStarted=FPlatformTime::Seconds();
    TArray64<uint8> ChartPixels;
    if(FFileHelper::LoadFileToArray(ChartPixels,*(FPaths::ProjectContentDir()/TEXT("FlightData/Theater.bgra"))) &&
       ChartPixels.Num()==2048*2048*4){
        Theater=UTexture2D::CreateTransient(2048,2048,PF_B8G8R8A8,NAME_None,MakeArrayView(ChartPixels));
        if(Theater) Theater->UpdateResource();
    }
    ImpactTest=FParse::Param(FCommandLine::Get(),TEXT("SkyCrashTest"));
    if(ImpactTest) Screen=Flying;
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyTest")) &&
       FParse::Param(FCommandLine::Get(),TEXT("SkyRunwayChecks"))) RunwayCheck=0;
    // Request the impact shader before the first collision, even on a cold editor cache.
    PuffMaterial=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Materials/M_SF_Impact.M_SF_Impact"));
    for(const TCHAR* Mode:{TEXT("SkyTest"),TEXT("SkyVisual"),TEXT("SkyHUDTest"),TEXT("SkyQuickStart")})
        if(FParse::Param(FCommandLine::Get(),Mode)) Screen=Flying;
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyVisual")) || FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest")))
        FCoreDelegates::OnEndFrameRT.AddStatic(&MeasureRenderFrames);
    auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    auto* Cube=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
    check(Base && Cube);
    auto Paint=[&](FLinearColor Color){
        auto* M=UMaterialInstanceDynamic::Create(Base,this);
        M->SetVectorParameterValue(TEXT("Color"),Color);
        return M;
    };
    TArray<FVector> V,N;
    TArray<int32> I;
    int32 Index=0;
    auto Surface=[](const TCHAR* Name,UMaterialInterface* Fallback){
        const FString Path=FString::Printf(TEXT("/Game/Skyfront/Materials/M_SF_%s.M_SF_%s"),Name,Name);
        auto* Asset=LoadObject<UMaterialInterface>(nullptr,*Path);
        if(!Asset) UE_LOG(LogTemp,Warning,TEXT("Missing surface %s"),*Path);
        return Asset?Asset:Fallback;
    };
    Base=Surface(TEXT("Finish"),Base);
    for(int K=0;K<13;++K){
        auto* Leg=NewObject<UProceduralMeshComponent>(this);
        Leg->SetupAttachment(Body);
        Leg->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Leg->RegisterComponent();
        if(K<3) Legs.Add(Leg);
        else if(K<5) Stabilators.Add(Leg);
        else if(K<7) Ailerons.Add(Leg);
        else if(K<9) Slats.Add(Leg);
        else if(K<11) Flaps.Add(Leg);
        else Rudders.Add(Leg);
    }
    auto Part=[&](UMaterialInterface* Finish,const float* Data,int32 Count,const int32* Faces,int32 NumIndices,int32 GroupId){
        TArray<FVector2D> XY,ZH,Skin,Empty;
        V.Reset(); N.Reset(); I.Reset();
        I.Append(Faces,NumIndices);
        for(int32 J=0;J<Count;J+=7){
            V.Emplace(Data[J],Data[J+1],Data[J+2]);
            N.Emplace(Data[J+3],Data[J+4],Data[J+5]);
            XY.Emplace(Data[J]*.01,Data[J+1]*.01);
            ZH.Emplace(Data[J+2]*.01,0.);
            Skin.Emplace((Data[J]*.01+9.)/20.,Data[J+6]);
        }

        if(GroupId==0){
            Body->CreateMeshSection(Index,V,I,N,XY,ZH,Skin,Empty,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Body->SetMaterial(Index++,Finish);
            return;
        }
        // Wing controls and stabilators are split at the aircraft centreline.
        auto& Components=GroupId==6?Rudders:GroupId==5?Flaps:GroupId==4?Slats:GroupId==3?Ailerons:GroupId==2?Stabilators:Legs;
        for(int K=0;K<Components.Num();++K){
            TArray<int32> FacesForLeg,Remap;
            TArray<FVector> P,Normals;
            TArray<FVector2D> UV,Height,Atlas;
            Remap.Init(INDEX_NONE,V.Num());
            for(int J=0;J<V.Num();++J){
                const int Group=GroupId>=2?(V[J].Y<0?0:1):(V[J].X>0?0:(V[J].Y<0?1:2));
                if(Group!=K) continue;
                Remap[J]=P.Add(V[J]);
                Normals.Add(N[J]);
                UV.Add(XY[J]);
                Height.Add(ZH[J]);
                Atlas.Add(Skin[J]);
            }
            if(P.IsEmpty()) continue;
            for(int J=0;J<I.Num();J+=3){
                if(Remap[I[J]]==INDEX_NONE) continue;
                for(int L=0;L<3;++L){
                    check(Remap[I[J+L]]!=INDEX_NONE);
                    FacesForLeg.Add(Remap[I[J+L]]);
                }
            }
            const int Section=Components[K]->GetNumSections();
            Components[K]->CreateMeshSection(Section,P,FacesForLeg,Normals,UV,Height,Atlas,Empty,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Components[K]->SetMaterial(Section,Finish);
        }
    };
    // The Blender exporter groups visible paint and articulated legs separately.
    TArray<uint8> JetData;
    if(!FFileHelper::LoadFileToArray(JetData,*(FPaths::ProjectContentDir()/TEXT("FlightData/NavalPaint.bin")))){
        UE_LOG(LogTemp,Fatal,TEXT("Missing NavalPaint.bin"));
    }
    FMemoryReader Reader(JetData);
    uint32 Signature=0,Groups=0;
    Reader<<Signature<<Groups;
    if(Signature!=0x53464e46 || Groups>32) UE_LOG(LogTemp,Fatal,TEXT("Invalid airframe"));
    const TCHAR* Finishes[]={TEXT("Slate"),TEXT("Carbon"),TEXT("Titanium"),TEXT("Visor")};
    for(uint32 Section=0;Section<Groups;++Section){
        int32 Gear=0,Slot=0,NV=0,NI=0;
        FLinearColor Col=FLinearColor::White;
        Reader<<Gear<<Slot<<NV<<NI<<Col.R<<Col.G<<Col.B;
        if(Reader.IsError() || Gear<0 || Gear>6 || Slot<0 || Slot>9 || NV<3 || NV>500000 || NI<3 || NI>1500000 ||
           NI%3 || Reader.TotalSize()-Reader.Tell()<NV*28+NI*4)
            UE_LOG(LogTemp,Fatal,TEXT("Invalid airframe section"));
        TArray<float> Points;
        TArray<int32> Faces;
        Points.SetNumUninitialized(7*NV); Faces.SetNumUninitialized(NI);
        Reader.Serialize(Points.GetData(),28*NV);
        Reader.Serialize(Faces.GetData(),4*NI);
        for(int32 Vertex:Faces)
            if(Vertex<0 || Vertex>=NV) UE_LOG(LogTemp,Fatal,TEXT("Invalid airframe index"));
        Part(Slot<4?Surface(Finishes[Slot],Base):Paint(Col),Points.GetData(),7*NV,Faces.GetData(),NI,Gear);
    }
    UE_LOG(LogTemp,Display,TEXT("SKYNAVAL %u sections"),Groups);
    for(int K=0;K<2;++K){
        if(!Flaps[K]->GetNumSections() || !Rudders[K]->GetNumSections())
            UE_LOG(LogTemp,Fatal,TEXT("Missing flight surfaces. Update NavalPaint.bin."));
    }
    PoseLandingSurfaces(0.,0.,0.);
    BuildCockpit(Base);
    PrepareWreck();
    // Additive geometry stays inside the nozzle lip and casts no shadow.
    auto* Plume=NewObject<UProceduralMeshComponent>(this);
    Nozzles=Plume;
    Plume->SetupAttachment(Body);
    Plume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Plume->SetCastShadow(false);
    Plume->RegisterComponent();
    Exhaust=UMaterialInstanceDynamic::Create(Surface(TEXT("Exhaust"),Base),this);
    V.Reset(); I.Reset();
    N.Reset();
    TArray<FVector2D> Profile,Radial;
    constexpr int Segments=32;
    for(double Y:{-63.1,63.1}){
        auto Ring=[&](double X,double Radius,FVector2D UV,bool Join){
            const int Offset=V.Num();
            for(int J=0;J<Segments;++J){
                const double A=2.*PI*J/Segments;
                V.Emplace(X,Y+Radius*std::cos(A),4.2+Radius*std::sin(A));
                N.Add(UV.Y<0?FVector(0,std::cos(A),std::sin(A)):FVector(-1,0,0));
                // Keep the original geometry. A separate UV carries the nozzle clock angle.
                Profile.Add(UV+FVector2D(Y>0?2.:0.,0.));
                Radial.Emplace(std::cos(A),std::sin(A));
                if(Join){
                    const int A0=Offset+J,B0=Offset+(J+1)%Segments;
                    I.Append({A0,B0,A0-Segments,B0,B0-Segments,A0-Segments});
                }
            }
        };
        Ring(-729,.1,{0,0},false);
        Ring(-729,45,{0,1},true);
        Ring(-770,40,{0,-1},false);
        Ring(-849,31,{.20,-1},true);
        Ring(-942,36,{.44,-1},true);
        Ring(-1160,1,{1,-1},true);
        const int K=Y>0;
        Plume->CreateMeshSection(K,V,I,N,Profile,Radial,TArray<FVector2D>(),TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        Plume->SetMaterial(K,Exhaust);
        Radial.Reset();
        V.Reset(); I.Reset(); N.Reset(); Profile.Reset();
        if(PuffMaterial){
            auto* Fire=NewObject<UProceduralMeshComponent>(this);
            Fire->SetupAttachment(Body);
            Fire->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Fire->SetCastShadow(false);
            Fire->RegisterComponent();
            Fire->CreateMeshSection(0,{{-70,-70,0},{70,-70,0},{70,70,0},{-70,70,0}},
                {0,2,1,0,3,2},TArray<FVector>(),{{0,0},{1,0},{1,1},{0,1}},
                TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Fire->SetMaterial(0,PuffMaterial);
            auto* Mat=Fire->CreateDynamicMaterialInstance(0);
            Mat->SetScalarParameterValue(TEXT("Heat"),1.f);
            Fire->SetVisibility(false);
            Flames.Add(Fire);
        }
    }
    auto* Film=NewObject<UProceduralMeshComponent>(this);
    Film->SetupAttachment(Body);
    Film->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Film->SetCastShadow(false);
    Film->RegisterComponent();
    Vapour=UMaterialInstanceDynamic::Create(Surface(TEXT("Vapour"),Base),this);
    V.Reset(); I.Reset(); N.Reset(); Profile.Reset();
    for(double Side:{-1.,1.}){
        for(int Layer=0;Layer<3;++Layer){
            const int Start=V.Num();
            for(int J=0;J<=12;++J){
                for(int K=0;K<=8;++K){
                    const double U=J/12.,Span=K/8.;
                    const double Y=110.+512.*Span;
                    const double Bow=std::sin(U*PI)*std::sin(Span*PI);
                    V.Emplace(261.-Y*.606-(680.-245.*Span)*U,Side*Y,73.-Span*46.+Layer*12+Bow*(35.+Layer*8.));
                    N.Add(FVector::UpVector);
                    Profile.Emplace(U,Span);
                    if(J && K){
                        const int T=Start+J*9+K;
                        I.Append({T-10,T-9,T,T-10,T,T-1});
                    }
                }
            }
        }
    }
    Film->CreateMeshSection(0,V,I,N,Profile,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
    Film->SetMaterial(0,Vapour);
    UWorld* World=GetWorld();
    auto* Sun=World->SpawnActor<ADirectionalLight>(FVector(0,0,5000),FRotator(-27,128,0));
    auto* Light=CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
    Daylight=Light;
    Light->SetMobility(EComponentMobility::Movable);
    Light->bCastCloudShadows=true;
    Light->SetAtmosphereSunLight(true);
    Light->SetIntensity(6.7f);
    Light->SetLightColor(FLinearColor(1.f,.903f,.79f));
    Light->SetDynamicShadowDistanceMovableLight(48000.f);
    auto* Field=World->SpawnActor<AActor>();
    auto* Root=NewObject<USceneComponent>(Field);
    Field->SetRootComponent(Root);
    Root->RegisterComponent();
    auto* Sky=NewObject<USkyAtmosphereComponent>(Field);
    Sky->SetupAttachment(Root);
    Sky->RegisterComponent();
    if(!FParse::Param(FCommandLine::Get(),TEXT("SkyTest"))){
        auto* Clouds=NewObject<UVolumetricCloudComponent>(Field);
        WeatherCloud=Clouds;
        Clouds->SetupAttachment(Root);
        Clouds->SetMaterial(LoadObject<UMaterialInterface>(nullptr,
            TEXT("/Engine/EngineSky/VolumetricClouds/m_SimpleVolumetricCloud_Inst.m_SimpleVolumetricCloud_Inst")));
        Clouds->SetLayerBottomAltitude(1.65f);
        Clouds->SetLayerHeight(3.1f);
        Clouds->SetTracingStartMaxDistance(42.f);
        Clouds->SetViewSampleCountScale(.85f);
        Clouds->SetReflectionViewSampleCountScale(.25f);
        Clouds->RegisterComponent();
        auto* Fill=NewObject<USkyLightComponent>(Field);
        SkylightFill=Fill;
        Fill->SetupAttachment(Root);
        Fill->SetMobility(EComponentMobility::Movable);
        Fill->SetIntensity(.98f);
        Fill->SetLowerHemisphereColor(FLinearColor(.07f,.076f,.068f));
        Fill->RegisterComponent();
        Fill->RecaptureSky();
    }
    auto Box=[&](FVector Pos,FVector Size,UMaterialInterface* Material){
        auto* C=NewObject<UStaticMeshComponent>(Field);
        C->SetupAttachment(Root);
        C->SetStaticMesh(Cube);
        C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        C->SetMaterial(0,Material);
        C->SetRelativeLocation(Pos*100);
        C->SetRelativeScale3D(Size);
        C->RegisterComponent();
        return C;
    };
    auto* White=Surface(TEXT("Stripe"),Paint({.39f,.39f,.37f}));
    auto* Road=Paint({.055f,.065f,.08f});


    // Shared vertices and area-weighted normals preserve the collision heights.
    constexpr int Width=SkyfrontSim::GridRadius*2+1;
    V.SetNumUninitialized(Width*Width);
    I.Reset();
    N.Init(FVector::ZeroVector,Width*Width);
    // Each worker owns a complete row. Accumulate shared normals in order afterwards.
    ParallelFor(Width,[&](int Row){
        const double X=1200.+SkyfrontSim::Grid(Row-SkyfrontSim::GridRadius);
        for(int J=0;J<Width;J++){
            const double Y=SkyfrontSim::Grid(J-SkyfrontSim::GridRadius);
            V[Row*Width+J]=FVector(100.*X,100.*Y,100.*SkyfrontSim::Elevation(X,Y));
        }
    });
    auto Triangle=[&](int32 A,int32 B,int32 C){
        if(FMath::Max3(V[A].Z,V[B].Z,V[C].Z)<SkyfrontSim::Sea*100) return;
        const FVector Face=FVector::CrossProduct(V[C]-V[A],V[B]-V[A]);
        for(int P:{A,B,C}) N[P]+=Face;
    };
    for(int X=0;X<Width-1;++X){
        for(int Y=0;Y<Width-1;++Y){
            const int A=X*Width+Y;
            Triangle(A,A+1,A+Width);
            Triangle(A+Width+1,A+Width,A+1);
        }
    }
    for(auto& Normal:N) if(!Normal.Normalize()) Normal=FVector::UpVector;
    GroundMaterial=Surface(TEXT("Hills"),Paint({.10f,.16f,.06f}));
    TerrainSamples=MoveTemp(V);TerrainNormals=MoveTemp(N);
    TerrainTiles.SetNum(SkyTiles::Count*SkyTiles::Count);
    TerrainLevels.Init(0,TerrainTiles.Num());
    StreamGround(true);
    // Extend the island grid with one offshore ring. Signed depth in UV0
    // preserves the exact shoreline even where land triangles cross sea level.
    auto* Water=NewObject<UProceduralMeshComponent>(Field);
    Water->SetupAttachment(Root);
    Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Water->SetCastShadow(false);
    Water->RegisterComponent();
    {
        constexpr int OceanWidth=Width+2;
        TArray<FVector2D> Depth;
        TArray<FVector> WaterVertices;
        Depth.Reserve(OceanWidth*OceanWidth);
        WaterVertices.Reserve(OceanWidth*OceanWidth);
        I.Reset();
        auto OceanAxis=[](int K)->double{
            if(K<0) return -65000.;
            if(K>=Width) return 65000.;
            return SkyfrontSim::Grid(K-SkyfrontSim::GridRadius);
        };
        for(int X=-1;X<=Width;++X){
            for(int Y=-1;Y<=Width;++Y){
                const bool Outer=X<0 || Y<0 || X>=Width || Y>=Width;
                const double D=Outer?100.:SkyfrontSim::Sea-TerrainSamples[X*Width+Y].Z*.01;
                Depth.Emplace(D,0);
                WaterVertices.Emplace((1200+OceanAxis(X))*100,OceanAxis(Y)*100,SkyfrontSim::Sea*100);
            }
        }
        for(int X=0;X<OceanWidth-1;++X){
            for(int Y=0;Y<OceanWidth-1;++Y){
                const int A=X*OceanWidth+Y,B=A+OceanWidth;
                if(Depth[A].X<0 && Depth[A+1].X<0 && Depth[B].X<0 && Depth[B+1].X<0) continue;
                I.Append({A,A+1,B,B+1,B,A+1});
            }
        }
        N.Init(FVector::UpVector,WaterVertices.Num());
        Water->CreateMeshSection(0,WaterVertices,I,N,Depth,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        Water->SetMaterial(0,Surface(TEXT("Sea"),Paint({.012f,.106f,.18f})));
    }
    I.Empty();N.Empty();
    const auto GroundForPlacement=[this](double X,double Y){
        return SkyfrontSim::GroundFromGrid(X,Y,[this](int K){return TerrainSamples[K].Z*.01;});
    };
    auto* Haze=NewObject<UExponentialHeightFogComponent>(Field);
    WeatherFog=Haze;
    Haze->SetupAttachment(Root);
    Haze->RegisterComponent();
    Haze->SetFogDensity(.0082f);
    Haze->SetFogHeightFalloff(.085f);
    Haze->SetStartDistance(20000.f);
    // The Blender meshes have a 16 m crown tip and a buried trunk base.
    auto* Needles=Surface(TEXT("Conifer"),Paint({.025f,.075f,.045f}));
    struct FFarmPlot { double X,Y,C,S,W,H; int Wheat; };
    static constexpr FFarmPlot Plots[]={
#include "FarmPlots.inl"
    };
    auto InFarm=[](double X,double Y){
        for(const auto& P:Plots){
            const double DX=X-P.X,DY=Y-P.Y;
            if(std::abs(DX)>165. || std::abs(DY)>165.) continue;
            if(std::abs(DX*P.C+DY*P.S)<P.W+7. && std::abs(DY*P.C-DX*P.S)<P.H+7.) return true;
        }
        return false;
    };
    TSet<FIntPoint> Occupied;
    Occupied.Reserve(75000);
    for(int Species=0;Species<2;++Species){
        auto* TreeMesh=LoadObject<UStaticMesh>(nullptr,Species?
            TEXT("/Game/Skyfront/Forest/Fir.Fir"):TEXT("/Game/Skyfront/Forest/Spruce.Spruce"));
        if(!TreeMesh){
            UE_LOG(LogTemp,Error,TEXT("Missing forest mesh %d"),Species);
            continue;
        }
        auto* Forest=NewObject<UHierarchicalInstancedStaticMeshComponent>(Field);
        Forest->SetupAttachment(Root);
        Forest->SetStaticMesh(TreeMesh);
        Forest->SetMaterial(0,Needles);
        Forest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Forest->SetCastShadow(true);
        Forest->SetCullDistances(290000,410000);
        Forest->InstancingRandomSeed=1581+Species;
        TArray<FTransform> Instances;
        Instances.Reserve(40000);
        FRandomStream Groves(914),Rand(773+Species);
        for(int Grove=0;Grove<444;Grove++){
            const bool Outer=Grove>=340;
            const double GX=Outer?Groves.FRandRange(-22200,24800):Groves.FRandRange(-4000,6800);
            const double GY=Outer?Groves.FRandRange(14300,23900):Groves.FRandRange(-3300,3300);
            const double Radius=Groves.FRandRange(56,158),Aspect=Groves.FRandRange(.45,1.);
            const double Mature=Groves.FRandRange(15,25);
            const double Axis=Groves.FRand()*PI;
            const int Count=Grove%3==Species?188:105;
            for(int T=0;T<Count;T++){
                const double Angle=Rand.FRand()*2*PI;
                // Loose outliers, a meandering centreline and lobed edges avoid circular stands.
                const double R=Radius*std::sqrt(Rand.FRand())*(T%8==0?2.45:1.);
                const double U=R*std::cos(Angle)*(1.26+.26*std::cos(Angle*3+Axis));
                const double W=Aspect*R*std::sin(Angle)+.23*Radius*std::sin(.032*U+Axis);
                const double X=GX+U*std::cos(Axis)-W*std::sin(Axis);
                const double Y=GY+U*std::sin(Axis)+W*std::cos(Axis);
                if(InFarm(X,Y) || SkyfrontSim::Developed(X,Y) || std::abs(Y)<240 || (std::abs(X-1200.)<4900 && std::abs(std::abs(Y)-470.-98.*std::sin(.00125*X)-43.*std::sin(.0031*X))<10.)) continue;
                const double Z=GroundForPlacement(X,Y);
                if(Z<-6 || Z>350 || (Outer && (Z<12. || RiverOps::Highway(X,Y)))) continue;
                const FIntPoint CellKey(FMath::FloorToInt(X/5.),FMath::FloorToInt(Y/5.));
                if(Occupied.Contains(CellKey)) continue;
                Occupied.Add(CellKey);
                const double Height=Mature*Rand.FRandRange(.56,1.15)/16.;
                const double Crown=Height*Rand.FRandRange(1.02,1.71);
                const double CanopyRadius=Crown*(Species?2.95:3.45);
                const double BaseZ=Species?3.4:1.9;
                RegisterObstacle({X,Y,Z+6*Height},{.22*Crown,.22*Crown,6*Height},EHitKind::Tree);
                for(int Band=0;Band<4;Band++){
                    const double DZ=(16.-BaseZ)*.25;
                    const double RTree=CanopyRadius*(.88-.21*Band);
                    RegisterObstacle({X,Y,Z+Height*(BaseZ+(Band+.5)*DZ)},
                        {RTree,RTree,.5*DZ*Height},EHitKind::Tree);
                }
                if(TestTree.IsZero()) TestTree=FVector(X,Y,Z+5*Height);
                Instances.Emplace(FQuat(FVector::UpVector,Rand.FRand()*2*PI),
                    FVector(X,Y,Z)*100,FVector(Crown,Crown,Height));
            }
        }
        UE_LOG(LogTemp,Display,TEXT("SKYFOREST %s instances %d"),*TreeMesh->GetName(),Instances.Num());
        Forest->AddInstances(Instances,false,false,false);
        Forest->RegisterComponent();
    }
    #include "Nature.inl"
    auto* Wall=Paint({.14f,.155f,.165f});
    auto* Apron=Surface(TEXT("Apron"),Wall);
    Box({380,138,-.06},{700,152,.12},Apron);
    Box({25,77,-.06},{10,24,.12},Apron);
    Box({1545,77,-.06},{1630,24,.12},Apron);
    for(double X:{50.,650.}) Box({X,46,-.06},{24,32,.12},Apron);
    Box({2330,47.5,-.06},{24,35,.12},Apron);

    WetSurface=UMaterialInstanceDynamic::Create(Surface(TEXT("WetRunway"),Surface(TEXT("Runway"),Road)),this);

    WeatherFX=NewObject<UProceduralMeshComponent>(Field);
    WeatherFX->SetupAttachment(Root);
    WeatherFX->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeatherFX->SetCastShadow(false);
    WeatherFX->SetTranslucentSortPriority(2);
    WeatherFX->SetMaterial(0,Surface(TEXT("Precip"),Base));
    WeatherFX->RegisterComponent();
    #include "District.inl"
    PrepareNetwork();
    PrepareWeapons();
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyOpsTest"))){
        Screen=Flying;SetCockpit(true);OpsFrame=1;
    }
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyQuickStart"))) SetCockpit(true);
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyWeaponsTest"))){
        Screen=Flying;
        WeaponFrame=1;
    }
    SetActorLocation({0,0,160});
    if(!WeaponFrame && !FParse::Param(FCommandLine::Get(),TEXT("SkyTest")) &&
       !FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest")) &&
       !FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"))){
        Settings(false);
        StartAudio();
    }
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyWeatherTest"))){
        FCoreDelegates::OnEndFrameRT.AddStatic(&MeasureRenderFrames);
        WeatherFrame=1;
        Screen=Flying;
    }else if(Screen==Intro && !FParse::Param(FCommandLine::Get(),TEXT("SkyMenuTest"))) WeatherSettings(false);
    UE_LOG(LogTemp,Display,TEXT("SKYFRONT READY: %d mesh sections in %.3f s"),Index,FPlatformTime::Seconds()-BuildStarted);
}

static void Hinge(UProceduralMeshComponent* Panel,FVector Pivot,FVector Axis,double Degrees)
{
    const FQuat Rotation(Axis.GetSafeNormal(),FMath::DegreesToRadians(Degrees));
    Panel->SetRelativeLocationAndRotation(Pivot-Rotation.RotateVector(Pivot),Rotation);
}

void ASkyJet::PoseLandingSurfaces(double Dt,double Speed,double Pedal)
{
    // Cosmetic schedule. At low speed, retract with the wheels or above 130 m/s.
    const double Slow=std::clamp((130.-Speed)/45.,0.,1.);
    const double Target=Wheels.Extension*Slow*(Flight.Grounded?18.:32.);
    FlapAngle+=std::clamp(Target-FlapAngle,-21.*Dt,21.*Dt);
    RudderAngle+=(Pedal*std::clamp(30.-Speed*.065,10.,30.)-RudderAngle)*(1.-std::exp(-10.*Dt));
    for(int K=0;K<2;++K){
        const double Side=K?1.:-1.;
        // Blender hinge lines in centimetres, positive Y to starboard.
        Hinge(Flaps[K],{-257.,210.*Side,42.9},{-.125*Side,1.,-.059*Side},-FlapAngle);
        Hinge(Rudders[K],{-603.,123.9*Side,98.1},{-.11,.3576*Side,1.},-RudderAngle);
    }
}

void ASkyJet::PoseGear(double Extension)
{
    const double Fold=1.-Extension*Extension*(3.-2.*Extension);
    for(int K=0;K<Legs.Num();++K){
        auto* Leg=Legs[K].Get();
        Leg->SetVisibility(Fold<.99999);
        if(!Leg->IsVisible()) continue;
        const double Side=K==0?0.:(K==1?-1.:1.);
        const FVector Hinge=K==0?FVector(522,0,-14):FVector(-113,88*Side,-31);
        const FQuat Rotation=FRotator(K==0?-95.*Fold:0.,0.,K==0?0.:Side*92.*Fold).Quaternion();
        const FVector Travel(0,0,35.*Fold*Fold);
        Leg->SetRelativeLocationAndRotation(Hinge-Rotation.RotateVector(Hinge)+Travel,Rotation);
    }
}

void ASkyJet::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* PC=Cast<APlayerController>(GetController());
    if(!PC) return;
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyDistrictTest"))){
        ++VisualFrame;
#if WITH_EDITOR
        if(VisualFrame==6 && GShaderCompilingManager)GShaderCompilingManager->FinishAllCompilation();
#endif
        const int Pass=(VisualFrame-1)/30;
        if(Pass>=10 || (Pass==9 && !FParse::Param(FCommandLine::Get(),TEXT("SkyRadioTest")))){FPlatformMisc::RequestExit(false);return;}
        const bool InStation=Pass==3 || Pass==4 || Pass==7 || Pass==9;
        if(VisualFrame%30==1){
            Screen=Pass==5 || Pass==6 || Pass==8?Start:Flying;
            Hangar=Pass==6 || Pass==8;
            BaseChart=Pass==8;
            SetCockpit(InStation);
            WX=InStation;
            Extra[11]=1;
            RegionMap=Pass==4;
            Weather.Mode=Pass==4?5:0;
            Weather.Clock=14.;
            Sortie.Scenario=2;
            Battle.enabled=true;
            const auto& Summit=RiverOps::Summits[3];
            East=Pass==0?-17400.:Pass==1?1200.:Pass==2?Summit.x:0.;
            North=Pass<2?12000.:Pass==2?Summit.y:0.;
            if(Pass==9){
                Regional.step(160.,-1,Network,Weather);
                Regional.team=0;Regional.onGround=false;Regional.leader={0.,12000.,800.};
                Regional.selectNext();Regional.com2=true;Battle.radio=true;
                const bool Accepted=Regional.request(Ops::Join,Network);
                UE_LOG(LogTemp,Display,TEXT("SKYRADIO selected=%d accepted=%d"),Regional.selected,int(Accepted));
                Flight.Height=800.;Flight.Grounded=false;
            }
            if(Pass==7){
                Flight={};
                SkyfrontSim::DampedStick TestStick;
                bool Pull=false;
                double OffRunway=0.;
                for(int K=1;K<=2400 && Flight.Height<55.;K++){
                    if(!Pull && Flight.Speed>=90.){Pull=true;TestStick.Move(0.,180.);}
                    TestStick.Advance(1./120.);
                    Power=FMath::Min(1.,K/300.);
                    SkyfrontSim::PilotStep(Flight,1./120.,Power,TestStick.Pitch(),false,0.,false,0.);
                    if(!Flight.Grounded && OffRunway==0.)OffRunway=Flight.Distance;
                }
                East=Flight.Distance;Ground=0.;
                UE_LOG(LogTemp,Display,TEXT("SKYBASE lift=%.1f speed=%.1f height=%.1f"),OffRunway,Flight.Speed,Flight.Height);
            }
            SetActorLocationAndRotation(FVector(East,North,1.6+Flight.Height)*100.,FRotator::ZeroRotator);
            StreamGround(false);
        }
        const auto& Hill=RiverOps::Summits[3];
        const FVector Aim=Pass==0?FVector(East-42.,North+202.,4.):Pass==1?FVector(East-85.,North+346.,5.):
            Pass==2?FVector(Hill.x,Hill.y,Hill.z+19.):FVector(0,0,3.);
        const FVector Offset=Pass==2?FVector(77.,-109.,52.):Pass==0?FVector(82.,-165.,65.):
            Pass==1?FVector(118.,-183.,107.):FVector(-19.,-18.,7.);
        if(InStation)View->SetWorldLocationAndRotation(GetActorTransform().TransformPosition({451,0,149}),FRotator(-5.,0.,0.));
        else View->SetWorldLocationAndRotation((Aim+Offset)*100.,(-Offset).Rotation());
        View->SetFieldOfView(InStation?78.f:58.f);
        if(WeatherCloud)UpdateWeather(1./30.);
        UpdateNetwork(1./30.);
        PlaceWeather();
        if(VisualFrame%30==26){
            const TCHAR* Names[]={TEXT("Apron"),TEXT("Forward"),TEXT("Summit"),TEXT("Cockpit"),TEXT("Map"),TEXT("Start"),TEXT("Hangar"),TEXT("Airborne"),TEXT("Deployment"),TEXT("Radio")};
            const FString Label=FString(TEXT("District-"))+Names[Pass]+TEXT(".png");
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/Label),false,false);
            UE_LOG(LogTemp,Display,TEXT("SKYBASE frame=%s installations=%d traffic=%d radar=%d"),*Label,Installations.Num(),RiverTraffic.Num(),RadarMode);
        }
        return;
    }
    if(WeaponFrame){WeaponTrial();return;}
    if(WeatherFrame){
        if(WeatherFrame%130==24) VisualPass.store(29+(WeatherFrame-1)/130);
        if(WeatherFrame%130==112) VisualPass.store(0);
        WeatherTrial();
    }
    const bool WasFlying=Screen==Flying;
    const bool InMenu=WeatherFrame?Screen!=Flying:HandleMenu(PC,Dt);
    if(WeatherCloud) UpdateWeather(Screen==Paused?0.:WeatherFrame?1./60.:FMath::Min(double(Dt),.1));
    UpdateAudio();
    if(InMenu){
        Arms.TriggerReady=false;
        if(Screen==Start && !MenuFrame && !WeatherFrame && !ImpactTest){
            // Preview the real traffic simulation. Sortie launch resets its inventory.
            Battle.enabled=true;
            UpdateTraffic(FMath::Min(.08f,Dt),PC);
            if(Hangar && MenuOrbit)UpdateWeapons(0.,false,false,false);
        }
        PlaceWeather();return;
    }
    if(ImpactTest){
        ++ImpactFrame;
        Dt=1.f/60;
        if(ImpactFrame==1){
            auto Check=[this](FVector A,FVector B,EHitKind Expected){
                if(SweepJet(A,B,FQuat::Identity)!=Expected)
                    UE_LOG(LogTemp,Fatal,TEXT("SKYIMPACT obstacle mismatch at %s"),*A.ToString());
            };
            Check({0,0,1.6},{2400,0,1.6},EHitKind::None);
            Check({100,100,39},{100,180,39},EHitKind::Tower);
            Check({170,130.9,8},{210,130.9,8},EHitKind::Hangar);
            Check({170,160,25},{220,160,25},EHitKind::None);
            Check(TestTree-FVector(15,0,0),TestTree+FVector(15,0,0),EHitKind::Tree);
            Check(TestTree+FVector(0,0,60),TestTree+FVector(1,0,60),EHitKind::None);
            UE_LOG(LogTemp,Display,TEXT("SKYIMPACT six probes passed"));
        }
        if(ImpactFrame==30){
            RegisterObstacle({1020,5.75,220},{.3,.3,4},EHitKind::Tree);
            Power=.7; East=1000; North=0; Flight.Height=218.4; Flight.Speed=105; Flight.Grounded=false;
            Flight.Axes.Reset(0.,0.);
        }
        if(ImpactFrame==73 && Damaged && !Failed && SpanLeft[0]==6.85 && SpanLeft[1]<5.5 && SpanLeft[1]>3.8){
            UE_LOG(LogTemp,Display,TEXT("SKYIMPACT tree graze passed"));
        }
        if(ImpactFrame==86){
            RegisterObstacle({East+13.,North+3.6,Flight.Height+1.6},{.3,.3,6},EHitKind::Tree);
        }
        if(ImpactFrame==122 && !Failed && SpanLeft[1]<3.4 && SpanLeft[0]==6.85){
            UE_LOG(LogTemp,Display,TEXT("SKYIMPACT second hit passed"));
            if(Systems.Available(1.)==.5 && Systems.Unit[1].Fire>0. && Systems.Unit[1].Fuel<1.
                && Systems.Control()<1. && !Nozzles->IsMeshSectionVisible(1))
                UE_LOG(LogTemp,Display,TEXT("SKYIMPACT systems passed"));
        }
        // Isolate the flare from navigation, keeping the actual damage from both strikes.
        if(ImpactFrame==125){
            East=700.; North=Heading=Bank=BankVelocity=0.;
            Flight.Height=.18; Flight.Climb=-2.; Flight.Speed=82.; Flight.Pitch=0.;
            Flight.Axes.Reset(0.,atan2(Flight.Climb,Flight.Speed));
            Wheels={};
        }
        if(ImpactFrame==134 && Damaged && Flight.Grounded && !Failed && Flight.TouchdownRate>0.
            && Flight.TouchdownRate<6. && Systems.Available(1.)==.5)
            UE_LOG(LogTemp,Display,TEXT("SKYIMPACT emergency touchdown=%.2f"),Flight.TouchdownRate);
        if(ImpactFrame==135) RestartFromMenu=true;
        if(ImpactFrame==141){
            if(Systems.Available(1.)==1. && Systems.Control()==1. && Systems.Unit[1].Fuel==1. && Nozzles->IsMeshSectionVisible(1))
                UE_LOG(LogTemp,Display,TEXT("SKYIMPACT repair passed"));
            East=700.; Flight.Height=.14; Flight.Climb=-9.; Flight.Speed=82.; Flight.Grounded=false;
            Flight.Axes.Reset(0.,atan2(Flight.Climb,Flight.Speed));
        }
        if(ImpactFrame==172 && Flight.Grounded && !Failed && Wheels.Extension<.2 && Flight.Speed<81.)
            UE_LOG(LogTemp,Display,TEXT("SKYIMPACT belly slide passed"));
        if(ImpactFrame==175) RestartFromMenu=true;
        if(ImpactFrame==180){
            East=145; North=160; Flight.Height=6; Flight.Speed=105; Flight.Grounded=false;
            Flight.Axes.Reset(0.,0.);
        }
        if(ImpactFrame==510){
            if(!Failed && !Wrecked && Smoke.IsEmpty() && Flight.Grounded && East<1. && Body->IsVisible()
               && !Fragments.ContainsByPredicate([](const auto* Part){return Part->IsVisible();}))
                UE_LOG(LogTemp,Display,TEXT("SKYIMPACT reset passed"));
            East=700.; North=0.; Flight.Height=14.; Flight.Speed=85.; Flight.Climb=-75.;
            Flight.Grounded=false;
            Flight.Axes.Reset(0.,atan2(Flight.Climb,Flight.Speed));
        }
        if(ImpactFrame==430 && Wrecked){
            // Inspect the cold wreck as well as the initial flash.
            for(int I=0;I<240;++I) AnimateImpact(.075);
            int Resting=0;
            double Span=0.;
            for(const auto& D:Shards){
                Resting+=D.Settled;
                Span=FMath::Max(Span,(D.Position-WreckFocus).Size());
                if(D.Position.X>17010. || D.Position.Z<0. || D.Position.ContainsNaN())
                    UE_LOG(LogTemp,Error,TEXT("SKYIMPACT escaped hangar or ground at %s"),*D.Position.ToString());
            }
            if(!Body->IsVisible() && Resting==Shards.Num() && Span>550.)
                UE_LOG(LogTemp,Display,TEXT("SKYIMPACT debris settled=%d extent=%.1f"),Resting,Span);
        }
        const TCHAR* Shot=ImpactFrame==172?TEXT("Slide"):ImpactFrame==73?TEXT("Graze"):ImpactFrame==122?TEXT("SecondHit"):ImpactFrame==212?TEXT("Blast"):ImpactFrame==355?TEXT("Smoke"):
            ImpactFrame==440?TEXT("Wreck"):ImpactFrame==490?TEXT("Reset"):ImpactFrame==670?TEXT("Dive"):nullptr;
        if(Shot) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(
            FPaths::ProjectDir()/TEXT("../../Builds/Impact")/(FString(Shot)+TEXT(".png"))),false,false);
        if(ImpactFrame==450) RestartFromMenu=true;
        if(ImpactFrame==710){
            if(Wrecked && HitKind==EHitKind::Ground && WreckFocus.X>ImpactOrigin.X && WreckFocus.Z<180.
               && CrashVelocity.Z< -5000. && ImpactRotation.GetForwardVector().Z<-.5)
                UE_LOG(LogTemp,Display,TEXT("SKYIMPACT dive passed forward=%.1f"),WreckFocus.X-ImpactOrigin.X);
            FPlatformMisc::RequestExit(false);
        }
    }
    const bool ResetFlight=RestartFromMenu || (!ImpactTest && PC->WasInputKeyJustPressed(EKeys::R));
    if(ResetFlight){
        ResetImpact();
        if(ActiveMode!=SkyfrontSim::FlightMode::Free) Sortie={};
        if(Sortie.Base>=2 && !DeploymentReady()){Sortie.Base=0;Sortie.Team=0;}
        Served=true;GroundService=0.;Carrier.clear();RegionMap=false;
        ResetWeapons();
        RepairJet();
        if(!ImpactTest) SetCockpit(true);
        HitKind=EHitKind::None;
        RestartFromMenu=false;
        Regional.resetRadio();Battle=Ops::World{};Battle.difficulty=Sortie.Difficulty;
        for(auto& Mesh:Traffic)Mesh->SetVisibility(false);
        for(auto& Mesh:RiverTraffic)Mesh->SetVisibility(false);
        for(auto& Missile:Interceptors)Missile->SetVisibility(false);
        Mouse={};
        Flight={};
        Wheels={};
        FlapAngle=18.; RudderAngle=0.;
        BankVelocity=CameraHeading=CameraBank=Ground=0;
        FollowAttitude=FQuat::Identity;
        LookYaw=LookPitch=0;
        OrbitZoom=1;
        LookBlend=Mist=TrimAngle=Differential=AileronAngle=DroopAngle=0;
        Power=Bank=Heading=East=North=Accumulator=0;
        HasFlown=Failed=Landed=false;
        LastLanding={}; Flares=Sortie.Decoys; FlareTime=0.;
        if(ActiveMode==SkyfrontSim::FlightMode::Free && Sortie.Valid() && !ImpactTest){
            if(Sortie.Base==8){
                Carrier.spawn(Flight,East,North,Heading);
                Carrier.supply.fuel-=Sortie.Fuel;Carrier.supply.ammo-=Sortie.Count();--Carrier.supply.planes;
                Ground=Naval::Level;
                FollowAttitude=FRotator(0.,FMath::RadiansToDegrees(Heading),0.).Quaternion();
                CameraHeading=FMath::RadiansToDegrees(Heading);
            }else if(Sortie.Base>=2){
                const auto& Port=RiverOps::Ports[Sortie.Base-2];
                East=Port.x-Port.half()+75.;North=Port.y;
                Regional.playerSpawn(Sortie.Base-2,Network);
                auto& Depot=Network.stock[Sortie.Base-2];
                Depot.ammo-=Sortie.Count();Depot.fuel-=Sortie.Fuel;--Depot.planes;
            }else{
                auto& Store=Battle.bases[Sortie.Base];
                if(Sortie.Base==1)East=-3420.;
                Store.ammo-=Sortie.Job==4?0:Sortie.Count();
                Store.fuel-=Sortie.Fuel;--Store.planes;
            }
            for(auto& Unit:Systems.Unit) Unit.Fuel=Sortie.Fuel*.01;
            Battle.pilot={East,North,Flight.Height+1.6};Battle.ground=true;
            if(Sortie.Job>=0 && Sortie.Scenario!=2) Battle.accept(Sortie.Job);
            if(Sortie.Scenario==2)Battle.enabled=true;
        }
        if(ActiveMode!=SkyfrontSim::FlightMode::Free){
            SkyfrontSim::StartApproach(ActiveMode,Flight,East,Heading,Power);
            Ground=SkyfrontSim::GroundAt(East,North);
            HasFlown=true;
            const auto& A=Flight.Axes;
            FollowAttitude=FQuat(A.x,A.y,A.z,A.w);
            CameraHeading=FMath::RadiansToDegrees(Heading);
        }
    }
    if(RunwayCheck>=0 && TestTicks==0){
        if(Wheels.Collapsed || Wheels.Extension<.99 || Failed || Damaged){
            UE_LOG(LogTemp,Error,TEXT("SKYSURFACE reset failed"));
            FPlatformMisc::RequestExit(false);
            return;
        }
        SkyfrontSim::Runway::Trials[RunwayCheck].Setup(Flight,East,Heading);
    }
    if(Wrecked){FlyCamera(PC,Dt);AnimateImpact(Dt);PlaceWeather();return;}
    if(Damaged) MoveDebris(FMath::Min(.08f,Dt));
    const bool Visual=FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"));
    const bool HUDTest=FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest"));
    if(Visual || HUDTest) ++VisualFrame;
    if(!ImpactTest && !Visual && !HUDTest && PC->WasInputKeyJustPressed(Controls[8])) SetCockpit(!Cockpit);
    if(Cockpit && !HUDTest && !Visual && !ImpactTest && !WeatherFrame){
        const bool Cycle=PC->WasInputKeyJustPressed(Controls[9]);
        const int Gain=int(PC->WasInputKeyJustPressed(EKeys::PageUp))-int(PC->WasInputKeyJustPressed(EKeys::PageDown));
        if(Cycle || Gain){
            VisorMode=(VisorMode+int(Cycle))%3;
            VisorGain=FMath::Clamp(VisorGain+Gain,2,10);
            GConfig->SetInt(TEXT("Skyfront.Options"),TEXT("VisorMode"),VisorMode,GGameUserSettingsIni);
            GConfig->SetInt(TEXT("Skyfront.Options"),TEXT("VisorGain"),VisorGain,GGameUserSettingsIni);
            GConfig->Flush(false,GGameUserSettingsIni);
        }
    }
    if(HUDTest && VisualFrame==901){
        SetCockpit(true);
        LookYaw=18.;
        LookPitch=-6.;
    }
    if(HUDTest && VisualFrame==961) SetCockpit(false);
    if(HUDTest && VisualFrame==1261) SetCockpit(true);
    if(HUDTest && VisualFrame==1321) SetCockpit(false);
    if(HUDTest && VisualFrame==361){
        Flight.Height=290;
        Flight.Speed=149;
        Flight.Grounded=false;
        Power=1.;
        Mouse.Move(85,65);
    }
#if WITH_EDITOR
    // Wait for newly generated materials before starting the first timing window.
    if((VisualFrame==15 || ImpactFrame==15) && GShaderCompilingManager){
        GShaderCompilingManager->FinishAllCompilation();
        UE_LOG(LogTemp,Display,TEXT("SKYVISUAL shaders ready"));
    }
#endif
    if(HUDTest && (VisualFrame==1081 || VisualFrame==1321)){
        Flight={};
        Flight.Height=450.;
        Flight.Speed=150.;
        Flight.Grounded=false;
        Failed=false;
        Bank=BankVelocity=Heading=CameraHeading=CameraBank=East=North=Accumulator=0.;
        Mouse.Center();
        if(VisualFrame==1081) Mouse.Move(180,0);
        else Mouse.Move(0,180);
    }
    const bool DoubleStepCapture=HUDTest && VisualFrame>=1901 && VisualFrame<=3060;
    if(HUDTest && VisualFrame==1801){
        Flight={};
        Flight.Height=560.;
        Flight.Speed=155.;
        Flight.Grounded=false;
        FollowAttitude=FQuat::Identity;
        Bank=BankVelocity=Heading=CameraHeading=CameraBank=East=North=Accumulator=0.;
        Mouse.Center();
        LookYaw=132.;
        LookPitch=-8.;
        OrbitZoom=.695;
    }
    if(HUDTest && VisualFrame==1901){
        Flight={};
        Flight.Height=1200.;
        Flight.Speed=175.;
        Flight.Grounded=false;
        East=North=Accumulator=LookYaw=LookPitch=0.;
        OrbitZoom=1.;
        Mouse.Move(0,180);
    }
    if(HUDTest && VisualFrame==2813) Mouse.Center();
    if(HUDTest && (VisualFrame==3061 || VisualFrame==3361)){
        Flight={};
        Flight.Height=1200;
        Flight.Speed=150;
        Flight.Grounded=false;
        Failed=false;
        East=North=Heading=CameraHeading=CameraBank=BankVelocity=Bank=Accumulator=0.;
        FollowAttitude=FQuat::Identity;
        Mouse.Center();
        Mouse.Move(VisualFrame==3061?-127.:127.,-127.);
    }

    if(HUDTest && VisualFrame==301) SetCockpit(true);
    if(HUDTest && VisualFrame==361) SetCockpit(false);
    if(HUDTest && VisualFrame==305){
        Systems.WingHit(1,2.7);
        Systems.Unit[1].Fuel=.62;
        Power=.7;
    }
    if(HUDTest && VisualFrame==332){
        Systems={};
        Flight={};
        East=North=Heading=Bank=BankVelocity=0.;
        Power=0.;
        Mouse.Center();
        LookPitch=LookYaw=0.;
    }
    // Replay a diagonal push at 50% sensitivity, already banked.
    // These are simulated mouse deltas, not interpolated attitude keyframes.
    const int BankFrame=VisualFrame-3661;
    const bool BankTest=HUDTest && BankFrame>=0 && BankFrame<720;
    if(BankTest){
        if(BankFrame==0){
            Flight={};
            Flight.Height=850.; Flight.Speed=236.; Flight.Grounded=false;
            Flight.TurnRate=-.09;
            Sensitivity=.5; Power=1.; Failed=false;
            East=North=Heading=CameraHeading=BankVelocity=Accumulator=0.;
            Bank=-68.; FollowAttitude=FRotator(0.,0.,Bank).Quaternion();
            Wheels.Down=false; Wheels.Extension=0.;
            Mouse.Center();
            // Centred stick now holds the established bank.
        }
        auto MoveToRim=[&](double Up){
            const double Right=-std::sqrt(1.-Up*Up);
            Mouse.Move((Right-Mouse.Target.Right)*360.*Sensitivity,(Up-Mouse.Target.Up)*360.*Sensitivity);
        };
        if(BankFrame==96) MoveToRim(-.76);
        if(BankFrame==132) Mouse.Center();
        if(BankFrame==186) Mouse.Move(0.,-180.*Sensitivity);
        if(BankFrame==312) Mouse.Move(0.,-40.*Sensitivity);
        if(BankFrame==396) Mouse.Center();
        if(BankFrame==438) Mouse.Move(176.*Sensitivity,314.*Sensitivity);
        if(BankFrame==596) Mouse.Center();
    }
    const int RollFrame=VisualFrame-4381;
    const bool RollTest=HUDTest && RollFrame>=0 && RollFrame<720;
    if(RollTest && RollFrame==0){
        Flight={}; Flight.Speed=150.; Flight.Height=1200.; Flight.Grounded=false;
        Failed=false; Power=.4; Sensitivity=1.;
        East=North=Heading=CameraHeading=BankVelocity=Bank=Accumulator=0.;
        FollowAttitude=FQuat::Identity;
        Mouse.Center(); Mouse.Move(180.,0.);
    }
    if(RollTest && RollFrame==526) Mouse.Center();
    if(HUDTest && VisualFrame>=5101){
        // Fixed-step demonstration of the same actuator, isolated from the flight test.
        const int T=VisualFrame-5101;
        Exhaust->SetScalarParameterValue(TEXT("Boost"),0.f);
        Exhaust->SetScalarParameterValue(TEXT("Power"),0.f);
        if(T==0){
            Vapour->SetScalarParameterValue(TEXT("Boost"),0.f);
            Wheels={};
            Wheels.Toggle(false);
            SetActorLocationAndRotation(FVector(0,0,900),FRotator::ZeroRotator);
            const FVector Side(946,-1660,986);
            View->SetFieldOfView(75.f);
            View->SetWorldLocationAndRotation(Side,(FVector(50,0,850)-Side).Rotation());
        }
        if(T==270) Wheels.Toggle(false);
        if(T<240 || T>=270) Wheels.Step(1./120.,false,120.,0.,105.);
        PoseGear(Wheels.Extension);
        Flight.Grounded=false;
        PoseLandingSurfaces(1./120.,80.,T<135?-1.:T<270?0.:1.);
        // Additional rear views outside the gear measurement windows.
        if(T==121 || T==251 || T==521){
            const FVector Rear(-1590,-565,1250);
            View->SetWorldLocationAndRotation(Rear,(FVector(-405,0,970)-Rear).Rotation());
        }
        if(T==126 || T==256 || T==526){
            const FString Name=T==126?TEXT("RudderLeft"):T==256?TEXT("RudderNeutral"):TEXT("RudderRight");
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(
                FPaths::ProjectDir()/TEXT("../../Builds")/(Name+TEXT(".png"))),false,false);
        }
        if(T==129 || T==259){
            const FVector Side(946,-1660,986);
            View->SetWorldLocationAndRotation(Side,(FVector(50,0,850)-Side).Rotation());
        }
        const int Pass=T<135?12:(T<270?13:14);
        if(T==25 || T==150 || T==310) VisualPass.store(Pass);
        if(T==119 || T==249 || T==519){
            VisualPass.store(0);
            const FString Label=SceneNames[Pass];
            UE_LOG(LogTemp,Display,TEXT("SKYHUD %s extension=%.2f flap=%.2f rudder=%.2f"),*Label,Wheels.Extension,FlapAngle,RudderAngle);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/(Label+TEXT(".png"))),false,false);
        }
        if(T>=560) FPlatformMisc::RequestExit(false);
        return;
    }
    // Optional real-time rendering benchmark. This path does not drive the flight model.
    if(VisualFrame>=3650 && FParse::Param(FCommandLine::Get(),TEXT("SkyOrbit"))){
        const double Now=FPlatformTime::Seconds();
        static double Start=Now,MeasureStart=0.,Finish=0.;
        static int32 Ticks=0;
        const double T=Now-Start;
        const double Angle=T*(2.*PI/60.);
        const FVector Centre(120000,0,42000);
        const FVector Air=Centre+FVector(170000*std::sin(Angle),-170000*std::cos(Angle),0);
        const double Yaw=FMath::RadiansToDegrees(Angle);
        SetActorLocationAndRotation(Air,FRotator(3,Yaw,62));
        PoseGear(0.);
        const FRotator Cam(-17,Yaw+12*std::sin(.37*T),10);
        View->SetFieldOfView(80.f);
        View->SetWorldLocationAndRotation(Air+Cam.RotateVector(FVector(-2450,0,160)),Cam);
        if(!Finish && T>=3.){
            if(!MeasureStart){
                MeasureStart=Now;
                VisualPass.store(8);
            }else ++Ticks;
            if(Now-MeasureStart>=60.){
                VisualPass.store(0);
                Finish=Now;
                UE_LOG(LogTemp,Display,TEXT("SKYORBIT %d ticks %.3f seconds %.1f FPS"),Ticks,Now-MeasureStart,Ticks/(Now-MeasureStart));
                FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds/Orbit.png")),false,false);
            }
        }
        if(Finish && Now-Finish>.6) FPlatformMisc::RequestExit(false);
        return;
    }
    const bool Flyby=Visual && VisualFrame>990;
    if(HUDTest && VisualFrame==961){
        Mouse.Center();
        Mouse.Move(0,-150);
        Bank=BankVelocity=0.;
        Flight.TurnRate=0.;
        Flight.Height=Ground+54.;
        Flight.Climb=-12.;
        Flight.Pitch=-.046; Flight.Axes.Reset(Heading,Flight.Pitch);
        Flight.PitchRate=Flight.Incidence=0.;
    }
    if(VisualFrame==991 && Visual){
        Flight.Height=110;
        Flight.Speed=158;
        Flight.Grounded=false;
        Power=1.;
        Accumulator=0;
    }
    const bool Testing=FParse::Param(FCommandLine::Get(),TEXT("SkyTest"));
    auto Key=[this,PC,Visual,HUDTest,Testing](FKey K){return !ImpactTest && !Visual && !HUDTest && !Testing && PC->IsInputKeyDown(K)?1.:0.;};
    FreeLook=Key(EKeys::RightMouseButton)>0 || (HUDTest && VisualFrame>=901 && VisualFrame<961) || (HUDTest && VisualFrame>=1801 && VisualFrame<1901);
    const int Wheel=int(PC->WasInputKeyJustPressed(EKeys::MouseScrollUp))-int(PC->WasInputKeyJustPressed(EKeys::MouseScrollDown));
    if(HUDTest && VisualFrame>=305 && VisualFrame<332){
        FreeLook=true;
        LookPitch=VisualFrame<320?-13.:-42.;
        LookYaw=VisualFrame<320?0.:-16.;
        if(VisualFrame==320) Mouse.Move(130,100);
    }
    if(WeatherFrame>=1042 && WeatherFrame<=1170){FreeLook=true;LookYaw=42.;LookPitch=-6.;}
    if(FreeLook && !Cockpit) OrbitZoom=std::clamp(OrbitZoom-Wheel*.08,.64,2.);
    if(!FreeLook) Sensitivity=std::clamp(Sensitivity+Wheel*.1,.3,2.);
    const bool Center=ResetFlight || PC->IsInputKeyDown(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton) ||
        PC->WasInputKeyJustPressed(EKeys::R);
    if(!ImpactTest && !Visual && !HUDTest && !Testing && !Failed && PC->PlayerInput){
        if(Center) Mouse.Center();
        const double DX=PC->PlayerInput->GetRawKeyValue(EKeys::MouseX);
        const double DY=PC->PlayerInput->GetRawKeyValue(EKeys::MouseY);
        if(FreeLook){
            LookYaw=FMath::UnwindDegrees(LookYaw+.22*DX);
            if(Cockpit) LookYaw=std::clamp(LookYaw,-58.,58.);
            LookPitch=std::clamp(LookPitch+.22*DY,Cockpit?-58.:-78.,Cockpit?45.:78.);
        }else if(!Center) Mouse.Move(Sensitivity*(std::abs(DX)>Extra[8]?DX:0.),Sensitivity*(std::abs(DY)>Extra[8]?DY:0.)*(Extra[6]?-1.:1.));
    }
    if(!FreeLook){
        const double Return=std::exp(-13.*FMath::Min(Dt,.15f));
        LookYaw*=Return;
        LookPitch*=Return;
    }
    auto StickAxis=[&](FKey Axis){
        if(Testing || Visual || HUDTest || ImpactTest || FreeLook)return 0.;
        const double Raw=PC->GetInputAnalogKeyState(Axis);
        return std::abs(Raw)<.12?0.:std::clamp(std::copysign((std::abs(Raw)-.12)/.88,Raw)*StickGain,-1.,1.);
    };
    static const FKey UsbRoll(FName(TEXT("GenericUSBController_Axis1")));
    static const FKey UsbPitch(FName(TEXT("GenericUSBController_Axis2")));
    static const FKey UsbPower(FName(TEXT("GenericUSBController_Axis3")));
    const bool StickConnected=UseHotas && !Testing && !HUDTest && !Visual && !ImpactTest && UsbPitch.IsValid() &&
        (PC->GetInputAnalogKeyState(UsbRoll)!=0.f || PC->GetInputAnalogKeyState(UsbPitch)!=0.f);
    auto UsbAxis=[&](FKey Axis){
        const double InputValue=2.*PC->GetInputAnalogKeyState(Axis)-1.;
        return std::abs(InputValue)<.06?0.:std::clamp(InputValue*StickGain,-1.,1.);
    };
    const double PadRoll=StickConnected?UsbAxis(UsbRoll):StickAxis(EKeys::Gamepad_LeftX);
    const double PadPitch=(StickConnected?-UsbAxis(UsbPitch):StickAxis(EKeys::Gamepad_LeftY))*(Extra[6]?-1.:1.);
    const double Lever=StickConnected?std::clamp(double(PC->GetInputAnalogKeyState(UsbPower)),0.,1.):0.;
    const double KeyboardRoll=std::clamp(Key(Controls[3])-Key(Controls[2])+PadRoll,-1.,1.);


    if(!Visual && !Testing && !HUDTest && !Failed && PC->WasInputKeyJustPressed(Controls[7]))
        Wheels.Toggle(Flight.Grounded);
    bool Brake=Key(Controls[6])>0;
    constexpr double Step=1./120;
    Accumulator+=RunwayCheck>=0?Step*12.:DoubleStepCapture?Step*2.:(Flyby || HUDTest)?Step:FMath::Min(Dt,.15f);
    while(Accumulator>=Step && !Failed){
        Accumulator-=Step;
        Power=Brake?0:StickConnected?Lever:std::clamp(Power+Step*.4*(Key(Controls[0])-Key(Controls[1])),0.,1.);
        Mouse.Advance(Step);
        const auto ShipBefore=Carrier.ship();
        const auto LocalBefore=ShipBefore.local(East,North);
        const bool Coupled=Carrier.phase!=Naval::Deck::Free;
        const bool DeckClosed=Coupled && Weather.Closed(ShipBefore.x,ShipBefore.y);
        Carrier.advance(Step,Power,Brake,DeckClosed,Flight,East,North,Heading);
        if(Coupled){
            if(Carrier.phase==Naval::Deck::Caught){
                Power=0.;
                if(Carrier.wait>5.){
                    if(Carrier.supply.fuel>=Sortie.Fuel && Carrier.supply.ammo>=Sortie.Count()){
                        Carrier.supply.fuel-=Sortie.Fuel;Carrier.supply.ammo-=Sortie.Count();
                        ResetWeapons();RepairJet();Flares=Sortie.Decoys;
                        for(auto& Tank:Systems.Unit)Tank.Fuel=Sortie.Fuel*.01;
                    }
                    Carrier.spawn(Flight,East,North,Heading);
                }
            }
            const bool DeckBoost=!DeckClosed && Power>.94 && (Key(EKeys::LeftShift)||Key(EKeys::RightShift));
            Flight.Boost=DeckBoost?std::clamp((Power-.94)/.06,0.,1.):0.;
            Systems.Step(Step,Power,DeckBoost);
            Ground=Naval::Level;
            Wheels.Step(Step,Flight.Grounded,Flight.Height-Ground,Flight.Climb,Flight.Speed);
            Bank=BankVelocity=0.;Mouse.Center();
            if(!Flight.Grounded){HasFlown=true;Landed=false;}
            continue;
        }
        double RollInput=Flyby?.32:(KeyboardRoll!=0 ? KeyboardRoll : Mouse.Roll());
        if(Detail[5] && !Flight.Grounded && std::abs(RollInput)<.02 && !Testing && !HUDTest && !Visual)
            RollInput=std::clamp(-FMath::UnwindDegrees(Bank)*.018,-.68,.68);
        const double V=std::hypot(Flight.Speed,Flight.Climb);
        if(Damaged && !Flight.Grounded){
            const double L=(6.85-SpanLeft[0])/4.75,R=(6.85-SpanLeft[1])/4.75;
            const double Tail=LostTail[0]+LostTail[1],Fin=LostFin[0]+LostFin[1];
            RollInput=Systems.Roll(RollInput,L,R,LostTail[1]-LostTail[0]);
            Flight.Speed*=exp(-Step*(.034*(L+R)+.014*(Tail+Fin)));
            Flight.Axes.Advance(-Step*(.061*(L+R)+.047*Tail),Step*.046*(LostFin[1]-LostFin[0]));
            Flight.Climb-=Step*(5.*(L+R)+2.*Tail);
        }
        if(Flight.Grounded){Bank=BankVelocity=0.;}
        else SkyfrontSim::RollStep(Step,RollInput,Bank,BankVelocity,V);
        const double Rad=FMath::DegreesToRadians(Bank);
        SkyfrontSim::Runway::Surface Before(East,North);
        const bool OnDeckBefore=Naval::surface(LocalBefore);
        if(OnDeckBefore){Before.Height=Naval::Level;Before.Paved=true;}
        Ground=Before.Height;
        const bool Burner=Flyby || (HUDTest && !Flight.Grounded) || (!Battle.transport && !Testing && (Key(EKeys::LeftShift)||Key(EKeys::RightShift)));
        const FVector Previous(East,North,Flight.Height+1.6);
        bool WasAirborne=!Flight.Grounded;
        if(RunwayCheck>=0){
            ++TestTicks;
            SkyfrontSim::Runway::Trials[RunwayCheck].Drive(East,Mouse,Power,Brake);
        }else if(Testing){
            const int32 T=TestTicks++;
            Power=T<1540?std::min(1.,T/300.):0.;
            if(T<1540 && Flight.Speed>75 && Mouse.Target.Up==0) Mouse.Move(0,180);
            if(T==1540) Mouse.Center();
            if(T==1640) Mouse.Move(0,-180);
            Brake=HasFlown && Flight.Grounded;
        }
        if(Flight.Grounded && Flight.Speed<10 && North>9000.){
            const int StripId=RiverOps::Landing(East,North);
            if(StripId>=0 && !RiverOps::launchAllowed(StripId,Sortie.Team,Network,Weather)){
                Power=0.;Brake=true;Battle.say("Bahn gesperrt");
            }
        }else if(Battle.enabled && Flight.Grounded && Flight.Speed<10 && std::abs(North)<35.){
            const int FieldId=East < -750.?1:East>3150.?2:0;
            const auto& FieldState=Battle.bases[FieldId];
            if(FieldId==2 || !FieldState.open()){
                Power=0.;Brake=true;
                Battle.say("Bahn gesperrt");
            }
        }
        Systems.Step(Step,Power,Burner);
        if(ReserveFuel>0.)for(auto& Cell:Systems.Unit){
            const double Transfer=std::min(ReserveFuel,std::max(0.,Sortie.Fuel*.01-Cell.Fuel));
            Cell.Fuel+=Transfer;ReserveFuel-=Transfer;
        }
        const double Pedal=(Key(Controls[5])-Key(Controls[4]))*(1.-.46*(LostFin[0]+LostFin[1]))*Systems.Control()
                          +Systems.Yaw(Power);
        CrashVelocity=FVector(std::cos(Heading)*Flight.Speed,std::sin(Heading)*Flight.Speed,Flight.Climb)*100.;
        if(Wheels.Collapsed){
            Power=0.;
            Wheels.Slide(Flight,Step);
        }else{
            SkyfrontSim::PilotStep(Flight,Step,Systems.Available(Power)*(Battle.transport?.74:1.)*(1.-.13*Weather.Ice)*(1.-.68*Weather.Exposure)*Sortie.Agility(),(PadPitch!=0.?PadPitch:Mouse.Pitch())*Systems.Control()*(1.-.43*(LostTail[0]+LostTail[1])),Brake,Rad,Burner,Ground,Pedal,BankVelocity);
            Wheels.Step(Step,Flight.Grounded,Flight.Height-Ground,Flight.Climb,std::hypot(Flight.Speed,Flight.Climb));
        }
        const auto& Axes=Flight.Axes;
        if(std::hypot(Axes.North(),Axes.East())>.0001)
            Heading=std::atan2(Axes.North(),Axes.East());
        East+=std::cos(Heading)*Flight.Speed*Step;
        North+=std::sin(Heading)*Flight.Speed*Step;
        if(!Flight.Grounded && Weather.Mode==6 && Weather.Local>.95 && Flight.Speed>90.){Systems.Unit[0].Hydraulic=true;Damaged=true;}
        if(!Flight.Grounded && Weather.Ice>0.)Flight.Speed*=std::exp(-.007*Weather.Ice*Step);
        if(!Flight.Grounded) Weather.Drift(Step,Weather.Seconds,East,North,Flight.Climb);
        const double WingUp=Axes.UpZ()*std::cos(Rad)+Axes.RightZ()*std::sin(Rad);
        // Detect a nose strike before the landing model levels the airframe.
        if(WasAirborne && Axes.Rise()<-.18 && Flight.Height-Ground+1.6+9.7*Axes.Rise()<.15)
            Failed=true;
        const double WingSlope=Axes.RightZ()*std::cos(Rad)-Axes.UpZ()*std::sin(Rad);
        if(WasAirborne && !Failed && !HUDTest && !Visual && FMath::Abs(WingSlope)>.1){
            const int K=WingSlope<0;
            const double Reach=(Flight.Height-Ground+1.6)/FMath::Abs(WingSlope);
            if(Reach<SpanLeft[K]){
                const FQuat Tilt=FQuat(Axes.x,Axes.y,Axes.z,Axes.w)*FRotator(0,0,Bank).Quaternion();
                if(Ground<=SkyfrontSim::Sea || Reach<2.) Failed=true;
                else Failed=Strike({-2.,K?Reach:-Reach,.2},EHitKind::Ground,Tilt);
            }
        }
        SkyfrontSim::Runway::Surface After(East,North);
        const auto ShipAfter=Carrier.ship();
        const auto LocalAfter=ShipAfter.local(East,North);
        const bool OnDeckAfter=Naval::surface(LocalAfter);
        if(OnDeckAfter){
            After.Height=Naval::Level;After.Paved=true;
            if((!OnDeckBefore && Flight.Height<Naval::Level-.25) ||
                (std::abs(LocalAfter.x-9)<27. && std::abs(LocalAfter.y-24)<12. && Flight.Height<Naval::Level+22.))Failed=true;
        }else if(OnDeckBefore && Flight.Grounded){
            Flight.Grounded=false;Flight.Climb=0.;Flight.Height=Naval::Level;
        }
        Ground=After.Height;
        if(After.Impact(Flight,Wheels,WasAirborne,Before,Step)) Failed=true;
        if(OnDeckAfter && Flight.Grounded && !Failed){
            const double RelativeSpeed=Flight.Speed-ShipAfter.speed;
            if(Wheels.Collapsed || Wheels.Extension<.98)Failed=true;
            else if(Naval::crossWire(LocalBefore,LocalAfter,RelativeSpeed,Heading-ShipAfter.yaw,true)){
                Carrier.attach(Naval::Deck::Caught,LocalAfter,RelativeSpeed);Power=0.;
            }
        }
        Wheels.Rotate(Step,Flight,Mouse.Pitch()>0.);
        if(!Flight.Grounded){ HasFlown=true; Landed=false; }
        if(Flight.Grounded && WasAirborne && WingUp<.951) Failed=true;
        if(Flight.Grounded && HasFlown && Flight.Speed<1 && !Failed) Landed=true;
        if(std::abs(East-1200)>SkyfrontSim::Half || std::abs(North)>SkyfrontSim::Half){
            HitKind=EHitKind::Boundary;
            Failed=true;
        }else if(!HUDTest && !Visual){
            const FQuat Pose=Flight.Grounded?FRotator(0,FMath::RadiansToDegrees(Heading),0).Quaternion():
                FQuat(Axes.x,Axes.y,Axes.z,Axes.w)*FRotator(0,0,Bank).Quaternion();
            FVector Contact=FVector::ZeroVector;
            HitKind=SweepJet(Previous,{East,North,Flight.Height+1.6},Pose,&Contact);
            if(HitKind!=EHitKind::None){
                Failed=Failed || Strike(Contact,HitKind,Pose);
                if(!Failed) HitKind=EHitKind::None;
            }
            else if(Failed) HitKind=Ground<=SkyfrontSim::Sea?EHitKind::Water:EHitKind::Ground;
        }
        if(WasAirborne && Flight.Grounded && !Failed && ActiveMode!=SkyfrontSim::FlightMode::Free)
            LastLanding.Capture(ActiveMode,Flight,East,North);
    }
    if(RunwayCheck>=0){
        const auto& Trial=SkyfrontSim::Runway::Trials[RunwayCheck];
        if(Trial.Sink==0. && !Flight.Grounded && Mouse.Target.Up==0.) Failed=true;
        const bool Pass=!Failed && !Damaged && Trial.Passed(East,Flight,Wheels);
        if(Pass || Failed || TestTicks>=7200){
            UE_LOG(LogTemp,Display,TEXT("SKYSURFACE case=%d pass=%d x=%.1f speed=%.1f sink=%.2f collapsed=%d"),
                RunwayCheck,int(Pass),East,Flight.Speed,Flight.TouchdownRate,int(Wheels.Collapsed));
            if(!Pass){FPlatformMisc::RequestExit(false);return;}
            if(++RunwayCheck==int32(UE_ARRAY_COUNT(SkyfrontSim::Runway::Trials))) RunwayCheck=-1;
            TestTicks=0;
            RestartFromMenu=true;
            return;
        }
    }else if(TestTicks>0 && (Failed || Landed || TestTicks>=7200)){
        UE_LOG(LogTemp,Display,TEXT("SKYTEST landed=%d touchdown=%.2f distance=%.1f"),int32(Landed),Flight.TouchdownRate,East);
        FPlatformMisc::RequestExit(false);
    }
    const double Yaw=FMath::RadiansToDegrees(Heading);
    const double Collapse=Wheels.Collapsed?1.-Wheels.Extension:0.;
    const FVector P(East*100,North*100,160+(Flight.Height+Wheels.PivotLift())*100-36.*Collapse);
    const auto& Basis=Flight.Axes;
    const double VisibleBank=Bank;
    const double VisiblePitch=Flight.Pitch;
    const double LocalPitch=FMath::RadiansToDegrees(Wheels.PitchOffset)+FMath::RadiansToDegrees(Flight.Incidence)*
        std::clamp((Flight.Height-Ground-3.)/8.,0.,1.);
    const FQuat Track=Flight.Grounded?
        FRotator(0.,Yaw,0.).Quaternion():
        FQuat(Basis.x,Basis.y,Basis.z,Basis.w)*FRotator(0.,0.,Bank).Quaternion();
    SetActorLocationAndRotation(P,Track*FRotator(LocalPitch,0.,0.).Quaternion());
    if(Failed){ResetWeapons();if(Traffic.Num()>31){Traffic[30]->SetVisibility(false);Traffic[31]->SetVisibility(false);}}
    else if(WasFlying && !Visual && !Testing && !HUDTest && !ImpactTest && !WeatherFrame){
        if(PC->WasInputKeyJustPressed(Controls[12])) WX=!WX;
        ChaffTimer=FMath::Max(0.,ChaffTimer-Dt);
        if(!Flight.Grounded && ChaffLeft>0 && ChaffTimer<=0. && PC->WasInputKeyJustPressed(EKeys::Insert)){
            --ChaffLeft;ChaffTimer=1.2;
        }
        if(PC->WasInputKeyJustPressed(EKeys::BackSpace))for(int K=1;K<=6;K++){
            const int Rail=(SelectedRail+K)%6;
            if(Arms.Mounted[Rail] && Sortie.type(Rail)!=SkyfrontSim::Loadout::Tank){SelectedRail=Rail;break;}
        }
        FlareTime=FMath::Max(0.,FlareTime-Dt);
        if(!Flight.Grounded && Flares>0 && FlareTime<=0. && PC->WasInputKeyJustPressed(Controls[13])){
            --Flares; FlareTime=.9;
        }
        const bool Held=PC->IsInputKeyDown(EKeys::LeftMouseButton);
        if(!Held) Arms.TriggerReady=true;
        UpdateWeapons(FMath::Min(.1f,Dt),Arms.TriggerReady && (Held || PC->WasInputKeyJustPressed(EKeys::LeftMouseButton)),
            PC->WasInputKeyJustPressed(Controls[10]),PC->WasInputKeyJustPressed(Controls[11]));
    }
    if(Failed && HitKind!=EHitKind::Boundary && !Visual && !HUDTest && !Testing){
        ImpactRotation=Flight.Grounded && CrashVelocity.Z< -600.?
            FQuat(Basis.x,Basis.y,Basis.z,Basis.w)*FRotator(0.,0.,Bank).Quaternion():GetActorQuat();
        AnimateImpact(Dt);
        return;
    }
    const double CameraDt=DoubleStepCapture?Step*2.:(Flyby || HUDTest)?Step:Dt;
    const double Ease=1.-std::exp(-6.3*CameraDt);
    // Follow the trajectory. The chase camera must not cancel elevator deflection.
    CameraHeading+=FMath::UnwindDegrees(Yaw-CameraHeading)*(1.-std::exp(-8.*CameraDt));
    FollowAttitude=FQuat::Slerp(FollowAttitude,Track,Ease).GetNormalized();
    CameraBank=FollowAttitude.Rotator().Roll;
    const FQuat Chase=FollowAttitude*FRotator(-10.,0.,0.).Quaternion();
    const FQuat Orbit=FRotator(-9.+LookPitch,CameraHeading+LookYaw,0.).Quaternion();
    LookBlend+=((FreeLook?1.:0.)-LookBlend)*Ease;
    const double Weight=LookBlend;
    const FQuat Cam=FQuat::Slerp(Chase,Orbit,Weight);
    const double Pace=std::clamp(std::hypot(Flight.Speed,Flight.Climb)/260.,0.,1.);
    View->SetFieldOfView(75.f+float(7*Pace+3*Flight.Boost));
    FVector Eye=P+Cam.RotateVector(FVector((-2550-310*Pace)*(1.+Weight*(OrbitZoom-1.)),0,205));
    const double FloorZ=300.+100.*SkyfrontSim::GroundAt(Eye.X/100,Eye.Y/100);
    FQuat ViewAngle=Cam;
    if(Eye.Z<FloorZ){
        Eye.Z=FloorZ;
        // Correct the line of sight if terrain lifted the orbit camera.
        const FVector Aim=P+Cam.RotateVector(FVector(0,0,205));
        ViewAngle=FQuat::FindBetweenNormals(Cam.GetForwardVector(),(Aim-Eye).GetSafeNormal())*Cam;
    }
    AnimateControls(KeyboardRoll!=0.?KeyboardRoll:Mouse.Roll());
    if(Cockpit){
        View->SetFieldOfView(90.f);
        const double Kick=Detail[3]?std::max(0.,IgnitionTime)*2.1:0.;
        View->SetWorldLocationAndRotation(GetActorTransform().TransformPosition({451,0,149}),
             GetActorQuat()*FRotator(LookPitch-5.+Kick,LookYaw,Detail[3]?.12*(FlightEffects::wingMotion(Arms.Shots[0].Life)-FlightEffects::wingMotion(Arms.Shots[1].Life)):0.).Quaternion());
    }else{
        // Let the jet move in frame while the camera catches up. Keep free look independent.
        const double Framing=std::clamp(-LocalPitch*.46,-1.7,3.8)*(1.-Weight);
        View->SetWorldLocationAndRotation(Eye,ViewAngle*FRotator(Framing,0.,0.).Quaternion());
    }
    PlaceWeather();
    if(WasFlying && !Failed && !Visual && !Testing && !HUDTest && !ImpactTest && !WeatherFrame){
        if(PC->WasInputKeyJustPressed(EKeys::F9))ShowRoutes=!ShowRoutes;
        StreamGround(false);
        UpdateNetwork(FMath::Min(.1f,Dt));
        UpdateTraffic(FMath::Min(.1f,Dt),PC);
    }
    const double Condense=FlightEffects::condensation(std::hypot(Flight.Speed,Flight.Climb),Flight.Load,Weather.Rain,Ground<=SkyfrontSim::Sea,Flight.Grounded);
    Mist+=(Condense-Mist)*Ease;
    Vapour->SetScalarParameterValue(TEXT("Boost"),Cockpit?0.f:float(Mist));
    Vapour->SetScalarParameterValue(TEXT("Power"),float(std::clamp((Pace-.29)*3.,0.,1.)));
    double Extension=Wheels.Extension;
    Exhaust->SetScalarParameterValue(TEXT("Boost"),float(Flight.Boost));
    Exhaust->SetScalarParameterValue(TEXT("Power"),float(Power));
    for(int K=0;K<2;++K){
        const auto& S=Systems.Unit[K];
        if(!S.Running() && Nozzles->IsMeshSectionVisible(K)) Nozzles->SetMeshSectionVisible(K,false);
        if(!Flames.IsValidIndex(K)) continue;
        auto* Fire=Flames[K].Get();
        Fire->SetVisibility(S.Fire>0. && !Failed);
        if(S.Fire<=0.) continue;
        const FVector Pos=Body->GetComponentTransform().TransformPosition(FVector(-795,K?63.:-63.,6));
        Fire->SetWorldLocationAndRotation(Pos,FRotationMatrix::MakeFromZ(View->GetComponentLocation()-Pos).Rotator());
        auto* Mat=CastChecked<UMaterialInstanceDynamic>(Fire->GetMaterial(0));
        Mat->SetScalarParameterValue(TEXT("Age"),float(12.-S.Fire));
        Mat->SetScalarParameterValue(TEXT("PuffAlpha"),float(FMath::Min(1.,S.Fire)));
    }
    if(RollTest){
        if(RollFrame==162 || RollFrame==290 || RollFrame==565 || RollFrame==719)
            UE_LOG(LogTemp,Display,TEXT("SKYHUD FreeRoll frame=%d bank=%.2f up=%.3f rate=%.2f"),RollFrame,Bank,GetActorUpVector().Z,BankVelocity);
        if(RollFrame%4==0 && FParse::Param(FCommandLine::Get(),TEXT("SkyRollMovie"))){
            const auto Name=FString::Printf(TEXT("RollMovie/F%04d.png"),RollFrame/4);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/Name),false,false);
        }
    }else if(BankTest){
        const int Pass=BankFrame<96?25:BankFrame<132?26:BankFrame<438?27:28;
        if(BankFrame==24 || BankFrame==99 || BankFrame==203 || BankFrame==458)VisualPass.store(Pass);
        const auto Capture=[&](const FString& Label){
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/(Label+TEXT(".png"))),false,false);
        };
        if(BankFrame==91 || BankFrame==131 || BankFrame==307 || BankFrame==587){
            VisualPass.store(0);
            Capture(SceneNames[Pass]);
        }else if(BankFrame%4==0 && FParse::Param(FCommandLine::Get(),TEXT("SkyBankMovie"))){
            Capture(FString::Printf(TEXT("BankMovie/F%04d"),BankFrame/4));
        }
    }else if(HUDTest){
        if(VisualFrame==316 || VisualFrame==329){
            const FString Shot=VisualFrame==316?TEXT("SystemsHUD.png"):TEXT("ControlsHUD.png");
            UE_LOG(LogTemp,Display,TEXT("SKYHUD station %s fuel=%.2f thrust=%.2f stick=%.1f lever=%.1f"),
                *Shot,Systems.Unit[1].Fuel,Systems.Available(Power),ControlColumn->GetRelativeRotation().Roll,
                ThrottleLever->GetRelativeRotation().Pitch);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/Shot),false,false);
        }
        const int Pass=VisualFrame>=3361?24:VisualFrame>=3061?23:VisualFrame>=2800?20:VisualFrame>=1901?19:VisualFrame>=1801?18:VisualFrame<=300?9:VisualFrame<=360?21:VisualFrame<=900?10:VisualFrame<=960?22:VisualFrame<=1080?11:VisualFrame<=1260?15:VisualFrame<=1320?17:16;
        if(VisualFrame==3080 || VisualFrame==3380 || VisualFrame==910 || VisualFrame==310 || VisualFrame==1810 || VisualFrame==1920 || VisualFrame==2815 || VisualFrame==120 || VisualFrame==540 || VisualFrame==971 || VisualFrame==1100 || VisualFrame==1265 || VisualFrame==1340) VisualPass.store(Pass);
        if(VisualFrame==3300 || VisualFrame==3600 || VisualFrame==950 || VisualFrame==350 || VisualFrame==1880 || VisualFrame==2340 || VisualFrame==3050 || VisualFrame==300 || VisualFrame==900 || VisualFrame==1031 || VisualFrame==1260 || VisualFrame==1310 || VisualFrame==1740){
            VisualPass.store(0);
            const FString Label=SceneNames[Pass];
            UE_LOG(LogTemp,Display,TEXT("SKYHUD %s ground=%d boost=%.2f altitude=%.1f stick=%.2f,%.2f yaw=%.1f bank=%.1f camera=%.1f pitch=%.1f eastSpeed=%.1f climb=%.1f"),
                *Label,int(Flight.Grounded),Flight.Boost,Flight.Height-Ground,Mouse.Right,Mouse.Up,Yaw,VisibleBank,CameraBank,FMath::RadiansToDegrees(VisiblePitch),Flight.Speed*Basis.East(),Flight.Climb);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/(Label+TEXT(".png"))),false,false);
        }

    }
    if(Visual){
        const int Frame=VisualFrame;
        if(FParse::Param(FCommandLine::Get(),TEXT("SkyGroundTest"))){
            struct FSurvey { const TCHAR* Name; double X,Y,Height,Pitch,Yaw; };
            static const FSurvey Survey[]={
                {TEXT("Shoulder"),140.,-29.,1.65,-19.,-18.},
                {TEXT("Junction"),34.,21.,12.,-34.,44.},
                {TEXT("Road"),0.,-474.,2.2,-16.,-8.},
                {TEXT("Verge"),120.,-41.,.93,-33.,50.},
                {TEXT("Airfield"),-67.,-77.,112.,-27.,25.},
                {TEXT("WestField"),-3680.,-80.,106.,-15.,14.},
                {TEXT("EastField"),5370.,-92.,98.,-20.,143.},
                {TEXT("SouthTown"),655.,-1105.,104.,-22.,42.},
                {TEXT("NorthTown"),2233.,1020.,64.,-24.,-138.},
                {TEXT("Control"),41.,81.,28.,-3.,45.},
                {TEXT("Shed"),155.,88.,11.,-2.,32.},
                {TEXT("Threshold"),-135.,-40.,53.,-17.,14.},
                {TEXT("Market"),867.,-847.,42.,-32.,118.},
                {TEXT("Farmland"),1100.,-210.,4120.,-89.,90.},
                {TEXT("Harvest"),1301.,-285.,1.62,-9.,-69.},
                {TEXT("Hedge"),1269.,-265.,6.9,-12.,95.},
                {TEXT("Outcrop"),95.,-518.,3.4,-8.,-23.},
                {TEXT("ValleyPass"),-1600.,-1480.,145.,-24.,13.}
            };
            const int Index=FMath::Clamp((Frame-1)/125,0,int(UE_ARRAY_COUNT(Survey))-1);
            const auto& Shot=Survey[Index];
            const double Z=SkyfrontSim::GroundAt(Shot.X,Shot.Y)+Shot.Height;
            View->SetFieldOfView(71.f);
            const int SubFrame=Frame%125;
            const int FirstNature=int(UE_ARRAY_COUNT(Survey))-4;
            if(Index>=FirstNature && SubFrame==23)
                VisualPass.store(int(UE_ARRAY_COUNT(SceneNames))-4+Index-FirstNature);
            if(SubFrame==106) VisualPass.store(0);
            const double Travel=Index==FirstNature+3?SubFrame*1.72:0.;
            View->SetWorldLocationAndRotation(FVector(Shot.X+Travel,Shot.Y,Z)*100.,FRotator(Shot.Pitch,Shot.Yaw,0.));
            if(Frame%125==110)
                FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/
                    TEXT("../../Builds/Ground")/(FString(Shot.Name)+TEXT(".png"))),false,false);
            if(Frame>=125*int(UE_ARRAY_COUNT(Survey))) FPlatformMisc::RequestExit(false);
            return;
        }
        const bool AtSea=Frame>2640;
        const bool AtHangar=Frame>2970;
        const bool AtCanopy=Frame>3300;
        if(AtCanopy){
            Extension=1.;
            SetActorLocationAndRotation(FVector(0,0,160),FRotator::ZeroRotator);
            const FVector Side(779,-539,401);
            View->SetFieldOfView(54.f);
            View->SetWorldLocationAndRotation(Side,(FVector(461,0,271)-Side).Rotation());
        }else if(AtHangar){
            Extension=0.;
            View->SetFieldOfView(75.f);
            View->SetWorldLocationAndRotation(FVector(14500,8200,430),FRotator(3,38,0));
        }else if(AtSea){
            Extension=0.;
            const FVector SurfaceEye(120000,450000,4200);
            View->SetFieldOfView(75.f);
            View->SetWorldLocationAndRotation(SurfaceEye,FRotator(-11,-18,0));
        }else if(Frame>330 && Frame<=660){
            Extension=0.;
            const FVector Air(-145000,156000,96000);
            SetActorLocationAndRotation(Air,FRotator(3,-23,18));
            const FRotator Angle(-20,-8,3);
            View->SetWorldLocationAndRotation(Air+Angle.RotateVector(FVector(-2450,0,180)),Angle);
        }else if(Frame>660 && !Flyby){
            const FVector Side(830,-1400,117);
            View->SetWorldLocationAndRotation(Side,(P-Side).Rotation());
        }else if(Flyby){
            const FRotator Angle(-10,Yaw+29,0);
            View->SetWorldLocationAndRotation(P+Angle.RotateVector(FVector(-2130,0,130)),Angle);
        }
        const int Pass=AtCanopy?7:AtHangar?6:AtSea?5:(Flyby?4:1+(Frame-1)/330);
        const int Local=AtCanopy?Frame-3300:AtHangar?Frame-2970:AtSea?Frame-2640:Frame-(Pass-1)*330;
        if(Local==120) VisualPass.store(Pass);
        if(Local==(Pass==4?1620:300)){
            VisualPass.store(0);
            if(Pass==4){
                UE_LOG(LogTemp,Display,TEXT("SKYFLY airborne=%d distance=%.1f height=%.1f boost=%.2f"),
                    int(!Failed && !Flight.Grounded),Flight.Distance,Flight.Height,Flight.Boost);
            }
            const FString Label=SceneNames[Pass];
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/(Label+TEXT(".png"))),false,false);
        }
        if(Frame>=3650) FPlatformMisc::RequestExit(false);
    }
    PoseGear(Battle.transport?0.:Extension);
    const double Servo=std::min(1.,(HUDTest?Step:double(Dt))*7.);
    // Rotations use the oblique hinge lines defined in naval_wing.py.
    const double RollDemand=KeyboardRoll!=0.?KeyboardRoll:Mouse.Roll();
    const double SpeedMS=std::hypot(Flight.Speed,Flight.Climb);
    PoseLandingSurfaces(CameraDt,SpeedMS,Key(Controls[5])-Key(Controls[4]));
    const double Deflection=RollDemand*std::clamp(24.-.04*SpeedMS,10.,22.);
    const double SlowWing=std::clamp((132.-SpeedMS)/58.,0.,1.);
    const double TargetDroop=std::clamp(13.*SlowWing+75.*std::max(0.,Flight.Incidence),0.,22.);
    AileronAngle+=(Deflection-AileronAngle)*(1.-std::exp(-13.*CameraDt));
    DroopAngle+=(TargetDroop-DroopAngle)*(1.-std::exp(-4.*CameraDt));
    for(int K=0;K<2;++K){
        const double Side=K?1.:-1.;
        Hinge(Ailerons[K],{-289.,460.*Side,28.1},{-.05*Side,1.,-.065*Side},Side*AileronAngle+FlightEffects::wingMotion(Arms.Shots[K].Life));
        Hinge(Slats[K],{31.5,210.*Side,42.9},{-.506*Side,1.,-.06176*Side},DroopAngle);
    }
    if(HUDTest && (VisualFrame==300 || VisualFrame==1260 || VisualFrame==3300 ||
                   RollFrame==0 || RollFrame==11 || RollFrame==23 || RollFrame==719)){
        UE_LOG(LogTemp,Display,TEXT("SKYHUD Controls frame=%d arrow=%.4f aileron=%.2f droop=%.2f"),
            VisualFrame,Mouse.Right,AileronAngle,DroopAngle);
    }
    TrimAngle+=(-Mouse.Pitch()*14.-TrimAngle)*Servo;
    Differential+=(std::clamp(BankVelocity*.12,-8.,8.)-Differential)*Servo;
    for(int IStab=0;IStab<Stabilators.Num();++IStab){
        const double Side=IStab?1.:-1.;
        const FVector Pivot(-615.,Side*185.,12.);
        const auto Deflect=FRotator(TrimAngle+Side*Differential,0.,0.).Quaternion();
        Stabilators[IStab]->SetRelativeLocationAndRotation(Pivot-Deflect.RotateVector(Pivot),Deflect);
    }
}

void ASkyHUD::DrawHUD()
{
    Super::DrawHUD();
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"))) return;
    auto* Jet=Cast<ASkyJet>(GetOwningPawn());
    if(!Jet || !Canvas || Jet->VisualFrame>=5101) return;
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyDistrictTest")) && Jet->VisualFrame<=90)return;
    if(Jet->Screen!=ASkyJet::Flying){DrawMenu(*Jet);return;}
    auto& F=Jet->Flight;
    float W=Canvas->SizeX,H=Canvas->SizeY;
    using namespace FlightUI;
    FDisplay UI(Canvas);
    const float S=UI.S,Mid=UI.W*.5f,Bottom=UI.H;
    const FLinearColor Amber=Gold;
    if(Jet->Failed){
        const TCHAR* Reasons[]={TEXT("KONTAKT"),TEXT("HANGAR"),TEXT("KONTROLLTURM"),TEXT("BAUM"),
            TEXT("BODENKONTAKT"),TEXT("WASSER"),TEXT("KARTENGRENZE"),TEXT("GEBÄUDE")};
        UI.Fade(0,Bottom-144,UI.W,144,0,.92,true);
        UI.Fill(40,Bottom-69,4,36,Signal);
        UI.Label(Reasons[int(Jet->HitKind)],60,Bottom-52,23,Paper,false,TEXT("BlackItalic"),true);
        if(Jet->Wrecked){
            UI.Key(TEXT("WASD"),Mid-276,Bottom-50,53);
            UI.Label(TEXT("BEWEGEN"),Mid-213,Bottom-50,13,Paper);
            UI.Key(TEXT("Q / E"),Mid-122,Bottom-50,48);
            UI.Label(TEXT("HÖHE"),Mid-64,Bottom-50,13,Paper);
            UI.Key(TEXT("LEERTASTE"),Mid+5,Bottom-50,93);
            UI.Label(TEXT("WRACK ANVISIEREN"),Mid+110,Bottom-50,13,Paper);
        }
        UI.Key(TEXT("R"),UI.W-171,Bottom-50,32);
        UI.Label(TEXT("NEUSTART"),UI.W-128,Bottom-50,15,Paper);
        return;
    }
    const double Altitude=F.Height-Jet->Ground;
    double TargetX=SkyfrontSim::NearestField(Jet->East).Centre,TargetY=0.;
    double Distance=std::hypot(Jet->East-TargetX,Jet->North);
    for(const auto& Port:RiverOps::Ports){
        const double Range=std::hypot(Jet->East-Port.x,Jet->North-Port.y);
        if(Range<Distance){TargetX=Port.x;TargetY=Port.y;Distance=Range;}
    }
    const auto Vessel=Jet->Carrier.ship();
    const double ShipRange=std::hypot(Jet->East-Vessel.x,Jet->North-Vessel.y);
    if(ShipRange<Distance){TargetX=Vessel.x;TargetY=Vessel.y;Distance=ShipRange;}
    const double Heading=FMath::RadiansToDegrees(Jet->Heading)+(F.Speed<0.?180.:0.);
    const double Bearing=FMath::RadiansToDegrees(std::atan2(TargetY-Jet->North,TargetX-Jet->East));
    const double Delta=FMath::UnwindDegrees(Bearing-Heading);
    auto Wrap=[](int Degrees){return (Degrees%360+360)%360;};
    const double Edge=SkyfrontSim::Half-std::max(std::abs(Jet->East-1200),std::abs(Jet->North));
    const bool Low=!F.Grounded && Altitude<65 && F.Climb< -6.;
    if(Jet->VisualFrame>=3661 && Jet->VisualFrame<4381){
        const int T=Jet->VisualFrame-3661;
        if(T==91 || T==131 || T==307 || T==587){
            const FVector Tip=Project(Jet->GetActorTransform().TransformPosition({1015.,0.,16.}));
            const FVector Tail=Project(Jet->GetActorTransform().TransformPosition({-769.,0.,4.}));
            const int Pass=T==91?25:T==131?26:T==307?27:28;
            UE_LOG(LogTemp,Display,TEXT("SKYHUD %s ground=%d yaw=%.1f bank=%.1f noseY=%.2f tailY=%.2f pitch=%.2f climb=%.2f incidence=%.2f"),
                SceneNames[Pass],int(F.Grounded),Heading,Jet->Bank,Tip.Y/H*720.,Tail.Y/H*720.,
                Jet->GetActorRotation().Pitch,F.Climb,FMath::RadiansToDegrees(F.Incidence));
        }
    }
    if(Jet->VisualFrame==1031 && FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest")))
        UE_LOG(LogTemp,Display,TEXT("SKYHUD low_warning=%d"),int(Low && !Jet->Failed && !F.Stall));
    if(Jet->Cockpit){
        // Project each instrument to its Blender bezel, including during free look.
        const FLinearColor Dim(.045f,.38f,.25f);
        auto Screen=[&](double Side,double Vertical){
            return Project(Jet->GetActorTransform().TransformPosition({522.,Side,129.43-Vertical}));
        };

        auto Stroke=[&](double A,double B,double D,double E,FLinearColor Tint,float Width=1.f){
            const auto Q=Screen(A,B),R=Screen(D,E);
            if(Q.Z>0 && R.Z>0) DrawLine(Q.X,Q.Y,R.X,R.Y,Tint,FMath::Max(1.f,S*Width));
        };
        // Draw in bezel coordinates so text follows the panel even in a side view.
        auto Label=[&](const FString& TextValue,float CentreX,float Baseline,float Size,FLinearColor Tint){
            const auto Q=Screen(CentreX,Baseline);
            if(Q.Z<=0 || Q.X<0 || Q.X>W || Q.Y<0 || Q.Y>H)return;
            const double Width=Baseline>11.f && CentreX!=0.f?5.85:Baseline<0 && FMath::Abs(CentreX)<8.f?2.75:14.25;
            const double FontSize=std::min(double(Size),Width/std::max(1.,TextValue.Len()-.333));
            const auto Ascii=StringCast<ANSICHAR>(*TextValue);
            SkyGlass::lettering(Ascii.Get(),CentreX,Baseline+Size*.78,FontSize,[&](double X1,double Y1,double X2,double Y2){
                Stroke(X1,Y1,X2,Y2,Tint,.76f);
            });
        };
        // Left DDI: attitude and energy. Right DDI: bearing to the runway centre.
        const double A=std::atan2(-Jet->GetActorRightVector().Z,Jet->GetActorUpVector().Z);
        const double NoseHeight=std::clamp(Jet->GetActorForwardVector().Z,-1.,1.);
        const float C=std::cos(A),Sn=std::sin(A);
        const float Tilt=FMath::Clamp(float(NoseHeight*5.),-2.9f,2.9f);
        const float Left=-20.58f,Right=20.58f;
        // The map shares the runway reference and heading convention of the HUD.
        const FLinearColor Lime=FLinearColor::FromSRGBColor(FColor(77,255,145)),Pale(.12f,.61f,.41f);
        for(int J=0;J<60;++J){
            const double T=J*PI/30.;
            const double R=4.7;
            Stroke(Left+R*std::cos(T),R*std::sin(T),Left+R*std::cos(T+PI/30.),R*std::sin(T+PI/30.),Dim);
            if(J%5==0) Stroke(Left+(R-.48)*std::cos(T),(R-.48)*std::sin(T),Left+R*std::cos(T),R*std::sin(T),Lime);
        }
        for(float Sign:{-1.f,1.f}){
            for(int J=-2;J<=2;++J){
                const double P=Tilt+J*1.41;
                if(std::abs(P)>3.4) continue;
                Stroke(Left+Sn*P+Sign*C*.57,C*P-Sign*Sn*.57,
                    Left+Sn*P+Sign*(J?2.16:3.85)*C,C*P-Sign*(J?2.16:3.85)*Sn,J?Pale:Lime,J?1.f:1.6f);
            }
            Stroke(Left+Sign*.31,0,Left+Sign*1.7,0,Amber,1.6f);

            for(int J=0;J<6;++J) Stroke(Left+Sign*6.66,J-2.5,Left+Sign*6.32,J-2.5,Pale);
        }
        // Cache horizontal relief spans once. Only the aircraft and its course move.
        struct FMapStrip { double X,Y,End; int Band; };
        static const TArray<FMapStrip> Chart=[](){
            TArray<FMapStrip> Lines;
            constexpr int Cells=64;
            for(int Row=0;Row<Cells;++Row){
                int Previous=0,Start=0;
                for(int Col=0;Col<=Cells;++Col){
                    const double Z=SkyfrontSim::Elevation(41200.-(Row+.5)*80000./Cells,
                                                         -40000.+(Col+.5)*80000./Cells);
                    const int Band=Col==Cells || Z<=SkyfrontSim::Sea?0:Z<120?1:Z<450?2:3;
                    if(Band==Previous) continue;
                    if(Previous) Lines.Add(FMapStrip{(Start-32)*.166,(Row-31.5)*.166,(Col-32)*.166,Previous});
                    Start=Col;
                    Previous=Band;
                }
            }
            return Lines;
        }();
        const FLinearColor Relief[]={{0,0,0},{.017f,.125f,.115f},{.025f,.24f,.16f},{.16f,.38f,.19f}};
        const float Pen=FMath::Clamp(float(Screen(Right+1,0).X-Screen(Right,0).X)*.18f/S,.7f,3.f);
        const auto Upper=Screen(Right-5.31,-5.31),Lower=Screen(Right+5.31,5.31);
        if(Jet->Theater && Jet->Theater->GetResource() && Upper.Z>0 && Lower.Z>0){
            // Project a small grid so the texture stays in the bezel when the head turns.
            auto Tile=[&](double U,double V){
                const auto Q=Screen(Right+(U-.5)*10.62,(V-.5)*10.62);
                return FVector2D(Q.X,Q.Y);
            };
            FCanvasTriangleItem MapTiles(FVector2D::ZeroVector,FVector2D::ZeroVector,FVector2D::ZeroVector,Jet->Theater->GetResource());
            MapTiles.TriangleList.Reset(32);
            MapTiles.BlendMode=SE_BLEND_Opaque;
            auto Triangle=[&](FVector2D P0,FVector2D P1,FVector2D P2){
                auto& Tri=MapTiles.TriangleList.AddDefaulted_GetRef();
                Tri.V0_Pos=Tile(P0.X,P0.Y);Tri.V1_Pos=Tile(P1.X,P1.Y);Tri.V2_Pos=Tile(P2.X,P2.Y);
                Tri.V0_UV=P0;Tri.V1_UV=P1;Tri.V2_UV=P2;
                Tri.V0_Color=Tri.V1_Color=Tri.V2_Color=FLinearColor::White;
            };
            for(int Row=0;Row<4;Row++)for(int Col=0;Col<4;Col++){
                const FVector2D UV(Col*.25,Row*.25),EastUV(.25,0),SouthUV(0,.25);
                Triangle(UV,UV+EastUV,UV+SouthUV);
                Triangle(UV+EastUV,UV+EastUV+SouthUV,UV+SouthUV);
            }
            Canvas->DrawItem(MapTiles);
            if(Jet->WX && Jet->Extra[11] && Jet->RadarMode==Jet->Weather.Mode &&
               Jet->RadarOverlay && Jet->RadarOverlay->GetResource()){
                FCanvasTriangleItem Echo(FVector2D::ZeroVector,FVector2D::ZeroVector,FVector2D::ZeroVector,Jet->RadarOverlay->GetResource());
                Echo.TriangleList=MapTiles.TriangleList;
                Echo.BlendMode=SE_BLEND_Translucent;
                Canvas->DrawItem(Echo);
            }
        }
        else for(const auto& Line:Chart) Stroke(Right+Line.X,Line.Y,Right+Line.End,Line.Y,Relief[Line.Band],Pen);
        for(int J=-1;J<=1;++J){
            Stroke(Right+J*5.31,-5.31,Right+J*5.31,5.31,Dim,.6f);
            Stroke(Right-5.31,J*5.31,Right+5.31,J*5.31,Dim,.6f);
        }
        if(Jet->WX && Jet->Extra[11] && (Jet->Weather.Mode==5 || Jet->Weather.Mode==6)){
            const double U=Right+Jet->Weather.CentreY()*5.31/40000.;
            const double V0=(1200.-Jet->Weather.CentreX())*5.31/40000.;
            const double Radius=Jet->Weather.Mode==6?.29:.21;
            for(int K=0;K<12;K++){
                const double StartAngle=K*PI/6.,EndAngle=(K+1)*PI/6.;
                Stroke(U+Radius*cos(StartAngle),V0+Radius*sin(StartAngle),U+Radius*cos(EndAngle),V0+Radius*sin(EndAngle),Paper,.94f);
            }
        }
        const double ShipU=Right+Vessel.y*5.31/40000.,ShipV=(1200.-Vessel.x)*5.31/40000.;
        Stroke(ShipU-.19,ShipV,ShipU+.19,ShipV,Amber,1.8f);
        const double MX=Right+Jet->North*5.31/40000.,MY=(1200.-Jet->East)*5.31/40000.;
        if(Distance>2500.) Stroke(MX,MY,Right+TargetY*5.31/40000.,(1200.-TargetX)*5.31/40000.,Amber,.8f);
        // Keep the runway distinct from the white aircraft at approach distances.
        for(auto Field:SkyfrontSim::Fields){
            const double CentreY=(1200.-Field.Centre)*5.31/40000.;
            const double Len=Field.HalfLength*5.31/40000.;
            for(double Offset:{-.29,.29})
                Stroke(Right+Offset,CentreY-Len,Right+Offset,CentreY+Len,TargetY==0. && TargetX==Field.Centre?Amber:Paper,1.55f);
        }
        for(int SiteId=0;SiteId<6;SiteId++){
            const auto& Site=RiverOps::Ports[SiteId];
            const double U=Right+Site.y*5.31/40000.,V0=(1200.-Site.x)*5.31/40000.;
            const auto Color=Jet->Network.stock[SiteId].owner!=Jet->Sortie.Team?Signal:TargetX==Site.x && TargetY==Site.y?Amber:Lime;
            Stroke(U,V0-.19,U,V0+.19,Color,1.8f);
        }
        if(Jet->Battle.enabled)for(const auto& Contact:Jet->Regional.flights)if(Contact.airborne()){
            const double U=Right+Contact.p.y*5.31/40000.,V0=(1200.-Contact.p.x)*5.31/40000.;
            const auto Mark=Contact.side==Jet->Sortie.Team?Lime:Signal;
            Stroke(U,V0,U+.27*sin(Contact.yaw),V0-.27*cos(Contact.yaw),Mark,1.45f);
        }
        const double DX=sin(Jet->Heading),DY=-cos(Jet->Heading);
        Stroke(MX,MY,MX+DX*1.35,MY+DY*1.35,Paper,1.2f);
        for(double K:{-.45,.45})
            Stroke(MX+DX*.66,MY+DY*.66,MX-DX*.42+DY*K,MY-DY*.42-DX*K,Paper,2.f);
        Label(FString::Printf(TEXT("%03d %s   %+.1fG"),FMath::RoundToInt(std::hypot(F.Speed,F.Climb)*(Jet->Extra[7]?1.943844:3.6)),Jet->Extra[7]?TEXT("KTS"):TEXT("KM/H"),F.Load),Left,-7.42,.85f,Lime);
        Label(FString::Printf(TEXT("T%.0f%%  %.0f %s"),100*Jet->Systems.Available(Jet->Power),Altitude*(Jet->Extra[7]?3.28084:1.),Jet->Extra[7]?TEXT("FT"):TEXT("M")),Left,5.29,.75f,Lime);
        Label(FString::Printf(TEXT("%s  HDG %03d"),Jet->WX && Jet->Extra[11]?TEXT("WX"):TEXT("80 KM"),Wrap(FMath::RoundToInt(Heading))),Right,-7.43,.88f,Lime);
        if(Jet->WX && Jet->Extra[11] && Jet->Arms.Active){
            Label(FString::Printf(TEXT("IR -%02d  CLT %02d"),FMath::RoundToInt(100.*Jet->Arms.CloudLoss),
                FMath::RoundToInt(100.*Jet->Arms.Clutter)),Right,5.29,.72f,Jet->Arms.Clutter>.58?Amber:Lime);
        }else Label(FString::Printf(TEXT("RWY %.1f %s"),Distance/(Jet->Extra[7]?1852.:1000.),Jet->Extra[7]?TEXT("NM"):TEXT("KM")),Right,5.29,.75f,Lime);
        int Tips=0,Inner=0;
        for(int K=0;K<6;++K) if(Jet->Arms.Mounted[K] && Jet->Sortie.type(K)==0 && !Jet->Battle.transport) (K<2?Tips:Inner)++;
        Label(FString::Printf(TEXT("AIM-9X %d  AIM-120 %d"),Tips,Inner),Left,6.56,.68f,Lime);
        Label(FString::Printf(TEXT("GUN %03d FLARE %02d C%02d"),Jet->Arms.Ammo,Jet->Flares,Jet->ChaffLeft),Right,6.56,.68f,Lime);
        const TCHAR* Keys[]={TEXT("1"),TEXT("2"),TEXT("3"),TEXT("NAV"),TEXT("4"),TEXT("5"),TEXT("6"),TEXT("T/R"),TEXT("7"),TEXT("8"),TEXT("9"),TEXT("COM"),TEXT("CLR"),TEXT("0"),TEXT("ENT"),TEXT("ADF")};
        for(int J=0;J<16;++J){
            const double X=(J%4-1.5)*3.32,Y=-9.2+(J/4)*2.65;
            Stroke(X-1.48,Y-1.18,X+1.48,Y-1.18,Pale);
            Stroke(X-1.48,Y+1.18,X+1.48,Y+1.18,Pale);
            for(double K:{-1.48,1.48}) Stroke(X+K,Y-1.18,X+K,Y+1.18,Pale);
            Label(Keys[J],X,Y-.7,.74,Lime);
        }
        for(int J=0;J<2;++J){
            const auto& Feed=Jet->Systems.Unit[J];
            const float X=J?3.7f:-3.7f;
            const auto FuelColor=Feed.Leak || Feed.Fuel<.15?Amber:Lime;
            const TCHAR* Tank=Feed.Leak?(J?TEXT("R  LEAK"):TEXT("L  LEAK")):(J?TEXT("R  FUEL"):TEXT("L  FUEL"));
            Label(Tank,X,12.64,.8,FuelColor);
            Label(FString::Printf(TEXT("%.0f %%"),100.*Feed.Fuel),X,14.55,1.,FuelColor);
            Stroke(X-2.85,17.04,X+2.85,17.04,Dim,2.8);
            if(Feed.Fuel>0.) Stroke(X-2.85,17.04,X-2.85+5.7*Feed.Fuel,17.04,FuelColor,2.8);
            const FString Engine=Feed.Fire>0.?TEXT("FIRE"):Feed.Running()?
                FString::Printf(TEXT("ENG %.0f"),100.*Jet->Power):TEXT("OFF");
            Label(Engine,X,17.55,.88,Feed.Running()?Lime:Signal);
            Label(Feed.Hydraulic?TEXT("HYD LOW"):TEXT("HYD OK"),X,19.65,.78,Feed.Hydraulic?Amber:Pale);
            if(Feed.Fire>0. || Feed.Hydraulic || Feed.Leak){
                const double Sign=J?1.:-1.;
                Stroke(Sign*11.7,-11.6,Sign*20.,-11.6,Feed.Fire>0.?Signal:Amber,3.);
            }
        }
        Stroke(0,13.,0,21.25,Dim);
        Label(Jet->Wheels.Collapsed?TEXT("GEAR FAILED"):Jet->Wheels.Extension>.99?TEXT("GEAR DOWN"):Jet->Wheels.Extension<.01?TEXT("GEAR UP"):TEXT("GEAR TRANSIT"),0,21.78,.78,Amber);
    }
    // Projected instruments stay visible even when the visor is stowed.
    if(Jet->Cockpit && DrawOperations(*Jet))return;
    if(!Jet->Cockpit || Jet->VisorMode==2) return;
    if(!FParse::Param(FCommandLine::Get(),TEXT("LegacyVisor"))){
#include "GlassHUD.inl"
        return;
    }
    if(Jet->LookPitch < -9.)return;
    const bool Full=Jet->VisorMode==0 && !Jet->FreeLook;
    const float Gain=.10f*Jet->VisorGain;
    const FLinearColor Phos(.18f*Gain,Gain,.52f*Gain,.97f);
    const FLinearColor Shadow(.002,.021,.015,.76);
    const float Axis=Bottom*.5f-UI.W*.5f*FMath::Tan(FMath::DegreesToRadians(5.f));
    constexpr float Rail=197.f;
    auto Fine=[&](float X,float Y,float A,float B,float Weight=1.2f){
        UI.Stroke(X,Y,A,B,Shadow,Weight+1.6f);
        UI.Stroke(X,Y,A,B,Phos,Weight);
    };
    auto Text=[&](const FString& T,float X,float Y,float Size=14.f){
        UI.Label(T,X,Y,Size,Phos,true,TEXT("Medium"),true);
    };
    auto Box=[&](float X,float Y,float Half,float Rise){
        for(float D:{-1.f,1.f}){
            Fine(X-Half,Y+D*Rise,X+Half,Y+D*Rise);
            Fine(X+D*Half,Y-Rise,X+D*Half,Y+Rise);
        }
    };
    const float Speed=std::hypot(F.Speed,F.Climb)*3.6;
    const float Track=Heading+Jet->LookYaw;
    const float Top=Axis-156.f;
    for(int I=-4;I<=4;I++){
        const int Degree=FMath::RoundToInt(Track/5)*5+I*5;
        const float X=Mid+(Degree-Track)*6.2f;
        const bool Major=Degree%10==0;
        if(FMath::Abs(X-Mid)<29 || (!Full && !Major)) continue;
        Fine(X,Top+6,X,Top+(Major?15:11));
        if(Major) Text(FString::Printf(TEXT("%02d"),Wrap(Degree)/10),X,Top-5,13);
    }
    Box(Mid,Top,23,12);
    Text(FString::Printf(TEXT("%03d"),Wrap(FMath::RoundToInt(Track))),Mid,Top,17);
    Fine(Mid-4,Top+18,Mid,Top+13);
    Fine(Mid+4,Top+18,Mid,Top+13);
    if(!F.Grounded && !Low && !F.Stall && !Jet->FreeLook){
        const auto Guide=SkyfrontSim::Runway::Approach(Jet->East,Jet->North,F.Height,Jet->Heading);
        if(Guide.Visible){
            // The diamond marks the desired path relative to the aircraft.
            const float X=87,Y=72;
            UI.Fill(32,19,296,106,Alpha(Night,.79f),8);
            UI.Stroke(X-37,Y,X+37,Y,Mist);
            UI.Stroke(X,Y-37,X,Y+37,Mist);
            UI.Ring(X,Y,7,Paper,1.5f);
            const float DX=X+float(std::clamp(Guide.AxisRight,-34.,34.));
            const float DY=Y+float(std::clamp(Guide.Above*2.,-34.,34.));
            const bool Aligned=std::abs(Guide.AxisRight)<5. && std::abs(Guide.Above)<3.;
            const auto Cue=Aligned?Paper:Gold;
            for(float D:{-1.f,1.f}){
                UI.Stroke(DX-6,DY,DX,DY+D*6,Cue,2.5f);
                UI.Stroke(DX+6,DY,DX,DY+D*6,Cue,2.5f);
            }
            UI.Label(FString::Printf(TEXT("ANFLUG   %.0f M"),Guide.Distance),146,43,16,Paper);
            UI.Label(std::abs(Guide.AxisRight)<5.?TEXT("AUF ACHSE"):
                FString::Printf(TEXT("ACHSE %.0f M %s"),std::abs(Guide.AxisRight),
                    Guide.AxisRight>0.?TEXT("RECHTS"):TEXT("LINKS")),146,72,13,Paper);
            UI.Label(std::abs(Guide.Above)<3.?TEXT("GLEITPFAD   3°"):
                FString::Printf(TEXT("%.0f M ZU %s"),std::abs(Guide.Above),
                    Guide.Above>0.?TEXT("HOCH"):TEXT("TIEF")),146,99,13,Cue);
        }
    }
    for(float D:{-1.f,1.f}){
        const bool Left=D<0;
        const float X=Mid+D*Rail;
        const float Value=Left?Speed:Altitude;
        Box(X,Axis,37,14);
        Text(FString::Printf(TEXT("%.0f"),Value),X,Axis,20);
        Text(Left?TEXT("KM/H"):TEXT("M AGL"),X,Axis-25,12);
        if(!Full) continue;
        Text(Left?FString::Printf(TEXT("%+.1f G"),F.Load):FString::Printf(TEXT("%+.1f VS"),F.Climb),X,Axis+27,14);
        const float Step=Left?10.f:(Altitude>500?50.f:10.f);
        for(int J=-5;J<=5;J++){
            const int Mark=FMath::RoundToInt(Value/Step)+J;
            const float Y=Axis+(Value/Step-Mark)*14.f;
            const float L=X+D*46;
            if(Mark<0 || Y>Axis+38 || Y<Axis-65) continue;
            Fine(L,Y,L+D*(Mark%5==0?11:5),Y,1.f);
            if(Mark%5==0) Text(FString::FromInt(FMath::RoundToInt(Mark*Step)),L+D*35,Y,13);
        }
        Fine(X+D*38,Axis,X+D*45,Axis-4);
        Fine(X+D*38,Axis,X+D*45,Axis+4);
    }
    if(!Jet->FreeLook){
        const float Roll=FMath::Atan2(-Jet->GetActorRightVector().Z,Jet->GetActorUpVector().Z);
        const float SinR=FMath::Sin(Roll),CosR=FMath::Cos(Roll);
        const float Pitch=Jet->GetActorRotation().Pitch;
        for(int I=-2;Full && I<=2;I++){
            const int Mark=FMath::RoundToInt(Pitch/5)*5+I*5;
            if(FMath::Abs(Mark)>90) continue;
            const float Off=UI.W*.5f*FMath::Tan(FMath::DegreesToRadians(Pitch-Mark));
            if(FMath::Abs(Off)>90) continue;
            for(float D:{-1.f,1.f}){
                const float Run=Mark==0?85.f:68.f;
                const float X=Mid+SinR*Off,Y=Axis+CosR*Off;
                if(Y-D*SinR*Run>Axis+38 || Y-D*SinR*34>Axis+38) continue;
                auto Segment=[&](float A,float B){
                    Fine(X+D*CosR*A,Y-D*SinR*A,X+D*CosR*B,Y-D*SinR*B);
                };
                if(Mark>=0) Segment(34,Run);
                else for(int K=0;K<3;K++) Segment(34+K*12,43+K*12);
                const float EndX=X+D*Run*CosR,EndY=Y-D*Run*SinR;
                if(Mark) Fine(EndX,EndY,EndX+SinR*(Mark>0?5:-5),EndY+CosR*(Mark>0?5:-5));
                if(Mark) Text(FString::FromInt(Mark),EndX+D*16*CosR,EndY-D*16*SinR,13);
            }
        }
        const float PathY=Axis+FMath::Clamp(float(F.Incidence*UI.W*.5),-78.f,78.f);
        for(float D:{-1.f,1.f}){
            Fine(Mid+D*5,Axis-3,Mid+D*11,Axis+2);
            Fine(Mid+D*11,Axis+2,Mid+D*20,Axis-3);
            Fine(Mid+D*8,PathY,Mid+D*25,PathY,1.5);
        }
        UI.Ring(Mid,PathY,8,Shadow,3);
        UI.Ring(Mid,PathY,8,Phos,1.5);
        Fine(Mid,PathY-8,Mid,PathY-16,1.5);
        if(Full){
            const float X=Mid+FMath::Clamp(float(Delta*6.2),-132.f,132.f);
            Fine(X-4,Top+27,X,Top+21);Fine(X+4,Top+27,X,Top+21);
            Text(FString::Printf(TEXT("RWY  %.1f KM"),Distance/1000.),Mid+Rail,Axis-79,13);
            Text(FString::Printf(TEXT("%s  %.0f"),F.Boost>.12?TEXT("AB"):TEXT("THR"),Jet->Power*100.),Mid-Rail,Axis-79,13);
            if(Jet->Wheels.Extension>.01) Text(Jet->Wheels.Extension>.99?TEXT("GEAR DN"):TEXT("GEAR MOV"),Mid-Rail,Axis-98,12);
            const float DX=Jet->Mouse.Right*38,DY=-Jet->Mouse.Up*38;
            if(DX*DX+DY*DY>16) UI.Ring(Mid+DX,Axis+DY,3,Phos,1.4);
        }
    }
    if(!F.Grounded) DrawWeapons(*Jet);
    const bool Fire=Jet->Systems.Unit[0].Fire>0. || Jet->Systems.Unit[1].Fire>0.;
    const bool Fuel=Jet->Systems.Unit[0].Fuel<.15 || Jet->Systems.Unit[1].Fuel<.15;
    const TCHAR* Message=Low?TEXT("PULL UP"):F.Stall?TEXT("STALL"):Fire?TEXT("ENG FIRE"):
        Edge<1800?TEXT("TURN BACK"):Fuel?TEXT("FUEL LOW"):Jet->Damaged?TEXT("CHECK SYS"):
        Jet->Wheels.Collapsed?TEXT("GEAR FAIL   R"):Jet->Landed?TEXT("LANDED   R"):nullptr;
    if(Message) UI.Label(Message,Mid,Axis-106,19,Gold,true,TEXT("Bold"),true);
    else if(F.Grounded && Full && !Jet->HasFlown)
        Text(F.Speed>74?TEXT("ROTATE   MAUS NACH OBEN"):TEXT("W   THR     270 KM/H"),Mid,Axis-99,14);
}
