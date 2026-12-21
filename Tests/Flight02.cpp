#include "../Unreal/Skyfront/Source/Skyfront/Assist.h"
#include "../Unreal/Skyfront/Source/Skyfront/Archipelago.h"
#include <cassert>
#include <cstdio>
using namespace SkyfrontSim;
int main(){
    FlightState A,B;
    for(int i=0;i<960;i++){
        A.Step(1./120,1,0,false);
        B.Step(1./120,1,0,false,0,true);
    }
    fprintf(stderr,"Dry %.1f boost %.1f\n",A.Speed,B.Speed);
    assert(B.Speed>A.Speed*1.25);
    for(double Bank:{-.85,.85}){
        FlightState F;
        F.Height=800; F.Speed=150; F.Grounded=false;
        double Angle=0;
        for(int i=0;i<1200;i++){
            F.Step(1./120,.25,AssistedStick(F,0,.25,Bank),false,Bank);
            Angle+=F.TurnRate/120;
        }
        fprintf(stderr,"Turn %.2f rad g %.2f height %.1f\n",Angle,F.Load,F.Height);
        assert(Angle*Bank>0 && F.Load>1.3 && std::abs(F.Height-800)<20);
    }
    FlightState Slow; Slow.Grounded=false; Slow.Height=500; Slow.Speed=56;
    for(int i=0;i<120;i++) Slow.Step(1./120,0,1,false);
    assert(Slow.Stall);
    for(int i=0;i<180;i++) Slow.Step(1./120,1,AssistedStick(Slow,-1,1),false);
    assert(!Slow.Stall);
    // Check both runway edges and the grade under the taxiways and apron.
    for(int X=-50;X<=2450;X+=25)
        for(double Y:{-30.,0.,30.,77.,214.})
            assert(std::abs(GroundAt(X,Y)+.012)<1.e-6);
    assert(GroundAt(13000,13000)==Sea && GroundAt(3900,-2850)>350);
    puts("PASS");
}
