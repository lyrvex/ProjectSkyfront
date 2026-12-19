#include "../Unreal/Skyfront/Source/Skyfront/LandingGear.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
    SkyfrontSim::LandingGear gear;
    auto run=[&](int count,double height,double climb,double speed){
        for(int i=0;i<count;i++) gear.Step(1./120.,false,height,climb,speed);
    };
    gear.Toggle(true);
    assert(gear.Down && !gear.Manual);
    run(120,36,2,100);
    assert(!gear.Down && std::abs(gear.Extension-.5)<.00001);
    run(121,50,5,105);
    assert(gear.Extension==0);
    run(30,53,-2,160);
    assert(!gear.Down);
    run(241,53,-2,98);
    assert(gear.Down && gear.Extension==1);
    gear.Toggle(false);
    run(241,70,0,108);
    assert(gear.Manual && gear.Extension==0);
    run(241,28,-9,152);
    assert(gear.Down && gear.Extension==1);
    gear.Step(.01,true,0,0,0);
    assert(!gear.Manual && gear.Down);
    puts("LandingGear PASS");
}
