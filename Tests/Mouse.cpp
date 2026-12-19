#include "../Unreal/Skyfront/Source/Skyfront/MouseStick.h"
#include "../Unreal/Skyfront/Source/Skyfront/Assist.h"
#include <cassert>
#include <cstdio>

int main()
{
    SkyfrontSim::MouseStick S;
    SkyfrontSim::FlightState F;
    S.Move(0,180);
    for(int i=0;i<240;i++)
        F.Step(1./120,0,SkyfrontSim::AssistedStick(F,S.Pitch(),0),false);
    assert(F.Grounded && F.Pitch==0 && F.Speed==0);
    S.Center();
    S.Move(5,-5);
    assert(S.Pitch()==0 && S.Roll()==0);
    S.Center();
    S.Move(0,90);
    double Half=S.Pitch();
    assert(Half>0 && Half<.5 && S.Roll()==0);
    for(int Frame=0;Frame<240;++Frame) S.Move(0,0);
    assert(S.Pitch()==Half);
    S.Move(0,200);
    assert(S.Pitch()==1);
    S.Move(0,-180);
    assert(S.Pitch()==0);
    S.Move(0,-180);
    assert(S.Pitch()==-1);
    S.Center();
    S.Move(-180,0);
    assert(S.Roll()==-1);
    S.Move(360,0);
    assert(S.Roll()==1);
    S.Move(0,180);
    assert(S.Roll()>0 && S.Pitch()>0 && std::abs(std::hypot(S.Right,S.Up)-1)<1e-8);
    S.Center();
    for(int i=0;i<90;i++) S.Move(0,1);
    assert(std::abs(S.Pitch()-Half)<1e-8);
    puts("MouseStick PASS: dead zone, pitch, roll, hold, reset, clamp, diagonal, split samples");
}
