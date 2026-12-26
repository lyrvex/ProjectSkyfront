#pragma once
#include <algorithm>
namespace SkyfrontSim {
struct ReleaseFrame {
    double delay,freeTime,drop;
    bool burning,ignition;
    ReleaseFrame(int rail,double age,double dt){
        delay=rail<2?0.:.12;
        freeTime=std::clamp(delay-age,0.,dt);
        drop=freeTime*(2.5+9.81*(age+freeTime*.5));
        burning=age+dt>delay+1.e-8;
        ignition=burning && age<=delay+1.e-8;
    }
};
inline int GunCycle(double& wait,double dt,bool trigger,int ammo){
    if(!trigger || ammo<=0){wait=std::max(0.,wait-dt);return 0;}
    wait-=dt;
    int rounds=0;
    while(rounds<ammo && wait< -1.e-9){wait+=.01;++rounds;}
    if(rounds==ammo)wait=std::max(0.,wait);
    return rounds;
}
}
