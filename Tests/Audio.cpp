#include "../Unreal/Skyfront/Source/Skyfront/SkySound.h"
#include <cassert>
#include <cstdio>
#include <vector>
using namespace SkySound;

int main(){
    Synth synth;
    Mix m;
    std::vector<int16_t> pcm(Rate);
    auto* sample=std::fopen("Builds/SkySound.pcm","wb");
    assert(sample);
    auto play=[&](const char* name,int seconds=1){
        double rms=0;
        int peak=0;
        for(int t=0;t<seconds;t++){
            synth.render(m,pcm.data(),Rate);
            m.latch=false; m.landing=0;
            rms=0;
            for(int16_t v:pcm){
                peak=std::max(peak,std::abs(int(v)));
                rms+=double(v)*v/Rate;
            }
            std::fwrite(pcm.data(),sizeof(int16_t),pcm.size(),sample);
        }
        rms=std::sqrt(rms);
        std::printf("%s RMS %.0f peak %d\n",name,rms,peak);
        assert(peak<31000);
        return rms;
    };
    m.menu=true;
    assert(play("Music",5)>200);
    m.menu=false;
    const auto idle=play("Idle",2);
    m.power=1; m.speed=85; m.rolling=true;
    assert(play("Runway",2)>idle);
    m.rolling=false; m.gear=true;
    play("Gear");
    m.gear=false; m.latch=true; play("Latch");
    const auto dry=play("Dry");
    m.boost=1;
    const auto boost=play("Burner");
    assert(boost>dry);
    m.inside=true;
    assert(play("Cockpit")<boost);
    m.power=0; m.boost=0; m.speed=280;
    assert(play("Wind",2)>idle);
    m.speed=60; m.warning=1;
    assert(play("Terrain")>idle);
    m.warning=2;
    assert(play("Stall")>idle);
    m.warning=0; m.landing=.85; m.rolling=true; play("Landing");
    m.paused=true; assert(play("Pause",2)==0);
    m.paused=false; m.master=0; m.menu=true;
    assert(play("Mute",2)==0);
    std::fclose(sample);
    for(bool internal:{false,true}){
        Synth fast,steady;
        Mix fly;
        fly.inside=internal;fly.speed=328.;
        int16_t first[1024],second[1024];
        fast.render(fly,first,1024);steady.render(fly,second,1024);
        fly.speed=344.;fast.render(fly,first,1024);
        fly.speed=342.;steady.render(fly,second,1024);
        int delta=0;
        for(int i=0;i<1024;i++)delta+=std::abs(int(first[i])-second[i]);
        assert(internal?delta==0:delta>500000);
        printf("Pressure transient inside %d difference %d\n",int(internal),delta);
    }
    auto* demo=std::fopen("Builds/Weapons.pcm","wb");
    assert(demo);
    for(bool inside:{false,true}){
        Synth preview;
        Mix run;
        run.inside=inside;
        run.power=.58; run.speed=150.;
        for(int tick=0;tick<550;tick++){
            run.firing=tick>=50 && tick<128;
            run.cues=tick==50?Cannon:
                tick==185?Acquire:tick==233?Release:tick==245?Launch:tick==380?Hit:0;
            if(tick>515) run.master=0;
            preview.render(run,pcm.data(),Rate/100);
            std::fwrite(pcm.data(),sizeof(int16_t),Rate/100,demo);
        }
    }
    std::fclose(demo);
    auto* reheat=std::fopen("Builds/Burner.pcm","wb");
    assert(reheat);
    Synth engines;
    Mix jet;
    jet.power=1.; jet.speed=175.;
    for(int tick=0;tick<650;tick++){
        jet.boost=std::clamp(std::min((tick-100)/48.,(525-tick)/35.),0.,1.);
        jet.inside=tick>=325;
        if(tick>615) jet.master=0.;
        engines.render(jet,pcm.data(),Rate/100);
        std::fwrite(pcm.data(),sizeof(int16_t),Rate/100,reheat);
    }
    std::fclose(reheat);
    m={};
    m.wreck=true; m.blast=true;
    synth.render(m,pcm.data(),Rate);
    auto energy=[&](int first){
        double sum=0;
        for(int i=first;i<first+Rate/8;i++) sum+=double(pcm[i])*pcm[i];
        return sum;
    };
    const double burst=energy(0);
    assert(burst>0 && burst>10*energy(Rate*7/8));
    m.blast=false;
    synth.render(m,pcm.data(),Rate);
    // The exponential tail should lose at least 15 dB over one second.
    std::printf("Impact decay %.2f dB/s\n",10.*std::log10(energy(0)/burst));
    assert(energy(0)<burst*.03162);
    m.wreck=false; m.paused=true;
    synth.render(m,pcm.data(),Rate);
    assert(energy(Rate*7/8)==0);
    std::puts("Impact decay passed");
    for(int state:{0,1,2,3}){
        Mix ui;ui.menu=state==0 || state==3;ui.paused=state==1;
        if(state==3)ui.effects=0.;
        Synth quiet,tick;
        std::vector<int16_t> reference(Rate);
        quiet.render(ui,reference.data(),Rate);
        ui.cues=MenuTick;
        tick.render(ui,pcm.data(),Rate);
        int delta=0;
        for(int i=0;i<Rate;i++){
            delta+=std::abs(int(pcm[i])-int(reference[i]));
            if(i>=Rate/32)assert(pcm[i]==reference[i]);
        }
        assert((delta>0)==(state<2));
    }
    puts("Menu tick isolated, muted and decay verified");
    for(int cue:{Cannon,Launch,Hit,Acquire,Release}){
        Synth voice, baseline;
        Mix mix;
        std::vector<int16_t> ref(Rate);
        baseline.render(mix,ref.data(),Rate);
        mix.cues=cue;
        voice.render(mix,pcm.data(),Rate);
        for(int i=0;i<Rate;i++) pcm[i]=int16_t((int(pcm[i])-ref[i])/2);
        assert(energy(0)>1e7 && energy(0)>10*energy(Rate*7/8));
        mix.effects=0;
        Synth muted;
        muted.render(mix,pcm.data(),Rate);
        assert(energy(0)==0);
        std::printf("Weapon cue %d passed\n",cue);
    }
}
