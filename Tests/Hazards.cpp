#include "../Unreal/Skyfront/Source/Skyfront/WeatherModel.h"
#include <cassert>
#include <cstdio>

int main(){
    using namespace SkyfrontSim;
    Conditions w;
    w.Mode=10;
    for(int tick=0;tick<600;tick++){
        w.Sample(w.VentX+300,w.VentY+1500,2800,1./60.);
        w.Advance(1./60.,2800);
    }
    assert(w.Ash>.95 && w.Exposure>.95 && w.Rain==0);
    assert(w.CellAt(w.VentX+300,w.VentY+1500)>.9);
    w.Sample(0,0,500,12);assert(w.Exposure==0);
    w.Mode=7;
    for(double y=-35000;y<=35000;y+=250){
        assert(std::abs(w.CellAt(w.front(y),y)-.5)<.00001);
        assert(w.Closed(w.front(y)+4000,y));
    }
    for(int mode=0;mode<=10;mode++){
        w.Mode=mode;
        for(int i=0;i<180;i++){
            w.Seconds=i*20.;
            w.Sample(9000,-3100,600,.1);
            w.Advance(.1,600);
            assert(std::isfinite(w.Wind()) && w.Rain>=0 && w.Rain<=1 && w.Ice>=0 && w.Ice<=1);
        }
    }
    puts("Plume exposure and recovery, dust front, 11 weather presets OK");
}