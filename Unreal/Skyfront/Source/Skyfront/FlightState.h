#pragma once
#include <algorithm>
#include <cmath>

namespace SkyfrontSim
{
struct FlightState
{
    double Distance=0, Height=0, Speed=0, Climb=0, Pitch=0;
    double TouchdownRate=0, Load=1, Boost=0, TurnRate=0;
    double PitchRate=0., Incidence=0.;
    bool Grounded=true, Stall=false;

    // SI units, lateral acceleration from the tilted lift vector.
    void Step(double Dt, double Throttle, double Stick, bool Brake,
              double BankRad=0, bool Burner=false, double Floor=0)
    {
        constexpr double Mass=13500, Gravity=9.81;
        const double Path=std::atan2(Climb,std::max(Speed,1.0));
        double Target=(Grounded?0.:Path+.04)+.21*std::clamp(Stick,-1.,1.);
        if(!Grounded && Speed<68 && Stick>.7) Target+=.13;
        Pitch+=(std::clamp(Target,Grounded?0.:-.6,.6)-Pitch)*std::min(1.,Dt*3);
        const double Alpha=Pitch-Path;
        const double Excess=std::max(0.,std::abs(Alpha)-.275);
        Stall=!Grounded && Excess>0;
        const double CL=std::clamp(.12+4.5*Alpha,-1.2,1.35)*std::max(.32,1.-Excess*4);
        const double QArea=29.4*(Speed*Speed+Climb*Climb);
        const double Lift=std::clamp(QArea*CL,-3.*Mass*Gravity,7.*Mass*Gravity);
        const double Drag=QArea*(.028+.06*CL*CL+.42*Excess);
        Boost+=((Burner && Throttle>.94 && !Brake ? 1.:0.)-Boost)*std::min(1.,Dt*4.);
        const double Thrust=(115000+56000*Boost)*std::clamp(Throttle,0.,1.);
        const double Roll=Grounded?(Brake?5.:.25):0.;
        const double VerticalLift=Lift*std::cos(BankRad);
        TurnRate=Grounded?0.:Lift*std::sin(BankRad)/(Mass*std::max(30.,Speed));
        Load=Grounded?1.:(Lift+Thrust*std::sin(Alpha))/(Mass*Gravity);
        Speed=std::max(0.,Speed+Dt*((Thrust*std::cos(Pitch)-Drag*std::cos(Path)-VerticalLift*std::sin(Path))/Mass-Roll));
        Climb+=Dt*((VerticalLift*std::cos(Path)+Thrust*std::sin(Pitch)-Drag*std::sin(Path))/Mass-Gravity);
        Height+=Dt*Climb;
        Distance+=Dt*Speed;
        if(Height<=Floor){
            if(!Grounded) TouchdownRate=-Climb;
            Height=Floor;
            Climb=0;
            Grounded=true;
        }else Grounded=false;
    }
};
}
