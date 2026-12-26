#pragma once
#include "Runway.h"

namespace SkyfrontSim
{
enum class FlightMode {Free, Approach000, Approach180};

inline FlightMode NextMode(FlightMode Mode){
    if(Mode==FlightMode::Free) return FlightMode::Approach000;
    return Mode==FlightMode::Approach000?FlightMode::Approach180:FlightMode::Free;
}

// Set the initial conditions only. All subsequent inputs come from the pilot.
inline void StartApproach(FlightMode Mode,FlightState& F,double& East,double& Heading,double& Power){
    if(Mode==FlightMode::Free) return;
    constexpr double Distance=1600.,Speed=100.;
    const bool Reverse=Mode==FlightMode::Approach180;
    East=Reverse?Runway::End+Distance:Runway::Start-Distance;
    Heading=Reverse?180.*Runway::Degree:0.;
    Power=.04;
    F.Height=Runway::GlideHeight(Distance);
    F.Pitch=-3.*Runway::Degree;
    F.Speed=Speed*std::cos(F.Pitch);
    F.Climb=Speed*std::sin(F.Pitch);
    F.Axes.Reset(Heading,F.Pitch);
    F.Tracking=true;
    F.Grounded=false;
}

struct Touchdown {
    bool Recorded=false,OnStrip=false;
    double Sink=0.,Offset=0.,FromThreshold=0.;
    void Capture(FlightMode Mode,const FlightState& F,double East,double North){
        Recorded=true;
        OnStrip=Runway::Contains(East,North);
        Sink=F.TouchdownRate;
        Offset=std::abs(North);
        FromThreshold=Mode==FlightMode::Approach180?Runway::End-East:East-Runway::Start;
    }
};
}
