#pragma once
#include "Assist.h"

namespace SkyfrontSim
{
// Dynamic pressure increases damping above cruise speed. No angle target.
inline double AirResponse(double v){
    return std::clamp(.32+v/205.,.32,1.)/(1.+.42*std::max(0.,v*v/40000.-1.));
}
inline void RollStep(double dt,double input,double& bank,double& rate,double speed=150.)
{
    const double response=AirResponse(speed);
    const double target=input*(.58+.42*std::abs(input))*84.*response;
    rate+=dt*std::clamp((target-rate)*(input==0.?10.:6.),-154.*response,154.*response);
    bank+=rate*dt;
}

inline void PilotStep(FlightState& F,double Dt,double Power,double Input,bool Brake,
                      double Bank,bool Burner,double Ground,double Pedal=0.,double RollRate=0.)
{
    constexpr double G=9.81, Mass=13500.;
    const double Path=std::atan2(F.Climb,F.Speed);
    const double Height=F.Height-Ground;
    const double V=std::hypot(F.Speed,F.Climb);
    const double Speed=std::max(V,52.);
    const double Side=std::sin(Bank), Upright=std::cos(Bank);
    auto& Q=F.Axes;
    if(!F.Tracking) Q.Reset(0.,Path);
    // Roll input resets on the wheels. Clear the matching reference twist
    // without changing runway heading after a half-loop and half-roll.
    else if(F.Grounded) Q.Reset(std::atan2(Q.North(),Q.East()),Path);
    const double BodyUp=Q.UpZ()*Upright+Q.RightZ()*Side;
    if(F.Grounded || (Height<26. && V<104. && std::abs(Path)<.24 && BodyUp>.95)){
        const double Yaw=std::atan2(Q.North(),Q.East());
        const double Tilt=std::atan2(Q.UpZ()*Side-Q.RightZ()*Upright,BodyUp);
        F.Step(Dt,Power,AssistedStick(F,Input,Power,Tilt,Ground),Brake,Tilt,Burner,Ground);
        F.PitchRate=F.Grounded?0.:(std::atan2(F.Climb,F.Speed)-Path)/Dt;
        F.Incidence=0.;
        F.TurnRate+=Pedal*.24*std::min(1.,V/10.);
        // A half loop followed by a half roll can land upright with both
        // reference axes inverted. Preserve that twist through the flare.
        const double half=.5*std::atan2(Q.RightZ(),Q.UpZ());
        const double c=std::cos(half),s=std::sin(half);
        Q.Reset(Yaw+F.TurnRate*Dt,std::atan2(F.Climb,F.Speed));
        Q={Q.x*c+Q.w*s,Q.y*c+Q.z*s,Q.z*c-Q.y*s,Q.w*c-Q.x*s};
        F.Tracking=true;
        return;
    }
    F.Tracking=true;
    const double Authority=std::clamp((V-39.)/50.,0.,1.);
    F.Stall=V<57.;
    const double Pull=std::max(0.,Input),Push=std::min(0.,Input);
    const double Trim=std::max(0.,1.-std::abs(Input)*12.);
    const double Slow=(1.-Authority)*G/Speed;
    const double Level=std::clamp(-1.06*Q.Rise(),-.255,.255)*Trim*Authority-Slow;
    // Rotate pull and pedals with the wings. Keep downward authority during
    // banked pushes and smoothly reverse it as the jet rolls inverted.
    const double PushAxis=std::clamp(Upright*5.,-1.,1.);
    const double Gain=Authority*G/Speed;
    const double RollDrag=AirResponse(V);
    const double VerticalG=Pull*7.1*Upright+Push*4.65*PushAxis;
    const double SideG=Side*(5.15*Pull+6.7*Push*(1.-PushAxis*PushAxis));
    const double WingTilt=Q.UpZ()*Side-Q.RightZ()*Upright;
    const double Coordinated=Gain*WingTilt*(1.55+.72*std::abs(WingTilt))*(1.-std::abs(Pedal));
    const double Rudder=.29*Pedal*RollDrag*std::min(1.,V/40.);
    const double Desired=std::clamp(VerticalG*Gain+Level*Q.UpZ()-Rudder*Side-Coordinated*Q.RightZ(),-.55,.60);
    const double Lateral=std::clamp(SideG*Gain+Level*Q.RightZ()+Rudder*Upright+Coordinated*Q.UpZ(),-.60,.60);
    const double Response=4.5+4.*Side*Side;
    F.PitchRate+=Dt*std::clamp(Response*(Desired-F.PitchRate),-1.65,1.65);
    F.TurnRate+=Dt*std::clamp(5.*(Lateral-F.TurnRate),-1.2,1.2);
    Q.Advance(F.PitchRate*Dt,F.TurnRate*Dt);
    const double Normal=Q.UpZ()+V*F.PitchRate/G;
    const double Cross=Q.RightZ()+V*F.TurnRate/G;
    F.Load=std::copysign(std::hypot(Normal,Cross),Normal*Upright+Cross*Side);
    const double Demand=Input*(Input<0. ? .161 : .139)*Authority;
    F.Incidence+=(Demand*std::clamp(205./Speed,.78,1.12)-F.Incidence)*(1.-std::exp(-10.*Dt));
    F.Boost+=((Burner && Power>.94 && !Brake ? 1.:0.)-F.Boost)*std::min(1.,Dt*4.);
    const double Thrust=(115000.+56000.*F.Boost)*Power;
    const double Drag=29.4*V*V*(.031+.006*std::abs(RollRate)/84.+.009*Pedal*Pedal)+2450.*F.Load*F.Load;
    const double Next=std::max(0.,V+Dt*((Thrust-Drag)/Mass-G*Q.Rise()));
    F.Pitch=std::asin(std::clamp(Q.Rise(),-1.,1.));
    F.Speed=Next*std::hypot(Q.East(),Q.North());
    F.Climb=Next*Q.Rise();
    F.Distance+=Dt*F.Speed;
    F.Height+=Dt*F.Climb;
    if(F.Height<=Ground){
        F.TouchdownRate=-F.Climb;
        F.Height=Ground;
        F.Climb=0.;
        F.Grounded=true;
    }
}
}
