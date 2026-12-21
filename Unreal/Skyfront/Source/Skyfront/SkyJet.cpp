#include "SkyJet.h"
#include "FlightUI.h"
#include "Misc/FileHelper.h"
#include "Serialization/MemoryReader.h"
#include "Pilot.h"
#include "Archipelago.h"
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
    constexpr const TCHAR* SceneNames[]={TEXT("Idle"),TEXT("Runway"),TEXT("Coast"),TEXT("Gear"),TEXT("Flyby"),TEXT("Sea"),TEXT("Hangar"),TEXT("Canopy"),TEXT("Orbit"),TEXT("GroundHUD"),TEXT("AirHUD"),TEXT("LowHUD"),TEXT("GearHalf"),TEXT("GearUp"),TEXT("GearDown"),TEXT("TurnHUD"),TEXT("VerticalHUD"),TEXT("CockpitHUD"),TEXT("OrbitHUD"),TEXT("LoopHUD"),TEXT("LevelHUD"),TEXT("PanelHUD"),TEXT("LookHUD"),TEXT("DiveLeft"),TEXT("DiveRight"),TEXT("BankEntry"),TEXT("BankPush"),TEXT("BankHold"),TEXT("BankRecover"),TEXT("Dawn"),TEXT("Sunset"),TEXT("Overcast"),TEXT("Fog"),TEXT("Rain"),TEXT("Storm"),TEXT("Night"),TEXT("FlyRain"),TEXT("SideRain")};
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
    ImpactTest=FParse::Param(FCommandLine::Get(),TEXT("SkyCrashTest"));
    if(ImpactTest) Screen=Flying;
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
    TArray<FVector2D> Profile;
    constexpr int Segments=32;
    for(double Y:{-63.1,63.1}){
        auto Ring=[&](double X,double Radius,FVector2D UV,bool Join){
            const int Offset=V.Num();
            for(int J=0;J<Segments;++J){
                const double A=2.*PI*J/Segments;
                V.Emplace(X,Y+Radius*std::cos(A),4.2+Radius*std::sin(A));
                N.Add(UV.Y<0?FVector(0,std::cos(A),std::sin(A)):FVector(-1,0,0));
                Profile.Add(UV);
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
        Plume->CreateMeshSection(K,V,I,N,Profile,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        Plume->SetMaterial(K,Exhaust);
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

    auto* Orange=Paint({.95f,.25f,.025f});
    auto* Land=NewObject<UProceduralMeshComponent>(Field);
    Land->SetupAttachment(Root);
    Land->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Land->SetCastShadow(false);
    Land->RegisterComponent();
    // Shared vertices and area-weighted normals preserve the collision heights.
    constexpr int Extent=SkyfrontSim::Half;
    constexpr int Spacing=SkyfrontSim::Cell;
    constexpr int Width=Extent*2/Spacing+1;
    V.Reset(Width*Width);
    I.Reset(6*(Width-1)*(Width-1));
    N.Init(FVector::ZeroVector,Width*Width);
    for(int X=1200-Extent;X<=1200+Extent;X+=Spacing){
        for(int Y=-Extent;Y<=Extent;Y+=Spacing){
            V.Emplace(100.*X,100.*Y,100.*SkyfrontSim::Elevation(X,Y));
        }
    }
    auto Triangle=[&](int32 A,int32 B,int32 C){
        if(FMath::Max3(V[A].Z,V[B].Z,V[C].Z)<SkyfrontSim::Sea*100) return;
        const FVector Face=FVector::CrossProduct(V[C]-V[A],V[B]-V[A]);
        for(int P:{A,B,C}){I.Add(P); N[P]+=Face;}
    };
    for(int X=0;X<Width-1;++X){
        for(int Y=0;Y<Width-1;++Y){
            const int A=X*Width+Y;
            Triangle(A,A+1,A+Width);
            Triangle(A+Width+1,A+Width,A+1);
        }
    }
    for(auto& Normal:N) if(!Normal.Normalize()) Normal=FVector::UpVector;
    Land->CreateMeshSection(0,V,I,N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
    Land->SetMaterial(0,Surface(TEXT("Hills"),Paint({.10f,.16f,.06f})));
    // Extend the island grid with one offshore ring. Signed depth in UV0
    // preserves the exact shoreline even where land triangles cross sea level.
    auto* Water=NewObject<UProceduralMeshComponent>(Field);
    Water->SetupAttachment(Root);
    Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Water->SetCastShadow(false);
    Water->RegisterComponent();
    constexpr int OceanWidth=Width+2;
    TArray<FVector2D> Depth;
    TArray<FVector> WaterVertices;
    Depth.Reserve(OceanWidth*OceanWidth);
    WaterVertices.Reserve(OceanWidth*OceanWidth);
    I.Reset();
    auto OceanAxis=[](int K)->double{
        if(K<0) return -65000.;
        if(K>=Width) return 65000.;
        return K*Spacing-Extent;
    };
    for(int X=-1;X<=Width;++X){
        for(int Y=-1;Y<=Width;++Y){
            const bool Outer=X<0 || Y<0 || X>=Width || Y>=Width;
            const double D=Outer?100.:SkyfrontSim::Sea-V[X*Width+Y].Z*.01;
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
    auto* Haze=NewObject<UExponentialHeightFogComponent>(Field);
    WeatherFog=Haze;
    Haze->SetupAttachment(Root);
    Haze->RegisterComponent();
    Haze->SetFogDensity(.0082f);
    Haze->SetFogHeightFalloff(.085f);
    Haze->SetStartDistance(20000.f);
    // The Blender meshes have a 16 m crown tip and a buried trunk base.
    auto* Needles=Surface(TEXT("Conifer"),Paint({.025f,.075f,.045f}));
    TSet<FIntPoint> Occupied;
    for(int Species=0;Species<2;++Species){
        auto* TreeMesh=LoadObject<UStaticMesh>(nullptr,Species?
            TEXT("/Game/Skyfront/Forest/Fir.Fir"):TEXT("/Game/Skyfront/Forest/Spruce.Spruce"));
        if(!TreeMesh){
            UE_LOG(LogTemp,Error,TEXT("Missing forest mesh %d"),Species);
            continue;
        }
        auto* Forest=NewObject<UInstancedStaticMeshComponent>(Field);
        Forest->SetupAttachment(Root);
        Forest->SetStaticMesh(TreeMesh);
        Forest->SetMaterial(0,Needles);
        Forest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Forest->SetCastShadow(true);
        Forest->SetCullDistances(290000,410000);
        Forest->InstancingRandomSeed=1581+Species;
        TArray<FTransform> Instances;
        FRandomStream Groves(914),Rand(773+Species);
        for(int Grove=0;Grove<340;Grove++){
            const double GX=Groves.FRandRange(-4000,6800),GY=Groves.FRandRange(-3300,3300);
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
                if(std::abs(Y)<240 || (std::abs(X-1200.)<4800 && std::abs(std::abs(Y)-470.-98.*std::sin(.00125*X)-43.*std::sin(.0031*X))<10.)) continue;
                const double Z=SkyfrontSim::GroundAt(X,Y);
                if(Z<-6 || Z>350) continue;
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
    auto* Wall=Paint({.14f,.155f,.165f});
    auto* Apron=Surface(TEXT("Apron"),Wall);
    Box({380,138,-.06},{700,152,.12},Apron);
    Box({25,77,-.06},{10,24,.12},Apron);
    Box({1545,77,-.06},{1630,24,.12},Apron);
    for(double X:{50.,650.}) Box({X,46,-.06},{24,32,.12},Apron);
    Box({2330,47.5,-.06},{24,35,.12},Apron);

    WetSurface=UMaterialInstanceDynamic::Create(Surface(TEXT("WetRunway"),Surface(TEXT("Runway"),Road)),this);
    Box({1200,0,-.05},{2500,60,.1},WetSurface);
    WeatherFX=NewObject<UProceduralMeshComponent>(Field);
    WeatherFX->SetupAttachment(Root);
    WeatherFX->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeatherFX->SetCastShadow(false);
    WeatherFX->SetTranslucentSortPriority(2);
    WeatherFX->SetMaterial(0,Surface(TEXT("Precip"),Base));
    WeatherFX->RegisterComponent();
    for(int X=35;X<2390;X+=55) Box({double(X),0,.015},{25,.7,.03},White);
    for(double Side:{-1.,1.}){
        for(int K=0;K<6;K++)
            for(double X:{-25.,2425.}) Box({X,Side*(3+K*4),.02},{32,2,.04},White);
    }
    auto* Lamp=Surface(TEXT("Lamp"),White);
    auto* Siding=Surface(TEXT("Cladding"),Wall);
    auto* Doors=Surface(TEXT("Shutter"),Road);
    auto Batch=[&](UMaterialInterface* Material){
        auto* Mesh=NewObject<UInstancedStaticMeshComponent>(Field);
        Mesh->SetupAttachment(Root);
        Mesh->SetStaticMesh(Cube);
        Mesh->SetMaterial(0,Material);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->RegisterComponent();
        return Mesh;
    };
    auto* Fixtures=Batch(Lamp);
    auto* Trim=Batch(Road);
    auto* Safety=Batch(Orange);
    auto* Signs=Batch(White);
    auto Detail=[](UInstancedStaticMeshComponent* Mesh,FVector Pos,FVector Scale){
        Mesh->AddInstance(FTransform(FQuat::Identity,Pos*100,Scale));
    };
    Fixtures->SetCastShadow(false);
    // Recessed centreline lights and transverse bars at both thresholds.
    for(int K=1;K<100;++K) Detail(Fixtures,{-50.+K*25.,0.,.13},{.57,.32,.16});
    for(double X:{-46.,2446.})
        for(int J=-9;J<=9;++J) Detail(Fixtures,{X,J*3.,.12},{.46,.46,.18});
    for(double Side:{-1.,1.}){
        for(int K=0;K<=50;++K){
            const double X=-50.+K*50.;
            if(Side>0 && (X==50 || X==650 || X==2350 || X==2300)) continue;
            Detail(Trim,{X,Side*30.7,.015},{.56,.44,.33});
            Detail(Fixtures,{X,Side*30.7,.30},{.64,.52,.38});
        }
    }
    auto* Gables=NewObject<UProceduralMeshComponent>(Field);
    Gables->SetupAttachment(Root);
    Gables->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Gables->RegisterComponent();
    V.Reset(); N.Reset(); I.Reset();
    for(int K=0;K<6;K++){
        const double X=200.+K*90;
        RegisterObstacle({X,160,7},{30,22.7,7},EHitKind::Hangar);
        for(int Strip=-5;Strip<=5;Strip++){
            const double Roof=17.5-std::abs(Strip)*.575;
            RegisterObstacle({X+Strip*5.6,160,(14.+Roof)*.5},{2.8,23.5,(Roof-14.)*.5},EHitKind::Hangar);
        }
        Box({X,160,7},{60,45,14},Siding);
        for(double Side:{-1.,1.}){
            const double Y=160+Side*22.5;
            const int A=V.Num();
            V.Emplace((X-30)*100,Y*100,1400);
            V.Emplace(X*100,Y*100,1715);
            V.Emplace((X+30)*100,Y*100,1400);
            for(int J=0;J<3;J++) N.Emplace(0,Side,0);
            if(Side<0) I.Append({A,A+1,A+2});
            else I.Append({A,A+2,A+1});
            Box({X+Side*15.25,160,15.71},{30.8,47,.37},Road)->SetRelativeRotation(FRotator(-Side*6,0,0));
            Detail(Trim,{X+Side*30.48,160,14.04},{.39,47,.42});
            Detail(Trim,{X+Side*29.66,137.25,7},{.24,.32,14});
            Detail(Trim,{X+Side*24.38,137.08,6},{.66,.86,12});
            Detail(Safety,{X+Side*24.38,136.59,1.42},{.64,.18,2.8});
            for(double Z:{.66,1.47,2.28}) Detail(Trim,{X+Side*24.38,136.45,Z},{.65,.14,.29});
            // Personnel doors and bollards.
            Detail(Trim,{X+Side*27,137.36,1.34},{1.68,.37,2.68});
            Detail(Safety,{X+Side*27,137.11,1.12},{.76,.17,.12});
            Detail(Fixtures,{X+Side*27,137.07,2.98},{.94,.34,.11});
            for(double Offset:{-1.3,1.3}) Detail(Safety,{X+Side*27+Offset,135.8,.59},{.22,.22,1.18});
            for(int J=0;J<8;++J)
                Detail(Trim,{X+Side*30.08,139.+J*6,6.98},{.28,.25,13.96});
        }
        Box({X,137.4,5.9},{48,.4,11.8},Doors);
        Detail(Trim,{X,136.76,11.96},{49.6,1.66,.49});
        Detail(Safety,{X,135.87,11.89},{49.6,.15,.19});
        for(int Rib=-3;Rib<=3;Rib++){
            Detail(Trim,{X+Rib*6,137.09,5.83},{.14,.28,11.66});
            if(Rib%2==0) Detail(Fixtures,{X+Rib*6,136.34,11.63},{2.5,.52,.16});
        }
        // Bay numbers 1 to 6, viewed from the apron looking north.
        constexpr int Digits[]={6,91,79,102,109,125};
        Detail(Trim,{X,137.29,14.35},{4.25,.42,3.54});
        for(int J=0;J<7;J++){
            if(!(Digits[K]&(1<<J))) continue;
            constexpr double DX[]={0,-.7,-.7,0,.7,.7,0},DZ[]={1.32,.66,-.66,-1.32,-.66,.66,0};
            const bool Horizontal=J%3==0;
            Detail(Signs,{X+DX[J],137.01,14.35+DZ[J]},Horizontal?FVector(1.58,.18,.27):FVector(.27,.18,1.22));
        }
    }
    Gables->CreateMeshSection(0,V,I,N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
    Gables->SetMaterial(0,Siding);
    RegisterObstacle({100,140,15},{5,5,15},EHitKind::Tower);
    RegisterObstacle({100,140,31},{9.5,9.5,3.5},EHitKind::Tower);
    RegisterObstacle({100,140,39},{.3,.3,5.6},EHitKind::Tower);
    Box({100,140,15},{10,10,30},Road);
    Box({100,140,28},{19,19,1},Wall);
    Box({100,140,31},{16,16,5},Paint({.012f,.048f,.07f}));
    Box({100,140,34},{18,18,1},Wall);
    Box({100,140,39},{.45,.45,10},White);
    Box({100,140,44},{.6,.6,1.2},Orange);
    for(double Side:{-1.,1.}){
        for(int Bar=0;Bar<=4;Bar++){
            Box({100+Side*8.,132.+4.*Bar,31},{.24,.24,5},Wall);
            Box({92.+4.*Bar,140+Side*8.,31},{.24,.24,5},Wall);
        }
        for(double Mark:{265.,2135.})
            Box({Mark,Side*11.5,.025},{41,5,.04},White);
        for(double Mark:{115.,415.,565.,1835.,1985.,2285.})
            for(double Offset:{-1.1,1.1})
                Box({Mark,Side*11.5+Offset,.025},{20,1.2,.04},White);
    }
    SetActorLocation({0,0,160});
    if(!FParse::Param(FCommandLine::Get(),TEXT("SkyTest")) &&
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
    UE_LOG(LogTemp,Display,TEXT("SKYFRONT READY: %d mesh sections"),Index);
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
    if(WeatherFrame){
        if(WeatherFrame%130==24) VisualPass.store(29+(WeatherFrame-1)/130);
        if(WeatherFrame%130==112) VisualPass.store(0);
        WeatherTrial();
    }
    const bool InMenu=WeatherFrame?Screen!=Flying:HandleMenu(PC,Dt);
    if(WeatherCloud) UpdateWeather(Screen==Paused?0.:WeatherFrame?1./60.:FMath::Min(double(Dt),.1));
    UpdateAudio();
    if(InMenu){PlaceWeather();return;}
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
    if(RestartFromMenu || (!ImpactTest && PC->WasInputKeyJustPressed(EKeys::R))){
        ResetImpact();
        RepairJet();
        HitKind=EHitKind::None;
        RestartFromMenu=false;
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
    }
    if(Wrecked){FlyCamera(PC,Dt);AnimateImpact(Dt);PlaceWeather();return;}
    if(Damaged) MoveDebris(FMath::Min(.08f,Dt));
    const bool Visual=FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"));
    const bool HUDTest=FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest"));
    if(Visual || HUDTest) ++VisualFrame;
    if(!ImpactTest && !Visual && !HUDTest && PC->WasInputKeyJustPressed(EKeys::C)) SetCockpit(!Cockpit);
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
    auto Key=[this,PC,Visual,HUDTest](FKey K){return !ImpactTest && !Visual && !HUDTest && PC->IsInputKeyDown(K)?1.:0.;};
    const bool Testing=FParse::Param(FCommandLine::Get(),TEXT("SkyTest"));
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
    const bool Center=PC->IsInputKeyDown(EKeys::SpaceBar) ||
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
        }else if(!Center) Mouse.Move(Sensitivity*DX,Sensitivity*DY);
    }
    if(!FreeLook){
        const double Return=std::exp(-13.*FMath::Min(Dt,.15f));
        LookYaw*=Return;
        LookPitch*=Return;
    }
    const double KeyboardRoll=Key(EKeys::D)-Key(EKeys::A);


    if(!Visual && !Testing && !HUDTest && !Failed && PC->WasInputKeyJustPressed(EKeys::G))
        Wheels.Toggle(Flight.Grounded);
    bool Brake=Key(EKeys::B)>0;
    constexpr double Step=1./120;
    Accumulator+=DoubleStepCapture?Step*2.:(Flyby || HUDTest)?Step:FMath::Min(Dt,.15f);
    while(Accumulator>=Step && !Failed){
        Accumulator-=Step;
        Power=Brake?0:std::clamp(Power+Step*.4*(Key(EKeys::W)-Key(EKeys::S)),0.,1.);
        Mouse.Advance(Step);
        double RollInput=Flyby?.32:(KeyboardRoll!=0 ? KeyboardRoll : Mouse.Roll());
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
        const bool OnRunway=East>=-50 && East<=2450 && std::abs(North)<30;
        Ground=OnRunway?0.:SkyfrontSim::GroundAt(East,North);
        const bool Burner=Flyby || (HUDTest && !Flight.Grounded) || (!Testing && (Key(EKeys::LeftShift)||Key(EKeys::RightShift)));
        const FVector Previous(East,North,Flight.Height+1.6);
        bool WasAirborne=!Flight.Grounded;
        if (Testing) {
            const int32 T=TestTicks++;
            Power=T<1540?std::min(1.,T/300.):0.;
            if(T<1540 && Flight.Speed>75 && Mouse.Target.Up==0) Mouse.Move(0,180);
            if(T==1540) Mouse.Center();
            if(T==1640) Mouse.Move(0,-180);
            Brake=HasFlown && Flight.Grounded;
        }
        Systems.Step(Step,Power,Burner);
        const double Pedal=(Key(EKeys::E)-Key(EKeys::Q))*(1.-.46*(LostFin[0]+LostFin[1]))*Systems.Control()
                          +Systems.Yaw(Power);
        CrashVelocity=FVector(std::cos(Heading)*Flight.Speed,std::sin(Heading)*Flight.Speed,Flight.Climb)*100.;
        if(Flight.Grounded && Flight.TouchdownRate>6.){
            // A collapsed undercarriage cannot take off again.
            Power=Flight.Boost=0.;
            Flight.Speed=FMath::Max(0.,Flight.Speed-Step*(8.+.00045*Flight.Speed*Flight.Speed));
            Flight.Pitch*=exp(-8.*Step);
            Wheels.Down=false;
            Wheels.Extension=FMath::Max(0.,Wheels.Extension-Step*3.5);
        }else{
            SkyfrontSim::PilotStep(Flight,Step,Systems.Available(Power),Mouse.Pitch()*Systems.Control()*(1.-.43*(LostTail[0]+LostTail[1])),Brake,Rad,Burner,Ground,Pedal,BankVelocity);
            Wheels.Step(Step,Flight.Grounded,Flight.Height-Ground,Flight.Climb,std::hypot(Flight.Speed,Flight.Climb));
        }
        const auto& Axes=Flight.Axes;
        if(std::hypot(Axes.North(),Axes.East())>.0001)
            Heading=std::atan2(Axes.North(),Axes.East());
        East+=std::cos(Heading)*Flight.Speed*Step;
        North+=std::sin(Heading)*Flight.Speed*Step;
        if(!Flight.Grounded) Weather.Drift(Step,Weather.Seconds,North,Flight.Climb);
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
        const bool OnStrip=East>=-50 && East<=2450 && std::abs(North)<30;
        if(!Flight.Grounded){ HasFlown=true; Landed=false; }
        if(Flight.Grounded && (!OnStrip || (WasAirborne && (Flight.TouchdownRate>13 || WingUp<.951)))) Failed=true;
        if(Flight.Grounded && HasFlown && Flight.Speed<1 && !Failed) Landed=true;
        if(!OnStrip && Flight.Height<=SkyfrontSim::GroundAt(East,North)) Failed=true;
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
    }
    if(TestTicks>0 && (Failed || Landed || TestTicks>=7200)){
        UE_LOG(LogTemp,Display,TEXT("SKYTEST landed=%d touchdown=%.2f distance=%.1f"),int32(Landed),Flight.TouchdownRate,East);
        FPlatformMisc::RequestExit(false);
    }
    const double Yaw=FMath::RadiansToDegrees(Heading);
    const double Collapse=Flight.Grounded && Flight.TouchdownRate>6.?1.-Wheels.Extension:0.;
    const FVector P(East*100,North*100,160+Flight.Height*100-36.*Collapse);
    const auto& Basis=Flight.Axes;
    const double VisibleBank=Bank;
    const double VisiblePitch=Flight.Pitch;
    const double LocalPitch=FMath::RadiansToDegrees(Flight.Incidence)*
        std::clamp((Flight.Height-Ground-3.)/8.,0.,1.);
    const FQuat Track=Flight.Grounded?
        FRotator(std::clamp(FMath::RadiansToDegrees(Flight.Pitch),-5.,5.),Yaw,0.).Quaternion():
        FQuat(Basis.x,Basis.y,Basis.z,Basis.w)*FRotator(0.,0.,Bank).Quaternion();
    SetActorLocationAndRotation(P,Track*FRotator(LocalPitch,0.,0.).Quaternion());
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
        View->SetFieldOfView(95.f);
        View->SetWorldLocationAndRotation(GetActorTransform().TransformPosition({451,0,149}),
             GetActorQuat()*FRotator(LookPitch-3.1,LookYaw,0).Quaternion());
    }else{
        // Let the jet move in frame while the camera catches up. Keep free look independent.
        const double Framing=std::clamp(-LocalPitch*.46,-1.7,3.8)*(1.-Weight);
        View->SetWorldLocationAndRotation(Eye,ViewAngle*FRotator(Framing,0.,0.).Quaternion());
    }
    PlaceWeather();
    const double Condense=Flight.Grounded?0.:std::clamp((std::abs(Flight.Load)-3.)/4.5,0.,1.);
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
                {TEXT("Airfield"),-67.,-77.,112.,-27.,25.}
            };
            const int Index=FMath::Clamp((Frame-1)/125,0,int(UE_ARRAY_COUNT(Survey))-1);
            const auto& Shot=Survey[Index];
            const double Z=SkyfrontSim::GroundAt(Shot.X,Shot.Y)+Shot.Height;
            View->SetFieldOfView(71.f);
            View->SetWorldLocationAndRotation(FVector(Shot.X,Shot.Y,Z)*100.,FRotator(Shot.Pitch,Shot.Yaw,0.));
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
    PoseGear(Extension);
    const double Servo=std::min(1.,(HUDTest?Step:double(Dt))*7.);
    // Rotations use the oblique hinge lines defined in naval_wing.py.
    const double RollDemand=KeyboardRoll!=0.?KeyboardRoll:Mouse.Roll();
    const double SpeedMS=std::hypot(Flight.Speed,Flight.Climb);
    PoseLandingSurfaces(CameraDt,SpeedMS,Key(EKeys::E)-Key(EKeys::Q));
    const double Deflection=RollDemand*std::clamp(24.-.04*SpeedMS,10.,22.);
    const double SlowWing=std::clamp((132.-SpeedMS)/58.,0.,1.);
    const double TargetDroop=std::clamp(13.*SlowWing+75.*std::max(0.,Flight.Incidence),0.,22.);
    AileronAngle+=(Deflection-AileronAngle)*(1.-std::exp(-13.*CameraDt));
    DroopAngle+=(TargetDroop-DroopAngle)*(1.-std::exp(-4.*CameraDt));
    for(int K=0;K<2;++K){
        const double Side=K?1.:-1.;
        Hinge(Ailerons[K],{-289.,460.*Side,28.1},{-.05*Side,1.,-.065*Side},Side*AileronAngle);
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
    if(Jet->Screen!=ASkyJet::Flying){DrawMenu(*Jet);return;}
    auto& F=Jet->Flight;
    float W=Canvas->SizeX,H=Canvas->SizeY;
    using namespace FlightUI;
    FDisplay UI(Canvas);
    const float S=UI.S,CX=W*.5f,Mid=UI.W*.5f,Bottom=UI.H;
    const FLinearColor Ink(.002f,.007f,.012f,.88f),Amber=Gold;
    if(Jet->Failed){
        const TCHAR* Reasons[]={TEXT("KONTAKT"),TEXT("HANGAR"),TEXT("KONTROLLTURM"),TEXT("BAUM"),
            TEXT("BODENKONTAKT"),TEXT("WASSER"),TEXT("KARTENGRENZE")};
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
    const double Distance=std::hypot(Jet->East-1200,Jet->North);
    const double Heading=FMath::RadiansToDegrees(Jet->Heading)+(F.Speed<0.?180.:0.);
    const double Bearing=FMath::RadiansToDegrees(std::atan2(-Jet->North,1200.-Jet->East));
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
        auto Caption=[&](const FString& T,float X,float Y,float Size,FLinearColor C,bool Centre){
            UI.Label(T,X/S,Y/S+7*Size,13*Size,C,Centre,TEXT("Bold"),true);
        };
        // Project each instrument to its Blender bezel, including during free look.
        const FLinearColor Phosphor(.17f,1.f,.49f),Dim(.045f,.38f,.25f);
        auto Screen=[&](double Side,double Vertical){
            return Project(Jet->GetActorTransform().TransformPosition({522.,Side,129.43-Vertical}));
        };
        auto Label=[&](FString T,float A,float B,float Size,FLinearColor Tint){
            const auto Q=Screen(A,B);
            if(Q.Z<=0 || Q.X<0 || Q.X>W || Q.Y<0 || Q.Y>H) return;
            const float Scale=FMath::Clamp(float(Screen(A+1,B).X-Q.X)/(8.1f*S),.55f,1.35f);
            Caption(T,Q.X,Q.Y,Size*Scale,Tint,true);
        };
        auto Stroke=[&](double A,double B,double D,double E,FLinearColor Tint,float Width=1.f){
            const auto Q=Screen(A,B),R=Screen(D,E);
            if(Q.Z>0 && R.Z>0) DrawLine(Q.X,Q.Y,R.X,R.Y,Tint,S*Width);
        };
        // Left DDI: attitude and energy. Right DDI: bearing to the runway centre.
        const double A=std::atan2(-Jet->GetActorRightVector().Z,Jet->GetActorUpVector().Z);
        const double NoseHeight=std::clamp(Jet->GetActorForwardVector().Z,-1.,1.);
        const float C=std::cos(A),Sn=std::sin(A);
        const float Tilt=FMath::Clamp(float(NoseHeight*5.),-2.9f,2.9f);
        const float Left=-20.58f,Right=20.58f;
        // The map shares the runway reference and heading convention of the HUD.
        const FLinearColor Lime(.35f,1.f,.095f),Pale(.16f,.66f,.058f);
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
                    const double Z=SkyfrontSim::Elevation(16200.-(Row+.5)*30000./Cells,
                                                         -15000.+(Col+.5)*30000./Cells);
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
        for(const auto& Line:Chart) Stroke(Right+Line.X,Line.Y,Right+Line.End,Line.Y,Relief[Line.Band],Pen);
        for(int J=-1;J<=1;++J){
            Stroke(Right+J*5.31,-5.31,Right+J*5.31,5.31,Dim,.6f);
            Stroke(Right-5.31,J*5.31,Right+5.31,J*5.31,Dim,.6f);
        }
        const double MX=Right+Jet->North*5.31/15000.,MY=(1200.-Jet->East)*5.31/15000.;
        if(Distance>2500.) Stroke(MX,MY,Right,0,Amber,.8f);
        // Keep the runway distinct from the white aircraft at approach distances.
        for(double Offset:{-.42,.42})
            Stroke(Right+Offset,-.63,Right+Offset,.63,Amber,1.7f);
        const double DX=sin(Jet->Heading),DY=-cos(Jet->Heading);
        Stroke(MX,MY,MX+DX*1.35,MY+DY*1.35,Paper,1.2f);
        for(double K:{-.45,.45})
            Stroke(MX+DX*.66,MY+DY*.66,MX-DX*.42+DY*K,MY-DY*.42-DX*K,Paper,2.f);
        Label(FString::Printf(TEXT("SPD  %03d     %+.1f G"),FMath::RoundToInt(std::hypot(F.Speed,F.Climb)*3.6),F.Load),Left,-7.42,.85f,Lime);
        Label(FString::Printf(TEXT("THR %.0f     %.0f M"),100*Jet->Systems.Available(Jet->Power),Altitude),Left,5.43,.83f,Lime);
        Label(FString::Printf(TEXT("30 KM    %03d°"),Wrap(FMath::RoundToInt(Heading))),Right,-7.43,.88f,Lime);
        Label(FString::Printf(TEXT("RWY   %.1f KM"),Distance/1000),Right,5.64,.82f,Lime);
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
        Label(Jet->Wheels.Extension>.99?TEXT("GEAR DOWN"):Jet->Wheels.Extension<.01?TEXT("GEAR UP"):TEXT("GEAR TRANSIT"),0,21.78,.78,Amber);
        if(!Jet->FreeLook){
            const float SightY=H*.412f;
            // Collimated pitch marks, sparse enough to keep terrain visible.
            for(int J=-3;J<=3;J++){
                const float PitchDeg=FMath::RadiansToDegrees(std::asin(NoseHeight));
                const int Mark=FMath::RoundToInt(PitchDeg/5)*5+J*5;
                const float Off=(PitchDeg-Mark)*7.f;
                if(std::abs(Off)>90 || std::abs(Mark)>90) continue;
                for(float Sign:{-1.f,1.f}){
                    const float X=CX+(Sn*Off+Sign*C*60)*S,Y=SightY+(C*Off-Sign*Sn*60)*S;
                    DrawLine(X,Y,X+Sign*22*C*S,Y-Sign*22*Sn*S,Ink,2.4f*S);
                    DrawLine(X,Y,X+Sign*22*C*S,Y-Sign*22*Sn*S,Phosphor,1.2f*S);
                    if(Mark%10==0) Caption(FString::FromInt(Mark),X+Sign*34*C*S,Y-Sign*34*Sn*S-6*S,.82f,Phosphor,true);
                }
            }
            for(int J=-4;J<=4;++J){
                const int Value=FMath::RoundToInt(Heading/5)*5+J*5;
                const float X=CX+(Value-Heading)*6*S;
                DrawLine(X,H*.18f,X,H*.18f+S*(Value%10==0?8:4),Ink,2.7f*S);
                DrawLine(X,H*.18f,X,H*.18f+S*(Value%10==0?8:4),Phosphor,1.3f*S);
                if(Value%10==0) Caption(FString::Printf(TEXT("%03d"),Wrap(Value)),X,H*.18f-16*S,.94f,Phosphor,true);
            }
            Caption(TEXT("^"),CX,H*.18f+6*S,1.15f,Phosphor,true);
            Caption(FString::Printf(TEXT("%.0f km/h"),std::hypot(F.Speed,F.Climb)*3.6),CX-198*S,SightY-11*S,1.17f,Phosphor,true);
            Caption(FString::Printf(TEXT("%.0f m"),Altitude),CX+198*S,SightY-11*S,1.17f,Phosphor,true);
            Caption(FString::Printf(TEXT("%+.1f G"),F.Load),CX-198*S,SightY+10*S,.94f,Phosphor,true);
            Caption(FString::Printf(TEXT("%+.1f m/s"),F.Climb),CX+198*S,SightY+10*S,.94f,Phosphor,true);
        }
    }
    const float Axis=Bottom*(Jet->Cockpit?.412f:.395f);
    const auto Light=Jet->Cockpit?FLinearColor(.29,1.,.61):Paper;
    const bool Warning=F.Stall || Edge<1800 || Low;
    const auto& Gear=Jet->Wheels;
    const bool Transit=Gear.Extension>.00001 && Gear.Extension<.99999;
    const bool Boost=F.Boost>.12;
    const double Speed=std::hypot(F.Speed,F.Climb)*3.6;
    auto Fine=[&](float X,float Y,float A,float B,FLinearColor Color,float Thickness=1.5f){
        UI.Stroke(X,Y,A,B,Ink,Thickness+1.6f);
        UI.Stroke(X,Y,A,B,Color,Thickness);
    };
    if(!Jet->Cockpit){
        UI.Fade(0,0,UI.W,112,.58,0,true);
        UI.Fade(0,Bottom-280,UI.W,280,0,.81,true);
        // Heading strip and runway index.
        for(int I=FMath::FloorToInt(Heading/5.)-10;I<=FMath::FloorToInt(Heading/5.)+10;++I){
            const float X=(I*5-Heading)*4.7;
            if(FMath::Abs(X)<40 || FMath::Abs(X)>226) continue;
            UI.Fill(Mid+X,43,1.3,I%2?5:10,Paper);
            if(!(I%2) && FMath::Abs(X)>52)
                UI.Label(FString::Printf(TEXT("%03d"),Wrap(I*5)),Mid+X,30,13,Paper,true,TEXT("Bold"),true);
        }
        UI.Fill(Mid-39,18,78,35,Alpha(Night,.77),8);
        UI.Label(FString::Printf(TEXT("%03d°"),Wrap(FMath::RoundToInt(Heading))),Mid,35,21,Paper,true,TEXT("Black"));
        if(Distance>20){
            const float X=Mid+FMath::Clamp(float(Delta*4.7),-225.f,225.f);
            UI.Tri({X,54},{X-6,62},{X+6,62},Gold,Gold,Gold);
        }
        // Large readouts at the edges. Small bars show acceleration reference and altitude.
        const float R=UI.W-137, L=137, Base=Bottom-159;
        auto Instrument=[&](float X,float Value,const TCHAR* Unit,FString Secondary,bool Danger,float Amount){
            auto Color=Danger?Signal:Paper;
            UI.Label(FString::FromInt(FMath::Max(0,FMath::RoundToInt(Value))),X,Base,Value>=9999.5?43:53,Color,true,TEXT("BlackItalic"),true);
            UI.Label(Unit,X,Base-39,14,Paper,true,TEXT("Bold"),true);
            UI.Label(Secondary,X,Base+38,16,Paper,true,TEXT("Bold"),true);
            const float Sign=X==L?-1:1;
            for(int I=0;I<=32;++I){
                double A=(I-16)*.067;
                const float DX=Sign*cos(A),DY=-sin(A);
                float Radius=I%4?87:93;
                const bool On=I<Amount*33;
                Fine(X+DX*80,Base+DY*80,X+DX*Radius,Base+DY*Radius,On?Gold:Mist,On?3:1.35);
            }
        };
        Instrument(L,Speed,TEXT("KM/H"),FString::Printf(TEXT("%+.1f G"),F.Load),F.Stall,Speed/1200.);
        Instrument(R,Altitude,TEXT("M AGL"),FString::Printf(TEXT("%+.1f M/S"),F.Climb),Low,Altitude/2000.);
        const auto Accent=Boost?Gold:Paper;
        UI.Label(Boost?TEXT("NACHBRENNER"):TEXT("SCHUB"),47,Bottom-52,13,Accent);
        UI.Label(FString::Printf(TEXT("%.0f %%"),100*Jet->Systems.Available(Jet->Power)),202,Bottom-52,16,Accent,true);
        for(int I=0;I<24;I++)
            UI.Fill(46+I*7.7,Bottom-36,8,7,I<Jet->Systems.Available(Jet->Power)*24?(Boost?Gold:Signal):Alpha(Paper,.4),2);
        UI.Fill(254,Bottom-58,2,31,Alpha(Paper,.33));
        UI.Label(Transit?(Gear.Down?TEXT("FÄHRT AUS"):TEXT("FÄHRT EIN")):(Gear.Down?TEXT("FW UNTEN"):TEXT("FW OBEN")),276,Bottom-51,13,Transit?Gold:Paper);
        UI.Label(FString::Printf(TEXT("MAUS  %.0f %%"),Jet->Sensitivity*100),276,Bottom-31,12,Mist);
        // Relative bearing to the runway, with a rotating pointer.
        const float NX=R-150,NY=Bottom-47;
        const double A=FMath::DegreesToRadians(Delta);
        const FVector2D V(sin(A),-cos(A)),Side(V.Y,-V.X),Centre(NX,NY);
        UI.Ring(NX,NY,23,Mist,1.15);
        for(double K:{-1.,1.}){
            const FVector2D P=Centre+V*16.,Q=Centre-V*10.+Side*K*10.,T=Centre-V*4.;
            UI.Tri(P,Q,T,Gold,Gold,Gold);
        }
        UI.Label(FString::Printf(TEXT("BAHN    %.1f KM"),Distance/1000),NX+40,NY-9,16,Paper);
        UI.Label(Distance<20?TEXT("BAHNMITTE"):FMath::Abs(Delta)<3.?TEXT("GERADEAUS"):
            FString::Printf(TEXT("%s  %.0f°"),Delta<0?TEXT("LINKS"):TEXT("RECHTS"),FMath::Abs(Delta)),NX+40,NY+11,13,Gold);
    }
    if(!Warning && (Jet->Damaged || Jet->Systems.Unit[0].Fuel<.15 || Jet->Systems.Unit[1].Fuel<.15)){
        for(int K=0;K<2;++K){
            const int Loss=FMath::RoundToInt((6.85-Jet->SpanLeft[K])*100./4.75);
            FString Info;
            const auto& UnitState=Jet->Systems.Unit[K];
            if(!UnitState.Running()) Info+=UnitState.Fire>0.?TEXT("BRAND   "):TEXT("TRIEBWERK AUS   ");
            if(UnitState.Hydraulic) Info+=TEXT("HYD   ");
            if(UnitState.Leak || UnitState.Fuel<.15) Info+=FString::Printf(TEXT("%s %.0f %%   "),UnitState.Leak?TEXT("LECK"):TEXT("TANK"),100*UnitState.Fuel);
            if(Loss) Info+=FString::Printf(TEXT("FLÜGEL -%d %%   "),Loss);
            if(Jet->LostFin[K]) Info+=TEXT("SEITENLEITWERK   ");
            if(Jet->LostTail[K]) Info+=TEXT("HÖHENRUDER");
            if(!Info.IsEmpty()) UI.Label(FString(K?TEXT("RECHTS   /   "):TEXT("LINKS   /   "))+Info,Mid,80+K*22,15,Gold,true,TEXT("Bold"),true);
        }
    }
    if(Warning){
        const TCHAR* Message=F.Stall?TEXT("STRÖMUNGSABRISS   /   NASE SENKEN"):
            Low?TEXT("BODEN   /   HOCHZIEHEN"):TEXT("KARTENRAND   /   UMKEHREN");
        UI.Fill(Mid-182,76,364,34,Signal,9);
        UI.Label(Message,Mid,93,16,Night,true,TEXT("Black"));
    }
    if(Jet->FreeLook) return;
    if(!F.Grounded && !Jet->Cockpit){
        const double BankAngle=atan2(-Jet->GetActorRightVector().Z,Jet->GetActorUpVector().Z);
        for(int I=-6;I<=6;++I){
            double A=I*PI/18.,R=I%3?116:122;
            Fine(Mid+sin(A)*111,Axis-cos(A)*111,Mid+sin(A)*R,Axis-cos(A)*R,Light,1.25);
        }
        const double A=FMath::Clamp(BankAngle,-PI/3.,PI/3.);
        for(double D:{-1.,1.}) Fine(Mid+sin(A)*108,Axis-cos(A)*108,Mid+sin(A+D*.056)*99,Axis-cos(A+D*.056)*99,Gold,2);
        UI.Label(FString::Printf(TEXT("%+.0f°"),FMath::RadiansToDegrees(BankAngle)),Mid,Axis-143,15,Paper,true,TEXT("Bold"),true);
    }
    // Flight director and actual damped stick command.
    for(float D:{-1.f,1.f}){
        Fine(Mid+D*10,Axis,Mid+D*31,Axis,Light,2);
        Fine(Mid+D*31,Axis,Mid+D*36,Axis+5,Light,2);
    }
    UI.Ring(Mid,Axis,7,Ink,3,0,360,24);
    UI.Ring(Mid,Axis,7,Light,1.5,0,360,24);
    UI.Fill(Mid-1.6,Axis-1.6,3.2,3.2,Light);
    if(Jet->Mouse.Pitch()!=0 || Jet->Mouse.Roll()!=0){
        const FVector2D Offset(Jet->Mouse.Right,-Jet->Mouse.Up),Dir=Offset.GetSafeNormal(),Right(-Dir.Y,Dir.X);
        const FVector2D O(Mid,Axis),Tip=O+Dir*(16.+130.*Offset.Size());
        Fine(Mid+8*Dir.X,Axis+8*Dir.Y,Tip.X,Tip.Y,Gold,2.1);
        for(double D:{-1.,1.}){
            const auto Q=Tip-Dir*11.+Right*D*6.;
            Fine(Tip.X,Tip.Y,Q.X,Q.Y,Gold,2.6);
        }
    }
    if(!F.Grounded || Warning) return;
    const float Y=Jet->Cockpit?51:Bottom-44;
    const FString Hint=F.TouchdownRate>6.?TEXT("FAHRWERK GEBROCHEN    /    R   NEUSTART"):Jet->Landed?TEXT("GELANDET    /    R   NEUSTART"):
        Jet->HasFlown?TEXT("B   /   BREMSEN"):
        F.Speed>74?TEXT("ABHEBEN    /    MAUS NACH OBEN"):TEXT("W   /   SCHUB HALTEN     ·     AB 270 KM/H ZIEHEN");
    UI.Fill(Mid-190,Y-18,380,36,Alpha(Night,.75),8);
    UI.Fill(Mid-198,Y-18,12,36,Signal,8);
    UI.Label(Hint,Mid,Y,14,Paper,true);
}
