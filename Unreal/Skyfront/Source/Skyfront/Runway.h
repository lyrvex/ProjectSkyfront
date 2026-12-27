#pragma once
#include "Archipelago.h"
#include "LandingGear.h"

namespace SkyfrontSim::Runway
{
constexpr double Start=-50., End=2450., HalfWidth=30.;
inline bool Contains(double East,double North){
    return East>=Start && East<=End && std::abs(North)<HalfWidth;
}

struct Surface {
    bool Paved;
    double Height;
    Surface(double East,double North):Paved(OnRunway(East,North)),Height(Paved?0.:GroundAt(East,North)){}

    // Resolve the new wheel position after the pilot step. Only a transition
    // from air to ground is a landing. Crossing the asphalt edge is not.
    bool Impact(FlightState& F,LandingGear& Gear,bool WasAirborne,const Surface& Previous,double Dt) const {
        if(!F.Grounded && F.Height>Height) return false;
        if(Height<=Sea) return true;

        // Ignore the small height step between the runway and grass.
        const double Rise=Paved || Previous.Paved ? 0. : (Height-Previous.Height)/Dt;
        if(WasAirborne){
            // PilotStep may already have resolved contact at the old ground height.
            const double Sink=F.Grounded?F.TouchdownRate:-F.Climb;
            F.TouchdownRate=std::max(0.,Sink+Rise);
            if(F.TouchdownRate>13.) return true;
            Gear.Collapsed=F.TouchdownRate>(Paved?6.:4.);
        }else if(Rise>13.) return true;

        F.Grounded=true;
        F.Height=Height;
        F.Climb=0.;
        if(!Paved){
            const double Resistance=1.4+.00025*F.Speed*F.Speed;
            F.Speed=std::max(0.,F.Speed-Dt*Resistance);
        }
        return false;
    }
};

constexpr double Degree=3.141592653589793/180.;
inline double GlideHeight(double Distance){
    return 15.+Distance*std::tan(3.*Degree);
}

struct Guidance {
    bool Visible=false;
    double Distance=0.;  // Remaining metres to the near threshold along the runway axis
    double AxisRight=0.; // Positive if the extended centreline is to the pilot's right
    double Above=0.;     // Metres above the glide path, relative to runway elevation
};

inline Guidance Approach(double East,double North,double Height,double HeadingRad){
    for(auto& P:RiverOps::Ports){
        if(std::abs(North-P.y)>200.)continue;
        const double D=East<P.x?1.:-1.,R=std::abs(East-P.x)-P.half();
        if(R>=0. && R<=3500. && D*std::cos(HeadingRad)>=std::cos(30.*Degree))
            return {true,R,D*(P.y-North),Height-GlideHeight(R)};
    }
    const double Direction=East<=Start?1.:-1.;
    const double Distance=Direction>0.?Start-East:East-End;
    // The ridges outside the final approach corridor rise above a 3 degree path.
    if(Distance<0. || Distance>3500. || std::abs(North)>200. ||
       Direction*std::cos(HeadingRad)<std::cos(30.*Degree)) return {};
    const double Target=GlideHeight(Distance);
    return {true,Distance,-Direction*North,Height-Target};
}
}
