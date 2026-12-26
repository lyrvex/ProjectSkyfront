#include "../Unreal/Skyfront/Source/Skyfront/Runway.h"
#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include <cassert>
#include <cstdio>

using namespace SkyfrontSim;
constexpr double Dt=1./120.;

int main(){
    const Runway::Surface Strip(1200.,0.),Grass(2700.,0.);
    for(const auto& Surface:{Strip,Grass}){
        for(double Sink:{2.5,4.,4.1,5.,6.,6.1,13.,13.1}){
            FlightState F;
            LandingGear Gear;
            F.Height=Surface.Height;
            F.Speed=80.;
            F.TouchdownRate=Sink;
            const bool Hit=Surface.Impact(F,Gear,true,Surface,Dt);
            assert(Hit==(Sink>13.));
            if(Hit) continue;
            const bool Broken=Sink>(Surface.Paved?6.:4.);
            assert(Gear.Collapsed==Broken);
            assert(F.TouchdownRate==Sink);
            // Rolling onto a different surface must not reinterpret the landing.
            const auto& Other=Surface.Paved?Grass:Strip;
            assert(!Other.Impact(F,Gear,false,Surface,Dt));
            assert(Gear.Collapsed==Broken);
            if(Broken){
                for(int I=0;I<120;I++) Gear.Slide(F,Dt);
                assert(Gear.Extension==0. && F.Speed<72. && F.Grounded);
                Gear={};
                assert(!Gear.Collapsed && Gear.Extension==1.);
            }
        }
        // Approach from above with the real pilot model.
        for(double Sink:{2.5,5.,8.}){
            FlightState F;
            LandingGear Gear;
            F.Grounded=false;
            F.Height=Surface.Height+.01;
            F.Speed=80.;
            F.Climb=-Sink;
            F.Pitch=std::atan2(F.Climb,F.Speed);
            PilotStep(F,Dt,0.,0.,false,0.,false,Surface.Height);
            assert(!Surface.Impact(F,Gear,true,Surface,Dt));
            assert(F.Grounded && F.Height==Surface.Height && F.Climb==0.);
            assert(Gear.Collapsed==(Sink>(Surface.Paved?6.:4.)));
            std::printf("%s %.2f m/s: %s\n",Surface.Paved?"Runway":"Grass",
                        F.TouchdownRate,Gear.Collapsed?"gear collapsed":"gear intact");
        }
    }
    // A rising surface can meet the wheels before PilotStep detects contact.
    FlightState F;
    LandingGear Gear;
    F.Grounded=false;
    F.Height=Grass.Height;
    F.Climb=-3.;
    auto Previous=Grass;
    Previous.Height-=2.*Dt;
    assert(!Grass.Impact(F,Gear,true,Previous,Dt));
    assert(F.Grounded && Gear.Collapsed && std::abs(F.TouchdownRate-5.)<1e-8);
    const Runway::Surface Water(13000.,13000.);
    assert(Water.Impact(F,Gear,true,Water,Dt));
}
