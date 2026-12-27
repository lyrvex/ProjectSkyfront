#include "../Unreal/Skyfront/Source/Skyfront/FlightEffects.h"
#include "../Unreal/Skyfront/Source/Skyfront/ReleaseTiming.h"
#include "../Unreal/Skyfront/Source/Skyfront/SkySound.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <vector>

using namespace FlightEffects;
using namespace SkySound;
using Buffer=std::vector<int16_t>;
static double band(const Buffer& pcm,double hz){
    double x=0.,y=0.;
    const int start=Rate/4;
    for(int k=start;k<Rate;k++){
        const double phase=Tau*k*hz/Rate;
        x+=pcm[k]*std::sin(phase);y+=pcm[k]*std::cos(phase);
    }
    return std::hypot(x,y)/(Rate-start);
}
static void rotorTest(){
    Synth synth,blocks;Mix run;
    run.firing=true;run.jetLevel=0.;
    Buffer pcm(Rate),split(Rate);
    synth.render(run,pcm.data(),Rate);
    for(int k=0;k<Rate;k+=397)blocks.render(run,split.data()+k,std::min(397,Rate-k));
    assert(split==pcm);
    double mean=0.;
    for(int k=Rate/4;k<Rate;k++)mean+=pcm[k];
    mean/=Rate*3/4;
    printf("Cannon bias %.2f PCM units\n",mean);
    assert(std::abs(mean)<100.);
    double peak=0.;int frequency=0;
    for(int hz=70;hz<130;hz++){
        const double power=band(pcm,hz);
        if(power>peak){peak=power;frequency=hz;}
    }
    printf("Mechanical band %d Hz at %.1f, 80 Hz %.1f and 120 Hz %.1f\n",frequency,peak,band(pcm,80),band(pcm,120));
    assert(frequency>=98 && frequency<=102 && peak>2.*std::max(band(pcm,80),band(pcm,120)));
    run.firing=false;
    synth.render(run,pcm.data(),Rate);
    for(int k=Rate*3/4;k<Rate;k++)assert(std::abs(pcm[k])<=1);
}
static void stereoTest(){
    Mix m;m.cues=Launch|Release;m.bearing=1.;m.jetLevel=0.;m.shift=doppler(98.);
    Synth right,left,muted,over;
    Buffer a(2*Rate),b(2*Rate),c(2*Rate),d(2*Rate);
    right.render(m,a.data(),Rate,true);
    m.bearing=-1.;left.render(m,b.data(),Rate,true);
    m.shift=doppler(-75.);over.render(m,d.data(),Rate,true);
    m.weaponLevel=0;muted.render(m,c.data(),Rate,true);
    double l=0.,r=0.,delta=0.;
    for(int k=0;k<Rate;k++){
        assert(a[2*k]==b[2*k+1] && a[2*k+1]==b[2*k]);
        assert(!c[2*k] && !c[2*k+1]);
        l+=double(a[2*k])*a[2*k];r+=double(a[2*k+1])*a[2*k+1];
        delta+=std::abs(int(b[2*k])-d[2*k]);
    }
    assert(r>l*2. && delta>500000);
    assert(doppler(-40)>1. && doppler(0)==1. && doppler(260)<1.);
    printf("Stereo isolation %.1f dB, relative-motion difference %.0f\n",10.*std::log10(r/l),delta);
}
static void effectTiming(){
    for(int hz:{15,25,30,60,90,120,144,240}){
        const double dt=1./hz;
        double wait=0.,smallest=1.,largest=0.,wingPeak=0.;
        int count=0,tracers=0;
        for(int i=0;i<hz;i++){
            const double age=dt-wait;
            const int n=SkyfrontSim::GunCycle(wait,dt,true,240-count);
            for(int j=0;j<n;j++){
                tracers+=((240-count)%5)==0;
                ++count;
            }
            if(n){
                const double power=muzzle(std::clamp(age-.01*(n-1),0.,dt),240-count);
                smallest=std::min(smallest,power);largest=std::max(largest,power);
            }
            wingPeak=std::max(wingPeak,std::abs(wingMotion(5.-dt*(i+1))));
        }
        assert(count==100 && tracers==20);
        assert(largest>smallest && largest<=1. && smallest>0.);
        assert(wingPeak>.2 && wingPeak<2.5);
    }
    assert(wingMotion(4.5)==0. && muzzle(.024,13)==0.);
    for(int k=0;k<180;++k)for(int j=0;j<14;j++){
        const double t=(j+.35)/14.;
        const FlameSlice flame(t,k*.01,j);
        assert(flame.radius>.1 && flame.radius<.5 && flame.opacity>=0 && flame.opacity<=1.);
        if(j==0)assert(flame.heat>5.5);
        if(j==13)assert(flame.heat<1.);
    }
    const Wake bright(.3,8.,puffSun(.6,0.),2.),dark(.3,8.,puffSun(-.5,0.),2.);
    const Wake west(.3,-8.,1.,2.),gone(TrailDuration,8.,1.,2.);
    assert(bright.opacity>dark.opacity && bright.lateral>0. && west.lateral<0. && !gone.opacity);
    assert(condensation(340.,1.,.9,true,false)>condensation(340.,1.,0.,false,false));
    assert(!condensation(280.,1.,.6,true,false) && !condensation(340.,7.,1.,false,true));
    puts("8 frame rates: 100 rounds/s, 20 tracers/s, tapered flash, wake and condensation OK");
}
static void sample(){
    constexpr int frames=9*Rate;
    Buffer pcm(2*frames);
    Synth synth;Mix m;m.power=.61;m.speed=148.;m.master=.56;
    for(int n=0;n<900;n++){
        m.cues=0;m.inside=n>=500;
        m.firing=(n>=50 && n<113) || (n>=553 && n<616);
        if(n==209 || n==367 || n==715)m.cues=Release;
        if(n==209 || n==379 || n==727)m.cues|=Launch;
        m.bearing=n<367?-.85:.85;
        m.shift=doppler(std::clamp((n<367?n-209:n<715?n-379:n-727)*2.7,0.,360.));
        if(n>=860)m.master=.56*(899.-n)/39.;
        synth.render(m,pcm.data()+2*n*(Rate/100),Rate/100,true);
    }
    std::ofstream out("Builds/FlightEffects.wav",std::ios::binary);
    auto u16=[&](unsigned v){out.put(char(v));out.put(char(v>>8));};
    auto u32=[&](unsigned v){u16(v);u16(v>>16);};
    out<<"RIFF";u32(36+frames*4);out<<"WAVEfmt ";u32(16);
    u16(1);u16(2);u32(Rate);u32(Rate*4);u16(4);u16(16);out<<"data";u32(frames*4);
    for(auto v:pcm)u16(uint16_t(v));
    assert(out.good());
}
int main(){
    setvbuf(stdout,nullptr,_IONBF,0);
    rotorTest();stereoTest();effectTiming();sample();
}
