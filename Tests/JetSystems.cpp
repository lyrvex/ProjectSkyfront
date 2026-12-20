#include "../Unreal/Skyfront/Source/Skyfront/JetSystems.h"
#include <cassert>
#include <cstdio>
using namespace SkyfrontSim;

int main(){
    for(int K=0;K<2;++K){
        JetSystems S;
        S.WingHit(K,4.67);
        assert(!S.Unit[K].Leak && S.Available(1.)==1.);
        S.WingHit(K,4.);
        S.Step(1.,0.,false);
        assert(S.Unit[K].Fuel<1. && S.Unit[1-K].Fuel==1. && S.Control()==1.);
        S.WingHit(K,3.5);
        assert(S.Control()<1. && S.Available(1.)==1.);
        S.WingHit(K,2.68);
        const double Sign=K?1.:-1.;
        assert(Sign*S.Roll(0.,K?0.:.88,K?.88:0.,int(Sign))>0.);
        assert(Sign*S.Roll(-Sign,K?0.:.88,K?.88:0.,int(Sign))<0.);
        assert(S.Available(.8)==.4 && S.Unit[K].Fire>0. && (K?S.Yaw(1.)>0.:S.Yaw(1.)<0.));
        for(int I=0;I<13*120;++I) S.Step(1./120.,1.,true);
        assert(S.Unit[K].Fire==0. && !S.Unit[K].Running());
        S.WingHit(K,2.1);
        assert(S.Unit[K].Fire==0.);
        S.WingHit(1-K,2.5);
        assert(S.Available(1.)==0. && S.Yaw(1.)==0.);
        S={};
        S.WingHit(K,4.);
        for(int I=0;I<84*120;++I) S.Step(1./120.,0.,false);
        assert(S.Unit[K].Fuel==0. && S.Available(1.)==.5 && S.Unit[K].Fire==0.);
    }
    puts("JetSystems PASS");
}
