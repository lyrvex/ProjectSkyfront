#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "FlightState.h"
#include "LandingGear.h"
#include "LandingPractice.h"
#include "MouseStick.h"
#include "ProceduralMeshComponent.h"
#include "JetSystems.h"
#include "WeatherModel.h"
#include "Operations.h"
#include "RiverFlights.h"
#include "Sortie.h"
#include "DeckOps.h"
#include "InputCoreTypes.h"
#include "SkyJet.generated.h"

UCLASS()
class ASkyJet : public APawn
{
    GENERATED_BODY()
public:
    ASkyJet();
    UPROPERTY() TObjectPtr<class UTexture2D> Theater;
    UPROPERTY() TObjectPtr<class UTexture2D> RadarOverlay;
    void UpdateRadar();
    int RadarMode=-1,RadarRow=0,LastCloudSteps=-1;
    double NextSweep=0.;
    TArray<SkyfrontSim::WX::Pixel> RadarPixels;
    SkyfrontSim::Conditions RadarScan;
    Ops::World Battle;
    RiverOps::Network Network;
    RiverOps::RiverFlights Regional;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> RiverTraffic;
    void DrawRiverTraffic();
    Naval::Deck Carrier;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> TerrainTiles;
    UPROPERTY() TObjectPtr<class UMaterialInterface> GroundMaterial;
    TArray<FVector> TerrainSamples,TerrainNormals;
    TArray<int> TerrainLevels;
    void StreamGround(bool Initial);
    SkyfrontSim::Loadout BeforeHangar;
    bool DeploymentReady() const;
    void PrepareNetwork();
    void UpdateNetwork(double Dt);
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> RiverModels;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Installations;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Remnants;
    TArray<int> InstallationId;
    TArray<bool> Rotating;
    double GroundService=0.;
    bool Served=true,ShowRoutes=false,RegionMap=false;
    int OpsFrame=0;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Traffic;
    UPROPERTY() TArray<TObjectPtr<class UStaticMeshComponent>> Interceptors;
    void PrepareTraffic();
    void UpdateTraffic(double Dt,APlayerController* PC);
    enum class EHitKind { None, Hangar, Tower, Tree, Ground, Water, Boundary, Building };
    struct FObstacle { FBox Bounds; EHitKind Kind; int Facility=-1; };
    TMap<FIntPoint,TArray<FObstacle>> Obstacles;
    void RegisterObstacle(FVector Centre,FVector HalfSize,EHitKind Kind,int Facility=-1);
    EHitKind SweepJet(FVector From,FVector To,FQuat Pose,FVector* Contact=nullptr) const;
    struct FSavedSkin { UProceduralMeshComponent* Mesh; int Index; FProcMeshSection Original; };
    TArray<FSavedSkin> SavedSkin;
    double SpanLeft[2]={6.85,6.85};
    bool LostFin[2]={}, LostTail[2]={};
    int LooseStart=0;
    bool Damaged=false;
    SkyfrontSim::JetSystems Systems;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Nozzles;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Flames;
    void RepairJet();
    bool Strike(FVector Local,EHitKind Kind,FQuat Pose);
    void CutPart(int Side,int Region,double Limit,FQuat Pose);
    void ClearShards();
    void AnimateImpact(double Dt);
    void ResetImpact();
    void FlyCamera(APlayerController* PC,double Dt);
    bool CameraKeysReady=false;
    EHitKind HitKind=EHitKind::None;
    bool Wrecked=false, ImpactTest=false;
    int ImpactFrame=0;
    double CrashAge=0., ImpactFloor=0., ImpactYaw=0.;
    FVector ImpactOrigin=FVector::ZeroVector, TestTree=FVector::ZeroVector;
    FQuat ImpactRotation=FQuat::Identity;
    struct FShard {
        FVector Offset, Position, Velocity, Spin;
        FQuat Rotation;
        TArray<FVector> Hull;
        double Radius=0;
        bool Settled=false;
    };
    TArray<FShard> Shards;
    TArray<FBox> Walls;
    FVector WreckFocus, CrashVelocity;
    void PrepareWreck();
    void StartBreakup();
    void MoveDebris(double Seconds);
    UPROPERTY() TObjectPtr<class UMaterialInstanceDynamic> Burn;
    UPROPERTY() TObjectPtr<class UMaterialInterface> PuffMaterial;
    UPROPERTY() TArray<class UProceduralMeshComponent*> Smoke;
    UPROPERTY() TArray<class UProceduralMeshComponent*> Fragments;
    UPROPERTY() TObjectPtr<class UPointLightComponent> Flash;
    enum ScreenState { Intro, Start, Flying, Paused };
    ScreenState Screen=Intro;
    bool Help=false, MenuInitialized=false, RestartFromMenu=false;
    float MenuTime=0, LastX=-1, LastY=-1;
    int Selection=0, MenuFrame=0;
    bool OptionsOpen=false, WeatherOpen=false;
    SkyfrontSim::Conditions Weather;
    UPROPERTY() TObjectPtr<class UDirectionalLightComponent> Daylight;
    UPROPERTY() TObjectPtr<class USkyLightComponent> SkylightFill;
    UPROPERTY() TObjectPtr<class UExponentialHeightFogComponent> WeatherFog;
    UPROPERTY() TObjectPtr<class UVolumetricCloudComponent> WeatherCloud;
    UPROPERTY() TArray<TObjectPtr<class UPointLightComponent>> PositionLights;
    UPROPERTY() TObjectPtr<class USpotLightComponent> LandingBeam;
    int WeatherFrame=0, LastSky=-1;
    double LastClock=-1., LastFlash=-1.;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> WeatherFX;
    UPROPERTY() TObjectPtr<UMaterialInstanceDynamic> WetSurface;
    void PlaceWeather();
    void UpdateWeather(double Dt);
    void WeatherTrial();
    void WeatherSettings(bool Save);
    TArray<FIntPoint> DisplayModes;
    int SettingsTab=0;
    int Listening=-1;
    FKey Controls[16]={EKeys::W,EKeys::S,EKeys::A,EKeys::D,EKeys::Q,EKeys::E,EKeys::B,EKeys::G,
        EKeys::C,EKeys::H,EKeys::F,EKeys::T,EKeys::X,EKeys::Z,EKeys::M,EKeys::V};
    int Detail[6]={2,2,2,1,1,0};
    void LoadoutSlot(bool Write);
    bool UseHotas=false;
    double StickGain=1.,LastLoad=0.;
    int LastGEffect=-1;
    int Extra[12]={0,0,2,100,100,100,0,0,0,0,1,1};
    int Options[6]={65,55,85,100,100,1};
    SkyfrontSim::FlightMode ActiveMode=SkyfrontSim::FlightMode::Free;
    SkyfrontSim::FlightMode SelectedMode=SkyfrontSim::FlightMode::Free;
    SkyfrontSim::Touchdown LastLanding;
    int DragSetting=-1;
    bool MenuOrbit=false;
    float MenuYaw=0, MenuHeight=235, MenuFov=54;
    static int MinSetting(int I){return I==3?30:I==4?60:0;}
    int MaxSetting(int I) const {return I==5?DisplayModes.Num()-1:(I==3 || I==4)?200:100;}
    void Settings(bool Save);
    TSharedPtr<struct FSkyAudioState,ESPMode::ThreadSafe> AudioState;
    UPROPERTY() TObjectPtr<class UAudioComponent> AudioPlayer;
    SkyfrontSim::Loadout Sortie;
    bool Hangar=false,BaseChart=false;
    const TCHAR* BaseBlock(int Id) const;
    bool GlassDeck=false, WX=false;
    UPROPERTY() TArray<TObjectPtr<UProceduralMeshComponent>> Stores;
    int Flares=30,ChaffLeft=0;
    double ReserveFuel=0.,ChaffTimer=0.;
    int SelectedRail=0;
    double FlareTime=0;
    struct FShot {
        FVector Position=FVector::ZeroVector, Direction=FVector::ForwardVector;
        double Life=0., Speed=0.;
        int Target=0;
        bool Tracer=false;
        double FirstStep=-1.;
    };
    struct FArmament {
        static constexpr int Stations=6, Slots=Stations+160;
        FShot Shots[Slots];
        bool Mounted[Stations]={true,true,true,true,true,true};
        static constexpr int Trails=24;
        FVector Wake[Stations][Trails]{};
        int Samples[Stations]={};
        double SampleAge[Stations][Trails]={};
        bool Firing=false;
        double CloudLoss=0.,Clutter=0.;
        double BurstLength=0., Fade[Stations]={};
        int Ammo=240, Rockets=Stations, Hits=0, Serial=0, Next=Stations;
        int Salvo[6]={};
        bool Active=false, TriggerReady=false;
        FVector Target=FVector::ZeroVector, Course=FVector::ForwardVector, Contact=FVector::ZeroVector;
        double Lock=0., GunDelay=0., LaunchDelay=0., Burst=0., Flash=-1., Feedback=0.;
        bool Kill=false;
    } Arms;
    UPROPERTY() TArray<TObjectPtr<class UStaticMeshComponent>> WeaponParts;
    UPROPERTY() TObjectPtr<class UPointLightComponent> GunLight;
    UPROPERTY() TObjectPtr<class UPointLightComponent> IgnitionLight;
    double IgnitionTime=0.;
    int WeaponFrame=0, WeaponCues=0;
    void PrepareWeapons();
    void ResetWeapons();
    void WeaponTrial();
    bool ShotBlocked(FVector A,FVector B,FVector& At,int Ignore=-1,int* SiteHit=nullptr) const;
    void UpdateWeapons(double Dt,bool Gun,bool Launch,bool Target);
    void StartAudio();
    void UpdateAudio();
    void EndPlay(const EEndPlayReason::Type Reason) override;
    bool HandleMenu(APlayerController* PC,float Dt);
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;
    SkyfrontSim::FlightState Flight;
    SkyfrontSim::DampedStick Mouse;
    double Power=0, Bank=0, Heading=0, East=0, North=0, Accumulator=0;
    double BankVelocity=0, CameraHeading=0, CameraBank=0;
    FQuat FollowAttitude=FQuat::Identity;
    bool Cockpit=false;
    int VisorMode=0, VisorGain=8;
    UPROPERTY() TObjectPtr<class UProceduralMeshComponent> Interior;
    double LookYaw=0, LookPitch=0, OrbitZoom=1;
    bool FreeLook=false;
    UPROPERTY() TObjectPtr<USceneComponent> ControlColumn;
    UPROPERTY() TObjectPtr<USceneComponent> ThrottleLever;
    UPROPERTY() TObjectPtr<class UPointLightComponent> PanelLight;
    void AnimateControls(double RollCommand);
    void SetCockpit(bool Enabled);
    void BuildCockpit(UMaterialInterface* Base);
    double Ground=0, Sensitivity=1;
    int32 VisualFrame=0;
    UPROPERTY() TObjectPtr<class UMaterialInstanceDynamic> Exhaust;
    UPROPERTY() TObjectPtr<class UMaterialInstanceDynamic> Vapour;
    double Mist=0, LookBlend=0;
    SkyfrontSim::LandingGear Wheels;
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Legs;
    void PoseGear(double Extension);
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Stabilators;
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Ailerons;
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Slats;
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Flaps;
    UPROPERTY() TArray<TObjectPtr<class UProceduralMeshComponent>> Rudders;
    double FlapAngle=18., RudderAngle=0.;
    void PoseLandingSurfaces(double Dt,double Speed,double Pedal);
    double TrimAngle=0., Differential=0., AileronAngle=0., DroopAngle=0.;
    int32 RunwayCheck=-1, TestTicks=0; bool HasFlown=false, Failed=false, Landed=false;
    UPROPERTY() TObjectPtr<class UCameraComponent> View;
    UPROPERTY() TObjectPtr<class UProceduralMeshComponent> Body;
};

UCLASS()
class ASkyMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASkyMode();
};

UCLASS()
class ASkyHUD : public AHUD
{
    GENERATED_BODY()
public:

    bool DrawOperations(const ASkyJet& J);
    void DrawWeapons(const ASkyJet& J);
    void DrawMenu(const ASkyJet& J);
    void DrawHUD() override;
};
