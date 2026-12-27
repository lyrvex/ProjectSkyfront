#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace SkySound {
constexpr int Rate=32000;
constexpr double Tau=6.283185307179586;
enum Cue { Cannon=1, Launch=2, Hit=4, Acquire=8, Release=32, MenuTick=64 };
struct Mix {
    int cues=0;
    double master=.65, music=.55, effects=.85;
    double power=0, boost=0, speed=0;
    bool menu=false, paused=false, inside=false, gear=false, rolling=false, firing=false;
    int warning=0; // 1 terrain, 2 stall
    double jetLevel=1.,weaponLevel=1.,radioLevel=1.;
    double shift=1.,bearing=0.,landing=0, rain=0, thunder=0;
    bool latch=false, blast=false, wreck=false;
};

class Synth {
    uint32_t seed=3171;
    double low=0, mid=0, high=0, mod=0, fan=0, hiss=0;
    double master=0, music=0, effects=0, rpm=0, burner=0, air=0, wheels=0, servo=0;
    double boom=0, impact=0, lock=0, alarm=0, tone=0, cab=0;
    double gun=0, plume=0, hit=0, ping=0, whizz=0, knock=0, jetBass=0, jetBand=0, flutter=0, hitPitch=0;
    double rumble=0, turbine=0, surge=0;
    double cannonBias=0.,pan=0.,motorPhase=0.,motorPitch=1.;
    int frontTick=Rate,menuTick=Rate;
    bool subsonic=true;
    double rotor=0, crack=0, drive=0, ring=0, launchKick=0, cabinFilter=0;
    int beat=0, alarmTick=0, warning=0;
    static double glide(double& x,double target,double k=.002){
        return x+=(target-x)*k;
    }
    static double sine(double cycles){return std::sin(Tau*cycles);}
    static double advance(double& phase,double hz){
        phase+=hz/Rate;
        phase-=std::floor(phase);
        return phase;
    }
    // Eight bars in D minor. Two slowly detuned voices, bass and a glassy motif.
    double score(){
        static constexpr double chords[][4]={
            {73.416,146.83,220,329.63},{58.27,174.61,220,293.66},
            {87.31,130.81,220,261.63},{65.41,164.81,196,293.66}};
        static constexpr double notes[]={440,0,523.25,392,349.23,0,329.63,293.66,
            440,659.26,587.33,0,523.25,392,0,329.63};
        constexpr int Bar=Rate*5;
        const double t=double(beat%Bar)/Rate;
        const auto& c=chords[beat/Bar];
        const double env=std::min({1.,t*1.6,(5.-t)*1.6});
        double pad=.14*sine(c[0]*t)+.04*sine(2*c[0]*t);
        for(int i=1;i<4;i++) pad+=.047*(sine(t*c[i])+sine(t*(c[i]+.37)));
        const double u=std::fmod(t,1.25), n=notes[beat/(Bar/4)];
        const double pluck=.105*std::exp(-3.3*u)*std::min({1.,u*55,(1.25-u)*40});
        beat=(beat+1)%(4*Bar);
        return pad*env+pluck*(sine(n*u)+.3*sine(n*2.002*u));
    }
public:
    void render(const Mix& m,int16_t* out,int count,bool stereo=false){
        const bool sustained=m.firing && !m.menu && !m.wreck && !m.paused;
        if(m.speed<323.)subsonic=true;
        if(m.speed>=343. && subsonic){
            subsonic=false;
            if(!m.inside && !m.menu && !m.wreck)frontTick=0;
        }
        if(m.menu || m.wreck || m.inside)frontTick=Rate;
        if((m.menu || m.paused) && (m.cues&MenuTick))menuTick=0;
        if((m.cues&Cannon) || sustained) {if(gun<.25) rotor=.999; gun=1.;}
        if(m.cues&Release) {launchKick=1.;whizz=0.;}
        if(m.cues&Launch) plume=1.;
        if(m.cues&Hit) {hit=1.;hitPitch=0.;}
        if(m.cues&Acquire) ping=1.;
        if(m.menu || m.wreck) gun=plume=hit=ping=drive=crack=launchKick=cabinFilter=cannonBias=0.;
        if(m.landing>0) impact=m.landing;
        if(m.blast) boom=1.;
        if(!m.wreck) boom=0.;
        if(m.latch) lock=1;
        if(warning!=m.warning){warning=m.warning;alarmTick=0;}
        for(int i=0;i<count;++i){
            glide(master,m.master);
            glide(music,m.menu?m.music:0.,.00024);
            glide(effects,m.paused?0.:m.effects*(m.menu?.15:1.),.0008);
            glide(rpm,m.power,.000075);
            glide(burner,m.boost,.0005);
            glide(air,std::clamp(m.speed/285.,0.,1.),.0003);
            glide(cab,m.inside?1.:0.,.0006);
            glide(wheels,m.rolling?std::min(1.,m.speed/65.):0.);
            glide(servo,m.gear?1.:0.);
            seed=1664525u*seed+1013904223u;
            const double noise=double(seed>>8)/8388608.-1.;
            glide(low,noise,.026); glide(mid,noise,.16); glide(high,noise,.49);
            glide(mod,noise,.00065);
            const double phase=advance(fan,41+rpm*84+mod*8);
            const double whine=advance(hiss,485+rpm*1030+mod*180);
            const double thrust=(.18+.82*rpm)*(.67*low+.22*mid+.039*sine(phase)
                +.019*sine(whine)+.012*sine(2*whine));
            // Low exhaust rumble, intermittent jet crackle and a slower pressure rise.
            glide(rumble,noise,.009);
            glide(surge,burner,.00022);
            const double roar=(1.74*rumble+1.23*(low-rumble)+.20*mid)*
                std::clamp(1.+6.*mod,.73,1.29);
            const double flutterTone=sine(advance(turbine,51.+17.*surge+mod*260.));
            const double jet=thrust+surge*(roar+.048*flutterTone+
                .59*std::max(0.,mid-.34)*(noise-high)*(1.-.86*cab))+
                std::max(0.,burner-surge)*1.32*low;
            const double wind=air*air*(.48*mid+.16*(high-mid))+rpm*rpm*(.075*(high-mid)+.14*(mid-low))*(1.-.84*cab);
            double fx=m.jetLevel*(jet+wind)*(1.-.56*cab)+wheels*(.38*low+.07*mid);
            // Short exterior transient and turbulent tail. No cockpit boom.
            if(frontTick<Rate){
                const double t=double(frontTick++)/Rate;
                const double wave=t<.045?.72*(1.-2.*t/.045):0.;
                const double tail=std::exp(-t*5.5)*(1.7*low+.69*mid+.18*(noise-high));
                fx+=m.jetLevel*(wave+tail);
            }
            if(m.wreck){
                fx=boom*(3.7*low+1.1*mid+boom*.38*noise);
                boom*=.999928;
            }
            fx+=m.rain*(.12*mid+.047*(noise-high))*(1.-.45*cab)+m.thunder*1.35*low;
            fx+=servo*(.035*sine(advance(tone,238+mod*130))+.16*mid);
            fx+=impact*(1.75*low+.35*high)+lock*(.76*mid+.27*noise);
            // Each gameplay cue sustains a rotating train of short reports.
            double weapons=0.,spatial=0.;
            glide(pan,std::clamp(m.bearing,-1.,1.),.002);
            glide(motorPitch,std::clamp(m.shift,.44,1.36),.0014);
            if(gun>.0001 || drive>.001){
                if(!sustained)gun*=.99973;
                glide(drive,gun>.46?1.:0.,gun>.46?.0014:.00048);
                const double rpmHz=94.+6.*drive+mod*8.;
                if(advance(rotor,rpmHz)<rpmHz/Rate && gun>.46){
                    crack=1.; knock=0.;
                }
                const double thump=sine(advance(knock,89.+crack*122.));
                const double clang=sine(advance(ring,1430.+crack*390.));
                weapons+=crack*(.47*thump+1.23*mid+.62*crack*(noise-high)+.083*clang)
                        +drive*(.13*sine(rotor)+.44*low+.14*(high-mid));
                crack*=.992;
            }
            // Remove the bias of the repeating impulse without thinning its 100 Hz fundamental.
            glide(cannonBias,weapons,.0039);
            weapons-=cannonBias;
            if(plume>.0001 || launchKick>.0001){
                // A short rail transient, followed by turbulent exhaust sweeping away.
                const double age=1.-plume;
                glide(jetBass,noise,.014);
                glide(jetBand,noise,motorPitch*(.08+.47*plume*plume));
                glide(flutter,noise,.0035);
                const double snap=launchKick*(.29*(noise-high)+.24*mid+
                    .27*sine(advance(whizz,motorPitch*(122.+launchKick*720.))));
                const double swell=std::min(1.,age*14.)*plume*plume;
                const double rush=(jetBand-low)*(.83+.51*plume)+
                    (low-jetBass)*1.57+jetBass*2.9;
                const double ringTone=advance(motorPhase,motorPitch*(325.+46.*plume+mod*225.));
                const double resonance=(.047*sine(ringTone)+.021*sine(2.*ringTone))*(1.-.55*cab);
                spatial=snap+swell*(rush+resonance)*std::clamp(.97+flutter*3.,.70,1.27);
                weapons+=spatial;
                launchKick*=.9982;
                plume*=.999955;
            }
            if(hit>.0001){
                const double body=sine(advance(hitPitch,43.+hit*48.));
                weapons+=hit*(2.14*low+.24*mid+.32*body+hit*hit*.11*noise);
                hit*=.99983;
            }
            if(ping>.0001){weapons+=.128*ping*sine(advance(tone,1040));ping*=.99965;}
            glide(cabinFilter,weapons,.19);
            fx+=m.weaponLevel*(weapons*(1.-.83*cab)+.57*cab*cabinFilter);
            impact*=.99972;lock*=.9981;
            const int pos=alarmTick%(Rate/4);
            const bool pulse=warning && pos<Rate/8 && (warning==2 || alarmTick<Rate/2);
            glide(alarm,pulse?.10:0.,.009);
            fx+=m.radioLevel*alarm*sine(double(alarmTick)*(warning==2?880:640)/Rate);
            alarmTick=(alarmTick+1)%Rate;
            double ui=0.;
            if(menuTick<Rate/32){
                const double t=double(menuTick++)/Rate;
                ui=.058*m.effects*sine(t*1175.)*std::sin(t*32.*Tau*.5)*std::exp(-t*82.);
            }
            const double mix=master*(ui+effects*fx+(music>.00001?music*score():0.));
            if(stereo){
                // Only the moving exhaust and release sound follow the rail across the stereo field.
                const double side=master*effects*m.weaponLevel*pan*spatial*(.62-.49*cab);
                out[2*i]=static_cast<int16_t>(31000*std::tanh(mix-side));
                out[2*i+1]=static_cast<int16_t>(31000*std::tanh(mix+side));
            }else out[i]=static_cast<int16_t>(31000*std::tanh(mix));
        }
    }
};
}
