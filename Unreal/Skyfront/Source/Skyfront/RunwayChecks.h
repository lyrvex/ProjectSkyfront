#pragma once
#include "Runway.h"
#include "MouseStick.h"

namespace SkyfrontSim::Runway
{
// Scenarios for -SkyTest -SkyRunwayChecks. Use the same controls and collision
// sweep as a normal flight, starting just before the event being checked.
struct Trial {
    double Direction, Sink;
    bool Brake, Grass, ExpectDamage;

    double Beyond(double X) const {return Direction>0.?X-End:Start-X;}
    void Setup(FlightState& F,double& X,double& Heading) const {
        Heading=Direction<0.?3.141592653589793:0.;
        X=Sink>0.?(Grass?End+200.:1200.):(Direction>0.?End-35.:Start+35.);
        F.Speed=Sink>0.?80.:225.;
        F.Grounded=Sink==0.;
        F.Height=Surface(X,0.).Height+(F.Grounded?0.:.01);
        F.Climb=-Sink;
        F.Pitch=std::atan2(F.Climb,F.Speed);
        F.Axes.Reset(Heading,F.Pitch);
        F.Tracking=true;
    }
    void Drive(double X,DampedStick& Stick,double& Power,bool& Braking) const {
        Braking=Brake && Beyond(X)>0.;
        Power=Sink>0. || Braking?0.:1.;
        if(!Brake && Sink==0. && Beyond(X)>250. && Stick.Target.Up==0.) Stick.Move(0.,180.);
    }
    bool Passed(double X,const FlightState& F,const LandingGear& Gear) const {
        if(Gear.Collapsed!=ExpectDamage) return false;
        if(Sink>0.) return F.Grounded && std::abs(F.TouchdownRate-Sink)<.3 &&
            (ExpectDamage?Gear.Extension<.01:Gear.Extension>.99);
        if(Beyond(X)<250.) return false;
        return Brake?(F.Grounded && F.Speed<1.):(!F.Grounded && F.Height>1.);
    }
};
constexpr Trial Trials[]={
    {1.,0.,true,false,false},{-1.,0.,true,false,false},
    {1.,0.,false,false,false},{-1.,0.,false,false,false},
    {1.,3.,false,true,false},{1.,5.,false,true,true},{1.,5.,false,false,false}
};
}
