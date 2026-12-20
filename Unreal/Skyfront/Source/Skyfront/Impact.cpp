#include "SkyJet.h"
#include "Archipelago.h"
#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UnrealClient.h"

namespace {
constexpr int Puffs=34, Scars=16, Sparks=48;
FIntPoint Grid(const FVector& P){
    return {int32(std::floor(P.X/64.)),int32(std::floor(P.Y/64.))};
}
}

// All obstacle data is in metres. Only the crash rendering code uses centimetres.
void ASkyJet::RegisterObstacle(FVector Centre,FVector HalfSize,EHitKind Kind)
{
    const FBox Bounds(Centre-HalfSize,Centre+HalfSize);
    const auto A=Grid(Bounds.Min), B=Grid(Bounds.Max);
    for(int X=A.X;X<=B.X;++X)
        for(int Y=A.Y;Y<=B.Y;++Y)
            Obstacles.FindOrAdd(FIntPoint(X,Y)).Add({Bounds,Kind});
}

ASkyJet::EHitKind ASkyJet::SweepJet(FVector From,FVector To,FQuat Pose) const
{
    // Sweep overlapping probes along the entire fixed step, including wing tips.
    const FBox Path(From.ComponentMin(To),From.ComponentMax(To));
    const auto Nearby=Path.ExpandBy(11.);
    const auto A=Grid(Nearby.Min), B=Grid(Nearby.Max);
    for(int X=A.X;X<=B.X;++X){
        for(int Y=A.Y;Y<=B.Y;++Y){
            const auto* Bucket=Obstacles.Find(FIntPoint(X,Y));
            if(!Bucket) continue;
            for(const auto& Ob:*Bucket){
                if(!Nearby.Intersect(Ob.Bounds)) continue;
                auto Probe=[&](FVector Local,double Radius){
                    const FVector Offset=Pose.RotateVector(Local);
                    const FBox Box=Ob.Bounds.ExpandBy(Radius);
                    return Box.IsInsideOrOn(From+Offset) || Box.IsInsideOrOn(To+Offset)
                        || FMath::LineBoxIntersection(Box,From+Offset,To+Offset,To-From);
                };
                for(int I=-4;I<=4;++I)
                    if(Probe({1.8*I,0,.15},1.05)) return Ob.Kind;
                if(Probe({8.9,0,.4},.65)) return Ob.Kind;
                for(double Side:{-1.,1.}){
                    for(int I=1;I<=8;++I){
                        const double Span=.8*I;
                        if(Probe({-1.6-.13*Span,Side*Span,.48-.05*Span},.48)
                           || Probe({-3.,Side*Span,.25},.48)) return Ob.Kind;
                    }
                    if(Probe({-5.8,Side*1.72,2.25},.95)
                       || Probe({-7.,Side*2.85,.1},.85)) return Ob.Kind;
                }
            }
        }
    }
    return EHitKind::None;
}

void ASkyJet::ResetImpact()
{
    if(!Wrecked) return;
    for(auto* Cloud:Smoke) Cloud->DestroyComponent();
    Smoke.Reset();
    Flash->DestroyComponent();
    for(auto* Part:Fragments) Part->SetVisibility(false);
    Body->SetVisibility(true,true);
    SetCockpit(false);
    Walls.Reset();
    Wrecked=false;
    CrashAge=0.;
    HitKind=EHitKind::None;
}

void ASkyJet::AnimateImpact(double Dt)
{
    if(!Wrecked){
        Wrecked=true;
        SetCockpit(false);
        FreeLook=false;
        Power=0.;
        Flight.Boost=0.;
        Exhaust->SetScalarParameterValue(TEXT("Boost"),0);
        Exhaust->SetScalarParameterValue(TEXT("Power"),0);
        Vapour->SetScalarParameterValue(TEXT("Boost"),0);
        ImpactOrigin=GetActorLocation();
        ImpactFloor=100.*SkyfrontSim::GroundAt(East,North);
        ImpactYaw=FMath::RadiansToDegrees(Heading);
        StartBreakup();
        const TArray<FVector> Quad={{-50,-50,0},{50,-50,0},{50,50,0},{-50,50,0}};
        const TArray<int32> Faces={0,2,1,0,3,2};
        const TArray<FVector2D> UV={{0,0},{1,0},{1,1},{0,1}};
        auto* FX=PuffMaterial.Get();
        for(int I=0;FX && I<Puffs+Scars+Sparks;++I){
            auto* Cloud=NewObject<UProceduralMeshComponent>(this);
            Cloud->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Cloud->SetCastShadow(false);
            Cloud->SetAbsolute(true,true,true);
            Cloud->RegisterComponent();
            Cloud->CreateMeshSection(0,Quad,Faces,TArray<FVector>(),UV,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Cloud->SetMaterial(0,FX);
            Cloud->CreateDynamicMaterialInstance(0)->SetScalarParameterValue(TEXT("Seed"),I*9.41f);
            Smoke.Add(Cloud);
        }
        Flash=NewObject<UPointLightComponent>(this);
        Flash->SetMobility(EComponentMobility::Movable);
        Flash->SetCastShadows(false);
        Flash->SetLightColor(FLinearColor(1.f,.26f,.04f));
        Flash->SetAttenuationRadius(3200.f);
        Flash->RegisterComponent();
        UE_LOG(LogTemp,Display,TEXT("SKYIMPACT kind=%d puffs=%d fragments=%d"),int(HitKind),FMath::Min(Puffs,Smoke.Num()),Fragments.Num());
    }
    const double Delta=FMath::Min(.08,Dt);
    CrashAge+=Delta;
    MoveDebris(Delta);
    const double T=CrashAge;
    const bool Water=HitKind==EHitKind::Water;
    const FVector Centre=WreckFocus;
    const double Pull=1.-exp(-T*.84);
    FVector Eye=Centre+FRotator(0,ImpactYaw,0).RotateVector(FVector(-1660.-490.*Pull,-1360.,780.+690.*Pull));
    Eye.Z=FMath::Max(Eye.Z,100.*SkyfrontSim::GroundAt(.01*Eye.X,.01*Eye.Y)+300.);
    View->SetFieldOfView(float(67.-9.*FMath::Clamp((T-2.)/4.,0.,1.)));
    View->SetWorldLocationAndRotation(Eye,(Centre+FVector(0,0,180)-Eye).Rotation());
    Flash->SetWorldLocation(Centre+FVector(0,0,230));
    Flash->SetIntensity(Water?0.f:float(130000.*exp(-5*T)+9500.*exp(-.25*T)));
    Burn->SetScalarParameterValue(TEXT("Cooling"),Water?0.f:float(FMath::Max(0.,exp(-.23*T)-.025)));
    for(int I=0;I<Smoke.Num();++I){
        auto* C=Smoke[I];
        auto* M=CastChecked<UMaterialInstanceDynamic>(C->GetMaterial(0));
        if(I>=Puffs+Scars){
            const int J=I-Puffs-Scars;
            const double U=T-.008*J;
            if(Water || U<=0. || U>1.3){ C->SetVisibility(false); continue; }
            const double A=J*2.4;
            const FVector Velocity=FRotator(0,ImpactYaw,0).RotateVector(
                FVector(-420.-(J%5)*170.,sin(A)*1610.,cos(A)*950.+510.));
            const FVector Pos=ImpactOrigin+Velocity*U-FVector(0,0,490.*U*U);
            C->SetVisibility(Pos.Z>ImpactFloor);
            C->SetWorldLocationAndRotation(Pos,FRotationMatrix::MakeFromZX(Eye-Pos,Velocity-FVector(0,0,980.*U)).Rotator());
            C->SetWorldScale3D(FVector(.52,.062,1.));
            M->SetScalarParameterValue(TEXT("Heat"),3.f);
            M->SetScalarParameterValue(TEXT("PuffAlpha"),float(1.-U/1.3));
            continue;
        }
        if(I>=Puffs){
            const auto& D=Shards[((I-Puffs)*7)%Shards.Num()];
            const FVector P=D.Position;
            const double Floor=100.*SkyfrontSim::GroundAt(P.X*.01,P.Y*.01);
            const bool Apron=P.X>=3000 && P.X<=73000 && P.Y>=6200 && P.Y<=21400;
            const bool Strip=P.X>=-5000 && P.X<=245000 && FMath::Abs(P.Y)<3000;
            const double Z=(Apron || Strip)?5.:Floor+3.;
            if(Water || !D.Settled || P.Z>Z+D.Radius+10.){C->SetVisibility(false);continue;}
            C->SetVisibility(true);
            C->SetTranslucentSortPriority(-1);
            const double Size=FMath::Clamp(D.Radius*.064,3.,13.);
            C->SetWorldLocationAndRotation(FVector(P.X,P.Y,Z),FRotator(0,ImpactYaw,0));
            C->SetWorldScale3D(FVector(Size,Size*.78,1.));
            M->SetScalarParameterValue(TEXT("Heat"),-1.f);
            M->SetScalarParameterValue(TEXT("PuffAlpha"),.87f);
            continue;
        }
        const bool Burst=I<12;
        const double Cycle=3.9+.15*(I%6);
        const double Age=Burst?T:T-(I-12)*.18;
        if(Age<0 || (Burst && T>=1.55) || (!Burst && (Water || Age>=Cycle*3))){
            C->SetVisibility(false);
            continue;
        }
        C->SetVisibility(true);
        const double U=Burst?T/1.55:std::fmod(Age,Cycle)/Cycle;
        const double A=I*2.4+U*.72;
        const double R=Burst?490.*(1.-std::exp(-6*T))*(.5+.5*(I%4)/3.):48.+168.*U;
        const FVector Source=Burst?Centre:FMath::Lerp(Centre,Shards[((I-12)%Scars*7)%Shards.Num()].Position,.92);
        FVector Position=Source+FVector(R*cos(A)+U*U*570,R*sin(A),
            Burst?80.+U*(360.+120.*(I%5)):80.+U*1770.);
        const double Size=Burst?3.+10.*std::sqrt(U):3.6+13.*U;
        // Keep the soft edge of a rising plume on the near side of a facade.
        if(!Burst){
            const double Gap=Size*37.;
            for(const auto& Wall:Walls){
                if(Position.Z>Wall.Max.Z+Gap || Position.Z<Wall.Min.Z || Wall.ComputeSquaredDistanceToPoint(ImpactOrigin)>1600.*1600.) continue;
                for(int Axis=0;Axis<2;++Axis){
                    const int Other=1-Axis;
                    if(Position[Other]<Wall.Min[Other]-Gap || Position[Other]>Wall.Max[Other]+Gap) continue;
                    if(ImpactOrigin[Axis]<Wall.Min[Axis]) Position[Axis]=FMath::Min(Position[Axis],Wall.Min[Axis]-Gap);
                    if(ImpactOrigin[Axis]>Wall.Max[Axis]) Position[Axis]=FMath::Max(Position[Axis],Wall.Max[Axis]+Gap);
                }
            }
        }
        C->SetWorldLocationAndRotation(Position,FRotationMatrix::MakeFromZ(Eye-Position).Rotator());
        C->SetWorldScale3D(FVector(Size,Size,1.));
        M->SetScalarParameterValue(TEXT("Age"),float(U));
        M->SetScalarParameterValue(TEXT("Heat"),Water?0.f:float(Burst?1.1*(1.-U):.88*std::exp(-8.*U)));
        M->SetScalarParameterValue(TEXT("PuffAlpha"),float((Burst?1.:FMath::Min(1.,U*16))*(1.-U*U)));
    }
}
