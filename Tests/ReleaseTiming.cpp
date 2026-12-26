#include "../Unreal/Skyfront/Source/Skyfront/ReleaseTiming.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
    using namespace SkyfrontSim;
    for(int hz:{15,25,30,60,90,120,144,240}){
        double wait=0,dt=1./hz;
        int fired=0;
        for(int i=0;i<hz;i++)fired+=GunCycle(wait,dt,true,240-fired);
        assert(fired==100);
        assert(GunCycle(wait,dt,false,1)==0);
        for(int rail=0;rail<6;rail++){
            int flashes=0;
            double drop=0;
            for(int i=0;i<hz;i++){
                ReleaseFrame f(rail,i*dt,dt);
                if(f.ignition)flashes++;
                assert(f.burning==(rail<2 || (i+1)*dt>.12000001));
                drop+=f.drop;
            }
            assert(flashes==1);
            assert(std::abs(drop-(rail<2?0.:.370632))<1e-8);
        }
    }
    puts("Release timing and gun cycle OK");
}
