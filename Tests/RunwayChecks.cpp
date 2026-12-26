#include "../Unreal/Skyfront/Source/Skyfront/RunwayChecks.h"
#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include <cassert>
#include <cstdio>

using namespace SkyfrontSim;
int main(){
    constexpr double Dt=1./120.;
    for(const auto& Trial:Runway::Trials){
        FlightState F;
        LandingGear Gear;
        DampedStick Stick;
        double X=0.,Heading=0.,Power=0.;
        bool Brake=false,Passed=false;
        Trial.Setup(F,X,Heading);
        for(int I=1;I<=7200 && !Passed;I++){
            Stick.Advance(Dt);
            Trial.Drive(X,Stick,Power,Brake);
            const Runway::Surface Before(X,0.);
            const bool Air=!F.Grounded;
            if(Gear.Collapsed) Gear.Slide(F,Dt);
            else{
                PilotStep(F,Dt,Power,Stick.Pitch(),Brake,0.,false,Before.Height);
                Gear.Step(Dt,F.Grounded,F.Height-Before.Height,F.Climb,F.Speed);
            }
            X+=F.Axes.East()*F.Speed*Dt;
            assert(!Runway::Surface(X,0.).Impact(F,Gear,Air,Before,Dt));
            if(!Trial.Sink && !F.Grounded) assert(Stick.Target.Up>0.);
            if(I%12==0) Passed=Trial.Passed(X,F,Gear);
        }
        std::printf("x %.1f speed %.1f sink %.2f collapsed %d\n",X,F.Speed,F.TouchdownRate,int(Gear.Collapsed));
        assert(Passed);
    }
}
