#pragma once
#include "Operations.h"
#include "WeatherModel.h"

namespace RiverOps {
using Ops::Point;
constexpr int AirCount=PortCount+2;
constexpr int FirstTrack=200;
constexpr double WheelHeight=1.775;
constexpr double GateDistance=2750.;
enum class Leg { Stand, Check, Taxi, Roll, Climb, Transit, Patrol, Inbound, Hold, Final, GoAround, Brake, Park };
inline const char* legName(Leg state){
    constexpr const char* names[]={"PARK","CHECK","TAXI","ROLL","CLIMB","FERRY","CAP","RTB","HOLD","FINAL","GO AROUND","BRAKE","TAXI IN"};
    return names[int(state)];
}
inline Point stand(int b,bool cargo){
    const auto& a=Ports[b];
    return {a.x+(a.shortField?(cargo?84.:0.):(cargo?42.:-42.)),a.y+166.,WheelHeight};
}
inline Point lineUp(int b){const auto& a=Ports[b];return {a.x-a.half()+70.,a.y,WheelHeight};}
inline Point touch(int b){return lineUp(b)+Point{75.,0.,0.};}
inline Point gate(int b){return touch(b)+Point{-GateDistance,0.,144.};}
inline bool stripClosed(int b,const SkyfrontSim::Conditions& air){
    const auto& a=Ports[b];
    for(double f:{-1.,-.5,0.,.5,1.})if(air.Closed(a.x+f*a.half(),a.y))return true;
    return false;
}
inline bool launchAllowed(int b,int team,const Network& net,const SkyfrontSim::Conditions& air){
    const auto& depot=net.stock[b];
    return depot.owner==team && depot.runway>=72 && !stripClosed(b,air);
}
struct Approach {
    bool closed=false,unsafe=false;
    double wind=0.,outer=0.,sink=0.;
    void sample(int b,SkyfrontSim::Conditions air){
        closed=stripClosed(b,air);
        unsafe=closed;
        sink=0.;
        for(int k=0;k<=4;k++){
            const auto p=touch(b)+(gate(b)-touch(b))*(k*.25);
            air.Sample(p.x,p.y,p.z,0.);
            if(k==0)wind=air.Wind();
            if(k==4)outer=air.Wind();
            sink=std::max(sink,air.Down);
            unsafe|=air.Closed(p.x,p.y);
        }
        unsafe|=sink>6. || std::abs(wind-outer)>18.;
    }
};
struct Airframe {
    Leg leg=Leg::Stand;
    Point p,v,goal;
    int side=0,base=0,destination=0,waypoint=0,ammo=0;
    bool cargo=false,loaded=false;
    Ops::Order order=Ops::Auto;
    int form=2,focus=-1;
    double hp=100.,fuel=0.,timer=0.,delay=0.,yaw=0.,bank=0.,gear=1.,cool=0.,evasion=0.;
    double speed()const{return cargo?112.:165.;}
    double rotate()const{return cargo?48.:72.;}
    bool visible()const{return leg!=Leg::Stand;}
    bool airborne()const{return leg>=Leg::Climb && leg<=Leg::GoAround;}
    bool groundTraffic()const{return visible() && !airborne();}
    void enter(Leg state){leg=state;timer=0.;waypoint=0;}
    bool move(Point target,double rate,double dt){
        goal=target;
        const Point delta=goal-p;
        if(delta.len()<=rate*dt){
            v=delta*(1./dt);p=goal;return true;
        }
        v=delta.unit()*rate;
        p=p+v*dt;
        return false;
    }
};
struct RiverFlights {
    Airframe flights[AirCount];
    int slot[PortCount]={-1,-1,-1,-1,-1,-1};
    Approach approach[PortCount];
    double time=0.,sampleTimer=0.,accumulator=0.;
    int mode=-1,cycles=0,deliveries=0,diversions=0,missed=0,losses=0;
    // COM 2 operates on live regional sorties, never on a transport or a parked spare.
    Point leader{},leaderV{};
    bool onGround=true,com2=false;
    int team=0,selected=-1,pattern=2;
    const char* message="TAB: Pilot waehlen";
    int contact=-1;
    double nextCall=0.,contactUntil=0.;
    static const char* call(int i){
        constexpr const char* names[]={"FALKE 1","FALKE 2","FALKE 3","LUCHS 1","LUCHS 2","LUCHS 3"};
        return i>=0 && i<PortCount?names[i]:"KEIN PILOT";
    }
    bool eligible(int i)const{
        return i>=0 && i<PortCount && flights[i].side==team && !flights[i].cargo &&
            (flights[i].leg==Leg::Transit || flights[i].leg==Leg::Patrol);
    }
    void selectNext(){
        for(int k=1;k<=PortCount;k++){
            const int i=(selected+k)%PortCount;
            if(eligible(i)){selected=i;message="Empfang bereit";return;}
        }
        selected=-1;message="Keine freie Patrouille";
    }
    void resetRadio(){
        selected=-1;com2=false;nextCall=0.;contact=-1;contactUntil=0.;message="TAB: Pilot waehlen";
        for(auto& j:flights){j.order=Ops::Auto;j.focus=-1;}
    }
    bool request(Ops::Order order,Network& net){
        const int lock=time<contactUntil?contact:-1;
        auto reject=[&](const char* reason){message=reason;return false;};
        if(!eligible(selected))return reject("Kein Pilot im Einsatz");
        auto& j=flights[selected];
        if(order==Ops::Abort){
            routeHome(selected,net);message="Rueckflug bestaetigt";return true;
        }
        if(order==Ops::Release){
            j.order=Ops::Auto;j.focus=-1;j.timer=0.;message="Zurueck zur Patrouille";return true;
        }
        if(time<nextCall)return reject("Funk belegt");
        if(onGround)return reject("Erst abheben");
        if(j.hp<45.)return reject("Schaden - nicht bereit");
        if(j.fuel<28.)return reject("Zu wenig Treibstoff");
        if(!j.ammo)return reject("Keine Munition");
        if(order==Ops::Attack && !track(lock,team))return reject("Regionales Luftziel erfassen");
        j.order=order;j.focus=order==Ops::Attack?lock:-1;
        j.form=pattern;j.enter(Leg::Patrol);nextCall=time+3.;
        message="Auftrag angenommen";return true;
    }
    void escort(int i,double dt){
        auto& j=flights[i];
        if(j.order==Ops::Attack && !track(j.focus,j.side)){
            j.order=Ops::Cover;j.focus=-1;
            if(i==selected)message="Ziel weg - gebe Deckung";
        }
        const auto f=std::hypot(leaderV.x,leaderV.y)>1.?Point{leaderV.x,leaderV.y,0}.unit():Point{1,0,0};
        const Point right{-f.y,f.x,0};
        int rank=0;
        for(int k=0;k<i;k++)if(flights[k].side==j.side && flights[k].order!=Ops::Auto)++rank;
        const auto offset=Ops::Slots[j.form][rank%3];
        Point feed=leaderV;
        Point goal=leader+f*(offset.x-420.*(rank/3))+right*offset.y+Point{0,0,offset.z};
        if(j.order==Ops::Cover)goal=goal-f*350.+Point{0,0,130.};
        if(j.order==Ops::Attack){
            const auto& other=flights[j.focus-FirstTrack];
            feed=other.v;goal=other.p-f*(450.+rank*90.)+Point{0,0,80.};
        }
        if(j.evasion>0.){
            goal=j.p+right*(i%2?750.:-750.)+Point{0,0,260.};
            feed={};
        }
        goal.z=std::max(240.,goal.z);j.goal=goal;
        Point desired=feed+(goal-j.p)*.55;
        if(desired.len()>225.)desired=desired.unit()*225.;
        const Point delta=desired-j.v;
        j.v=j.v+delta*std::min(dt*1.35,dt*62./std::max(.01,delta.len()));
        j.p=j.p+j.v*dt;
    }
    RiverFlights(){
        for(int i=0;i<AirCount;i++){
            auto& j=flights[i];
            j.cargo=i>=PortCount;
            j.side=j.cargo?i-PortCount:Ports[i].side;
            j.delay=j.cargo?1.:6.+(i%3)*9.;
        }
    }
    void release(int i){for(auto& id:slot)if(id==i)id=-1;}
    void retire(int i,double delay){
        auto& j=flights[i];release(i);j.order=Ops::Auto;j.focus=-1;j.enter(Leg::Stand);j.delay=delay;j.loaded=false;j.v={};
    }
    int active()const{int n=0;for(auto& j:flights)n+=j.visible();return n;}
    bool track(int id,int observingSide)const{
        if(id<FirstTrack || id>=FirstTrack+AirCount)return false;
        const auto& j=flights[id-FirstTrack];
        return j.side!=observingSide && j.airborne();
    }
    void damage(int i,double amount){
        if(i<0 || i>=AirCount || !flights[i].visible())return;
        auto& j=flights[i];
        j.hp-=amount;j.evasion=5.;
        if(j.hp<=0.){retire(i,70.);++losses;}
    }
    bool ready(const Network& net,int b,int side,bool land)const{
        const auto& depot=net.stock[b];
        return side==depot.owner && depot.runway>=72 && !(land?approach[b].unsafe:approach[b].closed);
    }
    int alternate(const Network& net,const Airframe& j)const{
        int best=-1;
        double range=1.e10;
        for(int b=0;b<PortCount;b++)if(ready(net,b,j.side,true)){
            const double score=Ops::dist(gate(b),j.p)+(slot[b]>=0?1800.:0.);
            if(score<range){best=b;range=score;}
        }
        return best;
    }
    int source(const Network& net,int side,int& to)const{
        // One Atlas per faction. Feed the most depleted friendly forward base.
        int need=0;to=-1;
        for(int b=0;b<PortCount;b++)if(Ports[b].shortField && ready(net,b,side,true)){
            const auto& s=net.stock[b];
            const int score=std::max(0,200-s.fuel)+10*std::max(0,18-s.ammo)+6*std::max(0,20-s.parts);
            if(score>need){need=score;to=b;}
        }
        if(to<0)return -1;
        int best=-1;double distance=1.e9;
        for(int b=0;b<PortCount;b++){
            const auto& stock=net.stock[b];
            if(Ports[b].shortField || !ready(net,b,side,false) || slot[b]>=0 ||
               !stock.launch(160,8) || stock.parts<10 || stock.planes<=1)continue;
            const double score=Ops::dist(stand(b,true),stand(to,true))-stock.fuel*15.;
            if(score<distance){best=b;distance=score;}
        }
        return best;
    }
    bool start(int i,int b,int to,Network& net){
        auto& j=flights[i];
        if(b<0 || b>=PortCount || to<0 || to>=PortCount || slot[b]>=0 || j.visible())return false;
        auto& stock=net.stock[b];
        const int fuel=j.cargo?160:65,rounds=j.cargo?8:4;
        if(!ready(net,b,j.side,false) || !stock.launch(fuel,rounds) ||
            (j.cargo && (stock.parts<10 || !ready(net,to,j.side,true))))return false;
        stock.fuel-=fuel;stock.ammo-=rounds;--stock.planes;
        if(j.cargo)stock.parts-=10;
        j.p=stand(b,j.cargo);j.v={};j.yaw=-1.57079632679;j.bank=0.;j.gear=1.;
        j.hp=100.;j.ammo=j.cargo?0:4;j.fuel=j.cargo?100.:65.;
        j.base=b;j.destination=to;j.loaded=j.cargo;j.cool=j.evasion=0.;
        slot[b]=i;j.enter(Leg::Check);return true;
    }
    void park(int i,Network& net,bool completed){
        auto& j=flights[i];auto& dest=net.stock[j.base];
        if(dest.owner==j.side){
            if(j.loaded){
                dest.fuel=std::min(480,dest.fuel+60);dest.ammo=std::min(48,dest.ammo+8);dest.parts+=10;
                if(completed && j.base==j.destination)++deliveries;
            }
            dest.fuel=std::min(480,dest.fuel+int(j.fuel));
            dest.ammo=std::min(48,dest.ammo+j.ammo);
            const int repair=int(std::ceil((100.-j.hp)*.1));
            if(dest.parts>=repair){dest.parts-=repair;++dest.planes;}
            if(completed)++cycles;
        }else ++losses;
        retire(i,(j.cargo?60.:36.)+dest.serviceTime()-6.);
    }
    void goAround(int i){
        auto& j=flights[i];release(i);
        j.enter(Leg::GoAround);j.v={j.rotate()+10.,0.,24.};++missed;
    }
    void routeHome(int i,Network& net){
        auto& j=flights[i];
        release(i);
        if(!ready(net,j.base,j.side,true)){
            const int other=alternate(net,j);
            if(other>=0 && other!=j.base){j.base=other;++diversions;}
        }
        j.order=Ops::Auto;j.focus=-1;j.enter(Leg::Inbound);
    }
    bool requestArrival(int b)const{
        for(auto& j:flights)if(j.base==b && (j.leg==Leg::Inbound || j.leg==Leg::Hold) && Ops::dist(gate(b),j.p)<4600.)return true;
        return false;
    }
    // Gate and touchdown use the same local datum as the Blender paving.
    void advance(int i,double dt,int occupied,Network& net,const SkyfrontSim::Conditions& air){
        auto& j=flights[i];
        if(!j.visible())return;
        j.timer+=dt;
        j.cool=std::max(0.,j.cool-dt);j.evasion=std::max(0.,j.evasion-dt);
        if(j.airborne()){
            j.fuel-=dt*(j.cargo?.115:.145);
            if(j.fuel<=0.){damage(i,200.);return;}
            j.gear=std::clamp(j.gear+(j.leg==Leg::Final?.42:-.42)*dt,0.,1.);
        }
        const int b=j.base;
        const auto& a=Ports[b];
        const auto& wind=approach[b];
        if(j.leg==Leg::Final && (occupied==b || !ready(net,b,j.side,true)))goAround(i);
        if(j.leg==Leg::Check || j.leg==Leg::Taxi || j.leg==Leg::Roll){
            if(!ready(net,b,j.side,false) || occupied==b){
                // Refund the unflown sortie once, leaving the runway free for the player.
                park(i,net,false);return;
            }
        }
        switch(j.leg){
        case Leg::Check:
            if(j.timer>=4.)j.enter(Leg::Taxi);
            break;
        case Leg::Taxi:{
            const auto startPoint=lineUp(b);
            const Point path[]={{stand(b,j.cargo).x,a.y+88.,WheelHeight},
                {startPoint.x,a.y+88.,WheelHeight},startPoint,startPoint+Point{22.,0.,0.}};
            if(j.move(path[j.waypoint],j.waypoint==1?18.:9.,dt) && ++j.waypoint==4){
                j.enter(Leg::Roll);j.v={};j.yaw=0.;
            }
            break;}
        case Leg::Roll:
            j.v.x+=(j.cargo?5.:8.5)*dt;j.p=j.p+j.v*dt;
            if(j.v.x>=j.rotate())j.enter(Leg::Climb);
            break;
        case Leg::Climb:
            j.v={std::min(j.speed(),j.rotate()+j.timer*6.),0.,j.cargo?18.:32.};
            j.p=j.p+j.v*dt;
            if(j.p.z>115.)release(i);
            if(j.p.z>405.){
                if(j.cargo)j.base=j.destination;
                j.enter(Leg::Transit);
            }
            break;
        case Leg::Transit:{
            if(j.cargo && !ready(net,b,j.side,true)){routeHome(i,net);break;}
            const Point target=j.cargo?
                Point{a.x-a.half()-2600.,a.y,590.}:
                Point{Crossing(b%3),SpanCentre(b%3)+(j.side?1250.:-1250.),800.+90.*b};
            if(j.move(target,j.speed(),dt)){
                if(j.cargo)routeHome(i,net);
                else j.enter(Leg::Patrol);
            }
            break;}
        case Leg::Patrol:{
            const double angle=(j.side?-1.:1.)*j.timer*.085;
            const double wide=j.evasion>0.?680.:0.;
            const Point target{Crossing(b%3)+1600.*std::sin(angle),
                SpanCentre(b%3)+(j.side?1.:-1.)*(1250.+950.*std::sin(angle*.5)+wide),800.+90.*b+wide*.28};
            if(j.order!=Ops::Auto){
                if(onGround || j.side!=team || j.fuel<24. || j.hp<40. || !j.ammo || net.stock[b].owner!=j.side){
                    if(i==selected)message="Abbruch - Rueckflug";
                    routeHome(i,net);break;
                }
                escort(i,dt);
            }else j.move(target,j.speed(),dt);
            // Patrols contest the river, spending their depot's ammunition.
            if(j.cool<=0. && j.ammo>0 && j.evasion<=0.){
                int rival=-1;double closest=2100.;
                for(int k=0;k<AirCount;k++){
                    if(j.order==Ops::Attack && k+FirstTrack!=j.focus)continue;
                    const auto& other=flights[k];
                    if(other.side==j.side || !other.airborne())continue;
                    const double range=Ops::dist(j.p,other.p);
                    if(range<closest && Ops::trackable(air,j.p,other.p,2100.,true)){rival=k;closest=range;}
                }
                if(rival>=0){--j.ammo;j.cool=16.;damage(rival,21.);}
            }
            if((j.order==Ops::Auto && j.timer>86.) || j.fuel<24. || j.hp<40. || !j.ammo || net.stock[b].owner!=j.side)routeHome(i,net);
            break;}
        case Leg::Inbound:case Leg::Hold:{
            const auto entry=gate(b);
            if(!ready(net,b,j.side,true)){
                const int other=alternate(net,j);
                if(other>=0 && other!=b){routeHome(i,net);break;}
            }
            const bool clear=ready(net,b,j.side,true) && occupied!=b && (slot[b]<0 || slot[b]==i);
            if(!clear && Ops::dist(j.p,entry)<1700. && j.leg!=Leg::Hold)j.enter(Leg::Hold);
            if(j.leg==Leg::Hold && clear)j.enter(Leg::Inbound);
            if(j.leg==Leg::Hold){
                const double angle=j.timer*.113+i*.84;
                const Point orbit=entry+Point{780.*std::sin(angle),970.+760.*std::cos(angle),230.+i*70.};
                j.move(orbit,j.speed()*.76,dt);
            }else{
                const double range=Ops::dist(j.p,entry);
                if(clear && range<1500.)slot[b]=i;
                const bool arrived=j.move(entry,std::min(j.speed(),j.rotate()+16.+range*.024),dt);
                if(arrived && clear){slot[b]=i;j.enter(Leg::Final);}
            }
            break;}
        case Leg::GoAround:
            j.p=j.p+j.v*dt;
            if(j.timer>=8.)routeHome(i,net);
            break;
        case Leg::Final:{
            const Point goal=touch(b);
            const double left=goal.x-j.p.x;
            j.goal=goal;
            const double step=std::min(left,dt*(j.rotate()*.96+left*.0065));
            const double s=std::clamp((left-step)/GateDistance,0.,1.);
            const double elevation=WheelHeight+144.*s*(1.-.6*std::exp(-s*19.))+wind.sink*4.*s*(1.-s);
            j.v={step/dt,0.,(elevation-j.p.z)/dt};
            j.p={goal.x-s*GateDistance,goal.y,elevation};
            if(left<=step){j.enter(Leg::Brake);j.p=goal;j.v={j.rotate()*.96,0.,0.};j.gear=1.;}
            break;}
        case Leg::Brake:{
            const Point exit{a.x+a.half()-70.,a.y,WheelHeight};
            const double distance=std::max(0.,exit.x-j.p.x);
            if(j.move(exit,std::clamp(std::sqrt(distance*5.2),9.,j.rotate()*.96),dt))j.enter(Leg::Park);
            break;}
        case Leg::Park:{
            const Point pad=stand(b,j.cargo);
            const Point path[]={{a.x+a.half()-70.,a.y+88.,WheelHeight},{pad.x,a.y+88.,WheelHeight},pad};
            if(j.move(path[j.waypoint],j.waypoint==1?18.:9.,dt) && ++j.waypoint==3)park(i,net,true);
            break;}
        default:break;
        }
        if(j.leg==Leg::Transit || j.leg==Leg::Patrol || j.leg==Leg::Hold || j.leg==Leg::Inbound){
            // Preserve clearance over the high eastern ridge even on diversions.
            const Point ahead=j.p+j.v*1.25;
            const double floor=std::max(SkyfrontSim::GroundAt(j.p.x,j.p.y),SkyfrontSim::GroundAt(ahead.x,ahead.y))+90.;
            if(j.p.z<floor){j.p.z=floor;j.v.z=std::max(0.,j.v.z);}
        }
        if(std::hypot(j.v.x,j.v.y)>.05){
            double offset=0.;
            if(j.leg==Leg::Final){
                const double fraction=std::clamp((touch(b).x-j.p.x)/GateDistance,0.,1.);
                offset=(wind.wind+(wind.outer-wind.wind)*fraction)*std::clamp((j.p.z-WheelHeight)/12.,0.,1.);
            }
            const double desired=std::atan2(j.v.y-offset,j.v.x);
            const double turn=std::remainder(desired-j.yaw,6.28318530718);
            const double limit=dt*(j.airborne()?.88:2.1);
            j.yaw+=std::clamp(turn,-limit,limit);
            const double bank=j.airborne() && j.leg!=Leg::Final?std::clamp(turn*60.,-37.,37.):0.;
            j.bank+=(bank-j.bank)*std::min(1.,dt*3.);
        }
    }
    // Deployment interrupts the simulation. Clear any parked traffic before
    // putting a new player on the threshold, without charging an aborted flight.
    void playerSpawn(int b,Network& net){
        const int i=slot[b];
        if(i<0)return;
        auto& j=flights[i];
        if(j.leg==Leg::Final)goAround(i);
        else if(j.groundTraffic())park(i,net,j.leg==Leg::Brake || j.leg==Leg::Park);
        else release(i);
    }
    void step(double dt,int occupied,Network& net,const SkyfrontSim::Conditions& air){
        if(dt<=0.)return;
        accumulator+=dt;
        constexpr double tick=.05;
        while(accumulator+1.e-9>=tick){
            time+=tick;accumulator-=tick;sampleTimer-=tick;
            if(sampleTimer<=0. || mode!=air.Mode){
                for(int b=0;b<PortCount;b++)approach[b].sample(b,air);
                sampleTimer=.45;mode=air.Mode;
            }
            // Inbound aircraft have priority over new departures.
            for(int i=0;i<AirCount;i++)advance(i,tick,occupied,net,air);
            for(int i=0;i<AirCount;i++){
                auto& j=flights[i];
                if(j.visible())continue;
                j.delay-=tick;
                if(j.delay>0.)continue;
                j.delay=2.;
                int to=i,b=i;
                if(j.cargo)b=source(net,j.side,to);
                else j.side=net.stock[b].owner;
                if(b<0 || occupied==b || requestArrival(b))continue;
                start(i,b,to,net);
            }
        }
    }
};
}
