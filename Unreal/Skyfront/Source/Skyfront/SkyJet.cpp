#include "SkyJet.h"
#include "Assist.h"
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
    auto* Sun=World->SpawnActor<ADirectionalLight>(FVector(0,0,5000),FRotator(-35,35,0));
    auto* Light=CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
    Light->SetMobility(EComponentMobility::Movable);
    Light->SetAtmosphereSunLight(true);
    Light->SetIntensity(8);
    auto* Field=World->SpawnActor<AActor>();
    auto* Root=NewObject<USceneComponent>(Field);
    Field->SetRootComponent(Root);
    Root->RegisterComponent();
    auto* Sky=NewObject<USkyAtmosphereComponent>(Field);
    Sky->SetupAttachment(Root);
    Sky->RegisterComponent();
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
    auto* Grass=Paint({.14f,.225f,.105f});
    auto* Orange=Paint({.95f,.25f,.025f});
    Box({1200,0,-1.1},{5000,5000,2},Grass);
    Box({1200,0,-.05},{2500,60,.1},Road);
    for(int X=35;X<2390;X+=55) Box({double(X),0,.015},{25,.7,.03},White);
    for(double Side:{-1.,1.}){
        Box({1200,Side*29,.015},{2500,.5,.03},White);
        for(int K=0;K<6;K++)
            for(double X:{-25.,2425.}) Box({X,Side*(3+K*4),.02},{32,2,.04},White);
        for(int K=0;K<=10;K++) Box({-50.+K*250,Side*34,1},{1,1,2},Orange);
        for(int K=0;K<15;K++) Box({K*300.-850,Side*(1250+K%4*180),-10},{320,380,100.+K%5*60},Grass);
    }
    for(int K=0;K<5;K++) Box({200.+K*90,160,7},{60,45,14},White);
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
        Power=Bank=Heading=East=North=Accumulator=0;
        HasFlown=Failed=Landed=false;
    }
    auto Key=[PC](FKey K){return PC->IsInputKeyDown(K)?1.:0.;};
    const bool Testing=FParse::Param(FCommandLine::Get(),TEXT("SkyTest"));
    const bool Center=PC->IsInputKeyDown(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::SpaceBar) ||
        PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton) ||
        PC->WasInputKeyJustPressed(EKeys::R);
    if(!Testing && !Failed && PC->PlayerInput){
        if(Center) Mouse.Center();
        else Mouse.Move(PC->PlayerInput->GetRawKeyValue(EKeys::MouseX),
                        PC->PlayerInput->GetRawKeyValue(EKeys::MouseY));
    }
    const double KeyboardRoll=Key(EKeys::D)-Key(EKeys::A);
    const double RollInput=KeyboardRoll!=0 ? KeyboardRoll : Mouse.Roll();

    bool Brake=Key(EKeys::B)>0;
    constexpr double Step=1./120;
    Accumulator+=FMath::Min(Dt,.15f);
    while(Accumulator>=Step && !Failed){
        Accumulator-=Step;
        Power=Brake?0:std::clamp(Power+Step*.4*(Key(EKeys::W)-Key(EKeys::S)),0.,1.);
        const double Roll=Flight.Grounded?0.:55.*RollInput;
        Bank+=(Roll-Bank)*Step*3;
        Heading+=Step*(9.81*std::tan(FMath::DegreesToRadians(Bank))/std::max(Flight.Speed,30.)
            +.24*(Key(EKeys::E)-Key(EKeys::Q))*std::min(1.,Flight.Speed/10));
        bool WasAirborne=!Flight.Grounded;
        if (Testing) {
            const int32 T=TestTicks++;
            Power=T<1540?std::min(1.,T/300.):0.;
            if(T<1540 && Flight.Speed>75 && Mouse.Up==0) Mouse.Move(0,180);
            if(T==1540) Mouse.Center();
            if(T==1640) Mouse.Move(0,-180);
            Brake=HasFlown && Flight.Grounded;
        }
        Flight.Step(Step,Power,SkyfrontSim::AssistedStick(Flight,Mouse.Pitch(),Power),Brake);
        East+=std::cos(Heading)*Flight.Speed*Step;
        North+=std::sin(Heading)*Flight.Speed*Step;
        const bool OnStrip=East>=-50 && East<=2450 && std::abs(North)<30;
        if(!Flight.Grounded){ HasFlown=true; Landed=false; }
        if(Flight.Grounded && (!OnStrip || (WasAirborne && (Flight.TouchdownRate>6 || std::abs(Bank)>18)))) Failed=true;
        if(Flight.Grounded && HasFlown && Flight.Speed<1 && !Failed) Landed=true;
        if(std::abs(East-1200)>2500 || std::abs(North)>2500) Failed=true;
    }
    if(TestTicks>0 && (Failed || Landed || TestTicks>=7200)){
        UE_LOG(LogTemp,Display,TEXT("SKYTEST landed=%d touchdown=%.2f distance=%.1f"),int32(Landed),Flight.TouchdownRate,East);
        FPlatformMisc::RequestExit(false);
    }
    const double Yaw=FMath::RadiansToDegrees(Heading);
    const FVector P(East*100,North*100,160+Flight.Height*100);
    // Keep the 8 m tail and 6.7 m half-span clear until the gear is modelled.
    const double BankLimit=FMath::RadiansToDegrees(std::asin(std::min(1.,(.7+Flight.Height)/6.7)));
    const double VisibleBank=std::clamp(Bank,-BankLimit,BankLimit);
    const double TailRoom=.78+Flight.Height-1.6*std::abs(std::sin(FMath::DegreesToRadians(VisibleBank)));
    const double PitchLimit=std::asin(std::clamp(TailRoom/8.1,0.,1.));
    const double VisiblePitch=std::clamp(Flight.Pitch,-PitchLimit,PitchLimit);
    SetActorLocationAndRotation(P,FRotator(FMath::RadiansToDegrees(VisiblePitch),Yaw,VisibleBank));
    const FRotator Cam(-10,Yaw,0);
    View->SetWorldLocationAndRotation(P+Cam.RotateVector(FVector(-2550,0,205)),Cam);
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
    DrawText(TEXT("SKYFRONT    /    SF-22    GHOST      +      01"),Mint,32,28,nullptr,1.25f);
    DrawText(FString::Printf(TEXT("%.0f km/h     %.0f m AGL     %+.1f m/s     %.0f %%"),F.Speed*3.6,F.Height,F.Climb,Jet->Power*100),FLinearColor::White,32,59,nullptr,1.35f);
    DrawText(FString::Printf(TEXT("Kurs %03d     Bahnmitte %+.0f m"),(FMath::RoundToInt(FMath::RadiansToDegrees(Jet->Heading))%360+360)%360,Jet->North),Mint,32,87);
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
    FString Hint=Jet->Failed?TEXT("Ausserhalb der Testflaeche oder harte Landung  |  R Neustart"):
        Jet->Landed?TEXT("Landung geschafft!  |  R Neustart"):
        !F.Grounded?TEXT("Maus hoch / runter: steigen / sinken    |    Links / rechts: Kurve"):
        Jet->HasFlown?TEXT("B halten bis zum Stillstand"):
        F.Speed>74?TEXT("Maus nach oben schieben zum Abheben"):TEXT("W halten bis 100 %  |  Ab 270 km/h Maus nach oben");
    DrawText(Hint,Mint,32,H-67,nullptr,1.3f);
    DrawText(TEXT("W/S Schub     Leertaste zentriert     A/D Rollen     Q/E Gieren     B Bremse     R Reset     Alt+F4 Ende"),FLinearColor::White,32,H-40);
}
