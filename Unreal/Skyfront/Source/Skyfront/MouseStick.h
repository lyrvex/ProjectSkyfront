#pragma once
#include <algorithm>
#include <cmath>

namespace SkyfrontSim
{
// Relative mouse movement in UE uses positive Y for up. Keep deflection
// until the pilot moves back or recentres, independent of the frame rate.
struct MouseStick
{
    static constexpr double Travel=180.;
    static constexpr double DeadZone=.06;
    double Right=0, Up=0;

    void Move(double X, double Y)
    {
        Right+=X/Travel;
        Up+=Y/Travel;
        const double Scale=std::max(1.,std::hypot(Right,Up));
        Right/=Scale;
        Up/=Scale;
    }
    void Center(){ Right=Up=0; }

    static double Axis(double Value)
    {
        const double T=std::clamp((std::abs(Value)-DeadZone)/(1.-DeadZone),0.,1.);
        return std::copysign(T*(.68+.32*T),Value);
    }
    double Pitch() const
    {
        // At the rim a small motion along the tangent is intentional. Keep the
        // full centre dead zone, but narrow it across an established turn.
        const double Across=Right*Right;
        const double Dead=DeadZone-.041*Across;
        const double T=std::clamp((std::abs(Up)-Dead)/(1.-Dead),0.,1.);
        const double Shape=T*(.68+.32*T);
        const double Rim=1.-(1.-T)*(1.-T);
        return std::copysign(Shape+(Rim-Shape)*Across,Up);
    }
    double Roll() const { return Axis(Right); }
};

// Raw deltas always accumulate at the target, including while changing direction.
// The HUD and the pilot both use the same rate-limited stick position.
struct DampedStick : MouseStick
{
    MouseStick Target;
    void Move(double X,double Y){ Target.Move(X,Y); }
    void Center(){ Target.Center(); MouseStick::Center(); }
    void Advance(double dt)
    {
        if(dt<=0.) return;
        const double x=Target.Right-Right,y=Target.Up-Up;
        const double distance=std::hypot(x,y);
        constexpr double rate=7.5, tau=.055, knee=rate*tau;
        const double linear=std::max(0.,(distance-knee)/rate);
        const double remaining=dt<=linear?distance-rate*dt:
            std::min(distance,knee)*std::exp(-(dt-linear)/tau);
        if(remaining<.0005){Right=Target.Right; Up=Target.Up; return;}
        const double fraction=1.-remaining/distance;
        Right+=x*fraction;
        Up+=y*fraction;
    }
};
}
