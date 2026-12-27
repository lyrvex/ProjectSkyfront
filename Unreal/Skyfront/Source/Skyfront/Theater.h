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
// Station locations follow surveyed crests on the existing height grid.
// Keep at least one full interpolation cell level around the installations.
struct Summit {
    const char* name;
    double x,y,z,pad;
    int side;
};
inline constexpr Summit Summits[]={
    {"LARCH",-5250.,2550.,1152.,88.,0},{"AURORA",33600.,-1200.,1573.3,315.,0},
    {"PINNACLE",13050.,34200.,1637.2,315.,1},{"THORN",26850.,24150.,2510.,165.,1}
};
inline constexpr int SummitCount=4;
inline double gradeSummit(double x,double y,double z){
    for(const auto& site:Summits){
        const double r=std::max(std::abs(x-site.x),std::abs(y-site.y));
        if(r>=site.pad+520.)continue;
        const double t=std::max(0.,(r-site.pad)/520.);
        return site.z+(z-site.z)*t*t*(3.-2.*t);
    }
    return z;
}
inline bool summitPad(double x,double y){
    for(const auto& site:Summits)
        if(std::max(std::abs(x-site.x),std::abs(y-site.y))<site.pad+12.)return true;
    return false;
}
constexpr int SupportEnd=163+SummitCount*3;
struct Facility {double x,y,z,rx,ry,rz;};
inline Facility facility(int id){
    if(id>=163 && id<SupportEnd){
        const auto& site=Summits[(id-163)/3];
        switch((id-163)%3){
        case 0:return {site.x,site.y,site.z+28.,13.,13.,24.};
        case 1:return {site.x+43.,site.y+21.,site.z+3.,12.,12.,3.};
        default:return {site.x-42.,site.y+20.,site.z+3.,9.,9.,3.};
        }
    }
    if(id>=133 && id<163){
        const auto& a=Ports[(id-133)/5];
        switch((id-133)%5){
        case 0:return {a.x-142.,a.y+349.,3.4,28.,7.,3.4};
        case 1:return {a.x-142.,a.y+380.,4.5,35.,11.,4.5};
        case 2:return {a.x+204.,a.y+360.,5.5,36.,23.,5.5};
        case 3:return {a.x+180.,a.y+453.,3.,12.,12.,3.};
        default:return {a.x-180.,a.y+453.,3.,9.,9.,3.};
        }
    }
    if(id>=100 && id<130){
        const auto& a=Ports[(id-100)/5];
        switch((id-100)%5){
        case 0:return {a.x+105.,a.y+360.,a.shortField?6.:17.,a.shortField?4.:7.,a.shortField?3.:7.,a.shortField?6.:17.};
        case 1:return {a.x-340.,a.y+355.,a.shortField?1.5:10.5,a.shortField?24.:40.,a.shortField?19.:31.,a.shortField?1.5:10.5};
        case 2:return {a.x+340.,a.y+355.,a.shortField?4.3:11.,a.shortField?34.:46.,a.shortField?24.:34.,a.shortField?4.3:11.};
        }
    }
    return {};
}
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
    bool power=true,command=true,magazine=true,sam=true,gun=true;
    double serviceTime()const{
        return 6.+(!refinery?12.:0.)+(!factory?12.:0.)+(!power?14.:0.)+(!command?8.:0.)+(!magazine?10.:0.);
    }
    bool scans()const{return radar && power && command;}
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
    // Support targets and hill stations share IDs between sensors, map and collision.
    bool summitRadar[SummitCount]={true,true,true,true};
    bool summitSam[SummitCount]={true,true,true,true};
    bool summitGun[SummitCount]={true,true,true,true};
    bool online(int id)const{
        if(id>=100 && id<130){
            const int i=(id-100)/5;
            const auto& s=stock[i];
            switch((id-100)%5){
            case 0:return s.radar;
            case 1:return s.refinery;
            case 2:return s.factory;
            case 3:return trucks[i].alive;
            default:return s.runway>=72;
            }
        }
        if(id>=130 && id<133)return intact[id-130];
        if(id>=133 && id<163){
            const auto& s=stock[(id-133)/5];
            switch((id-133)%5){
            case 0:return s.command;
            case 1:return s.power;
            case 2:return s.magazine;
            case 3:return s.sam;
            default:return s.gun;
            }
        }
        if(id<163 || id>=SupportEnd)return false;
        int k=(id-163)/3;
        return (id-163)%3==0?summitRadar[k]:(id-163)%3==1?summitSam[k]:summitGun[k];
    }
    int owner(int id)const{
        if(id>=100 && id<130)return stock[(id-100)/5].owner;
        if(id>=133 && id<163)return stock[(id-133)/5].owner;
        if(id>=163 && id<SupportEnd)return Summits[(id-163)/3].side;
        return -1;
    }
    bool disable(int id){
        if(!online(id))return false;
        if(id>=100 && id<130){
            auto& s=stock[(id-100)/5];
            switch((id-100)%5){
            case 0:s.radar=false;break;
            case 1:s.refinery=false;break;
            case 2:s.factory=false;break;
            default:return false;
            }
        }else if(id>=133 && id<163){
            auto& s=stock[(id-133)/5];
            switch((id-133)%5){
            case 0:s.command=false;break;
            case 1:s.power=false;break;
            case 2:s.magazine=false;s.ammo/=3;break;
            case 3:s.sam=false;break;
            default:s.gun=false;break;
            }
        }else if(id>=163 && id<SupportEnd){
            const int k=(id-163)/3;
            switch((id-163)%3){
            case 0:summitRadar[k]=false;break;
            case 1:summitSam[k]=false;break;
            default:summitGun[k]=false;break;
            }
        }else return false;
        return true;
    }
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
                if(s.refinery)s.fuel=std::min(480,s.fuel+(s.power?25:5));
                if(!s.factory)continue;
                if(s.magazine)s.ammo=std::min(48,s.ammo+(s.power?2:1));
                if(!s.command)continue;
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
        for(int id=133;id<SupportEnd;id++){
            const auto p=facility(id);
            if(std::abs(x-p.x)<=p.rx && std::abs(y-p.y)<=p.ry && std::abs(z-p.z)<=p.rz && disable(id))return true;
        }
        for(int i=0;i<6;i++){
            auto& a=Ports[i];auto& s=stock[i];
            if(trucks[i].alive && std::abs(z)<7)for(int slot=0;slot<3;slot++){
                auto p=vehicle(i,slot);
                if(std::hypot(x-p.x,y-p.y)<6){trucks[i].alive=false;return true;}
            }
            if(z < -5. || z>60)continue;
            for(int j=0;j<3;j++){
                const int id=100+5*i+j;
                const auto p=facility(id);
                if(std::abs(x-p.x)<=p.rx && std::abs(y-p.y)<=p.ry && std::abs(z-p.z)<=p.rz && disable(id))return true;
            }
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
