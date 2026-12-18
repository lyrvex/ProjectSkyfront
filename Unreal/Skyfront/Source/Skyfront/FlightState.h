#pragma once
#include <algorithm>
#include <cmath>

namespace SkyfrontSim
{
// Longitudinal prototype in SI units. Flat runway, constant mass, no wind.
struct FlightState
{
    double Distance = 0, Height = 0, Speed = 0, Climb = 0, Pitch = 0;
    double TouchdownRate = 0;
    bool Grounded = true;

    void Step(double Dt, double Throttle, double Stick, bool Brake)
    {
        constexpr double Mass = 13500, Gravity = 9.81;
        const double Path = std::atan2(Climb, std::max(Speed, 1.0));
        const double Target = (Grounded ? 0.0 : Path + 0.04) + 0.21 * std::clamp(Stick,-1.0,1.0);
        Pitch += (std::clamp(Target, Grounded ? 0.0 : -0.6, 0.6) - Pitch) * std::min(1.0, Dt*3);
        const double Alpha = Pitch - Path;
        const double CL = std::clamp(0.12 + 4.5*Alpha,-1.2,1.35);
        const double QArea = 0.6125 * 48 * (Speed*Speed + Climb*Climb);
        const double Lift = QArea * CL;
        const double Drag = QArea * (0.028 + 0.06*CL*CL);
        const double Thrust = 115000 * std::clamp(Throttle,0.0,1.0);
        const double Roll = Grounded ? (Brake ? 5.0 : 0.25) : 0;
        Speed = std::max(0.0, Speed + Dt*((Thrust*std::cos(Pitch)-Drag*std::cos(Path)-Lift*std::sin(Path))/Mass-Roll));
        Climb += Dt*((Lift*std::cos(Path)+Thrust*std::sin(Pitch)-Drag*std::sin(Path))/Mass-Gravity);
        Height += Dt*Climb;
        Distance += Dt*Speed;
        if (Height <= 0)
        {
            if (!Grounded) TouchdownRate = -Climb;
            Height = Climb = 0;
            Grounded = true;
        }
        else Grounded = false;
    }
};
}
