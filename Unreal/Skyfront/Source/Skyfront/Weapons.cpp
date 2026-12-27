#include "SkyJet.h"
#include "ReleaseTiming.h"
#include "FlightEffects.h"
#include "Archipelago.h"
#include "SkySound.h"
#include "FlightUI.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UnrealClient.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/PointLightComponent.h"
#if WITH_EDITOR
#include "ShaderCompiler.h"
#endif

namespace {
// Paired tip, outboard and middle rails in naval_fit.py. Alternate left/right.
constexpr int Rails=6, Scout=Rails+160, Throats=Scout+1, Muzzle=Throats+Rails;
constexpr int Sparks=Muzzle+1, Clouds=Sparks+14, Gas=Clouds+9, Trails=Gas+3;
constexpr int Jets=Trails+Rails*24, PartCount=Jets+14*Rails+9;
constexpr double LockTime=.55;
FVector Station(int I){
    const FVector Mounts[]={{-2.448,6.918,.149},{-1.927,5.263,-.413043},{-1.111,3.86,-.46346}};
    const FVector P=Mounts[I/2];
    return {P.X,I%2?P.Y:-P.Y,P.Z};
}
}

void ASkyJet::PrepareWeapons()
{
    static_assert(Scout==FArmament::Slots && Rails==FArmament::Stations && FArmament::Trails==24);
    auto* Skin=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Weapons/M_Weapons.M_Weapons"));
    auto* Dart=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/Dart.Dart"));
    auto* LightMesh=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/Flare.Flare"));
    auto* Drone=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/Scout.Scout"));
    auto* Card=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/VapourCard.VapourCard"));
    check(Skin && Dart && Drone && LightMesh && Card && PuffMaterial);
    GunLight=NewObject<UPointLightComponent>(this);
    GunLight->SetupAttachment(GetRootComponent());
    GunLight->SetRelativeLocation({872.,0.,99.});
    GunLight->SetLightColor(FLinearColor(1.f,.37f,.09f));
    GunLight->SetAttenuationRadius(345.f);
    GunLight->SetCastShadows(false);
    GunLight->SetVisibility(false);
    GunLight->RegisterComponent();
    IgnitionLight=NewObject<UPointLightComponent>(this);
    IgnitionLight->SetupAttachment(GetRootComponent());
    IgnitionLight->SetAbsolute(true,true,true);
    IgnitionLight->SetLightColor(FLinearColor(1.f,.56f,.21f));
    IgnitionLight->SetAttenuationRadius(530.f);
    IgnitionLight->SetCastShadows(false);
    IgnitionLight->SetVisibility(false);
    IgnitionLight->RegisterComponent();
    for(int I=0;I<PartCount;I++){
        auto* Part=NewObject<UStaticMeshComponent>(this);
        Part->SetupAttachment(GetRootComponent());
        Part->SetAbsolute(true,true,true);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetStaticMesh(I<Rails?Dart:I==Scout?Drone:I>=Clouds?Card:LightMesh);
        if(I>=Clouds){
            auto* Mat=Part->CreateDynamicMaterialInstance(0,PuffMaterial);
            Mat->SetScalarParameterValue(TEXT("Seed"),float(I)*.37f);
        } else Part->SetMaterial(0,Skin);
        Part->SetCastShadow(I<Rails || I==Scout);
        Part->SetVisibility(false);
        Part->RegisterComponent();
        WeaponParts.Add(Part);
    }
}

void ASkyJet::ResetWeapons()
{
    Arms=FArmament{};
    SelectedRail=0;ChaffTimer=0.;ChaffLeft=Sortie.Chaff;
    ReserveFuel=.16*Sortie.amount(SkyfrontSim::Loadout::Tank);
    for(auto& Mesh:Stores)Mesh->SetVisibility(false);
    for(int I=2;I<Rails;I++){
        if(Sortie.type(I)==SkyfrontSim::Loadout::Pod)Arms.Salvo[I]=7;
        if(Sortie.Loaded(I) && Sortie.type(I)==SkyfrontSim::Loadout::Tank)--Arms.Rockets;
    }
    for(int I=0;I<Rails;++I) if(!Sortie.Loaded(I)){
        Arms.Mounted[I]=false; --Arms.Rockets;
    }
    WeaponCues=0;
    GunLight->SetVisibility(false);
    IgnitionLight->SetVisibility(false);IgnitionTime=0.;
    for(auto& Part:WeaponParts) Part->SetVisibility(false);
}

// Segment sweep against the same metre grid used for flight collisions.
bool ASkyJet::ShotBlocked(FVector A,FVector B,FVector& At,int Ignore,int* SiteHit) const
{
    const FVector D=B-A;
    double First=2.;
    if(SiteHit)*SiteHit=-1;
    const int Steps=FMath::Max(1,FMath::CeilToInt(D.Size()/5.));
    for(int I=1;I<=Steps;I++){
        const double T=double(I)/Steps;
        const FVector P=A+D*T;
        if(P.Z<=SkyfrontSim::GroundAt(P.X,P.Y)){
            First=T;
            double Low=double(I-1)/Steps;
            for(int K=0;K<8;K++){
                const double Mid=(Low+First)*.5;
                const FVector Q=A+Mid*D;
                if(Q.Z<=SkyfrontSim::GroundAt(Q.X,Q.Y)) First=Mid; else Low=Mid;
            }
            break;
        }
    }
    const FBox Path(A.ComponentMin(B),A.ComponentMax(B));
    for(int X=FMath::FloorToInt(Path.Min.X/64.);X<=FMath::FloorToInt(Path.Max.X/64.);X++)
        for(int Y=FMath::FloorToInt(Path.Min.Y/64.);Y<=FMath::FloorToInt(Path.Max.Y/64.);Y++){
            const auto* Bucket=Obstacles.Find(FIntPoint(X,Y));
            if(!Bucket) continue;
            for(const auto& Ob:*Bucket){
                if(!Path.Intersect(Ob.Bounds)) continue;
                if(Ob.Facility>=0 && (Ob.Facility==Ignore || !Network.online(Ob.Facility)))continue;
                FVector Point,Normal;
                float T=0.f;
                if(Ob.Bounds.IsInsideOrOn(A) || FMath::LineExtentBoxIntersection(Ob.Bounds,A,B,FVector::ZeroVector,Point,Normal,T)){
                    if(T<First){
                        First=T;
                        if(SiteHit)*SiteHit=Ob.Facility;
                    }
                }
            }
        }
    if(First>1.) return false;
    At=A+D*First;
    return true;
}

void ASkyJet::UpdateWeapons(double Dt,bool Gun,bool Launch,bool Target)
{
    auto& A=Arms;
    const FVector Origin=GetActorLocation()*.01, Forward=GetActorForwardVector();
    const FQuat Pose=GetActorQuat();
    using KitType=SkyfrontSim::Loadout;
    const bool Ready=!Flight.Grounded && !Failed && !RegionMap && !Battle.map && !Battle.radio;
    for(auto& Mesh:Stores)Mesh->SetVisibility(false);
    auto ShowStore=[&](int I,FVector P,FQuat Q){
        if(I<2 || I>=6 || Sortie.type(I)==KitType::Air || Stores.Num()!=16)return false;
        auto* Model=Stores[(Sortie.type(I)-1)*4+I-2].Get();
        Model->SetWorldLocationAndRotation(P*100.,Q);Model->SetVisibility(true);
        WeaponParts[I]->SetVisibility(false);
        return true;
    };
    auto Show=[&](int I,FVector P,FQuat Q,FVector Scale){
        auto* Part=WeaponParts[I].Get();
        Part->SetWorldTransform(FTransform(Q,P*100.,Scale));
        Part->SetVisibility(true);
    };
    if(Screen==Start && Hangar){
        if(Sortie.Job==4 && Traffic.Num()==32){
            for(int Id:{30,31}){
                Traffic[Id]->SetWorldLocationAndRotation({0.,-8000.,160.},FRotator::ZeroRotator);
                Traffic[Id]->SetVisibility(true);
            }
        }
        for(int I=0;I<Rails;I++){
            WeaponParts[I]->SetVisibility(false);
            if(Sortie.Job==4 || !Sortie.Loaded(I))continue;
            const auto PreviewAt=Origin+Pose.RotateVector(Station(I));
            if(!ShowStore(I,PreviewAt,Pose))Show(I,PreviewAt,Pose,FVector(1.));
        }
        return;
    }
    bool Visible[PartCount]={};
    auto Puff=[&](int I,FVector P,double Size,double Age,double Heat,double Opacity){
        Visible[I]=true;
        auto* Mat=CastChecked<UMaterialInstanceDynamic>(WeaponParts[I]->GetMaterial(0));
        Mat->SetScalarParameterValue(TEXT("Age"),float(Age));
        Mat->SetScalarParameterValue(TEXT("Heat"),float(Heat));
        Mat->SetScalarParameterValue(TEXT("PuffAlpha"),float(Opacity));
        Show(I,P,(View->GetComponentLocation()*.01-P).Rotation().Quaternion(),FVector(Size));
    };
    for(int I=0;I<Rails;I++){
        if(A.Mounted[I] && SpanLeft[I%2]<(I<2?6.84:FMath::Abs(Station(I).Y)+.08)){
            A.Mounted[I]=false;
            if(Sortie.type(I)!=KitType::Tank)--A.Rockets;
            else ReserveFuel=FMath::Max(0.,ReserveFuel-.16);
        }
    }
    for(int K=0;K<Rails;K++){
        const int Pick=(SelectedRail+K)%Rails;
        if(A.Mounted[Pick] && Sortie.type(Pick)!=KitType::Tank){SelectedRail=Pick;break;}
    }
    // Overlapping hot gas fades from white at the nozzle into a turbulent fringe.
    auto Flame=[&](int Bank,FVector P,FVector Axis,double Length,double Phase){
        const int Layers=Bank<Rails?14:8;
        for(int J=0;J<Layers;J++){
            const double T=(J+.35)/Layers;
            if(Bank<Rails){
                const FlightEffects::FlameSlice Slice(T,Phase,J);
                Puff(Jets+Bank*14+J,P+Axis*(T*Length)+GetActorRightVector()*(Slice.side*Length),
                    Slice.radius*Length,Phase*3.+T,Slice.heat,Slice.opacity);
            }else{
                const double Ripple=FMath::Sin(Phase*82.+J*2.7);
                Puff(Jets+Bank*14+J,P+Axis*(T*Length),(.21+.12*T+.047*Ripple)*Length,Phase*3.+T,
                    1.46-.61*T+.082*Ripple,.97-.73*T*T);
            }
        }
    };
    A.LaunchDelay-=Dt;
    IgnitionTime=FMath::Max(0.,IgnitionTime-Dt);
    A.Burst-=Dt;
    A.Flash-=Dt;
    A.Feedback-=Dt;
    FVector Block;
    auto ResolveContact=[&](int Id,FVector& At){
        if(Id>=RiverOps::FirstTrack){
            if(!this->Regional.track(Id,Sortie.Team))return false;
            const auto& P=this->Regional.flights[Id-RiverOps::FirstTrack].p;
            At={P.x,P.y,P.z};
            return true;
        }
        if(Id<100 || Id>=RiverOps::SupportEnd)return false;
        if(Id>=133 || (Id<130 && (Id-100)%5<=2)){
            if(!Network.online(Id) || Network.owner(Id)==Sortie.Team)return false;
            const auto Facility=RiverOps::facility(Id);
            At={Facility.x,Facility.y,Facility.z};
            return true;
        }
        if(Id>=130){
            const int SpanId=Id-130;
            At={RiverOps::Crossing(SpanId),RiverOps::SpanCentre(SpanId),5.};
            return Network.intact[SpanId];
        }
        const int Depot=(Id-100)/5;
        auto& S=Network.stock[Depot];
        if(S.owner==Sortie.Team)return false;
        const auto& Site=RiverOps::Ports[Depot];
        switch((Id-100)%5){
            case 3:At={Network.lane(Depot),Network.trucks[Depot].y,2.};return Network.trucks[Depot].alive;
            default:At={Site.x,Site.y,.4};return S.runway>=72;
        }
    };
    if(Battle.enabled){
        if(Target && Ready){
            int Best=-1;double Score=-2;
            for(int K=0;K<Ops::Count+12;K++){
                if(!Battle.valid(K) || (K<Ops::Count?Battle.jets[K].side==0:K<Ops::Count+8))continue;
                auto P=Battle.pos(K);
                FVector D=FVector(P.x,P.y,P.z)-Origin;
                double Value=FVector::DotProduct(D.GetSafeNormal(),Forward)-D.Size()*.000021;
                if(D.Size()<6300 && Value>Score){Best=K;Score=Value;}
            }
            if(Sortie.type(SelectedRail)!=KitType::Air)for(int Id=100;Id<RiverOps::SupportEnd;Id++){
                FVector At;
                if(!ResolveContact(Id,At))continue;
                const auto D=At-Origin;
                const double Value=FVector::DotProduct(D.GetSafeNormal(),Forward)-D.Size()*.000021;
                if(D.Size()<6300 && Value>Score){Best=Id;Score=Value;}
            }
            if(Sortie.type(SelectedRail)==KitType::Air)for(int K=0;K<RiverOps::AirCount;K++){
                const int Id=RiverOps::FirstTrack+K;
                FVector At;
                if(!ResolveContact(Id,At))continue;
                const auto D=At-Origin;
                const double Value=FVector::DotProduct(D.GetSafeNormal(),Forward)-D.Size()*.000021;
                if(D.Size()<6300 && Value>Score){Best=Id;Score=Value;}
            }
            Battle.target=Best;A.Lock=0.;++A.Serial;
        }
        A.Active=Battle.target>=100?ResolveContact(Battle.target,A.Target):Battle.valid(Battle.target);
        if(A.Active && A.Lock>=LockTime && Regional.track(Battle.target,Sortie.Team)){
            Regional.flights[Battle.target-RiverOps::FirstTrack].evasion=3.;
            Regional.contact=Battle.target;
            Regional.contactUntil=Regional.time+8.;
        }else if(!Battle.radio && Battle.target!=Regional.contact)Regional.contact=-1;
        if(A.Active && Battle.target<Ops::Count && A.Lock>=LockTime)
            Battle.jets[Battle.target].threat=3.;
        if(A.Active && Battle.target<100){
            auto P=Battle.pos(Battle.target);
            A.Target=FVector(P.x,P.y,P.z);A.Course=FVector::ZeroVector;
        }
    }
    if(Battle.transport){Gun=false;Launch=false;}
    if(!Battle.enabled && Ready && Target){
        A.Kill=false;
        A.Burst=0.;
        A.Feedback=0.;
        A.Active=!A.Active;
        ++A.Serial;
        A.Lock=0.;
        A.Course=Forward;
        A.Target=Origin+Forward*560.;
        if(ShotBlocked(Origin,A.Target,Block)){
            A.Active=false;
            A.Feedback=1.5;
        }
    }
    if(A.Active && !Battle.enabled){
        const FVector Next=A.Target+A.Course*(74.*Dt);
        if(ShotBlocked(A.Target,Next,Block) || FVector::Dist(Next,Origin)>4200.) A.Active=false;
        A.Target=Next;
    }
    const FVector Delta=A.Target-Origin;
    const auto PathTo=[&](const FVector& From){
        return SkyfrontSim::AirPath(Weather,From.X,From.Y,From.Z,A.Target.X,A.Target.Y,A.Target.Z);
    };
    const auto Air=A.Active?PathTo(Origin):SkyfrontSim::AirPath();
    A.CloudLoss=1.-Air.optical;
    A.Clutter=Air.clutter;
    const bool Radar=SelectedRail>=2 && Sortie.type(SelectedRail)==KitType::Air;
    const double Reach=Air.range(Radar?3100.:2500.,Radar);
    const bool Track=Ready && A.Active && Delta.Size()<Reach && Delta.Size()>40.
        && FVector::DotProduct(Delta.GetSafeNormal(),Forward)>.94 && !ShotBlocked(Origin,A.Target,Block,Battle.enabled?Battle.target:-1);
    const bool Locked=A.Lock>=LockTime;
    A.Lock=Track?FMath::Min(LockTime,A.Lock+Dt*Air.trackRate(Radar)):0.;
    if(!Locked && A.Lock>=LockTime) WeaponCues|=SkySound::Acquire;
    const FVector Tip=Origin+Pose.RotateVector({8.343,0.,.84});
    const double FirstAge=Dt-A.GunDelay;
    A.Firing=Ready && Gun && A.Ammo>0;
    const int Rounds=SkyfrontSim::GunCycle(A.GunDelay,Dt,Ready && Gun,A.Ammo);
    for(int Round=0;Round<Rounds;Round++){
        auto& Shot=A.Shots[A.Next];
        Shot={Tip,Forward,1.45,920.+Flight.Speed,0,A.Ammo%5==0};
        Shot.FirstStep=FMath::Clamp(FirstAge-.01*Round,0.,Dt);
        if(++A.Next==FArmament::Slots) A.Next=Rails;
        A.Flash=FlightEffects::GasDuration-Shot.FirstStep;
        --A.Ammo;
        WeaponCues|=SkySound::Cannon;
    }
    if(Ready && Launch && A.Rockets && A.LaunchDelay<=0.){
        const int Side=SelectedRail;
        if(Sortie.type(Side)==KitType::Pod){
            auto& Round=A.Shots[A.Next];
            Round={Origin+Pose.RotateVector(Station(Side)),Forward,4.,450.+Flight.Speed,0,true};
            if(++A.Next==FArmament::Slots)A.Next=Rails;
            if(!--A.Salvo[Side]){A.Mounted[Side]=false;--A.Rockets;}
            A.LaunchDelay=.14;WeaponCues|=SkySound::Launch;
        }else{
            A.Mounted[Side]=false;
            const bool Bomb=Sortie.type(Side)==KitType::Bomb;
            A.Shots[Side]={Origin+Pose.RotateVector(Station(Side)),Forward,Bomb?25.:5.,Flight.Speed+(Side<2?18.:0.),
                !Bomb && A.Lock>=LockTime?A.Serial:0};
            A.LaunchDelay=.55;--A.Rockets;
        }
        WeaponCues|=SkySound::Release;
    }
    for(int I=0;I<FArmament::Slots;I++){
        auto& Shot=A.Shots[I];
        const bool Rocket=I<Rails;
        const bool Bomb=Rocket && Sortie.type(I)==KitType::Bomb;
        if(Rocket && (Shot.Life<=3.25+Dt)) WeaponParts[Throats+I]->SetVisibility(false);
        if(Shot.Life<=0.){
            if(Rocket && A.Mounted[I] && !Battle.transport && !ShowStore(I,Origin+Pose.RotateVector(Station(I)),Pose))
                Show(I,Origin+Pose.RotateVector(Station(I)),Pose,FVector(1.));
            else WeaponParts[I]->SetVisibility(false);
            continue;
        }
        const double AgeNow=(Bomb?25.:5.)-Shot.Life;
        const SkyfrontSim::ReleaseFrame Timing(I,AgeNow,Dt);
        const bool Burning=Rocket && !Bomb && Timing.burning;
        if(Rocket && !Bomb && Timing.ignition){
            WeaponCues|=SkySound::Launch;
            IgnitionTime=FlightEffects::FlashDuration;
        }
        if(Burning){
            Shot.Speed=FMath::Min(660.,Shot.Speed+440.*(Dt-Timing.freeTime));
            if(AgeNow>Timing.delay+.10 && A.Active && Shot.Target && Shot.Target==A.Serial){
                const bool Radio=I>=2 && Sortie.type(I)==KitType::Air;
                const auto SignalPath=PathTo(Shot.Position);
                if(FVector::Dist(A.Target,Shot.Position)>SignalPath.range(Radio?3400.:2700.,Radio))
                    Shot.Target=0;
                const FVector Seek=(A.Target-Shot.Position).GetSafeNormal();
                if(Shot.Target)Shot.Direction=(Shot.Direction+(Seek-Shot.Direction)*FMath::Min(1.,Dt*9.*SignalPath.trackRate(Radio))).GetSafeNormal();
            }
        }
        // The rail has already advanced with the jet during the release frame.
        const double Travel=(Shot.Speed-(Rocket && AgeNow==0.?Flight.Speed:0.))*(Shot.FirstStep>=0.?Shot.FirstStep:Dt);
        Shot.FirstStep=-1.;
        const double Drop=Bomb?Dt*(2.5+9.81*(AgeNow+Dt*.5)):Rocket?Timing.drop:0.;
        const FVector Next=Shot.Position+Shot.Direction*Travel-FVector(0,0,Drop);
        int FacilityHit=-1;
        bool Hit=ShotBlocked(Shot.Position,Next,Block,-1,&FacilityHit);
        if(FMath::Max(Next.Y,Shot.Position.Y)>11500. && FMath::Min(Next.Z,Shot.Position.Z)<65.){
            const FVector Span=(Hit?Block:Next)-Shot.Position;
            const int Samples=FMath::Max(1,FMath::CeilToInt(Span.Size()/3.));
            for(int Q=1;Q<=Samples;Q++){
                const FVector TestAt=Shot.Position+Span*(double(Q)/Samples);
                if(Network.strike(TestAt.X,TestAt.Y,TestAt.Z)){Block=TestAt;Hit=true;FacilityHit=-1;break;}
            }
        }
        if(Hit && FacilityHit>=0 && FVector::DistSquared(Block,Shot.Position)<=FVector::DistSquared(Next,Shot.Position))
            Network.disable(FacilityHit);
        const FVector End=Hit?Block:Next;
        const bool RiverContact=Battle.enabled && Battle.target>=RiverOps::FirstTrack;
        const bool Kill=A.Active && (Battle.target<100 || RiverContact) && FMath::PointDistToSegment(A.Target,Shot.Position,End)<(Rocket?9.:4.9);
        if(Kill || Hit){
            if(Kill && RiverContact){
                Regional.damage(Battle.target-RiverOps::FirstTrack,Rocket?100.:22.);
                if(!Regional.track(Battle.target,Sortie.Team))Battle.target=-1;
            }else if(Kill && Battle.enabled){
                int Id=Battle.target;
                Battle.hit(Id,Rocket?100.:22.);
                bool Done=!Battle.valid(Id);
                int Part=Id-Ops::Count-8;
                if((Battle.mission==Ops::Patrol && Id<Ops::Count && Done) ||
                   (Battle.mission==Ops::Support && Part==2 && Done) ||
                   (Battle.mission==Ops::Strike && Part==0 && !Battle.bases[2].intact()) ||
                   (Battle.mission==Ops::Suppress && Part==1 && Done))Battle.complete();
                if(Done)Battle.target=-1;
            }
            if(Kill){A.Hits++; A.Active=false; A.Lock=0.;}
            if(A.Burst<=0. || !A.Kill || Kill){
                A.Contact=Kill?A.Target:End;
                A.Kill=Kill;
                A.BurstLength=A.Burst=Kill?.85:Rocket?.49:.18;
            }
            WeaponCues|=SkySound::Hit;
            Shot.Life=0.;
        }
        Shot.Position=End;
        Shot.Life-=Dt;
        if(Shot.Life<=0.){
            WeaponParts[I]->SetVisibility(false);
            if(Rocket) WeaponParts[Throats+I]->SetVisibility(false);
            continue;
        }
        const FQuat Facing=Rocket && Shot.Life>4.9?Pose:Shot.Direction.Rotation().Quaternion();
        const bool Special=Rocket && ShowStore(I,End,Bomb?(Shot.Direction*Shot.Speed-FVector(0,0,9.81*AgeNow)).Rotation().Quaternion():Facing);
        if(!Special && (Rocket || Shot.Tracer)) Show(I,End,Facing,Rocket?FVector(1.):FVector(3.2,.045,.045));
        else WeaponParts[I]->SetVisibility(false);
        if(Burning && Shot.Life>3.25){
            const double Age=5.-Shot.Life;
            const double Length=(1.46+.11*FMath::Sin(117.*Age))*FMath::Min(1.,Shot.Life*8.-26.);
            const FVector Nozzle=End-Shot.Direction*1.52;
            if(Age-Timing.delay<FlightEffects::FlashDuration+Dt)
                IgnitionLight->SetWorldLocation(Nozzle*100.);
            // The incandescent nozzle stays visible while translucent passes warm up.
            const double CoreLength=Length*.22;
            Show(Throats+I,Nozzle-Shot.Direction*(CoreLength*.5),Facing,FVector(CoreLength,.077,.077));
            Flame(I,Nozzle,-Shot.Direction,Length,Age);
            // Space samples in metres instead of frames. Keep old smoke in world space.
            const FVector Tail=Nozzle-Shot.Direction*Length;
            if(!A.Samples[I]){
                A.Wake[I][0]=Tail;
                A.Samples[I]=1;A.SampleAge[I][0]=Age;
            }
            const FVector Prev=A.Wake[I][(A.Samples[I]-1)%FArmament::Trails];
            const FVector Path=Tail-Prev;
            const double PreviousAge=A.SampleAge[I][(A.Samples[I]-1)%FArmament::Trails];
            const int Steps=FMath::FloorToInt(Path.Size()/FlightEffects::TrailSpacing);
            const FVector StepDir=Path.GetSafeNormal()*FlightEffects::TrailSpacing;
            for(int K=1;K<=Steps;K++){
                const int N=A.Samples[I]++%FArmament::Trails;
                A.Wake[I][N]=Prev+K*StepDir;
                A.SampleAge[I][N]=PreviousAge+(Age-PreviousAge)*(K*FlightEffects::TrailSpacing/Path.Size());
            }
        }
    }
    for(int I=0;I<Rails;I++){
        const int Count=A.Samples[I];
        if(!Count) continue;
        const double SinceRelease=5.-A.Shots[I].Life;
        // If a round hit early, age the surviving wake from the last recorded sample.
        const double LastSample=A.SampleAge[I][(Count-1)%FArmament::Trails];
        if(A.Shots[I].Life<=0.)A.Fade[I]+=Dt;
        const double Now=A.Shots[I].Life<=0.?LastSample+A.Fade[I]:SinceRelease;
        if(Now-LastSample>=FlightEffects::TrailDuration){A.Samples[I]=0;continue;}
        const double Sun=FlightEffects::puffSun(Weather.Sun(),Weather.Rain);
        for(int J=0;J<FMath::Min(Count,FArmament::Trails);J++){
            const double Age=Now-A.SampleAge[I][J];
            if(Age>=FlightEffects::TrailDuration)continue;
            const FlightEffects::Wake SmokePuff(Age,Weather.Wind(),Sun,J+I*6.);
            const FVector P=A.Wake[I][J]+FVector(0,SmokePuff.lateral,SmokePuff.rise);
            Puff(Trails+I*FArmament::Trails+J,P,SmokePuff.size,Age,5.,SmokePuff.opacity);
        }
    }
    if(FlareTime>0.){
        const double Elapsed=.9-FlareTime;
        Puff(Jets+Rails*14+8,Origin-Forward*(4.+Elapsed*65.)-FVector(0,0,1.+Elapsed*10.),
            .45+Elapsed*.5,Elapsed,6.,FlareTime);
    }
    if(A.Active && !Battle.enabled) Show(Scout,A.Target,A.Course.Rotation().Quaternion(),FVector(1.));
    else WeaponParts[Scout]->SetVisibility(false);
    IgnitionLight->SetVisibility(IgnitionTime>0.);
    if(IgnitionTime>0.) IgnitionLight->SetIntensity(float(8900.*FMath::Square(IgnitionTime/FlightEffects::FlashDuration)));
    const double GunAge=FlightEffects::GasDuration-A.Flash;
    const double Pulse=FlightEffects::muzzle(GunAge,A.Ammo);
    GunLight->SetVisibility(Pulse>0.);
    if(Pulse>0.){
        GunLight->SetIntensity(float(4200.*Pulse*Pulse));
        const double Length=(0.59+.14*FMath::Sin(A.Ammo*8.))*Pulse;
        Flame(Rails,Tip,Forward,Length,A.Ammo+A.Flash);
        Show(Muzzle,Tip+Forward*(Length*.22),Pose,FVector(Length*.44,.054*Pulse,.054*Pulse));
    }
    else WeaponParts[Muzzle]->SetVisibility(false);
    if(A.Flash>0.){
        for(int J=0;J<3;J++){
            const double U=GunAge/FlightEffects::GasDuration;
            Puff(Gas+J,Tip+Forward*(.22+.33*J-U*std::clamp(Flight.Speed*.028,1.8,7.))+GetActorUpVector()*(.09+.44*U),
                .29+U+.09*J,U,5.,.26*(1.-U));
        }
    }
    const double Elapsed=A.BurstLength-A.Burst;
    if(A.Burst>0.){
        const double U=Elapsed/A.BurstLength;
        const double Size=A.Kill?18.:A.BurstLength>.3?7.:1.3;
        for(int J=0;J<Gas-Clouds;J++){
            const FVector Ray=FRotator(13.*J-28.,137.*J,0.).Vector();
            Puff(Clouds+J,A.Contact+Size*(Ray*.56*FMath::Sqrt(U)+FVector::UpVector*.29*U),
                Size*(.38+U),U,1.22*FMath::Exp(-3.*U),1.-U*U);
        }
    }
    for(int I=Clouds;I<PartCount;I++)
        if(!Visible[I] && WeaponParts[I]->IsVisible()) WeaponParts[I]->SetVisibility(false);
    for(int I=Sparks;I<Clouds;I++){
        if(A.Burst<=0.){WeaponParts[I]->SetVisibility(false);continue;}
        const FVector Ray=FRotator((I-Sparks)*9.-31.,I*137.,0.).Vector();
        const double Radius=Elapsed*(A.Kill?28.:6.);
        Show(I,A.Contact+Ray*Radius-FVector::UpVector*(4.9*Elapsed*Elapsed),Ray.Rotation().Quaternion(),FVector(4.,.23,.23)*A.Burst);
    }
}

void ASkyHUD::DrawWeapons(const ASkyJet& J)
{
    using namespace FlightUI;
    FDisplay UI(Canvas);
    const auto& A=J.Arms;
    const float Mid=UI.W*.5f, Gain=.10f*J.VisorGain;
    const float Y=UI.H*.5f-UI.W*.5f*FMath::Tan(FMath::DegreesToRadians(5.f));
    const FLinearColor Tint(.18f*Gain,Gain,.52f*Gain);
    const bool Locked=A.Lock>=LockTime;
    if(!J.Battle.transport && !J.VisorMode && !J.FreeLook){
        UI.Label(FString::Printf(TEXT("GUN  %03d"),A.Ammo),Mid-197,Y-61,14,Tint,true,TEXT("Medium"),true);
        UI.Label(FString::Printf(TEXT("DART  %d"),A.Rockets),Mid+197,Y-61,14,Tint,true,TEXT("Medium"),true);
        for(int I=0;I<Rails;I++){
            const float X=Mid+197+(I%2?1:-1)*(26-I/2*9);
            UI.Stroke(X-3,Y-47,X+3,Y-47,Tint,1.);
            if(A.Mounted[I]) UI.Stroke(X,Y-50,X,Y-44,Tint,2.);
        }
    }
    if(A.Active){
        const FVector Q=Project(A.Target*100.);
        const float X=Q.X/UI.S,H=Q.Y/UI.S;
        if(Q.Z>0. && X>25 && X<UI.W-25 && H>25 && H<UI.H-25){
            const float R=Locked?19:24;
            for(float D:{-1.f,1.f})for(float E:{-1.f,1.f}){
                UI.Stroke(X+D*R,H+E*R,X+D*(R-9),H+E*R,Tint,1.8);
                UI.Stroke(X+D*R,H+E*R,X+D*R,H+E*(R-9),Tint,1.8);
            }
            if(A.Lock>0.) UI.Ring(X,H,R+5,Tint,1.3,-90,-90+360*A.Lock/LockTime);
            UI.Label(FString::Printf(TEXT("%s  %.0f M"),Locked?TEXT("LOCK"):TEXT("TGT"),
                FVector::Dist(A.Target,J.GetActorLocation()*.01)),X,H>Y-15?H-R-17:H+R+17,13,Tint,true,TEXT("Medium"),true);
        }
    }
    if(A.Feedback>0. || (A.Kill && A.Burst>0.))
        UI.Label(A.Feedback>0.?TEXT("BLOCKED"):TEXT("HIT"),Mid,Y-71,15,Tint,true,TEXT("Bold"),true);
}

// Scripted range pass. Uses the same projectile, target and hit paths as the player.
void ASkyJet::WeaponTrial()
{
    const int Frame=WeaponFrame++;
#if WITH_EDITOR
    if((Frame==15 || Frame==41 || Frame==80) && GShaderCompilingManager) GShaderCompilingManager->FinishAllCompilation();
#endif
    const FVector Here(Frame*2.5,0.,350.);
    SetActorLocationAndRotation(Here*100.,FRotator::ZeroRotator);
    for(auto& Leg:Legs) Leg->SetVisibility(false);
    Flight.Speed=150.;
    Flight.Grounded=Frame==1;
    Flight.Height=350.;
    East=Here.X;
    View->SetWorldLocationAndRotation((Here+FVector(-25.,0.,6.))*100.,FRotator(-10.,0.,0.));
    auto DetailView=[&](FVector Eye,FVector Aim){
        View->SetWorldLocationAndRotation((Here+Eye)*100.,(Aim-Eye).Rotation());
    };
    if(Frame>=175 && Frame<=219){
        const float TestBoostStart=180.f;
        const float B=FMath::Clamp(FMath::Min((Frame-TestBoostStart)/18.f,(219-Frame)/9.f),0.f,1.f);
        Exhaust->SetScalarParameterValue(TEXT("Boost"),B);
        Exhaust->SetScalarParameterValue(TEXT("Power"),1.f);
        DetailView({-13.6,-4.8,1.66},{-8.5,0.,.04});
        if(Frame==205) DetailView({-10.,-7.6,.72},{-8.6,0.,.04});
        if(Frame==209) DetailView({-14.,0.,.65},{-7.65,0.,.04});
    }
    if(Frame==28) DetailView({1.1,-7.2,-1.27},{-1.4,-4.4,-.23});
    if(Frame==33) DetailView({5.22,-1.32,1.71},{4.51,0.,1.35});
    if(Frame==37) DetailView({7.,-9.,-4.5},{-1.5,0.,.1});
    if(Frame==42) DetailView({-1.6,-9.35,1.05},Station(0));
    if(Frame>=48 && Frame<=54) DetailView({1.,-11.,1.35},{-1.,-6.92,.14});
    if(Frame==267) DetailView({.5,-8.7,-1.12},{-1.,-5.,-.26});
    if(Frame==65 || Frame==283) SetCockpit(true);
    if(Frame==103 || Frame==301) SetCockpit(false);
    if(Frame==283){FreeLook=true; LookPitch=-15.;}
    if(Frame==301){FreeLook=false; LookPitch=0.;}
    if(Frame==88) VisorMode=2;
    if(Frame==91) VisorMode=1;
    if(Frame==95) VisorMode=0;
    if(Cockpit){
        View->SetFieldOfView(90.f);
        View->SetWorldLocationAndRotation((Here+FVector(4.51,0.,1.49))*100.,FRotator(Frame>=283?-20.:-5.,0.,0.));
    }else View->SetFieldOfView(75.f);
    if(Frame==63) DetailView({7.,-17.,2.6},{6.,-6.92,.1});
    if(Frame==165) DetailView({11.9,5.1,2.4},{6.77,0.,.75});
    if(Frame==151 || Frame==156) DetailView({10.3,-1.69,1.56},{8.25,0.,.81});
    UpdateWeapons(1./60.,Frame==1 || (Frame>=155 && Frame<=167),Frame==1 || Frame==52 || Frame==221 || Frame==264 || Frame==305 || Frame==345 || Frame==385,
        Frame==1 || Frame==4 || Frame==150);
    // Warm up translucent draws out of sight before the first capture.
    if(Frame==18){
        for(int I=Clouds;I<PartCount;I++){
            WeaponParts[I]->SetWorldLocation((Here-FVector(100.,0.,0.))*100.);
            WeaponParts[I]->SetVisibility(true);
        }
    }
    auto Check=[](bool Good,const TCHAR* Label){
        if(!Good){UE_LOG(LogTemp,Error,TEXT("SKYWEAPONS failed %s"),Label);}
        else {UE_LOG(LogTemp,Display,TEXT("SKYWEAPONS passed %s"),Label);}
    };
    if(Frame==1){
        Check(!Arms.Active && Arms.Ammo==240 && Arms.Rockets==Rails,TEXT("ground"));
        FVector Point;
        Check(ShotBlocked({100,100,39},{100,180,39},Point) && ShotBlocked({0,0,50},{0,0,-10},Point),TEXT("world"));
    }
    if(Frame==49) Check(Arms.Lock>=LockTime,TEXT("lock"));
    if(Frame==145) Check(!Arms.Active && Arms.Hits==1 && Arms.Rockets==Rails-1,TEXT("missile"));
    if(Frame==213) Check(Arms.Hits==2 && Arms.Ammo<240,TEXT("gun"));
    if(Frame==265) Check(Arms.Rockets==3 && Arms.Shots[2].Life>0. && Arms.Mounted[3],TEXT("underwing"));
    if(Frame==425){
        Check(!Arms.Rockets && Arms.Shots[5].Life<4.4,TEXT("empty"));
        ResetWeapons();
        Check(Arms.Rockets==Rails && Arms.Ammo==240 && Arms.Hits==0,TEXT("reset"));
        SpanLeft[0]=4.;
        UpdateWeapons(1./60.,false,true,false);
        Check(Arms.Rockets==3 && !Arms.Mounted[2] && Arms.Mounted[4] && Arms.Shots[0].Life<=0. && Arms.Shots[1].Life>0.,TEXT("rail"));
        FPlatformMisc::RequestExit(false);
    }
    const TCHAR* Name=Frame==28?TEXT("Pylons"):Frame==33?TEXT("Pilot"):Frame==37?TEXT("Loadout"):
        Frame==89?TEXT("Stowed"):Frame==93?TEXT("Reduced"):Frame==97?TEXT("Visor"):Frame==267?TEXT("RailLaunch"):Frame==295?TEXT("Console"):
        Frame==179?TEXT("Dry"):Frame==190?TEXT("Reheat"):
        Frame==201?TEXT("Burner"):Frame==205?TEXT("BurnerSide"):Frame==209?TEXT("BurnerRear"):
        Frame==63?TEXT("Separation"):Frame==42?TEXT("Dart"):Frame==53?TEXT("Ignition"):Frame==151?TEXT("Port"):
        Frame==156?TEXT("Flash"):Frame==56?TEXT("Launch"):Frame==142?TEXT("Hit"):Frame==165?TEXT("Gun"):nullptr;
    if(Name) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/
        TEXT("../../Builds/Weapons")/(FString(Name)+TEXT(".png"))),false,false);
}
