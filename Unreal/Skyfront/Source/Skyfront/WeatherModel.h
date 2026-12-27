#pragma once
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
    static constexpr double VentX=28600.,VentY=23200.;
    static double plume(double u,double v,double h){
        if(h<0. || h>4400.)return 0.;
        const double r=460.+.42*h;
        return std::exp(-(u*u+v*v)/(r*r))*std::min(1.,(4400.-h)/850.);
    }
    double front(double y)const{return -3000.*std::cos(.01*Seconds)-1100.*std::sin(y*.0007);}
    double CentreX()const{return 19700.*std::sin(Seconds*.0016);}
    double CentreY()const{return 2600.+24100.*std::sin(Seconds*.00117);}
    double CellAt(double X,double Y) const {
        const double T=Seconds;
        const double U=X-CentreX(), V=Y-CentreY();
        const double R=std::hypot(U,V);
        if(Mode==10){
            const double along=std::clamp(Y-VentY,0.,5400.);
            return plume(X-VentX-.2*along,Y-VentY-along,along/1.5);
        }
        if(Mode==5){
            const double Band=std::cos(.0018*R-3.*std::atan2(V,U)+.035*T);
            return std::clamp((R-1400.)/1000.,0.,1.)*std::clamp(1.16-(R-2400.)/13000.,0.,1.)*(.86+.14*Band);
        }
        if(Mode==6) return std::exp(-R*R/1800000.);
        if(Mode==7 || Mode==8) return .5+.5*std::tanh((X-front(Y))/1800.);
        const double Cover=std::clamp(.45+.21*std::cos(.00053*U)+.25*std::sin(.00072*V+.00019*X)+.09*std::sin(.002*U),0.,1.);
        return (Mode==4 || Mode==9)?Cover:Mode==2?.48*Cover:0.;
    }
    void Sample(double X,double Y,double Z,double Dt){
        Local=CellAt(X,Y);
        const double Height=Z-1800.;
        Ash=Mode==10?plume(X-VentX-.3*Height,Y-VentY-1.5*Height,Height):0.;
        Exposure=std::clamp(Exposure+Dt*(Ash>.38?.43*Ash:-.11),0.,1.);
        const double U=X-CentreX();
        Rotation=Mode==5 || Mode==6?Local*U/std::max(400.,std::abs(U)):0.;
        Down=(Mode==4 || Mode==9)?std::max(0.,Local-.74)*48.*std::clamp(1.-Z/1300.,0.,1.):0.;
        Ice=std::clamp(Ice+Dt*(Mode==8 && Z>600.?.024*Local:-.013),0.,1.);
    }
    bool Closed(double X,double Y) const {
        return Mode>=5 && CellAt(X,Y)>(Mode==6?.63:.84);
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
    void Drift(double Dt,double T,double& Y,double& ClimbSpeed) const {
        const double V=Wind();
        ClimbSpeed+=Dt*((Mode==6?20.*Local:0.)-Down);
        if(V==0.) return;
        Y+=Dt*V*(.73+.22*std::sin(T*.74)+.12*std::sin(T*2.9));
        ClimbSpeed+=Dt*V*(.22*std::sin(T*2.4)+.12*std::sin(T*5.7));
    }
};
}
