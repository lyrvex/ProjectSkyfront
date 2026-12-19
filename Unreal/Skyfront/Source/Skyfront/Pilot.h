#pragma once
#include "Assist.h"

namespace SkyfrontSim
{
// Roll inertia in degrees. Bound both angular acceleration and the reversal rate.
inline void RollStep(double Dt,double Input,double& Bank,double& Rate)
{
    const double Target=76.*Input;
    const double Request=std::clamp(3.35*(Target-Bank),-57.,57.);
    Rate+=Dt*std::clamp(6.7*(Request-Rate),-128.,128.);
    Bank=std::clamp(Bank+Dt*Rate,-81.,81.);
}

// Pilot commands normal acceleration with the virtual stick. The pitch rate
// is continuous through vertical and inverted flight. No manoeuvre selection.
inline void PilotStep(FlightState& F,double Dt,double Power,double Input,bool Brake,
                      double Bank,bool Burner,double Ground)
{
    constexpr double G=9.81, Mass=13500.;
    const double Path=std::atan2(F.Climb,F.Speed);
    const double Height=F.Height-Ground;
    const double V=std::hypot(F.Speed,F.Climb);
    const double Speed=std::max(V,52.);
    // Use wheel/flare dynamics for slow, shallow approaches. A diagonal dive
    // must keep its momentum all the way to impact or recovery.
    if(F.Grounded || (Height<26. && V<104. && std::abs(Path)<.24 && std::abs(Bank)<.32)){
        const double Previous=F.TurnRate;
        F.Step(Dt,Power,AssistedStick(F,Input,Power,Bank,Ground),Brake,Bank,Burner,Ground);
        F.PitchRate=F.Grounded?0.:(std::atan2(F.Climb,F.Speed)-Path)/Dt;
        F.Incidence=0.;
        F.TurnRate=Previous+(F.TurnRate-Previous)*std::min(1.,Dt*5.);
        return;
    }
    const double Authority=std::clamp((V-39.)/50.,0.,1.);
    F.Stall=V<57.;
    const double Side=std::sin(Bank);
    const double Upright=std::cos(Bank);
    const double Pull=std::max(0.,Input);
    const double Push=std::min(0.,Input);
    // Negative stick retains vertical authority at bank and cannot cancel
    // the turn. Back pressure progressively tightens the turn.
    const double VerticalG=Pull*7.1*Upright+Push*4.65*(.9+.1*Upright);
    const double SideG=Side*(1.55+.72*std::abs(Side)+5.15*Pull);
    // Do not trim against a pilot holding a slight downward input in a turn.
    const double Trim=std::max(0.,1.-std::abs(Input)*12.)*Upright*Upright;
    const double Gravity=std::cos(Path);
    const double Level=std::clamp(-1.06*std::sin(Path)*Gravity,-.255,.255);
    const double Desired=std::clamp((VerticalG*Authority-(1.-Authority)*Gravity)*G/Speed
        +Authority*Trim*Level,-.46,.60);
    const double Response=4.5+4.*Side*Side;
    F.PitchRate+=Dt*std::clamp(Response*(Desired-F.PitchRate),-1.65,1.65);
    const double Angle=Path+F.PitchRate*Dt;
    const double Turn=G*SideG*Authority*std::cos(Angle)/Speed;
    F.TurnRate+=Dt*std::clamp(4.1*(Turn-F.TurnRate),-.66,.66);
    const double Normal=std::cos(Angle)+V*F.PitchRate/G;
    F.Load=std::copysign(std::hypot(Normal,V*F.TurnRate/G),Normal);
    // Local angle of attack is signed. Lateral load belongs in the drag
    // budget, never in the elevator response. The airframe leads the path.
    const double Demand=Input*(Input<0. ? .161 : .139)*Authority;
    const double AoA=Demand*std::clamp(205./Speed,.78,1.12);
    F.Incidence+=(AoA-F.Incidence)*(1.-std::exp(-10.*Dt));
    F.Boost+=((Burner && Power>.94 && !Brake ? 1.:0.)-F.Boost)*std::min(1.,Dt*4.);
    const double Thrust=(115000.+56000.*F.Boost)*Power;
    const double Drag=29.4*V*V*.031+2450.*F.Load*F.Load;
    const double Next=std::max(0.,V+Dt*((Thrust-Drag)/Mass-G*std::sin(Angle)));
    F.Pitch=Angle;
    F.Speed=Next*std::cos(Angle);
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