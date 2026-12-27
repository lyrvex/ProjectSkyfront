#pragma once
#include "Archipelago.h"
#include <cstdint>
#include <cmath>
#include <algorithm>
namespace SkyfrontSim {
struct Conditions {
    // Menu order: fair, overcast, rain, fog, storm.
    int Mode=0, Hour=15, Rate=0;
    double Clock=15., Seconds=0.;
    double Night=0., Rain=0., Flash=0.;
    double Local=0., Ice=0., Rotation=0., Down=0.;
    double Exposure=0.,Ash=0.;
    double Stream=0.;
    static constexpr double VentX=28600.,VentY=23200.;
    static double ventAltitude(){
        static const double terrain=GroundAt(VentX,VentY);
        return terrain;
    }
    static double plume(double u,double v,double h){
        if(h<0. || h>4400.)return 0.;
        const double r=460.+.42*h;
        return std::exp(-(u*u+v*v)/(r*r))*std::min(1.,(4400.-h)/850.);
    }
    double AshAt(double x,double y,double z)const{
        if(Mode!=10)return 0.;
        const double h=z-ventAltitude();
        return plume(x-VentX-.3*h,y-VentY-1.5*h,h);
    }
    double front(double y)const{return -3000.*std::cos(.01*Seconds)-1100.*std::sin(y*.0007);}
    double CentreX()const{return 19700.*std::sin(Seconds*.0016);}
    double CentreY()const{return 2600.+24100.*std::sin(Seconds*.00117);}
    // Continuous advection, with broad fronts, small cells and fine edges all
    // driven by the same coordinates on the map, at the strips and in flight.
    static double noise(double x,double y){
        const int i=int(std::floor(x)),j=int(std::floor(y));
        auto curve=[](double t){return t*t*(3.-2.*t);};
        auto lattice=[](int a,int b){
            std::uint32_t h=std::uint32_t(a)*0x9E3779B1u+std::uint32_t(b)*0x85EBCA77u+317u;
            h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;
            return double(h>>8)*(1./16777216.);
        };
        const double u=curve(x-i),v=curve(y-j);
        return (1.-v)*((1.-u)*lattice(i,j)+u*lattice(i+1,j))
            +v*((1.-u)*lattice(i,j+1)+u*lattice(i+1,j+1));
    }
    static double field(double x,double y,double time){
        const double u=x+4200.*(noise(y/9100.,x/11100.)-.5);
        const double v=y+3350.*(noise(x/7140.,-y/5100.)-.5);
        const double airMass=noise(u/13400.-1.,v/9000.+2.);
        const double cell=noise((u-.61*v)/4250.+time*.0016,(u*.32+v)/3010.);
        const double billow=noise((u+v)/1220.,(u-v)/1370.+time*.0032);
        const double fine=noise(v/444.,u/762.-time*.014);
        return std::clamp(1.69*(.53*airMass+.29*cell+.13*billow+.05*fine)-.408,0.,1.);
    }
    double CellAt(double X,double Y) const {
        if(Mode<2 || Mode==3)return 0.;
        const double T=Seconds;
        const double U=X-CentreX(), V=Y-CentreY();
        const double R=std::hypot(U,V);
        if(Mode==10){
            const double along=std::clamp(Y-VentY,0.,5400.);
            return plume(X-VentX-.2*along,Y-VentY-along,along/1.5);
        }
        if(Mode==5){
            if(R>=18500. || R<=1400.)return 0.;
            const double texture=noise(U/1880.,V/2100.-T*.002)-.5;
            const double fleck=noise(U/590.+T*.014,V/640.)-.5;
            const double Band=std::cos(.0018*R-3.*std::atan2(V,U)+.035*T+texture*1.35);
            const double rings=std::clamp((R-1400.)/1000.,0.,1.)*std::clamp(1.16-(R-2400.)/13000.,0.,1.);
            return std::clamp(rings*(.86+.14*Band+.16*texture+.17*fleck),0.,1.);
        }
        if(Mode==6) return std::exp(-R*R/1800000.);
        if(Mode==7 || Mode==8) return .5+.5*std::tanh((X-front(Y))/1800.);
        const double Cover=field(U,V,T);
        return (Mode==4 || Mode==9)?Cover:Mode==2?.48*Cover:0.;
    }
    void Sample(double X,double Y,double Z,double Dt){
        Local=CellAt(X,Y);
        Ash=AshAt(X,Y,Z);
        Exposure=std::clamp(Exposure+Dt*(Ash>.38?.43*Ash:-.11),0.,1.);
        const double U=X-CentreX(),V=Y-CentreY();
        const double spin=(Mode==5 || Mode==6)?Local/std::max(400.,std::hypot(U,V)):0.;
        Rotation=spin*U;
        Stream=-spin*V;
        Down=(Mode==4 || Mode==9)?std::max(0.,Local-.74)*48.*std::clamp(1.-Z/1300.,0.,1.):0.;
        Ice=std::clamp(Ice+Dt*(Mode==8 && Z>600.?.024*Local:-.013),0.,1.);
    }
    bool Closed(double X,double Y) const {
        return Mode>=5 && Mode!=10 && CellAt(X,Y)>(Mode==6?.63:.84);
    }
    double Wind() const { return Mode>=5?(Mode<=6?34.*Rotation:16.*Local):Mode==4?9.:Mode==2?5.:Mode==1?2.:0.; }
    double Sun() const { return std::cos((Clock-12.)*.261799387799); }
    double BoltAge() const { return std::fmod(Seconds,16.); }
    void Advance(double Dt,double Height,bool Flying=true){
        Seconds+=Dt;
        if(Flying) Clock=std::fmod(Clock+Dt*(Rate==2?120.:Rate==1?1.:0.)/3600.,24.);
        Night=std::clamp((.08-Sun())/.24,0.,1.);
        const double Below=std::clamp((1900.-Height)/800.,0.,1.);
        Rain=Mode>=5?(Mode==7 || Mode==10?0.:Local)*Below:(Mode==4?1.:Mode==2?.61:0.)*Below;
        Flash=(Mode==4 || ((Mode==6 || Mode==9) && Local>.5))?std::max(0.,1.-BoltAge()/.34):0.;
    }
    // Freeze the discharge at its world position, even while the observer turns.
    int boltIndex=-1;
    double boltX=0.,boltY=0.,boltTop=0.,boltBase=0.,thunderDelay=0.,thunderLevel=0.;
    bool sheet=false;
    void discharge(double x,double y,double z){
        const int cycle=int(Seconds/16.);
        const bool active=Mode==4 || Mode==5 || Mode==6 || Mode==9;
        if(!active){boltIndex=-1;thunderLevel=0.;Flash=0.;return;}
        if(cycle!=boltIndex){
            boltIndex=cycle;
            thunderLevel=0.;
            if((Mode==4 || Local>.46) && BoltAge()<.34){
                const double a=cycle*2.399963+.69;
                const double r=690.+1160.*(.5+.5*std::sin(cycle*1.927));
                boltX=x+r*std::cos(a);boltY=y+r*std::sin(a);
                const double ground=GroundAt(boltX,boltY);
                sheet=cycle%3==2;
                boltTop=std::max(ground+1350.,std::min(5500.,z+860.));
                boltBase=sheet?boltTop-270.:ground;
                const double path=std::hypot(r,z-std::clamp(z,boltBase,boltTop));
                thunderDelay=path/343.;
                thunderLevel=std::clamp(1700./(800.+path),.06,1.);
            }
        }
        const double t=BoltAge();
        Flash=thunderLevel>0.?std::max(0.,1.-t/.157)+.51*std::max(0.,1.-std::abs(t-.205)/.084):0.;
    }
    double thunder()const{
        const double age=BoltAge()-thunderDelay;
        return age>0.?thunderLevel*std::min(1.,age*17.)*std::exp(-.88*age):0.;
    }
    double AlongWind() const {return 34.*Stream;}
    void Drift(double Dt,double T,double& X,double& Y,double& ClimbSpeed) const {
        X+=Dt*AlongWind()*(.73+.22*std::sin(T*.74)+.12*std::sin(T*2.9));
        Drift(Dt,T,Y,ClimbSpeed);
    }
    void Drift(double Dt,double T,double& Y,double& ClimbSpeed) const {
        const double V=Wind();
        ClimbSpeed+=Dt*((Mode==6?20.*Local:0.)-Down);
        if(V==0.) return;
        Y+=Dt*V*(.73+.22*std::sin(T*.74)+.12*std::sin(T*2.9));
        ClimbSpeed+=Dt*V*(.22*std::sin(T*2.4)+.12*std::sin(T*5.7));
    }
};
}
