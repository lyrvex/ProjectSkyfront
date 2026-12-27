#include "../Unreal/Skyfront/Source/Skyfront/HangarSelection.h"
#include "../Unreal/Skyfront/Source/Skyfront/DeckOps.h"
#include "../Unreal/Skyfront/Source/Skyfront/Sortie.h"
#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include <cassert>
#include <cstdio>

int main(){
    using namespace Naval;
    using namespace SkyfrontSim;
    for(int sector=0;sector<24;sector++){
        Deck d;d.clock=sector*291.;
        double x,y,yaw;
        FlightState f;
        const double step=1./120.;
        d.spawn(f,x,y,yaw);
        for(int i=0;i<1200;i++){
            d.advance(step,1.,i<600,i>=600,f,x,y,yaw);
            auto p=d.ship().local(x,y);
            assert(std::abs(p.x-8.)<1e-6 && std::abs(p.y-8.)<1e-6 && f.Grounded);
            assert(GroundAt(x,y)==Sea);
        }
        for(int i=0;i<360 && f.Grounded;i++)d.advance(step,1.,false,false,f,x,y,yaw);
        assert(!f.Grounded && f.Speed>89 && f.Height>Level && f.Climb>0);
        for(int i=0;i<120;i++)PilotStep(f,step,1.,.35,false,0.,false,Level);
        assert(!f.Grounded && f.Height>Level+1.);
        const auto inbound=d.ship().world({-1000.,stripe(-1000.)});
        auto g=d.guidance(inbound.x,inbound.y,Level+895./std::cos(Angle)*std::tan(3.5*Degree),d.ship().yaw+Angle);
        assert(g.Visible && std::abs(g.AxisRight)<.0001 && std::abs(g.Above)<.0001);
        for(double wire:{-97.,-88.,-79.}){
            const Point a{wire-.1,stripe(wire)},b{wire+.1,stripe(wire)};
            assert(crossWire(a,b,72.,Angle,true));
            assert(!crossWire(a,b,72.,Angle,false));
            assert(!crossWire(a,b,105.,Angle,true));
            assert(!crossWire(a,b,72.,Angle+1.,true));
            assert(!crossWire({a.x,20.},{b.x,20.},72.,Angle,true));
            d.attach(Deck::Caught,b,80.);
            for(int i=0;i<400;i++){
                d.advance(step,0.,false,false,f,x,y,yaw);
                assert(surface(d.ship().local(x,y)));
            }
            assert(d.speed==0. && f.Grounded && d.wait>.5);
        }
    }
    namespace Select=SkyfrontSim::HangarSelection;
    for(int mode=0;mode<4;mode++)for(int base=0;base<=8;base++){
        Loadout kit;
        Select::mode(kit,mode);
        if(mode==2)kit.Team=1;
        Select::field(kit,base);
        const auto initial=kit;
        Select::aircraft(kit,true);
        assert(kit.Valid() && (kit.Job==4)==(base==0));
        Select::aircraft(kit,false);
        assert(kit.Valid() && kit.Job!=4);
        for(int job=-1;job<=4;job++){
            auto next=initial;
            Select::mission(next,job);
            assert(next.Valid() && next.Job==job && next.Team==0);
            assert(next.Scenario==(job==4?3:job<0?0:1));
        }
    }
    puts("36 base and aircraft selections, 216 mission transitions OK");
    Loadout k;k.Base=8;assert(k.Valid());k.Job=4;assert(!k.Valid());k.Job=0;
    for(int i=0;i<5;i++){
        k.preset(i);assert(k.Valid());
        if(i==1)assert(k.amount(Loadout::Pod)==2 && k.amount(Loadout::Bomb)==2);
        if(i==2)assert(k.amount(Loadout::Ground)==4);
        if(i==3)assert(k.amount(Loadout::Tank)==2);
        if(i==4)assert(!k.Count());
    }
    for(int bits=0;bits<5184;bits++){
        int n=bits;k.Mask=n%4;n/=4;
        for(int i=2;i<6;i++){
            int v=n%6;n/=6;
            k.Payload[i]=0;
            while(v-->0)k.cycle(i);
        }
        assert(k.Valid() && k.Weight()>=14500 && k.Weight()<24000 && k.Count()<=6);
    }
    k.Payload[3]=90;assert(!k.Valid());
    puts("24 carrier courses, catapult holds and launch, 72 traps, 5184 mixed loadouts OK");
}