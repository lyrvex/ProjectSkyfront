#include "../Unreal/Skyfront/Source/Skyfront/LandingPractice.h"
#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include "../Unreal/Skyfront/Source/Skyfront/MouseStick.h"
#include <cassert>
#include <cstdio>

using namespace SkyfrontSim;
constexpr double Dt=1./120.;

int main(){
    FlightState Free;
    double X=0.,Heading=0.,Power=0.;
    StartApproach(FlightMode::Free,Free,X,Heading,Power);
    assert(Free.Grounded && X==0. && Power==0.);
    assert(NextMode(FlightMode::Free)==FlightMode::Approach000);
    assert(NextMode(FlightMode::Approach000)==FlightMode::Approach180);
    assert(NextMode(FlightMode::Approach180)==FlightMode::Free);

    for(auto Mode:{FlightMode::Approach000,FlightMode::Approach180}){
        const double Dir=Mode==FlightMode::Approach000?1.:-1.;
        for(double Push:{22.,23.,24.}){
            FlightState F;
            LandingGear Gear;
            DampedStick Stick;
            Touchdown Result;
            StartApproach(Mode,F,X,Heading,Power);
            const auto G=Runway::Approach(X,0.,F.Height,Heading);
            assert(G.Visible && G.Distance==1600. && G.Above==0. && G.AxisRight==0.);
            assert(!F.Grounded && F.Tracking && std::abs(std::hypot(F.Speed,F.Climb)-100.)<1e-8);
            assert(F.Axes.East()*Dir>.99 && Gear.Extension==1.);
            bool Final=false;
            double Y=0.;
            for(int I=0;I<7200 && F.Speed>0.;I++){
                // Replay two deliberate mouse movements, then centre and brake.
                if(I==120) Stick.Move(0.,-Push);
                if(!Final && F.Height<25.){Stick.Move(0.,-180.);Final=true;}
                const bool Air=!F.Grounded;
                if(!Air){Power=0.;Stick.Center();}
                Stick.Advance(Dt);
                const Runway::Surface Before(X,Y);
                PilotStep(F,Dt,Power,Stick.Pitch(),!Air,0.,false,Before.Height);
                Gear.Step(Dt,F.Grounded,F.Height-Before.Height,F.Climb,std::hypot(F.Speed,F.Climb));
                Heading=std::atan2(F.Axes.North(),F.Axes.East());
                X+=std::cos(Heading)*F.Speed*Dt;
                Y+=std::sin(Heading)*F.Speed*Dt;
                const Runway::Surface After(X,Y);
                assert(!After.Impact(F,Gear,Air,Before,Dt));
                if(Air && F.Grounded){
                    assert(!Result.Recorded && Gear.Extension==1.);
                    Result.Capture(Mode,F,X,Y);
                }
                if(Result.Recorded) assert(After.Paved && !Gear.Collapsed);
            }
            assert(Result.Recorded && Result.OnStrip && Result.Offset<.01);
            assert(Result.FromThreshold>0. && Result.FromThreshold<800.);
            assert(Result.Sink>0. && Result.Sink<3. && F.Speed==0.);
            std::printf("Course %03d, push %.0f: touchdown %.1f m, sink %.2f m/s, stop X %.1f\n",
                        Dir>0.?0:180,Push,Result.FromThreshold,Result.Sink,X);
        }
        // With the stick centred the normal level assist takes over.
        // Passing the threshold must not trigger an automatic landing.
        FlightState HandsOff;
        StartApproach(Mode,HandsOff,X,Heading,Power);
        for(int I=0;I<18*120;++I){
            PilotStep(HandsOff,Dt,Power,0.,false,0.,false,Runway::Surface(X,0.).Height);
            X+=Dir*HandsOff.Speed*Dt;
        }
        assert(Runway::Contains(X,0.) && !HandsOff.Grounded && HandsOff.Height>15.);
        Touchdown Field;
        Field.Capture(Mode,Free,1000.,-45.);
        assert(Field.Recorded && !Field.OnStrip && Field.Offset==45.);
    }
}
