#pragma once
#include <algorithm>
namespace SkyfrontSim
{
struct LandingGear
{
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
