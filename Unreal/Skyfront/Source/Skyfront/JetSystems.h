#pragma once
#include <algorithm>
namespace SkyfrontSim {
struct JetSystems {
    struct Side {
        double Fuel=1., Fire=0.;
        bool Leak=false, Hydraulic=false, EngineOut=false;
        bool Running() const { return !EngineOut && Fuel>0.; }
    } Unit[2];

    void WingHit(int K,double Span){
        auto& S=Unit[K];
        if(Span<=4.2) S.Leak=true;
        if(Span<=3.6) S.Hydraulic=true;
        if(Span<=3. && !S.EngineOut){
            S.EngineOut=true;
            if(S.Fuel>0.) S.Fire=12.;
        }
    }
    void Step(double Dt,double Power,bool Boost){
        for(auto& S:Unit){
            const double Flow=S.Running()?Power*(Boost && Power>.94?.0015:.00045):0.;
            S.Fuel=std::max(0.,S.Fuel-Dt*(Flow+(S.Leak?.012:0.)));
            S.Fire=S.Fuel>0.?std::max(0.,S.Fire-Dt):0.;
        }
    }
    double Available(double Power) const { return Power*.5*(Unit[0].Running()+Unit[1].Running()); }
    double Control() const { return 1.-.24*(Unit[0].Hydraulic+Unit[1].Hydraulic); }
    double Roll(double Input,double L,double R,int TailDifference) const {
        const double Authority=Control()*(1.-.33*(L+R));
        // Reserve enough travel to arrest the roll even with one damaged circuit.
        const double Bias=std::clamp(.78*(R-L)+.12*TailDifference,-.72*Authority,.72*Authority);
        return std::clamp(Input*Authority+Bias,-1.,1.);
    }
    double Yaw(double Power) const { return .16*Power*(Unit[0].Running()-Unit[1].Running()); }
};
}
