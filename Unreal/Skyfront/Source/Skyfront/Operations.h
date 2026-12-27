#pragma once
#include "Archipelago.h"
#include "WeatherRadar.h"
#include <array>
#include <cmath>
#include <algorithm>
namespace Ops {
struct Point {
    double x=0,y=0,z=0;
    Point operator+(Point b)const{return {x+b.x,y+b.y,z+b.z};}
    Point operator-(Point b)const{return {x-b.x,y-b.y,z-b.z};}
    Point operator*(double k)const{return {x*k,y*k,z*k};}
    double len()const{return std::hypot(x,y,z);}
    Point unit()const{return *this*(1/std::max(.001,len()));}
};
inline double dist(Point a,Point b){return (b-a).len();}
inline SkyfrontSim::AirPath path(const SkyfrontSim::Conditions& air,Point a,Point b){
    return {air,a.x,a.y,a.z,b.x,b.y,b.z};
}
// Sight lines use the same heightfield as the aircraft and its projectiles.
inline bool masked(Point a,Point b){
    if(std::min(a.z,b.z)>3100.)return false;
    const int steps=std::min(180,int(std::ceil(std::hypot(a.x-b.x,a.y-b.y)/90.)));
    for(int k=1;k<steps;k++){
        const auto p=a+(b-a)*(double(k)/steps);
        if(p.z<=SkyfrontSim::GroundAt(p.x,p.y))return true;
    }
    return false;
}
inline bool trackable(const SkyfrontSim::Conditions& air,Point a,Point b,double limit,bool radar){
    const double d=dist(a,b);
    return d<limit && d<path(air,a,b).range(limit,radar) && !masked(a,b);
}
enum Task { Patrol,Support,Strike,Suppress,Supply,Drop,Tanker,Short,TaskCount };
enum Phase { Idle,Preflight,Taxi,Roll,Climb,Transit,Active,Return,Final,Brake,Park,Refuel };
enum Order { Auto,Join,Cover,Attack,Abort,Release };
constexpr const char* Names[]={"CAP","CAS","STRIKE","SEAD","CARGO","DROP","TANKER","STOL"};
constexpr const char* Stages[]={"READY","CHECK","TAXI","ROLL","CLIMB","INBOUND","ON TASK","RTB","FINAL","BRAKE","PARK","TANK"};
constexpr const char* Patterns[]={"Echelon L","Echelon R","Finger Four","Line","Trail"};
constexpr Point Slots[][3]={
    {{-95,-80,5},{-190,-160,10},{-285,-240,15}},
    {{-95,80,5},{-190,160,10},{-285,240,15}},
    {{-85,-90,8},{-85,90,8},{-170,180,16}},
    {{0,-115,0},{0,115,0},{0,230,0}},
    {{-135,0,8},{-270,0,16},{-405,0,24}}};
struct Type {double speed,rotate,rollout,burn,cargo; int rounds;};
constexpr Type Fighter{167,72,690,.19,0,6},Transport{112,48,395,.14,60,0};
struct Field {
    const char* name;
    int side;
    double x,half,exitX,dir;
    Point threshold()const{return {x-dir*half,0,1.6};}
    Point touch()const{return threshold()+Point{dir*155,0,0};}
    Point gate()const{return touch()+Point{-dir*2150,0,148};}
    Point pad(int i)const{
        const int row=i<6?i/2:(i-6)/2+2;
        return {exitX+(i%2?1:-1)*(30+25*row),91,1.6};
    }
};
constexpr Field Sites[]={{"CENTRAL",0,1200,1250,650,1},{"WEST",0,-2700,900,-2700,-1},{"EAST",1,5100,900,5100,1}};
struct Base {
    int planes=5,ammo=36,owner=-1;
    double fuel=480,parts=70,health=100,alert=0;
    bool crew=true,sam=true,convoy=true;
    double crosswind=0.,gateWind=0.,downburst=0.;
    bool approachHold=false;
    bool weatherHold=false;
    bool intact()const{return health>=72 && alert<=0;}
    bool open()const{return !weatherHold && intact();}
    bool canLand()const{return open() && !approachHold;}
    template<class WeatherState>
    void sampleApproach(const Field& site,WeatherState air){
        weatherHold=air.Closed(site.x,0.);
        approachHold=false;
        downburst=0.;
        for(int k=0;k<=4;k++){
            const Point p=site.touch()+(site.gate()-site.touch())*(k*.25);
            air.Sample(p.x,p.y,p.z,0.);
            if(k==0)crosswind=air.Wind();
            if(k==4)gateWind=air.Wind();
            downburst=std::max(downburst,air.Down);
            approachHold|=air.Closed(p.x,p.y);
        }
        approachHold|=downburst>6. || std::abs(gateWind-crosswind)>18.;
    }
    bool ready()const{return open() && ammo>=6 && fuel>=80;}
    void damage(){health=std::max(0.,health-55);alert=24;}
    void supply(double n){fuel+=n*3;parts+=n;ammo+=int(n*.4);crew=true;}
};
constexpr int Count=9;
constexpr const char* Calls[]={"Falcon 1","Falcon 2","Lynx 1","Lynx 2","Atlas 1","Texaco 1","Rook 1","Rook 2","Rook 3"};
struct Flight {
    Point p,v,goal;
    int follow=-1,home=0,base=0,side=0,lead=-1,form=2,ammo=6,mark=-1,slot=-1;
    Phase phase=Idle;
    Task job=Patrol;
    Order order=Auto;
    double fuel=100,hp=100,time=0,delay=0,threat=0,cool=0,gear=1,queue=0,yaw=0;
    bool carrying=false;
    double missedClimb=0.;
    const Type& type()const{return job>=Supply?Transport:Fighter;}
    bool flying()const{return phase>=Climb && phase!=Brake && phase!=Park;}
    void enter(Phase next){phase=next;time=0;}
};
struct Package {Point p;int base=-1;double units=0;};
struct World {
    SkyfrontSim::Conditions weather;
    Base bases[3];
    int difficulty=1;
    int territory[6]={0,0,0,1,1,1};
    bool earlyWarning[6]={true,true,true,true,true,true};
    bool samOperational[6]={true,true,true,true,true,true};
    bool gunOperational[6]={true,true,true,true,true,true};
    bool highRadar[4]={true,true,true,true},highSam[4]={true,true,true,true},highGun[4]={true,true,true,true};
    int team=0;
    bool mountainDefense=false;
    Flight jets[Count];
    struct Round {Point p,v;int id=-1;double life=0;} rounds[Count];
    Package loads[3];
    Point pilot,velocity,aim;
    int choice=0,wing=0,formation=2,target=-1,mission=-1,score=0,cycles=0,diverts=0,drops=0;
    double clock=0,progress=0,notice=0,trust=1,hull=100,warning=0,service=0;
    bool enabled=false,map=false,radio=false,ground=false,transport=false,cargo=false,restock=false;
    const char* reply="";
    World(){
        bases[1].fuel=140;bases[1].ammo=12;
        for(int i=0;i<Count;i++){
            auto& j=jets[i];
            j.home=j.base=i>=6?2:i==2||i==3?1:0;
            j.side=Sites[j.home].side;
            j.delay=(i%2)*14+i*1.5;
        }
    }
    void say(const char* msg){reply=msg;notice=4;}
    int front(int side)const{return side?0:2;}
    Point site(int b,int part)const{
        const double x=Sites[b].x;
        if(part==0)return {x,0,1};
        if(part==1)return {x+240,-284,3};
        if(part==2)return {x-320+160*std::sin(clock*.035),-146,2};
        return {x+110,47,2};
    }
    Point objective(Task t,int side)const{
        if(t==Tanker)return {-1350,-740,490};
        if(t>=Supply)return t==Drop?Point{-2700,-320,68}:Sites[1].touch();
        if(t==Patrol)return {side?3650.:2600.,-470,520};
        return site(front(side),t==Support?2:t==Suppress?1:0);
    }
    bool hot(Point p,int side)const{
        if(mountainDefense)for(int k=0;k<RiverOps::SummitCount;k++){
            const auto& s=RiverOps::Summits[k];
            if((s.side^team)==side)continue;
            if(highSam[k] && trackable(weather,{s.x,s.y,s.z+37.},p,highRadar[k]?10500.:1800.,highRadar[k]))return true;
            if(highGun[k] && trackable(weather,{s.x-42.,s.y+20.,s.z+4.},p,850.,false))return true;
        }
        if(p.y>6500.)for(int i=0;i<6;i++){
            const auto& base=RiverOps::Ports[i];
            const Point eye{base.x+105,base.y+360,30};
            if(territory[i]==side)continue;
            if(samOperational[i] && trackable(weather,eye,p,earlyWarning[i]?5100.:950.,earlyWarning[i]))return true;
            if(gunOperational[i] && trackable(weather,{base.x-180.,base.y+453.,4.},p,750.,false))return true;
        }
        for(int b=0;b<3;b++)
            if(Sites[b].side!=side && bases[b].sam && trackable(weather,site(b,1),p,1850.,true))return true;
        return false;
    }
    int enemy(Point p,int side,double range)const{
        int result=-1;
        for(int i=0;i<Count;i++){
            const auto& j=jets[i];
            if(j.side==side || !j.flying())continue;
            double d=dist(j.p,p)*(j.carrying?.55:1.);
            if(d<range && trackable(weather,p,j.p,range/(j.carrying?.55:1.),true)){range=d;result=i;}
        }
        return result;
    }
    void freeSlot(int i){for(auto& b:bases)if(b.owner==i)b.owner=-1;}
    void back(int i){
        auto& j=jets[i];freeSlot(i);j.order=Auto;j.lead=-1;j.mark=-1;j.queue=0;j.enter(Return);
    }
    int alternate(const Flight& j)const{
        double best=1e8;int found=-1;
        for(int b=0;b<3;b++)if(Sites[b].side==j.side && bases[b].canLand()){
            const double d=dist(j.p,Sites[b].gate());
            if(d<best){best=d;found=b;}
        }
        return found;
    }
    Task dispatch(int i)const{
        if(i==4)return bases[1].open()?Supply:Drop;
        if(i==5)return Tanker;
        const auto& j=jets[i];auto& b=bases[front(j.side)];
        if((i==0 || i==2 || i==6) || enemy(Sites[j.home].touch(),j.side,1700)>=0)return Patrol;
        if(b.sam)return Suppress;
        if(b.convoy && i%2)return Support;
        return Strike;
    }
    void start(int i){
        auto& j=jets[i];auto& b=bases[j.home];
        Task task=dispatch(i);
        const auto& spec=task>=Supply?Transport:Fighter;
        if(!b.open() || b.planes<1 || b.fuel<100 || b.ammo<spec.rounds || Sites[j.home].half*2<spec.rollout+200)return;
        if(i==4 && bases[1].fuel>=280 && bases[1].ammo>=18 && bases[1].parts>=40)return;
        if(i==4 && (b.parts<20 || b.ammo<12 || b.fuel<160))return;
        if(i==4){b.parts-=20;b.ammo-=12;b.fuel-=60;}
        j.carrying=i==4;
        j.missedClimb=0.;j.job=task;j.base=j.home;j.p=Sites[j.home].pad(i);j.v={};j.yaw=-1.57;
        j.ammo=spec.rounds;j.fuel=j.hp=100;j.gear=1;j.order=Auto;j.mark=j.follow=-1;j.threat=0;j.cool=0;j.lead=-1;
        j.enter(Preflight);j.queue=clock;
        b.planes--;b.fuel-=100;b.ammo-=spec.rounds;
    }
    void hit(int id,double amount){
        if(id<0)return;
        if(id<Count){
            auto& j=jets[id];j.hp-=amount;j.threat=7;
            if(j.hp<=0){freeSlot(id);j.enter(Idle);j.delay=35;j.carrying=false;}
        }else{
            int b=(id-Count)/4,part=(id-Count)%4;
            if(b>=3)return;
            auto& field=bases[b];
            if(part==0)field.damage();
            if(part==1)field.sam=false;
            if(part==2)field.convoy=false;
            if(part==3)field.crew=false;
        }
    }
    bool valid(int id)const{
        if(id<0)return false;
        if(id<Count)return jets[id].phase!=Idle;
        int b=(id-Count)/4,k=(id-Count)%4;
        return b<3 && (k==0 || (k==1?bases[b].sam:k==2?bases[b].convoy:bases[b].crew));
    }
    Point pos(int id)const{return id<Count?jets[id].p:site((id-Count)/4,(id-Count)%4);}
    void complete(){mission=-1;score++;progress=0;say("Auftrag abgeschlossen");}
    bool accept(int t){
        if((t==Support && !bases[2].convoy) || (t==Suppress && !bases[2].sam) || (t==Strike && !bases[2].intact())){
            say("Ziel bereits ausgeschaltet");return false;}
        if(t>=Supply && t!=Tanker){
            if(!ground || dist(pilot,{1200,0,0})>1260 || velocity.len()>6 || bases[0].fuel<60 || bases[0].ammo<12 || bases[0].parts<20){
                say("Fracht nur im Stand auf CENTRAL laden");return false;}
            transport=true;
            if(!cargo){bases[0].fuel-=60;bases[0].ammo-=12;bases[0].parts-=20;cargo=true;}
        }
        if(transport && t<Supply){
            if(!ground || velocity.len()>4){say("Wechsel nur im Stand");return false;}
            transport=false;
            if(cargo){bases[0].fuel+=60;bases[0].ammo+=12;bases[0].parts+=20;cargo=false;}
        }
        enabled=true;mission=t;progress=0;map=false;say("Auftrag aktiv");return true;
    }
    void command(Order cmd,int lock){
        auto& j=jets[wing];
        if(dist(j.p,pilot)>9000 || !j.flying()){say("Kein Kontakt");return;}
        if(j.cool>0){trust=std::max(.25,trust-.1);say("Funk belegt");return;}
        j.cool=3/trust;
        if(cmd==Abort){back(wing);say("Roger, RTB");return;}
        if(cmd==Release){j.order=Auto;j.mark=-1;say("Roger, weiter im Auftrag");return;}
        if(j.fuel<25 || j.phase==Refuel){say("Unable, bingo fuel");return;}
        if(j.hp<45 || j.phase==Final || j.phase==Return){say("Unable, RTB");return;}
        if(j.threat>0){say("Unable, defensive");return;}
        if(!j.ammo){say("Unable, Winchester");return;}
        if(ground && (cmd==Cover || cmd==Join)){say("Unable, erst abheben");return;}
        if(cmd==Attack){
            aim=valid(lock)?pos(lock):objective(Task(choice),0);
            if(hot(aim,0)){
                j.follow=valid(lock)?lock:choice==Support?Count+10:choice==Strike?Count+8:-1;
                j.mark=Count+9;j.order=Attack;say("HOT / SEAD zuerst");return;
            }
            j.follow=-1;
            j.mark=valid(lock)?lock:choice==Patrol?enemy(aim,0,3000):choice>=Supply?-1:Count+8+(choice==Support?2:choice==Suppress?1:0);
            if(!valid(j.mark)){say("Kein Ziel");return;}
        }
        j.form=formation;j.order=cmd;
        say(cmd==Cover?"Roger, decke dich":cmd==Attack?"COLD / Angriff":"Roger, schliesse auf");
    }

    int recommend()const{
        if(bases[1].fuel<100 || bases[1].ammo<6 || bases[1].parts<15)return bases[1].open()?Supply:Drop;
        if(enemy(pilot,0,2400)>=0)return Patrol;
        if(bases[2].sam)return Suppress;
        if(bases[2].convoy)return Support;
        return bases[2].intact()?Strike:Patrol;
    }
    void traffic(){
        for(int b=0;b<3;b++){
            auto& field=bases[b];
            if(field.owner>=0 || !field.open())continue;
            double first=1e9;
            for(int i=0;i<Count;i++){
                auto& j=jets[i];
                if(j.base!=b || (j.phase!=Preflight && j.phase!=Return))continue;
                if(j.phase==Return && (!field.canLand() || j.missedClimb>0 || dist(j.p,Sites[b].gate())>240))continue;
                if(ground && std::abs(pilot.x-Sites[b].x)<Sites[b].half && std::abs(pilot.y)<35)continue;
                if(j.phase==Preflight && j.time<2)continue;
                double key=j.queue-(j.phase==Return?30:0);
                if(key<first){first=key;field.owner=i;}
            }
        }
    }
    void deliver(int b,double n){bases[b].supply(n);drops++;}
    bool drop(Point p,int b,double n){
        for(auto& l:loads)if(l.base<0){l={p,b,n};return true;}
        return false;
    }
    void player(double dt){
        if(warning>0)warning-=dt;
        if(!ground && hot(pilot,0) && warning<=0){warning=8.-2.*difficulty;hull-=8.+4.*difficulty;say("RWR / Flugabwehr");}
        if(ground && velocity.len()<4){
            for(int b=0;b<2;b++)if(dist(pilot,{Sites[b].x,0,0})<Sites[b].half){
                auto& f=bases[b];
                if(b==1 && cargo && (mission==Supply || mission==Short) && (f.open() || (mission==Short && f.health>=25))){
                    deliver(b,60);cargo=false;complete();}
                if(f.ready() && f.parts>=5 && service>0 && service<8){
                    service+=dt;
                    if(service>=8){restock=true;hull=100;f.fuel-=80;f.ammo-=6;f.parts-=5;say("Service abgeschlossen");}
                }
            }
        }else service=.01;
        if(mission<0)return;
        if((mission==Support && !bases[2].convoy) || (mission==Suppress && !bases[2].sam) || (mission==Strike && !bases[2].intact())){
            mission=-1;say("Ziel durch Verbuendete erledigt");return;}

        if(mission==Patrol && !ground && dist(pilot,objective(Patrol,0))<1550){progress+=dt;if(progress>=18)complete();}
        if(mission==Tanker && dist(pilot,jets[5].p)<220 && jets[5].phase==Active){
            progress+=dt;if(progress>=3){restock=true;complete();}}
        if(mission==Drop && cargo && !ground && pilot.z<155 && dist(pilot,objective(Drop,0))<350 && drop(pilot,1,38)){
            cargo=false;complete();}
    }
    void shoot(int i,int id){
        auto& j=jets[i];
        if(!j.ammo || j.delay>0 || !valid(id))return;
        const double range=j.side?900.+300.*difficulty:1540.;
        if(!trackable(weather,j.p,pos(id),range,id<Count || j.job==Suppress))return;
        if(id<Count && dist(j.p,pos(id))<1540)jets[id].threat=5;
        if(dist(j.p,pos(id))>1200)return;
        j.ammo--;j.delay=6;
        rounds[i]={j.p,(pos(id)-j.p).unit()*480,id,4};
    }
    void missionFlight(int i,double dt){
        auto& j=jets[i];const int b=front(j.side);
        const auto& spec=j.type();
        Point goal=objective(j.job,j.side);
        int foe=enemy(j.p,j.side,2450);
        if(j.order==Cover)foe=enemy(pilot,0,2300);
        if(j.phase==Transit && (dist(j.p,goal)<1300 || j.time>75))j.enter(Active);
        if(j.order==Attack && !valid(j.mark)){
            if(valid(j.follow)){j.mark=j.follow;j.follow=-1;say("COLD / Zielanflug");}
            else {j.order=Auto;j.mark=-1;}
        }
        if(j.order==Attack){
            goal=pos(j.mark);shoot(i,j.mark);
            if(j.mark==Count+8 && !bases[2].intact())j.order=Auto;
        }
        else if(j.order==Join){goal=pilot;}
        else if(j.job==Patrol || j.order==Cover){
            if(foe>=0){goal=jets[foe].p;shoot(i,foe);}
            else if(j.side && !ground && j.ammo>0 && j.delay<=0 && trackable(weather,j.p,pilot,1150.+350.*difficulty,true)){
                rounds[i]={j.p,(pilot-j.p).unit()*480,-2,4};
                warning=6;j.delay=9.-2.*difficulty;j.ammo--;say("RWR / Abfangjaeger");}
            else if(j.phase==Active)goal=goal+Point{850*std::cos(clock*.11+i),850*std::sin(clock*.11+i),0};
        }else if(j.job==Tanker){
            goal=goal+Point{810*std::cos(clock*.067),650*std::sin(clock*.067),0};
        }else if(j.job==Supply || j.job==Short){
            if(j.phase==Active){back(i);j.base=1;return;}
        }else if(j.job==Drop){
            if(dist(j.p,goal)<370 && j.p.z<185 && drop(j.p,1,38)){j.carrying=false;back(i);return;}
        }else{
            int id=Count+b*4+(j.job==Suppress?1:j.job==Support?2:0);
            if(j.job==Strike && bases[b].health<72 && bases[b].crew)id+=3;
            if(!valid(id) || (j.job==Strike && !bases[b].crew && bases[b].health<72)){back(i);return;}
            goal=pos(id);shoot(i,id);
        }
        if(j.phase==Active && j.time>(j.job==Tanker?240.:95.) && j.order==Auto){back(i);return;}
        // Nearby autonomous flights use stable lower-index leaders; no reference cycles.
        j.lead=-1;
        if(j.order==Join || (j.order==Cover && foe<0))j.lead=-2;
        else if(j.order==Auto && j.job<Supply && foe<0){
            for(int k=0;k<i;k++){
                const auto& a=jets[k];
                if(a.side==j.side && a.job==j.job && a.order==Auto && !a.threat && a.lead<0 &&
                    (a.phase==Transit || a.phase==Active) && dist(j.p,a.p)<2000){
                    j.lead=k;j.form=j.job==Patrol?2:j.job==Support?3:j.job==Strike?4:i%2;break;}
            }
        }
        Point feed{};
        if(j.threat>0){
            j.lead=-1;
            goal=j.p+Point{j.side?680.:-680.,i%2?700.:-700.,90};
        }else if(j.lead!=-1){
            auto p=j.lead==-2?pilot:jets[j.lead].p;
            feed=j.lead==-2?velocity:jets[j.lead].v;
            Point f={feed.x,feed.y,0};f=f.len()<1?Point{1,0,0}:f.unit();
            int slot=0;
            for(int k=0;k<i;k++)if(jets[k].lead==j.lead)slot++;
            Point off=Slots[j.form][slot%3];
            goal=p+f*(off.x-300*(slot/3))+Point{-f.y,f.x,0}*off.y+Point{0,0,off.z};
        }
        j.goal=goal;
        Point d=goal-j.p;
        Point desired=j.lead==-1?d.unit()*spec.speed:feed+d*.64;
        if(desired.len()>spec.speed*1.35)desired=desired.unit()*(spec.speed*1.35);
        if(j.job!=Drop && goal.z<230)desired.z=(360-j.p.z)*.6;
        for(int k=0;k<Count;k++)if(k!=i && jets[k].flying()){
            Point sep=j.p-jets[k].p;
            if(sep.len()<65)desired=desired+sep.unit()*(65-sep.len())*3.;
        }
        if((j.order==Cover || j.order==Join) && ground){j.order=Auto;j.lead=-1;say("Bodenkontakt / Freigabe");}
        j.v=j.v+(desired-j.v)*std::min(1.,dt*1.45);
    }
    void stepJet(int i,double dt){
        auto& j=jets[i];
        j.time+=dt;j.delay-=dt;j.cool-=dt;j.threat=std::max(0.,j.threat-dt);
        if(j.phase==Idle){if(j.delay<=0)start(i);return;}
        if(j.flying()){
            if(j.phase!=Final)j.gear=std::max(0.,j.gear-dt*.42);
            j.fuel-=dt*j.type().burn;
            if(j.fuel<=0){hit(i,200);return;}
            if(j.phase!=Final && j.phase!=Return && j.phase!=Refuel){
                if(j.fuel<21 && j.hp>=40 && j.ammo>0 && i!=5 && !j.side && jets[5].phase==Active && jets[5].fuel>45)j.enter(Refuel);
                else if(j.fuel<21 || j.hp<40 || (!j.ammo && j.job<Supply))back(i);
            }
            if(hot(j.p,j.side) && j.job!=Suppress && j.mark!=Count+9 && j.threat<=0){
                hit(i,14);if(j.phase==Idle)return;
            }
        }
        const bool occupied=ground && std::abs(pilot.x-Sites[j.base].x)<Sites[j.base].half && std::abs(pilot.y)<35;
        const bool unsafe=!bases[j.base].canLand();
        if(j.phase==Final && (occupied || unsafe)){
            const auto dir=Sites[j.base].dir;
            back(i);
            j.missedClimb=6.;
            j.v={dir*j.type().rotate,0,24};
        }
        if(j.phase==Return && unsafe){
            freeSlot(i);
            int other=alternate(j);
            if(other>=0){j.base=other;diverts++;}
        }
        if(j.phase==Return && j.missedClimb>0.){
            j.p=j.p+j.v*dt;
            j.missedClimb=std::max(0.,j.missedClimb-dt);
            j.yaw=std::atan2(j.v.y,j.v.x);
            return;
        }
        auto& b=bases[j.base];const auto& a=Sites[j.base];
        const Type& spec=j.type();
        auto move=[&](Point dest,double speed){
            j.goal=dest;
            Point d=dest-j.p;
            j.v=d.unit()*speed;
            if(d.len()<=speed*dt){j.p=dest;return true;}
            j.p=j.p+j.v*dt;return false;
        };
        switch(j.phase){
        case Preflight:
            if(b.owner==i && b.open()){j.slot=0;j.enter(Taxi);}
            break;
        case Taxi:{
            if(!b.open())break;
            Point taxi[]={{j.p.x,73,1.6},{a.exitX,73,1.6},{a.exitX,0,1.6},a.threshold()+Point{a.dir*28,0,0}};
            if(move(taxi[j.slot],j.slot==3?26:12) && ++j.slot==4){j.v={};j.yaw=a.dir>0?0:3.14159;j.enter(Roll);}
            break;}
        case Roll:
            if(!b.open() || occupied){j.v={};break;}
            j.v.x+=dt*a.dir*8.6;j.p=j.p+j.v*dt;
            if(std::abs(j.v.x)>=spec.rotate)j.enter(Climb);
            break;
        case Climb:
            j.v={a.dir*std::min(spec.speed,spec.rotate+j.time*9),0,38};
            j.p=j.p+j.v*dt;
            if(j.p.z>80)freeSlot(i);
            if(j.p.z>420)j.enter(Transit);
            break;
        case Transit:case Active:
            missionFlight(i,dt);j.p=j.p+j.v*dt;break;
        case Refuel:
            if(jets[5].phase!=Active){back(i);break;}
            if(move(jets[5].p+Point{-70,0,-12},195)){
                jets[5].fuel-=20;j.fuel+=42;j.enter(Transit);}
            break;
        case Return:{
            if(!j.queue)j.queue=clock;
            Point g=a.gate();
            if(b.owner==i && b.canLand() && dist(j.p,g)<5){j.enter(Final);break;}
            if(dist(j.p,g)<220 && b.owner!=i)g=g+Point{100*std::sin(clock*.5+i),105*std::cos(clock*.5+i),i*13.};
            move(g,135);break;}
        case Final:{
            j.gear=std::min(1.,j.gear+dt*.42);
            auto touchdown=a.touch();
            const double remain=dist(j.p,touchdown);
            if(move(touchdown,spec.rotate*.94+std::min(25.,remain*.012))){j.enter(Brake);j.v={a.dir*spec.rotate*.94,0,0};}
            else {
                const double fraction=std::clamp(std::abs(j.p.x-touchdown.x)/2150.,0.,1.);
                const double flare=1.24+std::min(.15,std::abs(b.crosswind)*.006);
                // Keep extra clearance in moderate downdrafts, taper to zero at both endpoints.
                const double height=1.6+148.*std::pow(fraction,flare)+b.downburst*6.*fraction*(1.-fraction);
                if(dt>0.)j.v.z=(height-(j.p.z-j.v.z*dt))/dt;
                j.p.z=height;
            }
            break;}
        case Brake:{
            Point exit={a.exitX,0,1.6};
            if(move(exit,std::max(10.,std::min(spec.rotate*.94,std::sqrt(dist(j.p,exit)*6))))){j.slot=0;j.enter(Park);}
            break;}
        case Park:{
            Point pad=a.pad(i);
            Point path[]={{a.exitX,73,1.6},{pad.x,73,1.6},pad};
            if(move(path[j.slot],13) && ++j.slot==3){
                if(j.carrying && j.base==1){deliver(1,60);j.carrying=false;}
                b.fuel+=j.fuel*.75;b.ammo+=j.ammo;
                double cost=(100-j.hp)*.15;
                if(b.parts>=cost){b.parts-=cost;b.planes++;}
                freeSlot(i);j.enter(Idle);j.delay=18;cycles++;
                if(j.job<Supply)j.home=j.base;
            }
            break;}
        default:break;
        }
        if(j.flying() && j.phase!=Final && j.phase!=Climb){
            auto next=j.p+j.v*1.7;
            j.p.z=std::max(j.p.z, (j.job==Drop?52.:111.)+std::max(SkyfrontSim::GroundAt(j.p.x,j.p.y),SkyfrontSim::GroundAt(next.x,next.y)));
        }
        if(j.v.len()>1){
            const double along=std::clamp(std::abs(j.p.x-a.touch().x)/2150.,0.,1.);
            const double wind=b.crosswind+(b.gateWind-b.crosswind)*along;
            const double crab=j.phase==Final?wind*std::clamp((j.p.z-1.6)/12.,0.,1.):0.;
            j.yaw=std::atan2(j.v.y-crab,j.v.x);
        }
    }
    void step(double dt){
        if(!enabled)return;
        notice-=dt;clock+=dt;trust=std::min(1.,trust+dt*.01);
        for(auto& b:bases){
            b.alert=std::max(0.,b.alert-dt);
            if(b.crew && b.parts>0 && b.health<100 && !b.alert){
                double n=std::min({100-b.health,b.parts,dt*1.65});b.parts-=n;b.health+=n;}
        }
        for(auto& l:loads)if(l.base>=0){
            l.p.z-=dt*8;
            if(l.p.z<=2){deliver(l.base,l.units);l.base=-1;}}
        for(auto& r:rounds)if(r.life>0){
            r.life-=dt;
            if(r.id!=-2 && !valid(r.id)){r.life=0;continue;}
            Point destination=r.id==-2?pilot:pos(r.id);
            Point delta=destination-r.p;
            if(delta.len()<dt*480+8){
                if(r.id==-2)hull-=18;else hit(r.id,38);
                r.life=0;
            }else{
                const bool radar=r.id<Count;
                if(delta.len()<path(weather,r.p,destination).range(2200.,radar))
                    r.v=(r.v+(delta.unit()*480-r.v)*std::min(1.,dt*6)).unit()*480;
                r.p=r.p+r.v*dt;
                if(r.p.z<SkyfrontSim::GroundAt(r.p.x,r.p.y))r.life=0;
            }
        }
        player(dt);traffic();
        for(int i=0;i<Count;i++)stepJet(i,dt);
    }
};
}
