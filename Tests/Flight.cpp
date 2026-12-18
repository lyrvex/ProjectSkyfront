#include "../Unreal/Skyfront/Source/Skyfront/FlightState.h"
#include <cassert>
#include <cstdio>
int main()
{
    SkyfrontSim::FlightState F;
    constexpr double Dt = 1.0/120;
    for(int i=0;i<1200;i++) F.Step(Dt,0,0,false);
    assert(F.Grounded && F.Speed==0);
    for(int i=0;i<2400 && F.Grounded;i++) F.Step(Dt,1,F.Speed>75 ? 1:0,false);
    assert(!F.Grounded && F.Distance<1200);
    std::printf("Liftoff %.1f m, %.1f m/s\n",F.Distance,F.Speed);
    for(int i=0;i<360;i++) F.Step(Dt,0.45,0.6,false);
    assert(F.Height>1);
    for(int i=0;i<3600 && !F.Grounded;i++)
    {
        double demand = F.Height>4 ? -3.0 : -1.0;
        F.Step(Dt,0.1,0.38+0.12*(demand-F.Climb),false);
    }
    assert(F.Grounded && F.TouchdownRate>0 && F.TouchdownRate<3);
    for(int i=0;i<3600;i++) F.Step(Dt,0,0,true);
    std::printf("Touchdown %.2f m/s, stop %.1f m\n",F.TouchdownRate,F.Distance);
    assert(F.Speed==0 && F.Grounded);
}
