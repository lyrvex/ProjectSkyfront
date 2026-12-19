#pragma once
#include "FlightState.h"

namespace SkyfrontSim
{
// Beginner mode: compensate weight and gently return to level flight.
inline double AssistedStick(const FlightState& State, double Input, double Power)
{
    if (State.Grounded) return Input * std::clamp((State.Speed-35.)/40.,0.,1.);
    const double V=std::max(40.,State.Speed);
    const double RequiredCL=13500*9.81/(29.4*V*V);
    const double Trim=(RequiredCL-.30)/.945;
    const double Demand=Input*(Input>0?14.:(State.Height<14?2.5:9.));
    const double Correction=(Demand-State.Climb)*std::clamp(650./(V*V),.01,.14);
    return std::clamp(Trim+Correction-.03*Power,-1.,1.);
}
}
