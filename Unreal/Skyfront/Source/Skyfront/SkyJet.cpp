#include "SkyJet.h"
#include "Assist.h"
#include "Archipelago.h"
#include "Components/SkyLightComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "UnrealClient.h"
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
}

void ASkyJet::BeginPlay()
{
    Super::BeginPlay();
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
    auto Part=[&](float R,float G,float B){
        N.Init(FVector::ZeroVector,V.Num());
        for(int32 J=0;J<I.Num();J+=3){
            FVector Face=FVector::CrossProduct(V[I[J+2]]-V[I[J]],V[I[J+1]]-V[I[J]]).GetSafeNormal();
            for(int K=0;K<3;++K) N[I[J+K]]+=Face;
        }
        for(auto& Normal:N) Normal.Normalize();
        Body->CreateMeshSection(Index,V,I,N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        Body->SetMaterial(Index++,Paint({R,G,B}));
    };
#include "Ghost.inl"
    UWorld* World=GetWorld();
    auto* Sun=World->SpawnActor<ADirectionalLight>(FVector(0,0,5000),FRotator(-19,112,0));
    auto* Light=CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
    Light->SetMobility(EComponentMobility::Movable);
    Light->SetAtmosphereSunLight(true);
        Light->SetIntensity(7.f);
    Light->SetLightColor(FLinearColor(1.f,.805f,.614f));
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
    };
    auto* White=Paint({.92f,.92f,.86f});
    auto* Road=Paint({.055f,.065f,.08f});

    auto* Orange=Paint({.95f,.25f,.025f});
    // Build the island once. Split by surface so the unmodified engine material
    // can colour beaches, grass and ridges without a separate asset import.
    auto* Land=NewObject<UProceduralMeshComponent>(Field);
    Land->SetupAttachment(Root);
    Land->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Land->SetCastShadow(false);
    Land->RegisterComponent();
    struct FBand { TArray<FVector> P,Normals; TArray<int32> Indices; };
    FBand Bands[6];
    const FLinearColor Tints[]={{.46f,.365f,.21f},{.104f,.168f,.067f},
        {.058f,.105f,.052f},{.12f,.135f,.108f},{.192f,.19f,.17f},{.77f,.82f,.86f}};
    auto Triangle=[&](FVector A,FVector B,FVector C){
        const double Z=(A.Z+B.Z+C.Z)/3.;
        if(FMath::Max3(A.Z,B.Z,C.Z)<SkyfrontSim::Sea) return;
        const FVector Normal=FVector::CrossProduct(C-A,B-A).GetSafeNormal();
        const int Band=Z<-13?0:Z>690?5:Normal.Z<.78?4:Z>310?3:Z>55?2:1;
        auto& Group=Bands[Band];
        int32 Start=Group.P.Num();
        for(auto Pt:{A,B,C}){
            Group.P.Add(Pt*100.);
            Group.Normals.Add(Normal);
            Group.Indices.Add(Start++);
        }
    };
    constexpr int Extent=SkyfrontSim::Half;
    constexpr int Spacing=SkyfrontSim::Cell;
    for(int X=1200-Extent;X<1200+Extent;X+=Spacing){
        for(int Y=-Extent;Y<Extent;Y+=Spacing){
            auto Point=[](double A,double B){return FVector(A,B,SkyfrontSim::Elevation(A,B));};
            const auto A=Point(X,Y),B=Point(X+Spacing,Y),C=Point(X,Y+Spacing),D=Point(X+Spacing,Y+Spacing);
            Triangle(A,C,B);
            Triangle(D,B,C);
        }
    }
    for(int K=0;K<6;K++){
        auto& Band=Bands[K];
        if(Band.P.IsEmpty()) continue;
        Land->CreateMeshSection(K,Band.P,Band.Indices,Band.Normals,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        Land->SetMaterial(K,Paint(Tints[K]));
    }
    Box({1200,0,SkyfrontSim::Sea-1},{80000,80000,2},Paint({.012f,.106f,.18f}));
    auto* Haze=NewObject<UExponentialHeightFogComponent>(Field);
    Haze->SetupAttachment(Root);
    Haze->RegisterComponent();
    Haze->SetFogDensity(.009f);
    Haze->SetStartDistance(20000.f);
    auto* PineMesh=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cone.Cone"));
    FRandomStream Rand(914);
    for(int Shade=0;Shade<2;Shade++){
        auto* Forest=NewObject<UInstancedStaticMeshComponent>(Field);
        Forest->SetupAttachment(Root);
        Forest->SetStaticMesh(PineMesh);
        Forest->SetMaterial(0,Paint(Shade?FLinearColor(.025f,.075f,.045f):FLinearColor(.047f,.102f,.06f)));
        Forest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Forest->SetCastShadow(false);
        Forest->SetCullDistances(180000,260000);
        TArray<FTransform> Instances;
        for(int Grove=0;Grove<260;Grove++){
            const double GX=Rand.FRandRange(-4000,6800),GY=Rand.FRandRange(-3300,3300);
            for(int T=0;T<44;T++){
                const double X=GX+Rand.FRandRange(-180,180),Y=GY+Rand.FRandRange(-130,130);
                if(std::abs(Y)<240) continue;
                const double Z=SkyfrontSim::GroundAt(X,Y);
                if(Z<-6 || Z>270) continue;
                double Tree=Rand.FRandRange(10,24);
                Instances.Emplace(FQuat::Identity,FVector(X,Y,Z+Tree*.42)*100,FVector(Tree*.48,Tree*.48,Tree));
            }
        }
        Forest->AddInstances(Instances,false,false,false);
        Forest->RegisterComponent();
    }
    auto* Apron=Paint({.14f,.155f,.165f});
    Box({380,138,-.04},{700,152,.12},Apron);
    Box({1190,77,-.04},{2340,24,.12},Apron);
    for(double X:{50.,650.,2330.}) Box({X,47,-.04},{24,44,.12},Apron);
    Box({1190,77,.04},{2320,.35,.025},Orange);

    Box({1200,0,-.05},{2500,60,.1},Road);
    for(int X=35;X<2390;X+=55) Box({double(X),0,.015},{25,.7,.03},White);
    for(double Side:{-1.,1.}){
        Box({1200,Side*29,.015},{2500,.5,.03},White);
        for(int K=0;K<6;K++)
            for(double X:{-25.,2425.}) Box({X,Side*(3+K*4),.02},{32,2,.04},White);
        for(int K=0;K<=10;K++) Box({-50.+K*250,Side*34,1},{1,1,2},Orange);

    }
    for(int K=0;K<6;K++){
        const double X=200.+K*90;
        Box({X,160,7},{60,45,14},Apron);
        Box({X,160,14.4},{62,47,1},White);
        Box({X,137.4,5.9},{48,.4,11.8},Road);
        Box({X,137.1,11.5},{48,.35,.6},Orange);
    }
    Box({100,140,15},{10,10,30},Road);
    Box({100,140,31},{18,18,5},Orange);
    SetActorLocation({0,0,160});
    UE_LOG(LogTemp,Display,TEXT("SKYFRONT READY: %d mesh sections"),Index);
}

void ASkyJet::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* PC=Cast<APlayerController>(GetController());
    if(!PC) return;
    if(PC->WasInputKeyJustPressed(EKeys::R)){
        Flight={};
        BankVelocity=CameraHeading=CameraBank=Ground=0;
        CameraPitch=-10;
        Power=Bank=Heading=East=North=Accumulator=0;
        HasFlown=Failed=Landed=false;
    }
    auto Key=[PC](FKey K){return PC->IsInputKeyDown(K)?1.:0.;};
    const bool Testing=FParse::Param(FCommandLine::Get(),TEXT("SkyTest"));
    if(PC->WasInputKeyJustPressed(EKeys::MouseScrollUp)) Sensitivity=std::min(2.,Sensitivity+.1);
    if(PC->WasInputKeyJustPressed(EKeys::MouseScrollDown)) Sensitivity=std::max(.3,Sensitivity-.1);
    const bool Center=PC->IsInputKeyDown(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton) ||
        PC->WasInputKeyJustPressed(EKeys::R);
    if(!Testing && !Failed && PC->PlayerInput){
        if(Center) Mouse.Center();
        else Mouse.Move(Sensitivity*PC->PlayerInput->GetRawKeyValue(EKeys::MouseX),
                        Sensitivity*PC->PlayerInput->GetRawKeyValue(EKeys::MouseY));
    }
    const double KeyboardRoll=Key(EKeys::D)-Key(EKeys::A);
    const double RollInput=KeyboardRoll!=0 ? KeyboardRoll : Mouse.Roll();

    bool Brake=Key(EKeys::B)>0;
    constexpr double Step=1./120;
    Accumulator+=FMath::Min(Dt,.15f);
    while(Accumulator>=Step && !Failed){
        Accumulator-=Step;
        Power=Brake?0:std::clamp(Power+Step*.4*(Key(EKeys::W)-Key(EKeys::S)),0.,1.);
        const double Roll=Flight.Grounded?0.:62.*RollInput;
        BankVelocity+=Step*(28.*(Roll-Bank)-9.8*BankVelocity);
        Bank+=Step*BankVelocity;
        const double Rad=FMath::DegreesToRadians(Bank);
        const bool OnRunway=East>=-50 && East<=2450 && std::abs(North)<30;
        Ground=OnRunway?0.:SkyfrontSim::GroundAt(East,North);
        const bool Burner=!Testing && (Key(EKeys::LeftShift)||Key(EKeys::RightShift));
        bool WasAirborne=!Flight.Grounded;
        if (Testing) {
            const int32 T=TestTicks++;
            Power=T<1540?std::min(1.,T/300.):0.;
            if(T<1540 && Flight.Speed>75 && Mouse.Up==0) Mouse.Move(0,180);
            if(T==1540) Mouse.Center();
            if(T==1640) Mouse.Move(0,-180);
            Brake=HasFlown && Flight.Grounded;
        }
        const double Stick=SkyfrontSim::AssistedStick(Flight,Mouse.Pitch(),Power,Rad,Ground);
        Flight.Step(Step,Power,Stick,Brake,Rad,Burner,Ground);
        const double Rudder=(Key(EKeys::E)-Key(EKeys::Q))*(Flight.Grounded?.24:.045);
        Heading+=Step*(Flight.TurnRate+Rudder*std::min(1.,Flight.Speed/10));
        East+=std::cos(Heading)*Flight.Speed*Step;
        North+=std::sin(Heading)*Flight.Speed*Step;
        const bool OnStrip=East>=-50 && East<=2450 && std::abs(North)<30;
        if(!Flight.Grounded){ HasFlown=true; Landed=false; }
        if(Flight.Grounded && (!OnStrip || (WasAirborne && (Flight.TouchdownRate>6 || std::abs(Bank)>18)))) Failed=true;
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
    // Keep the 8 m tail and 6.7 m half-span clear until the gear is modelled.
    const double BankLimit=FMath::RadiansToDegrees(std::asin(std::min(1.,(.7+Flight.Height-Ground)/6.7)));
    const double VisibleBank=std::clamp(Bank,-BankLimit,BankLimit);
    const double TailRoom=.78+Flight.Height-Ground-1.6*std::abs(std::sin(FMath::DegreesToRadians(VisibleBank)));
    const double PitchLimit=std::asin(std::clamp(TailRoom/8.1,0.,1.));
    const double VisiblePitch=std::clamp(Flight.Pitch,-PitchLimit,PitchLimit);
    SetActorLocationAndRotation(P,FRotator(FMath::RadiansToDegrees(VisiblePitch),Yaw,VisibleBank));
    const double Ease=1.-std::exp(-6.*Dt);
    CameraHeading+=(Yaw-CameraHeading)*Ease;
    CameraPitch+=(-10.+std::clamp(FMath::RadiansToDegrees(Flight.Pitch)*.52,-12.,13.)-CameraPitch)*Ease;
    CameraBank+=(VisibleBank*.16-CameraBank)*Ease;
    const FRotator Cam(CameraPitch,CameraHeading,CameraBank);
    const double Pace=std::clamp(Flight.Speed/260.,0.,1.);
    View->SetFieldOfView(75.f+float(7*Pace+3*Flight.Boost));
    FVector Eye=P+Cam.RotateVector(FVector(-2550-310*Pace,0,205));
    Eye.Z=std::max(Eye.Z,300.+100.*SkyfrontSim::GroundAt(Eye.X/100,Eye.Y/100));
    View->SetWorldLocationAndRotation(Eye,Cam);
    // Opt-in comparison shots. Wall clock includes the frame cap and viewport cost.
    if(FParse::Param(FCommandLine::Get(),TEXT("SkyVisual"))){
        static int Frame=0;
        static double Start=0;
        ++Frame;
        if(Frame>330){
            const FVector Air(-145000,156000,96000);
            SetActorLocationAndRotation(Air,FRotator(3,-23,18));
            const FRotator Angle(-20,-8,3);
            View->SetWorldLocationAndRotation(Air+Angle.RotateVector(FVector(-2450,0,180)),Angle);
        }
        if(Frame==120 || Frame==450) Start=FPlatformTime::Seconds();
        if(Frame==300 || Frame==630){
            const FString Label=Frame==300?TEXT("Runway"):TEXT("Coast");
            UE_LOG(LogTemp,Display,TEXT("SKYVISUAL %s %.1f FPS"),*Label,180./(FPlatformTime::Seconds()-Start));
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/(Label+TEXT(".png"))),false,false);
        }
        if(Frame>=680) FPlatformMisc::RequestExit(false);
    }
}

void ASkyHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* Jet=Cast<ASkyJet>(GetOwningPawn());
    if(!Jet || !Canvas) return;
    auto& F=Jet->Flight;
    float W=Canvas->SizeX,H=Canvas->SizeY;
    FLinearColor Mint(.35f,1,.77f);
    DrawRect({.005f,.016f,.03f,.85f},18,18,460,95);
    DrawText(TEXT("SKYFRONT    /    SF-22    GHOST      /      0.2"),Mint,32,28,nullptr,1.25f);
    DrawText(FString::Printf(TEXT("%.0f km/h     %.0f m AGL     %+.1f m/s     %.0f %%"),F.Speed*3.6,F.Height-Jet->Ground,F.Climb,Jet->Power*100),FLinearColor::White,32,59,nullptr,1.35f);
    DrawText(FString::Printf(TEXT("Kurs %03d     %+.1f G     Maus %.0f %%     Bahn %.1f km"),(FMath::RoundToInt(FMath::RadiansToDegrees(Jet->Heading))%360+360)%360,F.Load,Jet->Sensitivity*100,std::hypot(Jet->East-1200,Jet->North)/1000),Mint,32,87);
    const double Edge=SkyfrontSim::Half-std::max(std::abs(Jet->East-1200),std::abs(Jet->North));
    if(F.Boost>.12) DrawText(TEXT("NACHBRENNER"),FLinearColor(1,.43f,.09f),W-190,42,nullptr,1.35f);
    if(F.Stall || Edge<1800 || Jet->Failed){
        const FString Message=Jet->Failed?TEXT("R  /  NEUSTART"):F.Stall?TEXT("STALL  /  NASE SENKEN"):TEXT("KARTENRAND  /  UMKEHREN");
        DrawRect({.28f,.02f,.01f,.9f},W-300,78,282,36);
        DrawText(Message,FLinearColor::White,W-285,86,nullptr,1.2f);
    }
    // Anchor above the canopy. Dark stroke keeps the arrow visible on bright sky.
    const FVector2D Origin(W*.5,H*.395);
    const double Radius=FMath::Min(W,H)*.205;
    const FVector2D Offset(Jet->Mouse.Right,-Jet->Mouse.Up);
    const auto Line=[this](FVector2D A,FVector2D B,FLinearColor Tint,float Width){
        DrawLine(A.X,A.Y,B.X,B.Y,{.002f,.01f,.018f,.78f},Width+2);
        DrawLine(A.X,A.Y,B.X,B.Y,Tint,Width);
    };
    const FLinearColor Guide(.49f,.95f,.89f,.7f);
    const FLinearColor Arrow(.12f,1.f,.78f);
    for(int32 N=0;N<32;N++){
        const double A=N*UE_DOUBLE_PI/16.;
        const double B=(N+1)*UE_DOUBLE_PI/16.;
        const FVector2D D(FMath::Cos(A),FMath::Sin(A));
        const FVector2D Next(FMath::Cos(B),FMath::Sin(B));
        Line(Origin+D*8.,Origin+Next*8.,Guide,1.3f);
        if(N%4==0) Line(Origin+D*(Radius-4.),Origin+D*(Radius+3.),Guide,1.4f);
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

    DrawRect({.005f,.016f,.03f,.85f},18,H-76,W-36,60);
    FString Hint=Jet->Failed?TEXT("Bodenkontakt, harte Landung oder Kartenrand  |  R Neustart"):
        Jet->Landed?TEXT("Landung geschafft!  |  R Neustart"):
        !F.Grounded?TEXT("Maus hoch / runter: steigen / sinken    |    Links / rechts: Kurve"):
        Jet->HasFlown?TEXT("B halten bis zum Stillstand"):
        F.Speed>74?TEXT("Maus nach oben schieben zum Abheben"):TEXT("W halten bis 100 %  |  Ab 270 km/h Maus nach oben");
    DrawText(Hint,Mint,32,H-67,nullptr,1.3f);
    DrawText(TEXT("W/S Schub    Shift bei Vollgas: Nachbrenner    Mausrad: Empfindlichkeit    Leertaste: Mitte    B Bremse    R Reset"),FLinearColor::White,32,H-40);
}


