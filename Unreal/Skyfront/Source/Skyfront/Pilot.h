#pragma once
#include "Assist.h"

namespace SkyfrontSim
{
inline void RollStep(double Dt,double Input,double& Bank,double& Rate)
{
    Rate+=Dt*(81.*(76.*Input-Bank)-18.*Rate);
    Bank+=Dt*Rate;
}

// Mouse assist commands a flight path. Integrate along that path so a
// vertical climb has zero horizontal speed without losing all airspeed.
inline void PilotStep(FlightState& F,double Dt,double Power,double Input,bool Brake,
                      double Bank,bool Burner,double Ground,bool Unrestricted=false)
{
    constexpr double Vertical=1.5707963267948966, G=9.81, Mass=13500.;
    const double Path=std::atan2(F.Climb,F.Speed);
    const bool Inverted=F.Speed<0.;
    const double Height=F.Height-Ground;
    // Keep fine runway control for shallow approaches and rotation.
    // Never switch to the runway trim law in a steep dive.
    if(F.Grounded || (Height<26. && std::abs(Path)<.24 && std::abs(Bank)<.32)){
        F.Step(Dt,Power,AssistedStick(F,Input,Power,Bank,Ground),Brake,Bank,Burner,Ground);
        return;
    }
    const double V=std::hypot(F.Speed,F.Climb);
    const double Authority=std::clamp((V-42.)/35.,0.,1.);
    F.Stall=V<57.;
    // Allow slight lateral mouse jitter at full deflection.
    const double Command=std::abs(Input)>.995 ? std::copysign(Vertical,Input)
                                              : Vertical*Input*(.18+.82*std::abs(Input));
    const double Side=std::sin(Bank);
    // Tilt the pull vector with the airframe. At high bank, back pressure
    // produces mostly a heading change, with little world-up acceleration.
    const double Upright=std::cos(Bank);
    const double Target=Authority*Command*Upright*Upright-(1.-Authority)*.55;
    const double Limit=std::min(.78,8.*G/std::max(V,1.));
    const double Error=Target-Path;
    // Settle exactly at the command instead of creeping towards it forever.
    const double Demand=std::abs(Error)<.002 ? Error : Error*std::min(1.,Dt*6.);
    // L selects pitch rate control. Signed horizontal velocity carries the
    // flight path through the zenith, inverted flight and the bottom arc.
    double Delta=std::clamp(Demand,-Limit*Dt,Limit*Dt);
    if(Unrestricted){
        const double Rate=Input*Upright*Authority*Limit;
        Delta=Dt*(Rate-(1.-Authority)*G*std::cos(Path)/std::max(V,10.));
    }else if(Inverted){
        // Finish the positive pull through inverted flight before resuming assist.
        Delta=Limit*Dt;
    }
    const double Angle=Path+Delta;
    const double Curvature=std::clamp(1.65*G*std::tan(Bank)/std::max(V,75.),-.68,.68);
    const double Pull=Input*Side*Limit;
    const double TurnLimit=std::min(.82,9.*G/std::max(V,75.));
    F.TurnRate=std::clamp(Curvature+Pull,-TurnLimit,TurnLimit)*Authority*std::cos(Angle);
    const double Normal=std::cos(Angle)+V*Delta/(G*Dt);
    F.Load=std::copysign(std::hypot(Normal,V*F.TurnRate/G),Normal);
    F.Boost+=((Burner && Power>.94 && !Brake ? 1.:0.)-F.Boost)*std::min(1.,Dt*4.);
    const double Thrust=(115000.+56000.*F.Boost)*Power;
    const double Drag=29.4*V*V*.028+1800.*F.Load*F.Load;
    const double Next=std::max(0.,V+Dt*((Thrust-Drag)/Mass-G*std::sin(Angle)));
    F.Pitch=Angle;
    F.Speed=std::abs(std::cos(Angle))<1.e-10 ? 0. : Next*std::cos(Angle);
    F.Climb=Next*std::sin(Angle);
    F.Distance+=Dt*std::abs(F.Speed);
    F.Height+=Dt*F.Climb;
    if(F.Height<=Ground){
        F.TouchdownRate=-F.Climb;
        F.Height=Ground;
        F.Climb=0.;
        F.Grounded=true;
    }
}
}
