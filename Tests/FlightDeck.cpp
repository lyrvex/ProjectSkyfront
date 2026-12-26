#include "../Unreal/Skyfront/Source/Skyfront/Sortie.h"
#include "../Unreal/Skyfront/Source/Skyfront/WeatherModel.h"
#include "../Unreal/Skyfront/Source/Skyfront/Operations.h"
#include <cassert>
#include <cstdio>
using namespace SkyfrontSim;
int main(){
    for(int bits=0;bits<64;bits++) for(int fuel=25;fuel<=100;fuel+=25){
        Loadout s;s.Mask=bits;s.Fuel=fuel;
        assert(s.Valid() && s.Count()<=6 && s.Weight()>=16125 && s.Weight()<=21800);
        for(int i=0;i<6;i++)assert(s.Loaded(i)==bool(bits&(1<<i)));
    }
    Loadout cargo;cargo.Job=4;cargo.Base=1;assert(!cargo.Valid());
    Conditions c;c.Mode=5;
    assert(c.CellAt(0,2600)==0 && c.CellAt(2600,2600)>.7);
    c.Mode=6;c.Sample(0,2600,300,.1);
    assert(c.Closed(0,2600) && !c.Closed(3000,2600));
    double y=0,v=0;c.Drift(.1,0,y,v);assert(v>0);
    c.Mode=8;c.Sample(1000,0,1800,60);assert(c.Ice>.9);
    c.Mode=0;c.Sample(0,0,0,120);assert(c.Ice==0);
    Ops::Base b;assert(b.ready());b.weatherHold=true;assert(!b.open() && !b.ready());
    b.weatherHold=false;b.ammo=0;assert(!b.ready());b.supply(20);assert(b.ready());
    Ops::World sim;
    sim.bases[2].weatherHold=true;
    assert(sim.accept(Ops::Strike));
    sim.player(.04);assert(sim.mission==Ops::Strike);
    sim.bases[2].damage();sim.player(.04);assert(sim.mission==-1);
    double peak=0;int samples=0;
    for(int i=-GridRadius;i<GridRadius;i++){
        assert(Grid(i+1)>Grid(i) && Grid(i+1)-Grid(i)==PitchAt(Grid(i)));
        for(int j=-GridRadius;j<=GridRadius;j+=4){
            double x=Grid(i)+1200,y0=Grid(j);
            double z=GroundAt(x,y0);
            assert(std::abs(z-std::max(Sea,Elevation(x,y0)))<1.e-6);
            peak=std::max(peak,z);samples++;
        }
    }
    assert(Grid(GridRadius)==60000 && Half==40000 && peak>2000 && peak<=2800);
    printf("%d grid samples peak %.1f m, 256 loadouts, weather OK\n",samples,peak);
}
