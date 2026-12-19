#include "../Unreal/Skyfront/Source/Skyfront/Assist.h"
#include <cassert>
#include <cstdio>
int main(){
    SkyfrontSim::FlightState F;
    double peak=0;
    bool airborne=false;
    for(int i=0;i<7200;i++){
        double power=i<1540?std::min(1.,i/300.):0.;
        double stick=i<1540?(F.Speed>75?1.:0.):(i<1640?0.:-1.);
        F.Step(1./120,power,SkyfrontSim::AssistedStick(F,stick,power),airborne && F.Grounded);
        airborne|=!F.Grounded;
        peak=std::max(peak,F.Height);
    }
    fprintf(stderr,"Peak %.2f touchdown %.2f distance %.1f final speed %.2f\n",peak,F.TouchdownRate,F.Distance,F.Speed);
    assert(airborne && F.Grounded && F.TouchdownRate<6 && F.Distance<2450 && F.Speed==0);
}

