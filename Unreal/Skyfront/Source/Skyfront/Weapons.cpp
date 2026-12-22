#include "SkyJet.h"
#include "Archipelago.h"
#include "SkySound.h"
#include "FlightUI.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UnrealClient.h"
#if WITH_EDITOR
#include "ShaderCompiler.h"
#endif

namespace {
constexpr int Scout=26, Engines=27, Muzzle=29, Sparks=30, PartCount=44;
constexpr double LockTime=.55;
FVector Station(int Side){return FVector(-.57,Side?3.47:-3.47,-.54);}
}

void ASkyJet::PrepareWeapons()
{
    auto* Skin=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Weapons/M_Weapons.M_Weapons"));
    auto* Dart=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/Dart.Dart"));
    auto* LightMesh=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/Flare.Flare"));
    auto* Drone=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Skyfront/Weapons/Scout.Scout"));
    check(Skin && Dart && Drone && LightMesh);
    for(int I=0;I<PartCount;I++){
        auto* Part=NewObject<UStaticMeshComponent>(this);
        Part->SetupAttachment(GetRootComponent());
        Part->SetAbsolute(true,true,true);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetStaticMesh(I<2?Dart:I==Scout?Drone:LightMesh);
        Part->SetMaterial(0,Skin);
        Part->SetCastShadow(I<2 || I==Scout);
        Part->SetVisibility(false);
        Part->RegisterComponent();
        WeaponParts.Add(Part);
    }
}

void ASkyJet::ResetWeapons()
{
    Arms=FArmament{};
    WeaponCues=0;
    for(auto& Part:WeaponParts) Part->SetVisibility(false);
}

// Segment sweep against the same metre grid used for flight collisions.
bool ASkyJet::ShotBlocked(FVector A,FVector B,FVector& At) const
{
    const FVector D=B-A;
    double First=2.;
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
                FVector Point,Normal;
                float T=0.f;
                if(Ob.Bounds.IsInsideOrOn(A)) First=0.;
                else if(FMath::LineExtentBoxIntersection(Ob.Bounds,A,B,FVector::ZeroVector,Point,Normal,T))
                    First=FMath::Min(First,double(T));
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
    const bool Ready=!Flight.Grounded && !Failed;
    auto Show=[&](int I,FVector P,FQuat Q,FVector Scale){
        auto* Part=WeaponParts[I].Get();
        Part->SetWorldTransform(FTransform(Q,P*100.,Scale));
        Part->SetVisibility(true);
    };
    A.GunDelay=A.GunDelay>0. && Gun?A.GunDelay-Dt:FMath::Max(0.,A.GunDelay-Dt);
    A.LaunchDelay-=Dt;
    A.Burst-=Dt;
    A.Flash-=Dt;
    A.Feedback-=Dt;
    FVector Block;
    if(Ready && Target){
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
    if(A.Active){
        const FVector Next=A.Target+A.Course*(74.*Dt);
        if(ShotBlocked(A.Target,Next,Block) || FVector::Dist(Next,Origin)>4200.) A.Active=false;
        A.Target=Next;
    }
    const FVector Delta=A.Target-Origin;
    const bool Track=Ready && A.Active && Delta.Size()<2500. && Delta.Size()>40.
        && FVector::DotProduct(Delta.GetSafeNormal(),Forward)>.94 && !ShotBlocked(Origin,A.Target,Block);
    const bool Locked=A.Lock>=LockTime;
    A.Lock=Track?FMath::Min(LockTime,A.Lock+Dt):0.;
    if(!Locked && A.Lock>=LockTime) WeaponCues|=SkySound::Acquire;
    const FVector Tip=Origin+Pose.RotateVector({9.6,.33,.14});
    if(Ready && Gun && A.Ammo && A.GunDelay<=0.){
        auto& Shot=A.Shots[A.Next];
        Shot={Tip,Forward,1.45,920.+Flight.Speed,0};
        if(++A.Next==FArmament::Slots) A.Next=2;
        A.GunDelay+=.08;
        A.Flash=.045;
        --A.Ammo;
        WeaponCues|=SkySound::Cannon;
    }
    if(Ready && Launch && A.Rockets && A.LaunchDelay<=0.){
        const int Side=2-A.Rockets;
        A.Shots[Side]={Origin+Pose.RotateVector(Station(Side)),Forward,5.,Flight.Speed+110.,
            A.Lock>=LockTime?A.Serial:0};
        A.LaunchDelay=.55;
        --A.Rockets;
        WeaponCues|=SkySound::Launch;
    }
    for(int I=0;I<FArmament::Slots;I++){
        auto& Shot=A.Shots[I];
        const bool Rocket=I<2;
        if(Rocket) WeaponParts[Engines+I]->SetVisibility(false);
        if(Shot.Life<=0.){
            if(Rocket && I>=2-A.Rockets && SpanLeft[I]>3.5)
                Show(I,Origin+Pose.RotateVector(Station(I)),Pose,FVector(1.));
            else WeaponParts[I]->SetVisibility(false);
            continue;
        }
        if(Rocket){
            Shot.Speed=FMath::Min(660.,Shot.Speed+440.*Dt);
            if(A.Active && Shot.Target && Shot.Target==A.Serial){
                const FVector Seek=(A.Target-Shot.Position).GetSafeNormal();
                Shot.Direction=(Shot.Direction+(Seek-Shot.Direction)*FMath::Min(1.,Dt*9.)).GetSafeNormal();
            }
        }
        const FVector Next=Shot.Position+Shot.Direction*(Shot.Speed*Dt);
        const bool Hit=ShotBlocked(Shot.Position,Next,Block);
        const FVector End=Hit?Block:Next;
        const bool Kill=A.Active && FMath::PointDistToSegment(A.Target,Shot.Position,End)<(Rocket?9.:4.9);
        if(Kill || Hit){
            if(Kill){A.Hits++; A.Active=false; A.Lock=0.;}
            if(A.Burst<=0. || !A.Kill || Kill){
                A.Contact=Kill?A.Target:End;
                A.Kill=Kill;
                A.Burst=Kill?.85:Rocket?.49:.18;
            }
            WeaponCues|=SkySound::Hit;
            Shot.Life=0.;
        }
        Shot.Position=End;
        Shot.Life-=Dt;
        if(Shot.Life<=0.){WeaponParts[I]->SetVisibility(false);continue;}
        const FQuat Facing=Shot.Direction.Rotation().Quaternion();
        Show(I,End,Facing,Rocket?FVector(1.):FVector(12.,.21,.21));
        if(Rocket) Show(Engines+I,End-Shot.Direction*3.,Facing,FVector(3.2,.53,.53));
    }
    if(A.Active) Show(Scout,A.Target,A.Course.Rotation().Quaternion(),FVector(1.));
    else WeaponParts[Scout]->SetVisibility(false);
    if(A.Flash>0.) Show(Muzzle,Tip+Forward*.93,Pose,FVector(2.,.57,.57));
    else WeaponParts[Muzzle]->SetVisibility(false);
    for(int I=Sparks;I<PartCount;I++){
        if(A.Burst<=0.){WeaponParts[I]->SetVisibility(false);continue;}
        const FVector Ray=FRotator((I-Sparks)*9.-31.,I*137.,0.).Vector();
        const double Radius=A.Kill?(.85-A.Burst)*28.:(.5-A.Burst)*6.;
        Show(I,A.Contact+Ray*Radius,Ray.Rotation().Quaternion(),FVector(9.,2.,2.)*A.Burst);
    }
}

void ASkyHUD::DrawWeapons(const ASkyJet& J)
{
    using namespace FlightUI;
    FDisplay UI(Canvas);
    const auto& A=J.Arms;
    const float Mid=UI.W*.5f, Y=J.Cockpit?55.f:UI.H-43.f;
    const FLinearColor Ready(.22,1.,.61);
    const bool Locked=A.Lock>=LockTime;
    UI.Fill(Mid-157,Y-19,314,38,Alpha(Night,.84f),6);
    UI.Label(FString::Printf(TEXT("LMB   %03d"),A.Ammo),Mid-138,Y,14,A.Ammo?Paper:Signal);
    UI.Label(FString::Printf(TEXT("F   %d"),A.Rockets),Mid-39,Y,14,A.Rockets?Gold:Signal);
    UI.Label(A.Feedback>0.?TEXT("WEG BLOCKIERT"):A.Active?(Locked?TEXT("ERFASST"):TEXT("T   ZIEL AUS")):TEXT("T   ÜBUNGSZIEL"),
        Mid+79,Y,13,Locked?Ready:Paper,true);
    const FVector P=Project(J.GetActorLocation()+J.GetActorForwardVector()*56000.);
    if(P.Z>0.) UI.Ring(P.X/UI.S,P.Y/UI.S,12,Gold,1.7);
    if(A.Active){
        const FVector Q=Project(A.Target*100.);
        if(Q.Z>0.){
            const float X=Q.X/UI.S,H=Q.Y/UI.S;
            const auto Tint=Locked?Ready:Gold;
            for(int I=0;I<4;I++) UI.Ring(X,H,23,Tint,2.,90*I+19,90*I+71,10);
            if(A.Lock>0.) UI.Ring(X,H,28,Tint,2.,-90,-90+360*A.Lock/LockTime);
            UI.Label(FString::Printf(TEXT("%.0f M"),FVector::Dist(A.Target,J.GetActorLocation()*.01)),X,H+44,14,Tint,true,TEXT("Bold"),true);
        }
    }
    if(A.Kill && A.Burst>0.) UI.Label(FString::Printf(TEXT("TREFFER   /   %d"),A.Hits),Mid,UI.H*.29,19,Ready,true,TEXT("Bold"),true);
}

// Scripted range pass. Uses the same projectile, target and hit paths as the player.
void ASkyJet::WeaponTrial()
{
    const int Frame=WeaponFrame++;
#if WITH_EDITOR
    if(Frame==15 && GShaderCompilingManager) GShaderCompilingManager->FinishAllCompilation();
#endif
    const FVector Here(Frame*2.5,0.,350.);
    SetActorLocationAndRotation(Here*100.,FRotator::ZeroRotator);
    Flight.Speed=150.;
    Flight.Grounded=Frame==1;
    Flight.Height=350.;
    East=Here.X;
    View->SetWorldLocationAndRotation((Here+FVector(-25.,0.,6.))*100.,FRotator(-10.,0.,0.));
    UpdateWeapons(1./60.,Frame==1 || (Frame>=155 && Frame<=167),Frame==1 || Frame==52 || Frame==221 || Frame==264,
        Frame==1 || Frame==4 || Frame==150);
    auto Check=[](bool Good,const TCHAR* Label){
        if(!Good){UE_LOG(LogTemp,Error,TEXT("SKYWEAPONS failed %s"),Label);}
        else {UE_LOG(LogTemp,Display,TEXT("SKYWEAPONS passed %s"),Label);}
    };
    if(Frame==1){
        Check(!Arms.Active && Arms.Ammo==240 && Arms.Rockets==2,TEXT("ground"));
        FVector Point;
        Check(ShotBlocked({100,100,39},{100,180,39},Point) && ShotBlocked({0,0,50},{0,0,-10},Point),TEXT("world"));
    }
    if(Frame==49) Check(Arms.Lock>=LockTime,TEXT("lock"));
    if(Frame==145) Check(!Arms.Active && Arms.Hits==1 && Arms.Rockets==1,TEXT("missile"));
    if(Frame==213) Check(Arms.Hits==2 && Arms.Ammo<240,TEXT("gun"));
    if(Frame==270){
        Check(!Arms.Rockets && Arms.Shots[1].Life<4.4,TEXT("empty"));
        ResetWeapons();
        Check(Arms.Rockets==2 && Arms.Ammo==240 && Arms.Hits==0,TEXT("reset"));
        FPlatformMisc::RequestExit(false);
    }
    const TCHAR* Name=Frame==56?TEXT("Launch"):Frame==124?TEXT("Hit"):Frame==165?TEXT("Gun"):nullptr;
    if(Name) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/
        TEXT("../../Builds/Weapons")/(FString(Name)+TEXT(".png"))),false,false);
}
