#pragma once
#include <algorithm>
#include "FlightState.h"
namespace SkyfrontSim
{
struct LandingGear
{
    bool Collapsed=false;
    void Slide(FlightState& Flight,double Dt){
        Flight.Boost=0.;
        Flight.Speed=std::max(0.,Flight.Speed-Dt*(8.+.00045*Flight.Speed*Flight.Speed));
        Flight.Pitch*=std::exp(-8.*Dt);
        Down=false;
        Extension=std::max(0.,Extension-Dt*3.5);
    }

    // On the runway the body rotates about the main wheels. After liftoff
    // the rising flight path gradually takes over that pitch.
    double Rotation=0.,PitchOffset=0.;
    void Rotate(double Dt,const FlightState& Flight,bool Pulling){
        const bool OnRunway=Flight.Grounded && !Collapsed;
        if(!OnRunway && Rotation==0.) return;
        const double Path=std::atan2(Flight.Climb,Flight.Speed);
        const double Target=Pulling?std::clamp(Flight.Pitch,0.,.105):0.;
        Rotation+=std::clamp(Target-Rotation,-.18*Dt,OnRunway?.24*Dt:0.);
        PitchOffset=std::max(0.,Rotation-std::max(0.,Path));
        if(PitchOffset==0.) Rotation=0.;
    }
    double PivotLift() const {
        // Main axle in naval_e.py is 1.54 m aft and 1.237 m below the origin.
        return 1.54*std::sin(PitchOffset)+1.237*(std::cos(PitchOffset)-1.);
    }

    double Extension=1.;
    bool Down=true,Manual=false;
    void Toggle(bool Grounded){
        if(Grounded) return;
        Down=!Down;
        Manual=true;
    }
    void Step(double Dt,bool Grounded,double Clearance,double Climb,double Speed){
        if(Grounded){
            Manual=false;
            Down=true;
        }else if(!Manual){
            if(Clearance>35. && Climb>=0.) Down=false;
            if(Climb<0. && Clearance<60. && Speed<135.) Down=true;
        }
        // Keep enough time to extend even when the pilot has selected gear up.
        if(Climb<0. && Clearance<8.-Climb*2.5) Down=true;
        Extension=std::clamp(Extension+(Down?Dt:-Dt)/2.,0.,1.);
    }
};
}
