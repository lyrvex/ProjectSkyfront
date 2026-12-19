#pragma once
#include "FlightState.h"

namespace SkyfrontSim
{
// Beginner mode: compensate weight and gently return to level flight.
inline double AssistedStick(const FlightState& State, double Input, double Power, double BankRad=0, double Ground=0)
{
    if (State.Grounded) return Input * std::clamp((State.Speed-35.)/40.,0.,1.);
    const double V=std::max(40.,State.Speed);
    const double RequiredCL=13500*9.81/(29.4*V*V*std::max(.4,std::cos(BankRad)));
    const double Trim=(RequiredCL-.30)/.945;
    const double Demand=Input*(Input>0?(14.+std::clamp((V-95.)*.32,0.,45.)):(State.Height-Ground<14?2.5:std::clamp((V-70.)*.24,9.,38.)));
    const double Correction=(Demand-State.Climb)*std::clamp(650./(V*V),.004,.14);
    if(State.Stall && Input<=0) return -.35;
    return std::clamp(Trim+Correction-.03*Power*std::min(1.,8000./(V*V)),-1.,1.);
}
}

