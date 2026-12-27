#include "SkyJet.h"
#include "Archipelago.h"
#include "ProceduralMeshComponent.h"

namespace {
double SurfaceZ(FVector P)
{
    const double X=P.X*.01,Y=P.Y*.01;
    if(SkyfrontSim::OnRunway(X,Y)) return 3.;
    if(X>=30 && X<=730 && Y>=62 && Y<=214) return 2.;
    return 100.*SkyfrontSim::GroundAt(X,Y);
}
}

void ASkyJet::StartBreakup()
{
    Body->SetVisibility(false,true);
    WreckFocus=ImpactOrigin;
    const double Energy=FMath::Clamp(CrashVelocity.Size()/10500.,.22,1.65);
    const bool Structure=HitKind==EHitKind::Building || HitKind==EHitKind::Hangar || HitKind==EHitKind::Tower;
    FRandomStream Random(1837+int(East*11+North*32+Bank*3));
    for(auto& D:Shards){
        D.Position=ImpactOrigin+ImpactRotation.RotateVector(D.Offset);
        D.Rotation=ImpactRotation;
        D.Settled=false;
        const double Light=FMath::Clamp(150./FMath::Max(45.,D.Radius),.65,1.9);
        const double Scatter=Light*sqrt(Energy);
        FVector Burst=Random.VRand()*Random.FRandRange(120,480)*Scatter;
        Burst.Y+=FMath::Clamp(D.Offset.Y,-300.,300.)*Scatter*.68;
        Burst.Z*=.64;
        D.Velocity=CrashVelocity*Random.FRandRange(.115,.245)*(Structure?.55:1.)+ImpactRotation.RotateVector(Burst);
        D.Velocity.Z=FMath::Min(D.Velocity.Z,350.*Scatter);
        D.Spin=Random.VRand()*Random.FRandRange(1.2,4.7)*Scatter;
    }
    // Only nearby rigid building volumes can arrest fragments.
    const int GX=FMath::FloorToInt(East/64.), GY=FMath::FloorToInt(North/64.);
    for(int X=GX-2;X<=GX+2;X++) for(int Y=GY-2;Y<=GY+2;Y++){
        if(const auto* Bucket=Obstacles.Find(FIntPoint(X,Y)))
            for(const auto& Ob:*Bucket)
                if((Ob.Facility<0 || Network.online(Ob.Facility)) && (Ob.Kind==EHitKind::Building || Ob.Kind==EHitKind::Hangar || Ob.Kind==EHitKind::Tower))
                    Walls.AddUnique(FBox(Ob.Bounds.Min*100.,Ob.Bounds.Max*100.));
    }
}

void ASkyJet::MoveDebris(double Seconds)
{
    const int Steps=FMath::Max(1,FMath::CeilToInt(Seconds*120.));
    const double H=Seconds/Steps;
    const bool Water=HitKind==EHitKind::Water;
    FVector Mean=FVector::ZeroVector;
    double Total=0.;
    for(int I=Wrecked?0:LooseStart;I<Shards.Num();++I){
        auto& D=Shards[I];
        for(int Step=0;Step<Steps && !D.Settled;++Step){
            D.Velocity.Z-=981.*H;
            D.Velocity*=exp(-.51*H);
            D.Position+=D.Velocity*H;
            const double Rate=D.Spin.Size();
            if(Rate>.001) D.Rotation=(FQuat(D.Spin/Rate,Rate*H)*D.Rotation).GetNormalized();
            if(Water){
                if(D.Position.Z<ImpactFloor-D.Radius) D.Settled=true;
                continue;
            }
            FBox Bounds(ForceInit);
            for(const FVector& V:D.Hull) Bounds+=D.Position+D.Rotation.RotateVector(V);
            bool Contact=false;
            for(const auto& Wall:Walls){
                if(!Wall.Intersect(Bounds)) continue;
                // Remove only the inward velocity. No restitution or launch impulse.
                double Penetration=TNumericLimits<double>::Max();
                int Axis=0;
                for(int K=0;K<3;++K){
                    const double Depth=Wall.Min[K]-Bounds.Max[K];
                    const double Other=Wall.Max[K]-Bounds.Min[K];
                    const double Shift=FMath::Abs(Depth)<Other?Depth:Other;
                    if(FMath::Abs(Shift)<FMath::Abs(Penetration)){Axis=K;Penetration=Shift;}
                }
                FVector Correction=FVector::ZeroVector;
                Correction[Axis]=Penetration;
                Bounds=Bounds.ShiftBy(Correction);
                D.Position+=Correction;
                if(D.Velocity[Axis]*Penetration<0.) D.Velocity[Axis]=0.;
                D.Spin*=exp(-7.*H);
                Contact|=Axis==2 && Penetration>0.;
            }
            const double Depth=SurfaceZ(D.Position)-Bounds.Min.Z;
            if(Depth>=0.){
                Bounds=Bounds.ShiftBy(FVector(0,0,Depth));
                D.Position.Z+=Depth;
                D.Velocity.Z=0.;
                Contact=true;
            }
            bool Tipping=false;
            if(Depth>=0. && D.Spin.Size()<1.){
                // Tip an edge-balanced shard toward a lower centre of gravity.
                // Accept only orientations that lower it and clear adjacent walls.
                double Best=Bounds.Min.Z;
                FQuat Tilt=D.Rotation;
                for(int K=0;K<8;++K){
                    const double A=K*PI*.25;
                    const FQuat Trial=FQuat(FVector(cos(A),sin(A),0),H*2.85)*D.Rotation;
                    FBox Candidate(ForceInit);
                    for(const auto& V:D.Hull) Candidate+=D.Position+Trial.RotateVector(V);
                    if(Candidate.Min.Z<=Best+.005) continue;
                    const FBox Landing=Candidate.ShiftBy(FVector(0,0,Bounds.Min.Z-Candidate.Min.Z));
                    if(Walls.ContainsByPredicate([&](const FBox& Wall){return Wall.Intersect(Landing.ExpandBy(-.1));})) continue;
                    Tilt=Trial;
                    Best=Candidate.Min.Z;
                    Tipping=true;
                }
                D.Position.Z-=Best-Bounds.Min.Z;
                D.Rotation=Tilt;
            }
            if(Contact){
                const double Speed=D.Velocity.Size();
                D.Velocity*=FMath::Max(0.,1.-640.*H/FMath::Max(.01,Speed));
                D.Spin*=exp(-9.*H);
                if(!Tipping && Speed<6. && D.Spin.Size()<.05) D.Settled=true;
            }
        }
        auto* Chunk=Fragments[I];
        Chunk->SetWorldLocationAndRotation(D.Position,D.Rotation);
        Chunk->SetVisibility(!(Water && D.Settled));
        const double Weight=FMath::Clamp(D.Radius,20.,155.);
        Mean+=D.Position*Weight;
        Total+=Weight;
    }
    Mean/=FMath::Max(1.,Total);
    if(Water) Mean.Z=ImpactFloor;
    WreckFocus=FMath::Lerp(WreckFocus,Mean,1.-exp(-8.*Seconds));
}
