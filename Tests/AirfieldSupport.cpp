#include "../Unreal/Skyfront/Source/Skyfront/RiverFlights.h"
#include <cassert>
#include <cstdio>

using namespace RiverOps;
int main(){
    setvbuf(stdout,nullptr,_IONBF,0);
    int padSamples=0;
    for(int k=0;k<SummitCount;k++){
        const auto& p=Summits[k];
        for(double x=-54.;x<=54.;x+=3.)for(double y=-40.;y<=40.;y+=2.){
            assert(std::abs(SkyfrontSim::GroundAt(p.x+x,p.y+y)-p.z)<1.e-6);
            ++padSamples;
        }
        // Verify that the elevated coverage actually changes with terrain,
        // allegiance, power and loss of the array.
        Ops::World sim;
        sim.mountainDefense=true;
        for(int j=0;j<SummitCount;j++)sim.highSam[j]=sim.highGun[j]=false;
        for(int j=0;j<PortCount;j++)sim.samOperational[j]=sim.gunOperational[j]=false;
        sim.highSam[k]=true;
        const Ops::Point target{p.x+2700,p.y,p.z+2100};
        assert(sim.hot(target,1-p.side));
        assert(!sim.hot(target,p.side));
        sim.highRadar[k]=false;
        assert(!sim.hot(target,1-p.side));
        sim.team=1;
        sim.highRadar[k]=true;
        assert(sim.hot(target,p.side));
        sim.highSam[k]=false;
        assert(!sim.hot(target,p.side));
    }
    printf("4 summits, %d foundation samples; both factions, coverage and loss OK\n",padSamples);
    int destroyed=0;
    for(int id=100;id<SupportEnd;id++){
        if(id<133 && (id>=130 || (id-100)%5>=3))continue;
        Network net;
        const auto f=facility(id);
        const int base=id<130?(id-100)/5:id<163?(id-133)/5:-1;
        assert(f.rx>0 && f.ry>0 && f.rz>0 && net.online(id));
        if(base>=0){
            assert(net.owner(id)==Ports[base].side);
            assert(f.y-f.ry>Ports[base].y+250.);
            assert(std::abs(SkyfrontSim::GroundAt(f.x,f.y)+.012)<.001);
        }
        assert(net.strike(f.x,f.y,f.z));
        assert(!net.online(id) && !net.disable(id));
        if(id>=133 && id<163 && (id-133)%5<=2){
            const auto& depot=net.stock[base];
            assert(depot.serviceTime()>6.);
            if((id-133)%5==2)assert(depot.ammo==(Ports[base].shortField?4:12));
            else assert(!depot.scans());
        }
        ++destroyed;
    }
    Network n;
    auto& stock=n.stock[0];
    assert(stock.serviceTime()==6.);
    assert(n.disable(133) && n.disable(134) && n.disable(135));
    assert(!stock.scans() && stock.serviceTime()==38.);
    int ammo=stock.ammo,fuel=stock.fuel;
    stock.runway=55;
    for(int i=0;i<610;i++)n.step(.1);
    assert(stock.ammo==ammo && stock.fuel==fuel+5 && stock.runway==55);
    printf("%d distinct static targets, degraded service, repair and stores OK\n",destroyed);
}
