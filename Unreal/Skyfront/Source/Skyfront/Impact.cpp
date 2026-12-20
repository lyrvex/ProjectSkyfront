#include "SkyJet.h"
#include "Archipelago.h"
#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UnrealClient.h"

namespace {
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
    for(int I=0;I<OriginalPaint.Num();I++) Body->SetMaterial(I,OriginalPaint[I]);
    OriginalPaint.Reset();
    for(auto* Part:Fragments){
        Part->SetRelativeTransform(FTransform::Identity);
    }
    Fragments.Reset();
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
        auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
        auto* Charred=UMaterialInstanceDynamic::Create(Base,this);
        Charred->SetVectorParameterValue(TEXT("Color"),FLinearColor(.025f,.021f,.02f));
        for(int I=0;I<Body->GetNumSections();I++){
            OriginalPaint.Add(Body->GetMaterial(I));
            Body->SetMaterial(I,Charred);
        }
        Fragments={Rudders[0].Get(),Stabilators[1].Get(),Ailerons[0].Get(),Flaps[1].Get()};
        for(int I=0;I<Fragments.Num();I++)
            FragmentCentres[I]=GetActorTransform().InverseTransformPosition(Fragments[I]->Bounds.Origin);
        const TArray<FVector> Quad={{-50,-50,0},{50,-50,0},{50,50,0},{-50,50,0}};
        const TArray<int32> Faces={0,2,1,0,3,2};
        const TArray<FVector2D> UV={{0,0},{1,0},{1,1},{0,1}};
        auto* FX=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Materials/M_SF_Impact.M_SF_Impact"));
        for(int I=0;FX && I<34;++I){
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
        ImpactOrigin=GetActorLocation();
        ImpactFloor=100.*SkyfrontSim::GroundAt(East,North);
        ImpactYaw=FMath::RadiansToDegrees(Heading);
        UE_LOG(LogTemp,Display,TEXT("SKYIMPACT kind=%d puffs=%d fragments=%d"),int(HitKind),Smoke.Num(),Fragments.Num());
    }
    CrashAge+=FMath::Min(.08,Dt);
    const double T=CrashAge;
    const bool Water=HitKind==EHitKind::Water;
    const double Drop=FMath::Max(0.,ImpactOrigin.Z-ImpactFloor-(Water?-250.:90.));
    const double Fall=FMath::Min(Drop,490.*T*T);
    const FVector Centre=ImpactOrigin-FVector(0,0,Fall);
    const double Tilt=FMath::Min(1.,T*1.6);
    SetActorLocationAndRotation(Centre,FQuat::Slerp(ImpactRotation,FRotator(-4,ImpactYaw,18).Quaternion(),Tilt));
    const FVector Eye=ImpactOrigin+FRotator(0,ImpactYaw,0).RotateVector(FVector(-2020.-520.*Tilt,-1610.,1120.));
    View->SetFieldOfView(67.f);
    View->SetWorldLocationAndRotation(Eye,(Centre+FVector(0,0,320)-Eye).Rotation());
    Flash->SetWorldLocation(Centre+FVector(0,0,280));
    Flash->SetIntensity(Water?0.f:float(140000.*std::exp(-4*T)+3500.*std::exp(-.22*T)));
    for(int I=0;I<Fragments.Num();++I){
        auto* Part=Fragments[I];
        const double Side=I%2?1.:-1.;
        const FVector Local=FragmentCentres[I];
        const double Rise=350.+145.*I;
        const double Height=ImpactOrigin.Z+ImpactRotation.RotateVector(Local).Z;
        const double GroundZ=ImpactFloor+(Water?-380.:24.);
        const double Stop=(Rise+std::sqrt(Rise*Rise+1960.*FMath::Max(0.,Height-GroundZ)))/980.;
        const double U=FMath::Min(T,Stop);
        const FVector Start=ImpactOrigin+ImpactRotation.RotateVector(Local);
        const FVector Position=Start+FRotator(0,ImpactYaw,0).RotateVector(FVector(-450.*U,Side*(490.+90.*I)*U,Rise*U-490.*U*U));
        const FQuat Spin=FRotator(175*U,ImpactYaw+Side*230*U,Side*287*U).Quaternion();
        Part->SetWorldLocationAndRotation(Position-Spin.RotateVector(Local),Spin);
    }
    for(int I=0;I<Smoke.Num();++I){
        auto* C=Smoke[I];
        auto* M=CastChecked<UMaterialInstanceDynamic>(C->GetMaterial(0));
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
        const double R=Burst?580.*(1.-std::exp(-6*T))*(.5+.5*(I%4)/3.):165.+210.*U;
        const FVector Position=Centre+FVector(R*cos(A)+U*U*570,R*sin(A),
            Burst?80.+U*(360.+120.*(I%5)):80.+U*1770.);
        const double Size=Burst?4.+13.*std::sqrt(U):5.+15.*U;
        C->SetWorldLocationAndRotation(Position,FRotationMatrix::MakeFromZ(Eye-Position).Rotator());
        C->SetWorldScale3D(FVector(Size,Size,1.));
        M->SetScalarParameterValue(TEXT("Age"),float(U));
        M->SetScalarParameterValue(TEXT("Heat"),Water?0.f:float(Burst?1.1*(1.-U):.88*std::exp(-8.*U)));
        M->SetScalarParameterValue(TEXT("PuffAlpha"),float((Burst?1.:FMath::Min(1.,U*16))*(1.-U*U)));
    }
}
