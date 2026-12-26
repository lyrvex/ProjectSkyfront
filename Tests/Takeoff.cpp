#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include "../Unreal/Skyfront/Source/Skyfront/MouseStick.h"
#include "../Unreal/Skyfront/Source/Skyfront/LandingGear.h"
#include <cassert>
#include <cstdio>

using namespace SkyfrontSim;

int main(){
    constexpr double Dt=1./120.;
    FlightState Straight;
    while(Straight.Distance<2450.){
        PilotStep(Straight,Dt,1.,0.,false,0.,true,0.);
        assert(Straight.Grounded && Straight.Height==0.);
    }
    assert(Straight.Speed>195.);
    std::printf("Neutral at runway end %.1f m/s\n",Straight.Speed);

    // A cancelled rotation should settle back on all wheels.
    FlightState Abort;
    LandingGear Nose;
    Abort.Speed=60.;
    for(int I=0;I<40;++I){
        PilotStep(Abort,Dt,.5,1.,false,0.,false,0.);
        Nose.Rotate(Dt,Abort,true);
    }
    assert(Abort.Grounded && Nose.PitchOffset>0.);
    for(int I=0;I<120;++I){
        PilotStep(Abort,Dt,0.,0.,true,0.,false,0.);
        Nose.Rotate(Dt,Abort,false);
    }
    assert(Abort.Grounded && Nose.PitchOffset==0. && Nose.PivotLift()==0.);

    for(double PullAt:{75.,90.}){
        FlightState F;
        LandingGear Gear;
        DampedStick Mouse;
        bool Pulled=false;
        double RotationAtLift=0.,LastPitch=0.;
        int LiftTick=0;
        for(int I=1;I<=2400;I++){
            if(!Pulled && F.Speed>=PullAt){
                Pulled=true;
                Mouse.Move(0.,180.);
            }
            Mouse.Advance(Dt);
            const bool OnWheels=F.Grounded;
            PilotStep(F,Dt,std::min(1.,I/300.),Mouse.Pitch(),false,0.,false,0.);
            const double Path=std::atan2(F.Climb,F.Speed);
            Gear.Rotate(Dt,F,Mouse.Pitch()>0.);
            const double BodyPitch=Gear.PitchOffset+Path;
            assert(std::abs(BodyPitch-LastPitch)<.004);
            if(LiftTick) assert(BodyPitch>=RotationAtLift-1e-8);
            LastPitch=BodyPitch;
            if(F.Grounded){
                assert(!LiftTick);
                const double AxleZ=1.6+Gear.PivotLift()-1.54*std::sin(BodyPitch)-1.237*std::cos(BodyPitch);
                assert(std::abs(AxleZ-.363)<1e-8);
            }else if(OnWheels){
                assert(Pulled && F.Distance<1200.);
                LiftTick=I;
                RotationAtLift=Gear.Rotation;
                assert(RotationAtLift>.02);
                std::printf("Pull at %.0f m/s, lift at %.1f m, rotation %.2f deg\n",PullAt,F.Distance,RotationAtLift*57.29578);
            }
            if(LiftTick && I-LiftTick==150){
                assert(Gear.Rotation==0. && F.Height>0.);
                break;
            }
        }
        assert(LiftTick && Gear.Rotation==0.);
    }
}
