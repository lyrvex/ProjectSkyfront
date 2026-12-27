#include "../Unreal/Skyfront/Source/Skyfront/Operations.h"
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

using namespace SkyfrontSim;
static void pathTest(){
    Conditions w;
    const AirPath clear(w,-2400,2600,1700,2400,2600,1700);
    assert(clear.optical==1. && clear.radar==1. && clear.clutter==0.);
    w.Mode=6;
    assert(w.CellAt(-2400,2600)<.05 && w.CellAt(2400,2600)<.05);
    const AirPath cross(w,-2400,2600,1700,2400,2600,1700);
    const AirPath reverse(w,2400,2600,1700,-2400,2600,1700);
    assert(std::abs(cross.optical-reverse.optical)<1.e-8);
    assert(cross.optical<.15 && cross.radar>.6 && cross.clutter>.58);
    printf("Storm between clear endpoints: IR %.3f radar %.3f clutter %.3f\n",cross.optical,cross.radar,cross.clutter);
    const AirPath high(w,-2400,2600,7100,2400,2600,7100);
    assert(high.radar==1. && high.optical==1.);
    w.Mode=7;
    const AirPath dust(w,690,0,350,1890,0,380);
    assert(dust.radar==1. && dust.optical<.25);
    assert(Ops::trackable(w,{690,0,350},{1890,0,380},1700,true));
    assert(!Ops::trackable(w,{690,0,350},{1890,0,380},1700,false));
    assert(Ops::masked({-7900,2300,210},{-900,2300,210}));
    assert(!Ops::masked({-7900,2300,3200},{-900,2300,3200}));
    // Horizontal and vertical cloud boundaries, including a zero-length ray.
    for(int mode=0;mode<=10;mode++){
        w.Mode=mode;
        for(int i=0;i<380;i++){
            const double a=i*1.374;
            w.Seconds=i*2.7;
            const double x=w.CentreX(),y=w.CentreY();
            const AirPath p(w,x,y,i*8.,x+3600.*std::sin(a),y+2000.*std::cos(a),8700.-i*24.);
            assert(p.radar>=0. && p.radar<=1. && p.optical>=0. && p.optical<=1.);
            assert(p.clutter>=0. && p.clutter<=1.);
            assert(p.trackRate(true)>.4 && p.trackRate(false)>.25);
            assert(AirPath(w,x,y,0,x,y,0).optical==1.);
        }
    }
    const double base=w.ventAltitude();
    const double x=w.VentX,y=w.VentY;
    assert(base==GroundAt(x,y));
    assert(w.AshAt(x,y,base-1)==0.);
    const AirPath ash(w,x,y,base,x+780,y+3900,base+2600);
    assert(ash.optical<.005 && ash.radar>.9);
    printf("Vent %.1f m, cloud path, terrain masking, 4180 mixed rays OK\n",base);
}

static void aircraftTest(){
    Ops::World battle;
    const Ops::Point a{-1050.,2600.,2300.},b{1050.,2600.,2300.};
    auto& aircraft=battle.jets[6];
    aircraft.p=b;
    aircraft.phase=Ops::Active;aircraft.carrying=false;
    assert(battle.enemy(a,0,2450.)==6);
    battle.weather.Mode=6;
    assert(battle.enemy(a,0,2450.)==-1);
    // A close target in the same cell can still be resolved by radar.
    assert(battle.enemy({-250.,2600.,2300.},0,2450.)==6);
    battle.weather.Mode=7;
    assert(battle.enemy(a,0,2450.)==6);
    // With no obstruction and in clear air, a short-range unit is HOT.
    const Ops::Point ground=battle.site(2,1);
    const Ops::Point pilot=ground+Ops::Point{1570.,0.,425.};
    battle.weather.Mode=0;
    assert(battle.hot(pilot,0));
    battle.bases[2].sam=false;
    assert(!battle.hot(pilot,0));
    puts("AI loses distant echo, resolves nearby track, retains radar in dust OK");
}

static void rotationTest(){
    Conditions w;
    int count=0;
    for(int mode:{5,6})for(int tick=0;tick<36;tick++){
        w.Mode=mode;w.Seconds=137.+tick;
        const double a=tick*.1745329252,r=mode==5?2840.:550.;
        const double u=r*std::cos(a),v=r*std::sin(a);
        w.Sample(w.CentreX()+u,w.CentreY()+v,400.,.1);
        assert(std::abs(w.AlongWind()*u+w.Wind()*v)<1.e-6);
        assert(std::hypot(w.Wind(),w.AlongWind())>17.);
        double x=0.,y=0.,rate=0.;
        w.Drift(.2,w.Seconds,x,y,rate);
        assert(x*v-y*u<0.);
        ++count;
    }
    printf("%d rotating wind directions OK\n",count);
}
static void lightningTest(){
    Conditions air;air.Mode=4;
    int ground=0,sheet=0;
    for(int i=0;i<16;i++){
        air.Seconds=16.*i+.02;air.discharge(1200.,-380.,400.);
        const auto x=air.boltX,y=air.boltY;
        const double delay=air.thunderDelay;
        assert(air.Flash>.8 && !air.thunder());
        assert(delay>1.8 && delay<10.);
        if(air.sheet){++sheet;assert(air.boltBase>GroundAt(x,y));}
        else {++ground;assert(air.boltBase==GroundAt(x,y));}
        air.Seconds=16.*i+delay-.01;
        air.discharge(2200.,0.,1800.);
        assert(air.boltX==x && air.boltY==y && !air.Flash && !air.thunder());
        air.Seconds+=.1;
        assert(air.thunder()>.2);
    }
    air.Mode=0;air.discharge(0,0,0);
    assert(!air.Flash && !air.thunder());
    printf("Fixed strike, speed-of-sound delay: %d ground, %d sheet OK\n",ground,sheet);
}

static void rasterTest(){
    using namespace WX;
    std::vector<Pixel> scan(Size*Size),tiled(Size*Size);
    for(int i=0;i<Size;i++)assert(row(x(i))==i && col(y(i))==i);
    auto sample=[&](double a,double b){return scan[row(a)*Size+col(b)];};
    Conditions w;
    std::ofstream out("Builds/WeatherRadar.bgra",std::ios::binary);
    for(int mode:{0,1,2,3,7,8,9,4,5,6,10}){
        w.Mode=mode;w.Seconds=441.;
        paint(w,scan.data());
        for(int j=0;j<Size;j+=32)paint(w,tiled.data(),j,j+32);
        assert(!std::memcmp(scan.data(),tiled.data(),Size*RowBytes));
        if(mode==0 || mode==1 || mode==3)for(auto pixel:scan)assert(!pixel.a);
        if(mode==5){
            assert(!sample(w.CentreX(),w.CentreY()).a);
            assert(sample(w.CentreX()+3050.,w.CentreY()).a>156);
        }
        if(mode==6)assert(sample(w.CentreX(),w.CentreY()).b>180);
        if(mode==10)assert(sample(w.VentX+410.,w.VentY+2050.).b>180);
        if(mode==4 || mode==5 || mode==6 || mode==10)
            out.write(reinterpret_cast<const char*>(scan.data()),Size*RowBytes);
    }
    assert(out.good());
    int hits=0,hooks=0;
    double longest=0.;
    for(int k=0;k<64;k++){
        w.Mode=6;w.Seconds=k*61.;
        const auto start=std::chrono::steady_clock::now();
        paint(w,scan.data());
        longest=std::max(longest,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
        if(sample(w.CentreX(),w.CentreY()).b>180)++hits;
        const double a=w.Seconds*.016+.00132*4600.-.8;
        if(sample(w.CentreX()+4600.*std::cos(a),w.CentreY()+4600.*std::sin(a)).a>130 &&
           !sample(w.CentreX()-4600.*std::cos(a),w.CentreY()-4600.*std::sin(a)).a)++hooks;
    }
    assert(hits==64 && hooks==64);
    printf("WX %d x %d, 11 presets, %d cores and %d hooks, slowest full tornado map %.2f ms\n",Size,Size,hits,hooks,longest);
}
int main(){
    setvbuf(stdout,nullptr,_IONBF,0);
    pathTest();aircraftTest();rotationTest();lightningTest();rasterTest();
}
