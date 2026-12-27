#include "../Unreal/Skyfront/Source/Skyfront/Operations.h"
#include <cassert>
#include <cstdio>
using namespace Ops;
struct Front {
    double sink=0.,shear=0.,Down=0.,wind=0.;
    bool Closed(double,double)const{return false;}
    void Sample(double x,double,double,double){
        const double t=(Sites[0].touch().x-x)/2150.;
        Down=std::abs(t-.5)<.01?sink:0.;
        wind=3.+t*shear;
    }
    double Wind()const{return wind;}
};
static void arrivals(){
    for(bool alternate:{false,true}){
        World w;w.ground=false;
        auto& b=w.bases[0];auto& j=w.jets[0];
        b.owner=0;j.base=0;j.side=0;j.p=Sites[0].gate();j.enter(Final);
        w.bases[1].weatherHold=!alternate;
        b.sampleApproach(Sites[0],Front{0.,19.});
        assert(!b.canLand() && b.open());
        b.sampleApproach(Sites[0],Front{7.,0.});
        assert(!b.canLand() && b.downburst==7.);
        const auto initial=j.p;
        for(int k=0;k<120;++k)w.stepJet(0,.05);
        assert(j.phase==Return && j.p.z>initial.z+140 && j.p.x>initial.x);
        assert(b.owner==-1 && j.base==int(alternate) && w.diverts==int(alternate));
        if(!alternate){
            j.p=Sites[0].gate();j.missedClimb=0.;w.traffic();assert(b.owner==-1);
            b.sampleApproach(Sites[0],Front{});w.traffic();assert(b.owner==0);
        }
    }
    int n=0;
    for(int field:{0,1,2})for(auto task:{Patrol,Supply})for(double wind:{-12.,12.})for(double dt:{.01,.04,.05}){
        World w;w.ground=false;
        auto& b=w.bases[field];auto& j=w.jets[0];const auto& site=Sites[field];
        b.owner=0;b.gateWind=wind;b.crosswind=wind*.5;b.downburst=4.;
        j.job=task;j.side=site.side;j.base=field;j.p=site.gate();j.enter(Final);
        for(int k=0;k<6000 && j.phase==Final;k++){
            const double last=j.p.z;
            w.stepJet(0,dt);
            assert(j.p.z<=last+.0001 && j.p.z>=1.6);
            if(k==0)assert(std::sin(j.yaw)*wind<0.);
        }
        assert(j.phase==Brake && dist(j.p,site.touch())<.01 && std::abs(std::sin(j.yaw))<.001);
        ++n;
    }
    std::printf("%d wind approaches, shear, missed approaches and recovery OK\n",n);
}
int main(){
    arrivals();
    setvbuf(stdout,nullptr,_IONBF,0);World w;w.enabled=true;
    int seen[12]={};
    for(int k=0;k<24000;k++){
        w.step(.05);
        for(int i=0;i<Count;i++){
            auto& j=w.jets[i];seen[j.phase]++;
            if(j.phase==Taxi || j.phase==Roll || j.phase==Final || j.phase==Brake || j.phase==Park)
                assert(w.bases[j.base].owner==i);
            assert(std::isfinite(j.p.z));
        }
    }
    for(int i=0;i<12;i++)std::printf("%s %d\n",Stages[i],seen[i]);
    std::printf("cycles %d cargo %d diverts %d\n",w.cycles,w.drops,w.diverts);
    for(int i=0;i<11;i++)assert(seen[i]);
    assert(w.cycles>0 && w.drops>0);
    World a;a.enabled=true;a.bases[0].ammo=0;a.start(0);assert(a.jets[0].phase==Idle);
    a.bases[0].supply(30);a.start(0);assert(a.jets[0].phase==Preflight);
    auto& j=a.jets[0];j.enter(Final);a.bases[0].owner=0;a.bases[0].damage();
    a.stepJet(0,.05);assert(j.base==1 && a.bases[0].owner<0);
    j.enter(Active);a.command(Join,-1);assert(j.order==Join);
    j.cool=0;a.command(Attack,Count+8);assert(j.mark==Count+9);
    j.cool=0;j.fuel=10;a.command(Cover,-1);assert(j.order==Attack);
    a.jets[5].enter(Active);a.stepJet(0,.05);assert(j.phase==Refuel);
    a.bases[1].ammo=0;a.drop({0,0,5},1,30);
    for(int k=0;k<20;k++)a.step(.05);
    assert(a.bases[1].ammo>0);
    World q;q.enabled=true;
    q.jets[0].enter(Transit);q.jets[1].enter(Transit);
    q.jets[0].p={0,0,500};q.jets[1].p={-180,0,500};
    q.missionFlight(1,.05);assert(q.jets[1].lead==0);
    q.jets[1].threat=4;q.missionFlight(1,.05);assert(q.jets[1].lead==-1);
    q.jets[1].threat=0;q.missionFlight(1,.05);assert(q.jets[1].lead==0);
    q.ground=true;q.pilot={0,0,1.6};assert(q.accept(Short));
    q.bases[1].damage();q.pilot={-2700,0,1.6};q.player(.05);assert(q.score==1);
    q.pilot={0,0,1.6};assert(q.accept(Drop));q.ground=false;
    q.pilot=q.objective(Drop,0);q.player(.05);assert(q.score==2);
    assert(q.transport && !q.cargo && !q.accept(Patrol));
    q.ground=true;q.velocity={};assert(q.accept(Patrol) && !q.transport);
    World supply;
    supply.bases[1].fuel=0;
    assert(supply.recommend()==Supply);
    supply.bases[1].damage();
    assert(supply.recommend()==Drop);
    supply.enabled=true;supply.ground=true;
    for(int k=0;k<1000;k++)supply.step(.05);
    assert(supply.bases[1].open());
    World tower;
    tower.clock=1;tower.start(0);tower.start(1);
    tower.jets[0].time=tower.jets[1].time=5;
    tower.ground=true;tower.traffic();assert(tower.bases[0].owner==-1);
    tower.ground=false;tower.traffic();assert(tower.bases[0].owner==0);
    tower.jets[0].enter(Climb);tower.jets[0].p.z=85;tower.stepJet(0,.05);
    tower.traffic();assert(tower.bases[0].owner==1);
    World radio;radio.jets[0].enter(Active);
    for(int k=0;k<5;k++){
        radio.formation=k;radio.jets[0].cool=0;radio.command(Join,-1);
        assert(radio.jets[0].form==k);
    }
    radio.command(Abort,-1);assert(radio.trust<1 && radio.jets[0].phase==Active);
    radio.jets[0].cool=0;radio.command(Abort,-1);assert(radio.jets[0].phase==Return);
    World tanker;
    tanker.jets[5].enter(Active);tanker.jets[5].p={-1350,-740,490};
    tanker.jets[0].enter(Refuel);tanker.jets[0].fuel=12;
    tanker.jets[0].p=tanker.jets[5].p+Point{-70,0,-12};
    tanker.stepJet(0,.05);assert(tanker.jets[0].fuel>50 && tanker.jets[5].fuel<100);
    tanker.pilot=tanker.jets[5].p;tanker.accept(Tanker);
    for(int k=0;k<65;k++)tanker.player(.05);
    assert(tanker.score==1 && tanker.restock);
    World strike;strike.enabled=true;
    strike.jets[0].p={4200,0,350};strike.jets[0].delay=0;
    strike.shoot(0,Count+8);assert(strike.bases[2].open() && strike.rounds[0].life>0);
    for(int k=0;k<65;k++)strike.step(.05);
    assert(!strike.bases[2].open());
    std::puts("OPS OK");
}
