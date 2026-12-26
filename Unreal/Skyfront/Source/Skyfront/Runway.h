#pragma once
#include <cmath>

namespace SkyfrontSim::Runway
{
constexpr double Start=-50., End=2450., HalfWidth=30.;
inline bool Contains(double East,double North){
    return East>=Start && East<=End && std::abs(North)<HalfWidth;
}

struct Guidance {
    bool Visible=false;
    double Distance=0.;  // Remaining metres to the near threshold along the runway axis
    double AxisRight=0.; // Positive if the extended centreline is to the pilot's right
    double Above=0.;     // Metres above the glide path, relative to runway elevation
};

inline Guidance Approach(double East,double North,double Height,double HeadingRad){
    constexpr double Degree=3.141592653589793/180.;
    const double Direction=East<=Start?1.:-1.;
    const double Distance=Direction>0.?Start-East:East-End;
    // The ridges outside the final approach corridor rise above a 3 degree path.
    if(Distance<0. || Distance>3500. || std::abs(North)>200. ||
       Direction*std::cos(HeadingRad)<std::cos(30.*Degree)) return {};
    const double Target=15.+Distance*std::tan(3.*Degree);
    return {true,Distance,-Direction*North,Height-Target};
}
}
