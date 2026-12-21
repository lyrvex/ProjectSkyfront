#pragma once
#include <cmath>
#include <algorithm>
namespace SkyfrontSim {
struct Conditions {
    // Menu order: fair, overcast, rain, fog, storm.
    int Mode=0, Hour=15, Rate=0;
    double Clock=15., Seconds=0.;
    double Night=0., Rain=0., Flash=0.;
    double Wind() const { return Mode==4?9.:Mode==2?5.:Mode==1?2.:0.; }
    double Sun() const { return std::cos((Clock-12.)*.261799387799); }
    double BoltAge() const { return std::fmod(Seconds,16.); }
    void Advance(double Dt,double Height,bool Flying=true){
        Seconds+=Dt;
        if(Flying) Clock=std::fmod(Clock+Dt*(Rate==2?120.:Rate==1?1.:0.)/3600.,24.);
        Night=std::clamp((.08-Sun())/.24,0.,1.);
        const double Below=std::clamp((1900.-Height)/800.,0.,1.);
        Rain=(Mode==4?1.:Mode==2?.61:0.)*Below;
        Flash=Mode==4?std::max(0.,1.-BoltAge()/.34):0.;
    }
    void Drift(double Dt,double T,double& Y,double& ClimbSpeed) const {
        const double V=Wind();
        if(V==0.) return;
        Y+=Dt*V*(.73+.22*std::sin(T*.74)+.12*std::sin(T*2.9));
        ClimbSpeed+=Dt*V*(.22*std::sin(T*2.4)+.12*std::sin(T*5.7));
    }
};
}
