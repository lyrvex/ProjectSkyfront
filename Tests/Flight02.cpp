#include "../Unreal/Skyfront/Source/Skyfront/Assist.h"
#include "../Unreal/Skyfront/Source/Skyfront/Archipelago.h"
#include <cassert>
#include <cstdio>
using namespace SkyfrontSim;
int main(){
    FlightState A,B;
    for(int i=0;i<960;i++){
        A.Step(1./120,1,0,false);
        B.Step(1./120,1,0,false,0,true);
    }
    fprintf(stderr,"Dry %.1f boost %.1f\n",A.Speed,B.Speed);
    assert(B.Speed>A.Speed*1.25);
    for(double Bank:{-.85,.85}){
        FlightState F;
        F.Height=800; F.Speed=150; F.Grounded=false;
        double Angle=0;
        for(int i=0;i<1200;i++){
            F.Step(1./120,.25,AssistedStick(F,0,.25,Bank),false,Bank);
            Angle+=F.TurnRate/120;
        }
        fprintf(stderr,"Turn %.2f rad g %.2f height %.1f\n",Angle,F.Load,F.Height);
        assert(Angle*Bank>0 && F.Load>1.3 && std::abs(F.Height-800)<20);
    }
    FlightState Slow; Slow.Grounded=false; Slow.Height=500; Slow.Speed=56;
    for(int i=0;i<120;i++) Slow.Step(1./120,0,1,false);
    assert(Slow.Stall);
    for(int i=0;i<180;i++) Slow.Step(1./120,1,AssistedStick(Slow,-1,1),false);
    assert(!Slow.Stall);
    // Check both runway edges and the grade under the taxiways and apron.
    for(int X=-50;X<=2450;X+=25)
        for(double Y:{-30.,0.,30.,77.,214.})
            assert(std::abs(GroundAt(X,Y)+.012)<1.e-6);
    for(auto T:Towns) for(int X=-192;X<=192;X+=24) for(int Y=-192;Y<=192;Y+=24){
        assert(Developed(T.X+X,T.Y+Y));
        assert(std::abs(GroundAt(T.X+X,T.Y+Y)+.012)<1.e-6);
    }
    for(auto Strip:Fields){
        const double C=Strip.Centre,L=Strip.HalfLength;
        assert(NearestField(C).Centre==C);
        for(double Sign:{-1.,1.}){
            assert(!OnRunway(C+Sign*(L+1.),0.) && !OnRunway(C,Sign*30.));
            for(double X=-L;X<=L;X+=10.){
                assert(OnRunway(C+X,Sign*29.99));
                assert(std::abs(GroundAt(C+X,Sign*30.)+.012)<1.e-6);
            }
            FlightState Landing;
            Landing.Height=3.; Landing.Grounded=false; Landing.Speed=80.; Landing.Climb=-2.;
            for(int i=0;i<4800 && Landing.Speed>0.;++i){
                const bool Brake=Landing.Grounded;
                Landing.Step(1./120,Brake?0.:.1,Brake?0.:.38+.12*(-1.-Landing.Climb),Brake);
                assert(OnRunway(C+Sign*(Landing.Distance-L+90.),0.));
            }
            assert(Landing.Grounded && Landing.TouchdownRate<3. && Landing.Speed==0.);
            printf("Field %.0f direction %.0f touchdown %.2f stop %.1f m\n",C,Sign,Landing.TouchdownRate,Landing.Distance);
        }
    }
    assert(GroundAt(13000,13000)==Sea && GroundAt(3900,-2850)>350);
    puts("PASS");
}
