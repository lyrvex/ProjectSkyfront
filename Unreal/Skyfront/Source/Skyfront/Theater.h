#pragma once
#include <algorithm>
#include <cmath>

namespace RiverOps {
// The two trunk roads share the same coordinates with the district renderer,
// supply simulation, map baker and contact model. World units are metres.
struct Site {
    const char* name;
    double x,y;
    bool shortField;
    int side;
    double half() const {return shortField?525.:1300.;}
    double width() const {return shortField?15.:22.5;}
    bool strip(double u,double v)const{return std::abs(u-x)<=half() && std::abs(v-y)<width();}
};
constexpr Site Ports[]={
    {"KESTREL",-17400,12000,false,0},{"REED",1200,12000,true,0},{"CAPE",20100,12000,false,0},
    {"RIDGE",-17400,25200,false,1},{"SLATE",1200,25200,true,1},{"DELTA",20100,25200,false,1}};
constexpr int PortCount=6;
constexpr double South=12600,North=25800,Offset=1800;
inline double Channel(double x){return 17600.+1450.*std::sin(x*.00031)+540.*std::sin(x*.00069);}
inline double Crossing(int k){return Ports[k].x+Offset;}
inline double SpanCentre(int k){return 150.*std::round(Channel(Crossing(k))/150.);}
inline int Landing(double x,double y){
    if(y<11970)return -1;
    for(int k=0;k<PortCount;k++)if(Ports[k].strip(x,y))return k;
    return -1;
}
inline double RectDistance(double x,double y,double dx,double dy){
    return std::max(std::abs(x)-dx,std::abs(y)-dy);
}
inline bool Highway(double x,double y){
    if(x>=-17400 && x<=21900 && std::min(std::abs(y-South),std::abs(y-North))<=12.)return true;
    if(y>=South && y<=North)for(int k=0;k<3;k++)if(std::abs(x-Crossing(k))<=12.)return true;
    for(auto& p:Ports)if(std::abs(x-p.x)<10 && y>=p.y+130 && y<=p.y+600)return true;
    return false;
}
inline double Grade(double x,double y,double raw){
    if(y<9600 || y>28300)return raw;
    double d=std::min(RectDistance(x-2250,y-South,19850,170),RectDistance(x-2250,y-North,19850,170));
    for(auto& a:Ports){
        d=std::min(d,RectDistance(x-a.x,y-a.y-150,a.half()+300,640));
        d=std::min(d,RectDistance(x-a.x,y-a.y,a.half()+3225,165));
    }
    // A steep quay along the south road keeps the inlet navigable.
    const double quay=std::clamp((std::abs(y-South)-170.)/160.,0.,1.);
    const double inlet=std::clamp((std::abs(x-12800.)-500.)/1500.,0.,1.);
    for(int k=0;k<3;k++){
        const double u=x-Crossing(k),v=std::abs(y-SpanCentre(k));
        if(y<South || y>North)continue;
        // The middle section stays submerged. Abutments reach wheel height.
        const double bank=std::clamp((v-270.)/180.,0.,1.);
        const double cross=std::clamp((std::abs(u)-165.)/480.,0.,1.);
        const double bed=-52.+51.988*bank;
        raw+= (bed-raw)*(1.-cross*cross*(3.-2.*cross));
    }
    const double t=std::clamp(d/(160.+1590.*std::max(inlet,1.-quay)),0.,1.);
    return -.012+(raw+.012)*t*t*(3.-2.*t);
}
struct Store {
    int fuel=360,ammo=36,planes=6,parts=80,runway=100;
    bool refinery=true,factory=true,radar=true;
    int owner=0;
    bool launch(int litres,int rounds)const{return runway>=72 && fuel>=litres && ammo>=rounds && planes>0;}
};
struct Truck {
    double y=0,travel=42.;
    int side=0;
    bool alive=true,halt=false;
    double direction()const{return side?-1.:1.;}
};
struct Network {
    Store stock[6];
    Truck trucks[6];
    bool intact[3]={true,true,true};
    int shipments=0;
    double time=0,production=0;
    Network(){
        for(int i=0;i<6;i++){
            auto& s=stock[i];s.owner=Ports[i].side;
            if(Ports[i].shortField){s.fuel=160;s.ammo=12;s.planes=3;}
            trucks[i].side=s.owner;
            trucks[i].y=vehicle(i,0).y;
        }
    }
    struct Pose {double x,y,yaw;};
    Pose vehicle(int i,int slot)const{
        const auto& t=trucks[i];
        const double x=Crossing(i%3)+t.direction()*4.,a=(t.side?North:South)+4.,b=(t.side?South:North)-4.;
        const double d=t.travel-slot*20.,turn=x-Ports[i].x;
        if(d<turn)return {Ports[i].x+d,a,0.};
        if(d<turn+std::abs(a-b))return {x,a+(d-turn)*t.direction(),t.direction()*90.};
        return {x-(d-turn-std::abs(a-b)),b,180.};
    }
    double lane(int i)const{return vehicle(i,0).x;}
    double distance(int i)const{return std::abs(trucks[i].y-SpanCentre(i%3));}
    void step(double dt){
        time+=dt;
        production+=dt;
        if(production>=60.){
            production-=60.;
            for(auto& s:stock){
                if(s.refinery)s.fuel=std::min(480,s.fuel+25);
                if(!s.factory)continue;
                s.ammo=std::min(48,s.ammo+2);
                if(s.parts>=5 && s.runway<100){s.parts-=5;s.runway=std::min(100,s.runway+15);}
                else if(s.parts>=10 && s.planes<6){s.parts-=10;++s.planes;}
            }
        }
        for(int i=0;i<6;i++){
            auto& t=trucks[i];auto& from=stock[i];
            if(!t.alive)continue;
            const double remain=(SpanCentre(i%3)-t.y)*t.direction();
            t.halt=(!intact[i%3] && remain>=0 && remain<485.) || (!from.factory && !from.refinery);
            if(t.halt)continue;
            t.travel+=dt*22.;
            auto lead=vehicle(i,0);
            t.y=lead.y;
            if(lead.y!=(t.side?North:South)+4. && lead.x<=Ports[i].x){
                auto& dest=stock[(i+3)%6];
                if(from.owner==dest.owner){
                    if(from.refinery)dest.fuel=std::min(480,dest.fuel+80);
                    if(from.factory){dest.ammo=std::min(48,dest.ammo+8);dest.parts+=10;}
                    ++shipments;
                }else if(from.factory && dest.parts>0){
                    dest.parts=std::max(0,dest.parts-10);
                }else if(from.factory){dest.owner=from.owner;dest.runway=100;}
                t.travel=42.;t.y=vehicle(i,0).y;
            }
        }
    }
    bool strike(double x,double y,double z){
        for(int i=0;i<6;i++){
            auto& a=Ports[i];auto& s=stock[i];
            if(trucks[i].alive && std::abs(z)<7)for(int slot=0;slot<3;slot++){
                auto p=vehicle(i,slot);
                if(std::hypot(x-p.x,y-p.y)<6){trucks[i].alive=false;return true;}
            }
            if(z < -5. || z>60)continue;
            if(std::hypot(x-a.x+340,y-a.y-355)<70 && s.refinery){s.refinery=false;return true;}
            if(std::hypot(x-a.x-340,y-a.y-355)<70 && s.factory){s.factory=false;return true;}
            if(std::hypot(x-a.x-105,y-a.y-360)<30 && s.radar){s.radar=false;return true;}
            if(z<=1. && a.strip(x,y)){s.runway=std::max(0,s.runway-45);return true;}
        }
        for(int k=0;k<3;k++)if(intact[k] && std::abs(x-Crossing(k))<15 && std::abs(y-SpanCentre(k))<=450 && z>=-15 && z<19){
            intact[k]=false;
            for(int i:{k,k+3})if(distance(i)<490.) trucks[i].alive=false;
            return true;
        }
        return false;
    }
};
}
