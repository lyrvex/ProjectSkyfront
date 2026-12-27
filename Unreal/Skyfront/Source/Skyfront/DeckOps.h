#pragma once
#include "Runway.h"

namespace Naval {
constexpr double Degree=SkyfrontSim::Runway::Degree;
constexpr double Angle=9.*Degree;
constexpr double Level=SkyfrontSim::Sea+18.3;
struct Point{double x,y;};
struct Ship{
    double x,y,yaw,speed;
    Point rotate(double u,double v)const{
        return {u*std::cos(yaw)-v*std::sin(yaw),v*std::cos(yaw)+u*std::sin(yaw)};
    }
    Point world(Point p)const{
        auto q=rotate(p.x,p.y);return {x+q.x,y+q.y};
    }
    Point local(double a,double b)const{
        return {(a-x)*std::cos(yaw)+(b-y)*std::sin(yaw),(b-y)*std::cos(yaw)-(a-x)*std::sin(yaw)};
    }
};
inline Ship position(double t){
    const double a=t*.0009,u=13700.*std::cos(a),v=-3600.*std::sin(a);
    return {13700.*std::sin(a),-28000.+3600.*std::cos(a),std::atan2(v,u),.0009*std::hypot(u,v)};
}
inline double stripe(double x){return -8.+(x+25.)*std::tan(Angle);}
inline bool surface(Point p){
    const double width=p.x>98?35.-.35*(p.x-98):p.x< -139?35.+.53*(p.x+139):35.;
    return (p.x>=-158 && p.x<=148 && std::abs(p.y)<=width) ||
        (p.x>=-144 && p.x<90 && std::abs(p.y-stripe(p.x))<15.);
}
inline bool crossWire(Point a,Point b,double relativeSpeed,double bearing,bool gear){
    if(!gear || relativeSpeed<28. || relativeSpeed>96. || std::cos(bearing-Angle)<.978)return false;
    for(double wire:{-97.,-88.,-79.}){
        if(a.x>=wire || b.x<wire)continue;
        const double y=a.y+(b.y-a.y)*(wire-a.x)/(b.x-a.x);
        if(std::abs(y-stripe(wire))<=12.)return true;
    }
    return false;
}
struct Deck {
    enum Phase {Free,Hold,Launch,Caught};
    Phase phase=Free;
    double clock=0.,speed=0.,wait=0.;
    Point spot{8.,8.};
    RiverOps::Store supply;
    Ship ship()const{return position(clock);}
    void clear(){phase=Free;speed=wait=0.;}
    void attach(Phase state,Point at,double v){
        phase=state;spot=at;speed=v;wait=0.;
    }
    void align(SkyfrontSim::FlightState& f,double& x,double& y,double& heading)const{
        const auto d=ship();
        const auto w=d.world(spot);
        x=w.x;y=w.y;heading=d.yaw+(phase==Caught?Angle:0.);
        f.Speed=speed;f.Height=Level;f.Climb=0.;f.Grounded=true;f.Tracking=true;
        f.Pitch=f.TurnRate=f.PitchRate=f.Incidence=f.Boost=0.;f.Load=1.;f.Stall=false;
        f.Axes.Reset(heading,0.);
    }
    void spawn(SkyfrontSim::FlightState& f,double& x,double& y,double& heading){
        attach(Hold,{8.,8.},0.);align(f,x,y,heading);
    }
    // Deck motion uses the same fixed clock as wheel contact, including during slow frames.
    void advance(double dt,double power,bool brake,bool closed,SkyfrontSim::FlightState& f,double& x,double& y,double& heading){
        clock+=dt;
        if(phase==Free)return;
        if(phase==Hold && power>=.97 && !brake && !closed)phase=Launch;
        if(phase==Launch){
            speed+=36.*dt;
            spot.x+=speed*dt;
        }else if(phase==Caught){
            speed=std::max(0.,speed-30.*dt);
            spot.x+=speed*std::cos(Angle)*dt;
            spot.y+=speed*std::sin(Angle)*dt;
            if(speed==0.)wait+=dt;
        }
        align(f,x,y,heading);
        if(phase==Launch && spot.x>=116.){
            f.Speed+=ship().speed;f.Height+=.03;f.Grounded=false;f.Climb=5.;
            f.Pitch=std::atan2(f.Climb,f.Speed);
            f.Axes.Reset(heading,f.Pitch);clear();
        }
    }
    SkyfrontSim::Runway::Guidance guidance(double x,double y,double z,double heading)const{
        const auto d=ship();const auto p=d.local(x,y);
        const double range=(-105.-p.x)/std::cos(Angle);
        if(range<0 || range>5500 || std::abs(p.y-stripe(p.x))>500 || std::cos(heading-d.yaw-Angle)<.75)return {};
        return {true,range,stripe(p.x)-p.y,z-Level-range*std::tan(3.5*Degree)};
    }
};
}