#include "../Unreal/Skyfront/Source/Skyfront/RiverFlights.h"
#include <cassert>
#include <cstdio>
using namespace RiverOps;
using SkyfrontSim::Conditions;

static void inspect(const RiverFlights& flow){
    for(int b=0;b<PortCount;b++){
        const int id=flow.slot[b];
        if(id>=0){
            assert(id<AirCount && flow.flights[id].base==b && flow.flights[id].visible());
        }
    }
    for(int i=0;i<AirCount;i++){
        const auto& j=flow.flights[i];
        if(!j.visible())continue;
        assert(std::isfinite(j.p.x+j.p.y+j.p.z+j.yaw+j.bank));
        if(j.groundTraffic() || j.leg==Leg::Final)assert(flow.slot[j.base]==i);
        if(j.leg==Leg::Roll || j.leg==Leg::Brake)assert(Landing(j.p.x,j.p.y)==j.base);
        if(j.leg==Leg::Final)assert(j.p.y==Ports[j.base].y);
        assert(j.p.z>=WheelHeight-.001);
        assert(j.gear>=0. && j.gear<=1.);
        const auto ground=SkyfrontSim::GroundAt(j.p.x,j.p.y);
        if(j.p.z<ground+1.5){
            printf("terrain contact t %.2f id %d %s at %.1f %.1f h %.1f ground %.1f\n",flow.time,i,legName(j.leg),j.p.x,j.p.y,j.p.z,ground);
            assert(false);
        }
        for(int k=0;k<i;k++){
            const auto& other=flow.flights[k];
            if(!other.visible())continue;
            if(Ops::dist(j.p,other.p)<25.){
                printf("overlap t %.2f id %d %s id %d %s at %.1f %.1f h %.1f\n",flow.time,i,legName(j.leg),k,legName(other.leg),j.p.x,j.p.y,j.p.z);
                assert(false);
            }
        }
    }
}
static void logistics(){
    Network net;RiverFlights flow;Conditions air;
    // The local player may fly either side of the valley.
    for(int b=0;b<6;b++){
        assert(launchAllowed(b,Ports[b].side,net,air));
        assert(!launchAllowed(b,1-Ports[b].side,net,air));
    }
    net.stock[0].ammo=3;assert(!flow.start(0,0,0,net));
    net.stock[0].ammo=4;net.stock[0].fuel=64;assert(!flow.start(0,0,0,net));
    net.stock[0].fuel=65;
    assert(flow.start(0,0,0,net));
    assert(!flow.start(1,0,0,net) && net.stock[0].fuel==0 && net.stock[0].ammo==0);
    net.stock[0].runway=55;
    flow.advance(0,.05,-1,net,air);
    assert(flow.slot[0]==-1 && net.stock[0].fuel==65 && net.stock[0].ammo==4);
    assert(!flow.start(0,0,0,net));
    assert(flow.start(6,2,1,net));
    assert(net.stock[2].parts==70 && net.stock[2].fuel==200 && net.stock[2].ammo==28);
    flow.advance(6,.05,2,net,air);
    assert(net.stock[2].parts==80 && net.stock[2].fuel==360 && net.stock[2].ammo==36 && !flow.deliveries);
    assert(flow.start(5,5,5,net));
    assert(!flow.track(FirstTrack+5,0));
    flow.flights[5].enter(Leg::Climb);
    assert(flow.track(FirstTrack+5,0) && !flow.track(FirstTrack+5,1));
    flow.damage(5,100.);
    assert(!flow.track(FirstTrack+5,0) && flow.slot[5]<0 && flow.losses==1);
}
static void diversion(){
    for(int b=0;b<PortCount;b++){
        Network net;RiverFlights flow;Conditions air;
        auto& j=flow.flights[b];
        j.p=gate(b);j.base=b;j.enter(Leg::Final);j.fuel=60.;
        flow.slot[b]=b;
        j.p.x+=1800;j.p.z=46.;
        flow.advance(b,.05,b,net,air);
        assert(j.leg==Leg::GoAround && flow.slot[b]<0 && j.p.z>46.);
        net.stock[b].runway=55;
        for(int k=0;k<165;k++)flow.advance(b,.05,-1,net,air);
        assert(j.leg==Leg::Inbound && j.base!=b && net.stock[j.base].owner==j.side && flow.diversions==1);
        for(auto& d:net.stock)d.runway=0;
        j.p=gate(j.base);flow.advance(b,.05,-1,net,air);
        assert(j.leg==Leg::Hold);
        net.stock[b].runway=90;flow.advance(b,.05,-1,net,air);
        assert(j.leg==Leg::Inbound && j.base==b);
        air.Mode=6;
        air.Seconds=1040.;
        flow.approach[b].sample(b,air);
    }
}
static void interruptions(){
    int aborted=0;
    for(int b=0;b<PortCount;b++)for(auto stage:{Leg::Check,Leg::Taxi,Leg::Roll,Leg::Climb,Leg::Final,Leg::Brake,Leg::Park}){
        RiverFlights flow;Network net;auto& j=flow.flights[b];
        assert(flow.start(b,b,b,net));
        j.enter(stage);
        flow.playerSpawn(b,net);
        assert(flow.slot[b]<0);
        if(stage==Leg::Final)assert(j.leg==Leg::GoAround);
        else if(stage!=Leg::Climb)assert(!j.visible() && net.stock[b].ammo==(Ports[b].shortField?12:36));
        ++aborted;
    }
    printf("%d player priority handovers OK\n",aborted);
}
static void changingFront(){
    int flights=0,diversions=0,missed=0;
    for(int test=0;test<6;++test){
        Network net;RiverFlights flow;Conditions air;
        for(int tick=0;tick<11000;tick++){
            const double t=.1*tick;
            air.Seconds=t+test*304.;
            air.Mode=(test*3+tick/1031)%11;
            if(tick%1650==160){
                auto& depot=net.stock[(test+tick/1650)%PortCount];
                depot.runway=55;
                if(tick>=3300)depot.owner=1-depot.owner;
            }
            if(tick%3119==800)flow.playerSpawn((test+tick/3119)%PortCount,net);
            const int player=tick%1147<226?(test+tick/1147)%PortCount:-1;
            net.step(.1);flow.step(.1,player,net,air);
            inspect(flow);
            for(const auto& depot:net.stock){
                assert(depot.fuel>=0 && depot.parts>=0 && depot.ammo>=0 && depot.planes>=0);
            }
        }
        flights+=flow.cycles;diversions+=flow.diversions;missed+=flow.missed;
    }
    printf("Changing fronts: %d cycles, %d diversions, %d missed approaches\n",flights,diversions,missed);
    assert(flights && diversions && missed);
}
static void run(int mode,double frame,int seconds){
    RiverFlights flow;Network net;Conditions weather;
    weather.Mode=mode;
    int seen[13]={};
    for(int k=0;k<int(seconds/frame);k++){
        net.step(frame);
        weather.Seconds=k*frame;
        int occupied=(k*frame>230. && k*frame<268.)?1:-1;
        flow.step(frame,occupied,net,weather);
        inspect(flow);
        for(auto& j:flow.flights)seen[int(j.leg)]++;
    }
    printf("Weather %d, dt %.3f, %d cycles, %d deliveries, %d diversions, %d losses\n",
        mode,frame,flow.cycles,flow.deliveries,flow.diversions,flow.losses);
    for(auto& j:flow.flights)printf("%s %.1f ",legName(j.leg),j.timer);
    puts("");
    if(mode==0){
        assert(flow.cycles>=8 && flow.deliveries>=2);
        for(auto phase:{Leg::Check,Leg::Taxi,Leg::Roll,Leg::Climb,Leg::Transit,Leg::Patrol,Leg::Inbound,Leg::Final,Leg::Brake,Leg::Park})assert(seen[int(phase)]>0);
    }
}
static void formationFlight(){
    for(int pattern=0;pattern<5;pattern++){
        RiverFlights r;Network net;Conditions weather;
        r.onGround=false;r.pattern=pattern;
        for(auto& jet:r.flights)jet.delay=1000.;
        r.leader={9000.,12000.,1800.};r.leaderV={0.,120.,0.};
        for(int i=0;i<3;i++){
            auto& j=r.flights[i];j.leg=Leg::Transit;j.base=i;
            j.ammo=4;j.fuel=65.;j.p=r.leader+Point{200.*(i+1),-500.,120.};j.v=r.leaderV;
            r.selectNext();assert(r.selected==i);
            assert(r.request(Ops::Join,net));
            for(int k=0;k<65;k++){
                r.leader=r.leader+r.leaderV*.05;r.step(.05,-1,net,weather);
            }
        }
        // Three independent followers through a sustained turn and one breakaway.
        for(int k=0;k<2400;k++){
            const double a=k*.05*.018;
            r.leaderV={-120.*std::sin(a),120.*std::cos(a),0.};
            r.leader=r.leader+r.leaderV*.05;
            if(k==900)r.damage(1,8.);
            r.step(.05,-1,net,weather);
            if(k<600 || (k>=900 && k<1500))continue;
            for(int i=0;i<3;i++){
                auto& j=r.flights[i];
                assert(j.order==Ops::Join && Ops::dist(j.p,j.goal)<30.);
                for(int l=0;l<i;l++)assert(Ops::dist(j.p,r.flights[l].p)>60.);
            }
        }
        r.onGround=true;r.step(.05,-1,net,weather);
        for(int i=0;i<3;i++)assert(r.flights[i].leg==Leg::Inbound);
    }
    puts("COM2: three followers, five 120 s turns, split, rejoin and group RTB OK");
}
static void radio(){
    RiverFlights live;Network field;Conditions air;
    live.selectNext();assert(live.selected==-1);
    live.step(160.,-1,field,air);live.selectNext();
    assert(live.eligible(live.selected));
    live.onGround=false;assert(live.request(Ops::Join,field));
    for(int team=0;team<2;team++)for(int pattern=0;pattern<5;pattern++){
        RiverFlights r;Network net;
        r.team=team;r.pattern=pattern;r.leader={1200.,12000.,800.};r.leaderV={120.,0,0};
        for(auto& u:r.flights)u.delay=1000.;
        const int id=3*team,enemy=3-id;
        auto& j=r.flights[id];
        j.p={100.,12000.,800.};j.v=r.leaderV;j.leg=Leg::Transit;j.base=id;j.ammo=4;j.fuel=60.;
        auto& other=r.flights[enemy];
        other.p={18000.,12000.,800.};other.leg=Leg::Patrol;other.base=enemy;other.ammo=4;other.fuel=65.;
        r.selectNext();assert(r.selected==id);
        assert(!r.request(Ops::Join,net));r.onGround=false;
        j.hp=30.;assert(!r.request(Ops::Join,net));j.hp=100.;
        j.fuel=20.;assert(!r.request(Ops::Cover,net));j.fuel=65.;
        j.ammo=0;assert(!r.request(Ops::Join,net));j.ammo=4;
        assert(!r.request(Ops::Attack,net));
        assert(r.request(Ops::Join,net));
        assert(!r.request(Ops::Cover,net));
        for(int k=0;k<400;k++){
            r.leader=r.leader+r.leaderV*.05;r.step(.05,-1,net,air);
        }
        assert(Ops::dist(j.p,r.leader+Ops::Slots[pattern][0])<15.);
        j.evasion=2.;r.step(.05,-1,net,air);
        assert(j.order==Ops::Join && j.goal.z>j.p.z+100.);
        r.step(2.1,-1,net,air);assert(j.evasion==0. && j.goal.z<900.);
        assert(r.request(Ops::Cover,net));r.step(3.1,-1,net,air);
        r.contact=FirstTrack+id;r.contactUntil=r.time+8.;assert(!r.request(Ops::Attack,net));
        r.contact=FirstTrack+enemy;r.contactUntil=r.time;assert(!r.request(Ops::Attack,net));
        r.contactUntil=r.time+8.;assert(r.request(Ops::Attack,net));
        other.p=j.p+Point{850,0,0};other.cool=5.;j.cool=0.;const int rounds=j.ammo;
        r.step(.05,-1,net,air);assert(j.ammo==rounds-1 && other.hp<100.);
        // A threatened wingman must break off even with a valid order and a ready weapon.
        j.cool=0.;r.damage(id,5.);const int held=j.ammo;
        r.step(.05,-1,net,air);assert(j.evasion>0. && j.ammo==held);
        r.retire(enemy,180.);r.step(.05,-1,net,air);assert(j.order==Ops::Cover);
        assert(r.request(Ops::Release,net));assert(j.order==Ops::Auto);
        assert(r.request(Ops::Abort,net));assert(j.leg==Leg::Inbound);
        r.resetRadio();assert(!r.com2 && r.selected==-1 && r.contact==-1);
    }
    auto& wing=live.flights[live.selected];
    wing.fuel=23.;live.step(.05,-1,field,air);
    assert(wing.leg==Leg::Inbound && wing.order==Ops::Auto);
    puts("COM2: both teams, 5 patterns, cooldown, refusals, contact expiry, rejoin and RTB OK");
}
int main(){
    radio();formationFlight();
    setvbuf(stdout,nullptr,_IONBF,0);
    logistics();diversion();interruptions();changingFront();
    run(0,.05,1200);run(0,1./60.,1200);
    for(int preset:{5,6,7,9,10})run(preset,.1,1200);
    puts("River departures, ATC, patrols, go-arounds, diversions and cargo OK");
}
