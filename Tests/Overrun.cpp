#include "../Unreal/Skyfront/Source/Skyfront/Runway.h"
#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include <cassert>
#include <cstdio>

using namespace SkyfrontSim;
constexpr double Dt=1./120.;

int main(){
    for(double Dir:{1.,-1.}){
        for(bool Brake:{false,true}){
            FlightState F;
            LandingGear Gear;
            double X=Dir>0.?0.:2400.;
            const double Edge=Dir>0.?Runway::End:Runway::Start;
            double ExitSpeed=0.;
            for(int I=0;I<12000;++I){
                const double Beyond=Dir*(X-Edge);
                const bool Stop=Brake && Beyond>0.;
                const bool Pull=!Brake && Beyond>250.;
                const Runway::Surface Before(X,0.);
                PilotStep(F,Dt,Stop?0.:1.,Pull?1.:0.,Stop,0.,!Stop,Before.Height);
                X+=Dir*F.Speed*Dt;
                const Runway::Surface After(X,0.);
                const bool Hit=After.Impact(F,Gear,false,Before,Dt);
                assert(!Hit && !Gear.Collapsed);
                if(Beyond>0. && ExitSpeed==0.) ExitSpeed=F.Speed;
                if(!F.Grounded || (Stop && F.Speed==0.)) break;
                assert(F.Height==After.Height && F.Climb==0.);
            }
            assert(ExitSpeed>220. && F.Speed<ExitSpeed && Dir*(X-Edge)>250.);
            if(Brake) assert(F.Grounded && F.Speed==0.);
            else assert(!F.Grounded && F.Height>Runway::Surface(X,0.).Height);
            std::printf("Direction %+.0f, %.1f m/s at exit, %s %.1f m beyond runway\n",
                        Dir,ExitSpeed,Brake?"stop":"lift",Dir*(X-Edge));
        }
    }

    FlightState F;
    LandingGear Gear;
    const Runway::Surface Strip(1200.,29.9),Grass(1200.,30.);
    F.Speed=30.;
    assert(!Grass.Impact(F,Gear,false,Strip,Dt));
    assert(F.Height<0. && F.Speed<30.);
    assert(!Strip.Impact(F,Gear,false,Grass,Dt));
    assert(F.Height==0. && !Gear.Collapsed);
    const Runway::Surface Water(13000.,13000.),Hill(3900.,-2850.);
    assert(Water.Impact(F,Gear,false,Grass,Dt));
    assert(Hill.Impact(F,Gear,false,Grass,Dt));
    F.Grounded=false;
    F.Height=20.;
    assert(!Grass.Impact(F,Gear,true,Grass,Dt));
    assert(F.Height==20.);
}
