#pragma once
#include <algorithm>
#include <cmath>

namespace FlightEffects {
// Values below are art parameters for Skyfront, not real aircraft specifications.
constexpr double FlashDuration=.074;
constexpr double GasDuration=.19;
constexpr double TrailDuration=.82;
constexpr double TrailSpacing=2.6;
inline double fade(double age,double duration){
    return std::clamp(1.-age/duration,0.,1.);
}
inline double wingMotion(double life){
    if(life<=4.64 || life>5.)return 0.;
    const double t=5.-life;
    return 2.45*std::sin(54.*t)*std::exp(-13.5*t)*fade(t,.36);
}
inline double muzzle(double age,int serial){
    const double sparkle=.76+.24*std::cos(serial*2.399963);
    return sparkle*std::pow(fade(age,.023),1.55);
}
inline double puffSun(double elevation,double rain){
    return (.17+.83*std::clamp((elevation+.12)*1.6,0.,1.))*(1.-.33*std::clamp(rain,0.,1.));
}
struct Wake {
    double size=0.,opacity=0.,rise=0.,lateral=0.;
    Wake(double age,double wind,double sun,double phase){
        const double t=std::clamp(age/TrailDuration,0.,1.);
        const double haze=std::sin(phase*1.73+8.*age);
        size=3.55+5.25*std::sqrt(t)+.32*haze;
        opacity=(.42-.13*t)*fade(age,TrailDuration)*(.38+.62*sun);
        rise=age*(1.38+.68*std::cos(phase*3.1+age*11.));
        lateral=age*(wind*.77+1.3*haze);
    }
};
struct FlameSlice {
    double radius=0.,heat=0.,opacity=0.,side=0.;
    FlameSlice(double at,double age,int n){
        const double ripple=std::sin(age*113.+n*1.39)+.38*std::cos(age*69.-n*.97);
        radius=.25+.10*at+.041*ripple*at;
        // The existing impact material provides a white core and a warmer fringe.
        heat=at<.46?6.:1.38-.69*at+.079*ripple;
        opacity=std::clamp((.69+.06*ripple)*(1.-at*at),0.,1.);
        side=.031*at*at*ripple;
    }
};
inline double condensation(double speed,double load,double rain,bool sea,bool grounded){
    if(grounded)return 0.;
    const double humidity=std::clamp(.17+.71*rain+(sea?.22:0.),0.,1.);
    const double envelope=std::max(0.,1.-std::abs(speed-340.)/21.);
    return std::max(envelope*envelope*humidity,std::clamp((std::abs(load)-3.)/4.5,0.,1.));
}
inline double doppler(double radialSpeed){
    return 343./(343.+std::clamp(radialSpeed,-90.,420.));
}
}
