#include "SkyJet.h"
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
    constexpr const TCHAR* SceneNames[]={TEXT("Idle"),TEXT("Runway"),TEXT("Coast"),TEXT("Gear"),TEXT("Flyby"),TEXT("Sea"),TEXT("Hangar"),TEXT("Canopy"),TEXT("Orbit"),TEXT("GroundHUD"),TEXT("AirHUD"),TEXT("LowHUD"),TEXT("GearHalf"),TEXT("GearUp"),TEXT("GearDown"),TEXT("TurnHUD"),TEXT("VerticalHUD"),TEXT("CockpitHUD"),TEXT("OrbitHUD"),TEXT("LoopHUD"),TEXT("LevelHUD"),TEXT("PanelHUD"),TEXT("LookHUD")};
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
    Body=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Ghost"));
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
    Grade.ColorContrast=FVector4(1.,1.,1.,1.09);
    Grade.bOverride_ColorSaturation=true;
    Grade.ColorSaturation=FVector4(1.,1.,1.,1.08);
    Grade.bOverride_VignetteIntensity=true;
    Grade.VignetteIntensity=.34f;
}

void ASkyJet::BeginPlay()
{
    Super::BeginPlay();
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
    for(int K=0;K<3;++K){
        auto* Leg=NewObject<UProceduralMeshComponent>(this);
        Leg->SetupAttachment(Body);
        Leg->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Leg->RegisterComponent();
        Legs.Add(Leg);
    }
    auto Part=[&](const TCHAR* Name,const double* Data,int32 Count,const int32* Faces,int32 NumIndices,bool Gear){
        TArray<FVector2D> XY,ZH,Empty;
        V.Reset(); N.Reset(); I.Reset();
        I.Append(Faces,NumIndices);
        for(int32 J=0;J<Count;J+=6){
            V.Emplace(Data[J],Data[J+1],Data[J+2]);
            N.Emplace(Data[J+3],Data[J+4],Data[J+5]);
            XY.Emplace(Data[J]*.01,Data[J+1]*.01);
            ZH.Emplace(Data[J+2]*.01,0.);
        }
        auto* Finish=Surface(Name,Base);
        if(!Gear){
            Body->CreateMeshSection(Index,V,I,N,XY,ZH,Empty,Empty,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Body->SetMaterial(Index++,Finish);
            return;
        }
        // Blender batches by finish. Split each batch once at load time by leg.
        for(int K=0;K<3;++K){
            TArray<int32> FacesForLeg,Remap;
            TArray<FVector> P,Normals;
            TArray<FVector2D> UV,Height;
            Remap.Init(INDEX_NONE,V.Num());
            for(int J=0;J<V.Num();++J){
                const int Group=V[J].X>0?0:(V[J].Y<0?1:2);
                if(Group!=K) continue;
                Remap[J]=P.Add(V[J]);
                Normals.Add(N[J]);
                UV.Add(XY[J]);
                Height.Add(ZH[J]);
            }
            if(P.IsEmpty()) continue;
            for(int J=0;J<I.Num();J+=3){
                if(Remap[I[J]]==INDEX_NONE) continue;
                for(int L=0;L<3;++L){
                    check(Remap[I[J+L]]!=INDEX_NONE);
                    FacesForLeg.Add(Remap[I[J+L]]);
                }
            }
            const int Section=Legs[K]->GetNumSections();
            Legs[K]->CreateMeshSection(Section,P,FacesForLeg,Normals,UV,Height,Empty,Empty,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Legs[K]->SetMaterial(Section,Finish);
        }
    };
#include "Ghost.inl"
    BuildCockpit(Base);
    // Additive geometry stays inside the nozzle lip and casts no shadow.
    auto* Plume=NewObject<UProceduralMeshComponent>(this);
    Plume->SetupAttachment(Body);
    Plume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Plume->SetCastShadow(false);
    Plume->RegisterComponent();
    Exhaust=UMaterialInstanceDynamic::Create(Surface(TEXT("Exhaust"),Base),this);
    V.Reset(); I.Reset();
    N.Reset();
    TArray<FVector2D> Profile;
    constexpr int Segments=32;
    for(double Y:{-103.,103.}){
        auto Ring=[&](double X,double Radius,FVector2D UV,bool Join){
            const int Offset=V.Num();
            for(int J=0;J<Segments;++J){
                const double A=2.*PI*J/Segments;
                V.Emplace(X,Y+Radius*std::cos(A),-21.+Radius*.93*std::sin(A));
                N.Add(UV.Y<0?FVector(0,std::cos(A),std::sin(A)):FVector(-1,0,0));
                Profile.Add(UV);
                if(Join){
                    const int A0=Offset+J,B0=Offset+(J+1)%Segments;
                    I.Append({A0,B0,A0-Segments,B0,B0-Segments,A0-Segments});
                }
            }
        };
        Ring(-765,.1,{0,0},false);
        Ring(-765,51,{0,1},true);
        Ring(-805,44,{0,-1},false);
        Ring(-875,34,{.20,-1},true);
        Ring(-960,39,{.44,-1},true);
        Ring(-1160,1,{1,-1},true);
    }
    Plume->CreateMeshSection(0,V,I,N,Profile,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
    Plume->SetMaterial(0,Exhaust);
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
                    V.Emplace(283.-Y-(645.-292.*Span)*U,Side*Y,24.+Layer*13+Bow*(35.+Layer*8.));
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
    auto* Sun=World->SpawnActor<ADirectionalLight>(FVector(0,0,5000),FRotator(-19,112,0));
    auto* Light=CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
    Light->SetMobility(EComponentMobility::Movable);
    Light->SetAtmosphereSunLight(true);
        Light->SetIntensity(7.f);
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
        Clouds->SetupAttachment(Root);
        Clouds->SetMaterial(LoadObject<UMaterialInterface>(nullptr,
            TEXT("/Engine/EngineSky/VolumetricClouds/m_SimpleVolumetricCloud_Inst.m_SimpleVolumetricCloud_Inst")));
        Clouds->SetLayerBottomAltitude(1.65f);
        Clouds->SetLayerHeight(3.1f);
        Clouds->SetTracingStartMaxDistance(42.f);
        Clouds->SetViewSampleCountScale(.5f);
        Clouds->SetReflectionViewSampleCountScale(.25f);
        Clouds->RegisterComponent();
        auto* Fill=NewObject<USkyLightComponent>(Field);
        Fill->SetupAttachment(Root);
        Fill->SetMobility(EComponentMobility::Movable);
        Fill->SetIntensity(.85f);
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
    Box({380,138,-.04},{700,152,.12},Apron);
    Box({25,77,-.04},{10,24,.12},Apron);
    Box({1545,77,-.04},{1630,24,.12},Apron);
    for(double X:{50.,650.}) Box({X,46,-.04},{24,32,.12},Apron);
    Box({2330,47.5,-.04},{24,35,.12},Apron);

    Box({1200,0,-.05},{2500,60,.1},Surface(TEXT("Runway"),Road));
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
    for(double Side:{-1.,1.}){
        for(int K=0;K<=50;++K){
            const double X=-50.+K*50.;
            if(Side>0 && (X==50 || X==650 || X==2350 || X==2300)) continue;
            Detail(Trim,{X,Side*30.7,.015},{.56,.44,.33});
            Detail(Fixtures,{X,Side*30.7,.30},{.46,.38,.26});
        }
    }
    auto* Gables=NewObject<UProceduralMeshComponent>(Field);
    Gables->SetupAttachment(Root);
    Gables->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Gables->RegisterComponent();
    V.Reset(); N.Reset(); I.Reset();
    for(int K=0;K<6;K++){
        const double X=200.+K*90;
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
    UE_LOG(LogTemp,Display,TEXT("SKYFRONT READY: %d mesh sections"),Index);
}

void ASkyJet::PoseGear(double Extension)
{
    const double Fold=1.-Extension*Extension*(3.-2.*Extension);
    for(int K=0;K<Legs.Num();++K){
        auto* Leg=Legs[K].Get();
        Leg->SetVisibility(Fold<.99999);
        if(!Leg->IsVisible()) continue;
        const double Side=K==0?0.:(K==1?-1.:1.);
        const FVector Hinge=K==0?FVector(478,0,-43):FVector(-167,119*Side,-43);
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
    if(PC->WasInputKeyJustPressed(EKeys::R)){
        Flight={};
        Wheels={};
        BankVelocity=CameraHeading=CameraBank=Ground=0;
        CameraPitch=-10;
        LookYaw=LookPitch=0;
        OrbitZoom=1;
        LookBlend=Mist=0;
        Power=Bank=Heading=East=North=Accumulator=0;
        HasFlown=Failed=Landed=false;
    }
    const bool Visual=FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"));
    const bool HUDTest=FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest"));
    if(Visual || HUDTest) ++VisualFrame;
    if(!Visual && !HUDTest && PC->WasInputKeyJustPressed(EKeys::C)) SetCockpit(!Cockpit);
    if(HUDTest && VisualFrame==901){
        SetCockpit(true);
        LookYaw=18.;
        LookPitch=-6.;
    }
    if(HUDTest && VisualFrame==961) SetCockpit(false);
    if(HUDTest && VisualFrame==1261) SetCockpit(true);
    if(HUDTest && VisualFrame==1321) SetCockpit(false);
    if(HUDTest && VisualFrame==361){
        Flight.Height=165;
        Flight.Speed=149;
        Flight.Grounded=false;
        Power=1.;
        Mouse.Move(85,65);
    }
#if WITH_EDITOR
    // Wait for newly generated materials before starting the first timing window.
    if(VisualFrame==15 && GShaderCompilingManager){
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
    const bool TestLoop=HUDTest && VisualFrame>=1901 && VisualFrame<=2750;
    if(HUDTest && VisualFrame==1801){
        Flight={};
        Flight.Height=560.;
        Flight.Speed=155.;
        Flight.Grounded=false;
        CameraPitch=-10;
        Bank=BankVelocity=Heading=CameraHeading=CameraBank=East=North=Accumulator=0.;
        Mouse.Center();
        LookYaw=128.;
        LookPitch=-13.;
        OrbitZoom=.77;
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
    if(HUDTest && VisualFrame==2751) Mouse.Center();

    if(HUDTest && VisualFrame==301) SetCockpit(true);
    if(HUDTest && VisualFrame==361) SetCockpit(false);
    if(HUDTest && VisualFrame>=2801){
        // Fixed-step demonstration of the same actuator, isolated from the flight test.
        const int T=VisualFrame-2801;
        if(T==0){
            Vapour->SetScalarParameterValue(TEXT("Boost"),0.f);
            Wheels={};
            Wheels.Toggle(false);
            SetActorLocationAndRotation(FVector(0,0,900),FRotator::ZeroRotator);
            const FVector Side(520,-1360,790);
            View->SetFieldOfView(75.f);
            View->SetWorldLocationAndRotation(Side,(FVector(50,0,850)-Side).Rotation());
        }
        if(T==270) Wheels.Toggle(false);
        if(T<240 || T>=270) Wheels.Step(1./120.,false,120.,0.,105.);
        PoseGear(Wheels.Extension);
        const int Pass=T<135?12:(T<270?13:14);
        if(T==25 || T==150 || T==310) VisualPass.store(Pass);
        if(T==119 || T==249 || T==519){
            VisualPass.store(0);
            const FString Label=SceneNames[Pass];
            UE_LOG(LogTemp,Display,TEXT("SKYHUD %s extension=%.2f"),*Label,Wheels.Extension);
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
        Flight.Height=Ground+54.;
        Flight.Climb=-12.;
        Flight.Pitch=-.046;
    }
    if(VisualFrame==991 && Visual){
        Flight.Height=110;
        Flight.Speed=158;
        Flight.Grounded=false;
        Power=1.;
        Accumulator=0;
    }
    auto Key=[PC,Visual,HUDTest](FKey K){return !Visual && !HUDTest && PC->IsInputKeyDown(K)?1.:0.;};
    const bool Testing=FParse::Param(FCommandLine::Get(),TEXT("SkyTest"));
    FreeLook=Key(EKeys::RightMouseButton)>0 || (HUDTest && VisualFrame>=901 && VisualFrame<961) || (HUDTest && VisualFrame>=1801 && VisualFrame<1901);
    const int Wheel=int(PC->WasInputKeyJustPressed(EKeys::MouseScrollUp))-int(PC->WasInputKeyJustPressed(EKeys::MouseScrollDown));
    if(FreeLook && !Cockpit) OrbitZoom=std::clamp(OrbitZoom-Wheel*.08,.64,2.);
    if(!FreeLook) Sensitivity=std::clamp(Sensitivity+Wheel*.1,.3,2.);
    const bool Center=PC->IsInputKeyDown(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton) ||
        PC->WasInputKeyJustPressed(EKeys::R);
    if(!Visual && !HUDTest && !Testing && !Failed && PC->PlayerInput){
        if(Center) Mouse.Center();
        const double DX=PC->PlayerInput->GetRawKeyValue(EKeys::MouseX);
        const double DY=PC->PlayerInput->GetRawKeyValue(EKeys::MouseY);
        if(FreeLook){
            LookYaw=FMath::UnwindDegrees(LookYaw+.22*DX);
            if(Cockpit) LookYaw=std::clamp(LookYaw,-58.,58.);
            LookPitch=std::clamp(LookPitch+.22*DY,Cockpit?-30.:-78.,Cockpit?45.:78.);
        }else if(!Center) Mouse.Move(Sensitivity*DX,Sensitivity*DY);
    }
    if(!FreeLook){
        const double Return=std::exp(-13.*FMath::Min(Dt,.15f));
        LookYaw*=Return;
        LookPitch*=Return;
    }
    const double KeyboardRoll=Key(EKeys::D)-Key(EKeys::A);
    const double RollInput=Flyby?.32:(KeyboardRoll!=0 ? KeyboardRoll : Mouse.Roll());

    if(!Visual && !Testing && !HUDTest && !Failed && PC->WasInputKeyJustPressed(EKeys::G))
        Wheels.Toggle(Flight.Grounded);
    bool Brake=Key(EKeys::B)>0;
    constexpr double Step=1./120;
    Accumulator+=TestLoop?Step*2.:(Flyby || HUDTest)?Step:FMath::Min(Dt,.15f);
    while(Accumulator>=Step && !Failed){
        Accumulator-=Step;
        Power=Brake?0:std::clamp(Power+Step*.4*(Key(EKeys::W)-Key(EKeys::S)),0.,1.);
        SkyfrontSim::RollStep(Step,Flight.Grounded?0.:RollInput,Bank,BankVelocity);
        const double Rad=FMath::DegreesToRadians(Bank);
        const bool OnRunway=East>=-50 && East<=2450 && std::abs(North)<30;
        Ground=OnRunway?0.:SkyfrontSim::GroundAt(East,North);
        const bool Burner=Flyby || (HUDTest && !Flight.Grounded) || (!Testing && (Key(EKeys::LeftShift)||Key(EKeys::RightShift)));
        bool WasAirborne=!Flight.Grounded;
        if (Testing) {
            const int32 T=TestTicks++;
            Power=T<1540?std::min(1.,T/300.):0.;
            if(T<1540 && Flight.Speed>75 && Mouse.Up==0) Mouse.Move(0,180);
            if(T==1540) Mouse.Center();
            if(T==1640) Mouse.Move(0,-180);
            Brake=HasFlown && Flight.Grounded;
        }
        SkyfrontSim::PilotStep(Flight,Step,Power,Mouse.Pitch(),Brake,Rad,Burner,Ground,TestLoop || Key(EKeys::L)>0);
        Wheels.Step(Step,Flight.Grounded,Flight.Height-Ground,Flight.Climb,std::hypot(Flight.Speed,Flight.Climb));
        const double Rudder=(Key(EKeys::E)-Key(EKeys::Q))*(Flight.Grounded?.24:.045);
        Heading+=Step*(Flight.TurnRate+Rudder*std::min(1.,Flight.Speed/10));
        East+=std::cos(Heading)*Flight.Speed*Step;
        North+=std::sin(Heading)*Flight.Speed*Step;
        const bool OnStrip=East>=-50 && East<=2450 && std::abs(North)<30;
        if(!Flight.Grounded){ HasFlown=true; Landed=false; }
        if(Flight.Grounded && (!OnStrip || (WasAirborne && (Flight.TouchdownRate>6 || Flight.Speed<0 || std::abs(Bank)>18)))) Failed=true;
        if(Flight.Grounded && HasFlown && Flight.Speed<1 && !Failed) Landed=true;
        if(!OnStrip && Flight.Height<=SkyfrontSim::GroundAt(East,North)) Failed=true;
        if(std::abs(East-1200)>SkyfrontSim::Half || std::abs(North)>SkyfrontSim::Half) Failed=true;
    }
    if(TestTicks>0 && (Failed || Landed || TestTicks>=7200)){
        UE_LOG(LogTemp,Display,TEXT("SKYTEST landed=%d touchdown=%.2f distance=%.1f"),int32(Landed),Flight.TouchdownRate,East);
        FPlatformMisc::RequestExit(false);
    }
    const double Yaw=FMath::RadiansToDegrees(Heading);
    const FVector P(East*100,North*100,160+Flight.Height*100);
    // Keep the 8 m tail and 6.7 m half-span clear near the ground.
    const double BankLimit=FMath::RadiansToDegrees(std::asin(std::min(1.,(.7+Flight.Height-Ground)/6.7)));
    const double VisibleBank=std::clamp(Bank,-BankLimit,BankLimit);
    const double TailRoom=.78+Flight.Height-Ground-1.6*std::abs(std::sin(FMath::DegreesToRadians(VisibleBank)));
    const double PitchLimit=std::asin(std::clamp(TailRoom/8.1,0.,1.));
    const double VisiblePitch=Flight.Speed<0. ? Flight.Pitch : std::clamp(Flight.Pitch,-PitchLimit,PitchLimit);
    SetActorLocationAndRotation(P,FRotator(FMath::RadiansToDegrees(VisiblePitch),Yaw,VisibleBank));
    const double Ease=1.-std::exp(-11.*((Flyby || HUDTest)?Step:Dt));
    CameraHeading+=(Yaw-CameraHeading)*Ease;
    CameraPitch+=FMath::UnwindDegrees(-10.+FMath::RadiansToDegrees(VisiblePitch)-CameraPitch)*Ease;
    CameraBank+=(VisibleBank*.90-CameraBank)*Ease;
    // Apply chase elevation around the camera's local right axis, even at 90 degrees.
    const FQuat Chase=FRotator(CameraPitch+10.,CameraHeading,CameraBank).Quaternion()
                   *FRotator(-10.,0.,0.).Quaternion();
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
    if(Cockpit){
        View->SetFieldOfView(90.f);
        View->SetWorldLocationAndRotation(GetActorTransform().TransformPosition({380,0,85}),
             GetActorQuat()*FRotator(LookPitch,LookYaw,0).Quaternion());
    }else View->SetWorldLocationAndRotation(Eye,ViewAngle);
    const double Condense=Flight.Grounded?0.:std::clamp((std::abs(Flight.Load)-3.)/4.5,0.,1.);
    Mist+=(Condense-Mist)*Ease;
    Vapour->SetScalarParameterValue(TEXT("Boost"),Cockpit?0.f:float(Mist));
    Vapour->SetScalarParameterValue(TEXT("Power"),float(std::clamp((Pace-.29)*3.,0.,1.)));
    double Extension=Wheels.Extension;
    Exhaust->SetScalarParameterValue(TEXT("Boost"),float(Flight.Boost));
    Exhaust->SetScalarParameterValue(TEXT("Power"),float(Power));
    if(HUDTest){
        const int Pass=VisualFrame>=2701?20:VisualFrame>=1901?19:VisualFrame>=1801?18:VisualFrame<=300?9:VisualFrame<=360?21:VisualFrame<=900?10:VisualFrame<=960?22:VisualFrame<=1080?11:VisualFrame<=1260?15:VisualFrame<=1320?17:16;
        if(VisualFrame==910 || VisualFrame==310 || VisualFrame==1810 || VisualFrame==1920 || VisualFrame==2705 || VisualFrame==120 || VisualFrame==540 || VisualFrame==971 || VisualFrame==1100 || VisualFrame==1265 || VisualFrame==1340) VisualPass.store(Pass);
        if(VisualFrame==950 || VisualFrame==350 || VisualFrame==1880 || VisualFrame==2260 || VisualFrame==2795 || VisualFrame==300 || VisualFrame==900 || VisualFrame==1031 || VisualFrame==1260 || VisualFrame==1310 || VisualFrame==1740){
            VisualPass.store(0);
            const FString Label=SceneNames[Pass];
            UE_LOG(LogTemp,Display,TEXT("SKYHUD %s ground=%d boost=%.2f altitude=%.1f stick=%.2f,%.2f yaw=%.1f bank=%.1f camera=%.1f pitch=%.1f horizontal=%.1f climb=%.1f"),
                *Label,int(Flight.Grounded),Flight.Boost,Flight.Height-Ground,Mouse.Right,Mouse.Up,Yaw,VisibleBank,CameraBank,FMath::RadiansToDegrees(VisiblePitch),Flight.Speed,Flight.Climb);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/(Label+TEXT(".png"))),false,false);
        }

    }
    if(Visual){
        const int Frame=VisualFrame;
        const bool AtSea=Frame>2640;
        const bool AtHangar=Frame>2970;
        const bool AtCanopy=Frame>3300;
        if(AtCanopy){
            Extension=1.;
            SetActorLocationAndRotation(FVector(0,0,160),FRotator::ZeroRotator);
            const FVector Side(779,-539,401);
            View->SetFieldOfView(54.f);
            View->SetWorldLocationAndRotation(Side,(FVector(389,0,229)-Side).Rotation());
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
}

void ASkyHUD::DrawHUD()
{
    Super::DrawHUD();
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"))) return;
    auto* Jet=Cast<ASkyJet>(GetOwningPawn());
    if(!Jet || !Canvas || Jet->VisualFrame>=2801) return;
    auto& F=Jet->Flight;
    float W=Canvas->SizeX,H=Canvas->SizeY;
    const float S=FMath::Clamp(FMath::Min(W/1280.f,H/720.f),.65f,1.65f);
    const float CX=W*.5f;
    const FLinearColor Mint(.30f,1.f,.76f),Ink(.004f,.013f,.022f,.79f),Soft(.56f,.74f,.79f);
    const FLinearColor Amber(1.f,.46f,.085f),White=FLinearColor::White;
    auto Caption=[&](const FString& Text,float X,float Y,float Size,FLinearColor Color,bool Centered=false){
        float TW=0,TH=0;
        if(Centered) GetTextSize(Text,TW,TH,nullptr,Size*S);
        if(Jet->Cockpit && Y<H*.61f){
            for(const auto& Bias:{FVector2D(-1,0),FVector2D(1,0),FVector2D(0,-1),FVector2D(0,1)})
                DrawText(Text,{0,.016f,.007f,.76f},X-TW*.5f+Bias.X*S,Y+Bias.Y*S,nullptr,Size*S);
        }
        DrawText(Text,Color,X-TW*.5f,Y,nullptr,Size*S);
    };
    auto Panel=[&](float X,float Y,float Width,float Height){
        DrawRect(Ink,X,Y,Width*S,Height*S);
        DrawRect(Mint,X,Y,2*S,Height*S);
    };
    const double Altitude=F.Height-Jet->Ground;
    const double Distance=std::hypot(Jet->East-1200,Jet->North);
    const double Heading=FMath::RadiansToDegrees(Jet->Heading)+(F.Speed<0.?180.:0.);
    const double Bearing=FMath::RadiansToDegrees(std::atan2(-Jet->North,1200.-Jet->East));
    const double Delta=FMath::UnwindDegrees(Bearing-Heading);
    auto Wrap=[](int Degrees){return (Degrees%360+360)%360;};
    const double Edge=SkyfrontSim::Half-std::max(std::abs(Jet->East-1200),std::abs(Jet->North));
    const bool Low=!F.Grounded && Altitude<65 && F.Climb< -6.;
    if(Jet->VisualFrame==1031 && FParse::Param(FCommandLine::Get(),TEXT("SkyHUDTest")))
        UE_LOG(LogTemp,Display,TEXT("SKYHUD low_warning=%d"),int(Low && !Jet->Failed && !F.Stall));
    if(Jet->Cockpit){
        // Project each instrument to its Blender bezel, including during free look.
        const FLinearColor Phosphor(.17f,1.f,.49f),Dim(.045f,.38f,.25f);
        auto Screen=[&](double Side,double Vertical){
            return Project(Jet->GetActorTransform().TransformPosition({459.,Side,58.2-Vertical}));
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
        Label(TEXT("SPD     KM/H"),-25,-6.8f,.9f,Soft);
        Label(FString::Printf(TEXT("%.0f"),std::hypot(F.Speed,F.Climb)*3.6),-25,-5.1f,2.1f,Phosphor);
        Label(FString::Printf(TEXT("THR %.0f%%  %+.1f G"),Jet->Power*100,F.Load),-25,-.6f,.87f,White);
        for(int J=0;J<20;++J)
            Stroke(-32.+J*.72,2.,-32.+J*.72,3.2,J<Jet->Power*20?(F.Boost>.3?Amber:Phosphor):Dim,3.6);
        Label(F.Boost>.3?TEXT("AUGMENT"):TEXT("MIL   /   AUTO"),-25,4.1f,.88f,F.Boost>.3?Amber:Dim);
        Label(FString::Printf(TEXT("AGL   %.0f M"),Altitude),25,-6.8f,1.1f,Phosphor);
        Label(FString::Printf(TEXT("V/S  %+.1f M/S"),F.Climb),25,-4.f,.86f,White);
        Label(FString::Printf(TEXT("RWY  %.1f KM"),Distance/1000),25,-1.7f,.92f,Soft);
        Stroke(18,.55,32,.55,Dim);
        Label(Jet->Wheels.Extension>.99?TEXT("GEAR   DOWN"):Jet->Wheels.Extension<.01?TEXT("GEAR   UP"):TEXT("GEAR   TRANSIT"),25,1.3f,.93f,Amber);
        Label(FString::Printf(TEXT("BRG     %03d"),Wrap(FMath::RoundToInt(Bearing))),25,4.f,.91f,Phosphor);
        const double A=FMath::DegreesToRadians(Jet->Bank)+(F.Speed<0?PI:0.);
        const float C=std::cos(A),Sn=std::sin(A);
        for(int J=0;J<48;++J){
            const double T=J*PI/24.;
            Stroke(5.65*std::cos(T),5.65*std::sin(T),5.65*std::cos(T+PI/24.),5.65*std::sin(T+PI/24.),Dim);
            if(J%4==0) Stroke(5.*std::cos(T),5.*std::sin(T),5.6*std::cos(T),5.6*std::sin(T),Phosphor);
        }
        const float Shift=FMath::Clamp(float(std::sin(F.Pitch)*6),-3.f,3.f);
        for(float Sign:{-1.f,1.f}){
            Stroke(Sn*Shift+Sign*C,C*Shift-Sign*Sn,Sn*Shift+Sign*4*C,C*Shift-Sign*4*Sn,Phosphor,1.6f);
            Stroke(Sign,0,Sign*3,0,Amber,2);
            for(int J=0;J<9;J++) Stroke(Sign*8,J-4,Sign*(J%4==0?7:7.6),J-4,Dim);
        }
        Label(FString::Printf(TEXT("%03d"),Wrap(FMath::RoundToInt(Heading))),0,-7.3f,.94f,White);
        if(!Jet->FreeLook){
            const float Mid=H*.42f;
            // Collimated pitch marks, sparse enough to keep terrain visible.
            for(int J=-3;J<=3;J++){
                const float PitchDeg=FMath::RadiansToDegrees(std::asin(std::sin(F.Pitch)));
                const int Mark=FMath::RoundToInt(PitchDeg/5)*5+J*5;
                const float Off=(PitchDeg-Mark)*7.f;
                if(std::abs(Off)>90 || std::abs(Mark)>90) continue;
                for(float Sign:{-1.f,1.f}){
                    const float X=CX+(Sn*Off+Sign*C*60)*S,Y=Mid+(C*Off-Sign*Sn*60)*S;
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
            Caption(FString::Printf(TEXT("%.0f km/h"),std::hypot(F.Speed,F.Climb)*3.6),CX-198*S,Mid-11*S,1.17f,Phosphor,true);
            Caption(FString::Printf(TEXT("%.0f m"),Altitude),CX+198*S,Mid-11*S,1.17f,Phosphor,true);
            Caption(FString::Printf(TEXT("%+.1f G"),F.Load),CX-198*S,Mid+10*S,.94f,Phosphor,true);
            Caption(FString::Printf(TEXT("%+.1f m/s"),F.Climb),CX+198*S,Mid+10*S,.94f,Phosphor,true);
        }
    }else{
    // Heading in the simulation's coordinate system. Amber points to runway centre.
    DrawRect(Ink,CX-178*S,18*S,356*S,51*S);
    const int First=FMath::FloorToInt(Heading/5.);
    for(int K=First-8;K<=First+8;++K){
        const float Offset=float(K*5-Heading)*4.2f;
        if(FMath::Abs(Offset)>161) continue;
        const bool Major=K%2==0;
        DrawRect(Soft,CX+Offset*S,23*S,1.3f*S,(Major?10:5)*S);
        if(Major && FMath::Abs(Offset)>34)
            Caption(FString::Printf(TEXT("%03d"),Wrap(K*5)),CX+Offset*S,36*S,.92f,Soft,true);
    }
    DrawRect({.017f,.105f,.105f,1},CX-23*S,20*S,46*S,32*S);
    Caption(FString::Printf(TEXT("%03d"),Wrap(FMath::RoundToInt(Heading))),CX,24*S,1.46f,Mint,true);
    if(Distance>20){
        const float Marker=CX+float(std::clamp(Delta*4.2,-166.,166.))*S;
        for(float Sign:{-1.f,1.f})
            DrawLine(Marker,54*S,Marker+Sign*6*S,61*S,Amber,2.4f*S);
    }
    Panel(22*S,20*S,196,48);
    Caption(TEXT("SF-22   /   GHOST"),34*S,25*S,1.22f,White);
    Caption(FString::Printf(TEXT("MAUS  %.0f %%     %+.1f G"),Jet->Sensitivity*100,F.Load),34*S,47*S,.95f,Soft);
    Panel(W-218*S,20*S,196,48);
    Caption(FString::Printf(TEXT("BAHN    %.1f km"),Distance/1000),W-205*S,25*S,1.22f,White);
    FString Turn=Distance<20?TEXT("BAHNMITTE"):FMath::Abs(Delta)<3.?TEXT("GERADEAUS"):
        FString::Printf(TEXT("%s   %.0f Grad"),Delta<0?TEXT("LINKS"):TEXT("RECHTS"),FMath::Abs(Delta));
    Caption(Turn,W-205*S,47*S,.95f,Amber);

    const auto& Gear=Jet->Wheels;
    const bool InTransit=Gear.Extension>.00001 && Gear.Extension<.99999;
    if(InTransit || Gear.Manual || Gear.Down){
        const TCHAR* State=InTransit?(Gear.Down?TEXT("FÄHRT AUS"):TEXT("FÄHRT EIN")):(Gear.Down?TEXT("UNTEN"):TEXT("OBEN"));
        DrawRect(Ink,22*S,71*S,196*S,24*S);
        Caption(FString::Printf(TEXT("G   FAHRWERK   %s"),State),34*S,75*S,.96f,InTransit?Amber:Mint);
    }
    const float Y=H*.395f-40*S;
    auto Gauge=[&](float X,const TCHAR* Unit,double Value,const FString& Detail,FLinearColor Tint){
        Panel(X,Y,130,86);
        Caption(Unit,X+12*S,Y+7*S,1.f,Soft);
        Caption(FString::Printf(TEXT("%.0f"),Value),X+11*S,Y+24*S,2.38f,Tint);
        Caption(Detail,X+12*S,Y+63*S,1.04f,White);
    };
    Gauge(22*S,TEXT("km/h"),std::hypot(F.Speed,F.Climb)*3.6,FString::Printf(TEXT("SCHUB  %.0f %%"),Jet->Power*100),F.Stall?Amber:Mint);
    Gauge(W-152*S,TEXT("m AGL"),Altitude,FString::Printf(TEXT("%+.1f m/s"),F.Climb),Low?Amber:Mint);
    DrawRect(Ink,22*S,Y+89*S,130*S,5*S);
    DrawRect(F.Boost>.12?Amber:Mint,22*S,Y+89*S,130*S*float(Jet->Power),5*S);
    if(F.Boost>.12){
        DrawRect(Ink,22*S,Y+97*S,130*S,24*S);
        Caption(TEXT("NACHBRENNER"),87*S,Y+101*S,.98f,Amber,true);
    }
    }
    if(F.Stall || Edge<1800 || Jet->Failed || Low){
        const FString Message=Jet->Failed?TEXT("R  /  NEUSTART"):F.Stall?TEXT("STALL  /  NASE SENKEN"):
            Low?TEXT("BODEN  /  HOCHZIEHEN"):TEXT("KARTENRAND  /  UMKEHREN");
        DrawRect({.29f,.014f,.008f,.91f},CX-150*S,82*S,300*S,34*S);
        Caption(Message,CX,89*S,1.19f,White,true);
    }
    if(Jet->FreeLook) return;
    if(Jet->IsLocallyControlled() && PlayerOwner && PlayerOwner->IsInputKeyDown(EKeys::L))
        Caption(TEXT("LOOP   /   NICKRATE"),CX,H*.105f,1.1f,Amber,true);
    // Anchor above the canopy. Dark stroke keeps the arrow visible on bright sky.
    const FVector2D Origin(W*.5,H*(Jet->Cockpit?.42:.395));
    const double Radius=FMath::Min(W,H)*.205;
    const FVector2D Offset(Jet->Mouse.Right,-Jet->Mouse.Up);
    const auto Line=[this,S](FVector2D A,FVector2D B,FLinearColor Tint,float Width){
        DrawLine(A.X,A.Y,B.X,B.Y,{.002f,.01f,.018f,.78f},(Width+2)*S);
        DrawLine(A.X,A.Y,B.X,B.Y,Tint,Width*S);
    };
    const FLinearColor Guide(.49f,.95f,.89f,.7f);
    const FLinearColor Arrow(.12f,1.f,.78f);
    for(int32 N=0;N<32;N++){
        const double A=N*UE_DOUBLE_PI/16.;
        const double B=(N+1)*UE_DOUBLE_PI/16.;
        const FVector2D D(FMath::Cos(A),FMath::Sin(A));
        const FVector2D Next(FMath::Cos(B),FMath::Sin(B));
        Line(Origin+D*8.,Origin+Next*8.,Guide,1.3f);
        if(N%8==0) Line(Origin+D*(Radius-4.),Origin+D*(Radius+3.),Guide,1.4f);
    }
    for(double Sign:{-1.,1.})
        Line(Origin+FVector2D(12*Sign,0),Origin+FVector2D(25*Sign,0),Guide,1.7f);
    if(Jet->Mouse.Pitch()!=0 || Jet->Mouse.Roll()!=0){
        const FVector2D Direction=Offset.GetSafeNormal();
        const FVector2D Side(-Direction.Y,Direction.X);
        const FVector2D Tip=Origin+Direction*(16.+(Radius-16.)*Offset.Size());
        Line(Origin+Direction*8.,Tip,Arrow,2.4f);
        for(double Sign:{-1.,1.})
            Line(Tip,Tip-Direction*12.+Side*(7.*Sign),Arrow,3.f);
    }else{
        DrawRect(Mint,Origin.X-2,Origin.Y-2,4,4);
    }

    FString Hint=Jet->Failed?TEXT("Flug beendet    /    R zum Neustart"):
        Jet->Landed?TEXT("Landung geschafft    /    R zum Neustart"):
        !F.Grounded?TEXT("Maus zum Steuern    /    Leertaste zum Zentrieren"):
        Jet->HasFlown?TEXT("B bis zum Stillstand halten"):
        F.Speed>74?TEXT("Zum Abheben die Maus nach oben bewegen"):TEXT("W bis 100 % halten    /    Ab 270 km/h Maus nach oben");
    if(Jet->Cockpit){
        if(F.Grounded || Jet->Failed){
            DrawRect(Ink,CX-245*S,H*.60f,490*S,28*S);
            Caption(Hint,CX,H*.60f+5*S,1.05f,Mint,true);
        }
        return;
    }
    DrawRect(Ink,CX-316*S,H-75*S,632*S,56*S);
    Caption(Hint,CX,H-69*S,1.22f,Mint,true);
    Caption(TEXT("W/S  Schub     Shift  Nachbrenner     C  Cockpit     RMB  Blick    L  Looping    B  Bremse    R  Neustart"),CX,H-43*S,1.f,White,true);
}
