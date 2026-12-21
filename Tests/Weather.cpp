#include "../Unreal/Skyfront/Source/Skyfront/WeatherModel.h"
#include "../Unreal/Skyfront/Source/Skyfront/SkySound.h"
#include <cassert>
#include <cstdio>

int main(){
    SkyfrontSim::Conditions Sky;
    Sky.Clock=23.5;
    Sky.Advance(60.,0.);
    assert(Sky.Clock==23.5 && Sky.Night==1. && !Sky.Rain);
    Sky.Rate=2;
    Sky.Advance(30.,0.,false);
    assert(Sky.Clock==23.5);
    Sky.Advance(30.,0.);
    assert(std::abs(Sky.Clock-.5)<1.e-6);
    Sky.Rate=1;
    Sky.Advance(3600.,0.);
    assert(std::abs(Sky.Clock-1.5)<1.e-6);
    Sky.Clock=12.;
    Sky.Mode=2;
    Sky.Advance(0.,0.);
    assert(Sky.Rain>.5 && Sky.Night==0. && Sky.Wind()>0.);
    Sky.Advance(0.,2000.);
    assert(Sky.Rain==0.);
    for(int I=0;I<5;++I){
        Sky.Mode=I;
        double Y=0.,V=0.;
        for(int J=0;J<1200;++J) Sky.Drift(1./120.,J/120.,Y,V);
        assert(Sky.Wind()>0.?Y>0.:Y==0.);
        assert(std::abs(V)<3.);
        std::printf("Mode %d: drift %.2f m in 10 s, vertical %.2f m/s\n",I,Y,V);
    }
    Sky.Seconds=15.99;
    Sky.Advance(.02,0.);
    assert(Sky.Flash>.9 && Sky.Rain==1.);
    Sky.Advance(.5,0.);
    assert(Sky.Flash==0.);
    SkySound::Mix M;
    M.rain=1.; M.thunder=1.;
    SkySound::Synth Synth;
    int16_t Samples[2048];
    Synth.render(M,Samples,2048);
    assert(*std::max_element(Samples,Samples+2048)>100);
    puts("Weather PASS");
}
