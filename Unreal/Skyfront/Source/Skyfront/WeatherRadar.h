#pragma once
#include "WeatherModel.h"
#include <cstdint>

namespace SkyfrontSim {
// Game-scale attenuation. Sample the full sight line so a cell can interrupt
// a track even when the aircraft at both ends are outside the weather.
struct AirPath {
    double optical=1.,radar=1.,clutter=0.;
    double range(double clear,bool radio)const{return clear*(radio?radar:optical);}
    double trackRate(bool radio)const{return radio?1.-.52*clutter:.3+.7*optical;}
    static double layer(double z,double bottom,double top,double edge){
        return std::clamp(std::min(z-bottom,top-z)/edge,0.,1.);
    }
    AirPath()=default;
    AirPath(const Conditions& air,double x,double y,double z,double endX,double endY,double endZ){
        if(!air.Mode)return;
        const double dx=endX-x,dy=endY-y,dz=endZ-z;
        const double span=std::hypot(dx,dy,dz);
        if(span<.001)return;
        const int steps=std::clamp(int(std::ceil(span/160.)),3,48);
        double opacity=0.,scattering=0.,peak=0.;
        for(int i=0;i<steps;i++){
            const double t=(i+.5)/steps,px=x+dx*t,py=y+dy*t,h=z+dz*t;
            const double sector=air.CellAt(px,py);
            double visual=0.,rain=0.;
            switch(air.Mode){
            case 1:
                visual=.72*layer(h,1050.,3540.,290.);
                break;
            case 2:
                visual=(.29+sector)*layer(h,-200.,2750.,190.);
                rain=visual*.31;
                break;
            case 3:
                visual=1.27*layer(h,-400.,920.,375.);
                break;
            case 7:
                visual=1.68*sector*layer(h,-400.,1840.,430.);
                break;
            case 8:
                visual=1.36*sector*layer(h,-400.,4830.,540.);
                rain=visual*.16;
                break;
            case 10:
                visual=1.75*air.AshAt(px,py,h);
                rain=.08*visual;
                break;
            default:
                // Low precipitation beneath the denser storm cloud.
                rain=sector*layer(h,-420.,6900.,400.);
                visual=rain*(.79+.64*layer(h,540.,6600.,310.));
                if(air.Mode==4)visual+=.19*layer(h,-420.,3000.,400.);
                break;
            }
            peak=std::max(peak,rain);
            opacity+=visual;scattering+=rain;
        }
        const double kilometres=span/(1000.*steps);
        optical=std::exp(-.81*opacity*kilometres);
        clutter=std::clamp(.65*scattering/steps+.35*peak,0.,1.);
        radar=std::exp(-.078*scattering*kilometres)*(1.-.17*clutter);
    }
};

namespace WX {
constexpr int Size=320;
constexpr int RowBytes=Size*4;
constexpr double Scale=80000./Size;
inline double x(int row){return 41200.-(row+.5)*Scale;}
inline double y(int col){return -40000.+(col+.5)*Scale;}
inline int col(double b){return std::clamp(int((b+40000.)/Scale),0,Size-1);}
inline int row(double a){return std::clamp(int((41200.-a)/Scale),0,Size-1);}

// Reflectivity includes the wrapping band of precipitation around a vortex.
// The hazardous core itself still drives the wind and runway closures.
inline double reflectivity(const Conditions& air,double a,double b){
    const double cell=air.CellAt(a,b);
    if(air.Mode!=6)return cell;
    const double u=a-air.CentreX(),v=b-air.CentreY();
    if(std::abs(u)>8500. || std::abs(v)>8500.)return cell;
    const double r=std::hypot(u,v);
    const double angle=std::atan2(v,u)-.016*air.Seconds;
    const double error=std::remainder(angle-.00132*r+.8,6.28318530718);
    const double irregular=.96+.25*(Conditions::noise(u/810.,v/1430.)-.5);
    const double wrap=irregular*.89*std::exp(-error*error*2.6)*std::clamp((7900.-r)/4300.,0.,1.);
    return std::max(cell,wrap);
}
struct Pixel {std::uint8_t b,g,r,a;};
static_assert(sizeof(Pixel)==4);
inline Pixel swatch(double level){
    if(level<.13)return {0,0,0,0};
    const std::uint8_t alpha=std::uint8_t(std::clamp(72.+142.*level,72.,214.));
    if(level<.44)return {95,228,45,alpha};
    if(level<.68)return {42,225,249,alpha};
    if(level<.87)return {54,64,255,alpha};
    return {215,46,242,alpha};
}
// Straight-alpha BGRA8, same orientation as Theater.bgra.
inline void paint(const Conditions& air,Pixel* data,int start=0,int limit=Size){
    for(int r=start;r<limit;r++)for(int c=0;c<Size;c++)
        data[r*Size+c]=swatch(reflectivity(air,x(r),y(c)));
}
}
}
