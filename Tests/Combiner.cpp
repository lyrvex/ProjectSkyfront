#include <fstream>
#include "../Unreal/Skyfront/Source/Skyfront/Combiner.h"
#include <cassert>
#include <limits>
#include <vector>
#include <string>
using namespace SkyGlass;
constexpr double degree=3.141592653589793/180.;

struct Projection {
    Corner quad[4];
    Frame frame;
    Projection(bool imported,int width,int height,double yaw,double look){
        const double a=yaw*degree,b=(look-5.)*degree;
        const double ca=std::cos(a),sa=std::sin(a),cb=std::cos(b),sb=std::sin(b);
        auto camera=[&](int side,int vertical){
            auto p=Pane::corner(imported,side,vertical);
            double forward=p.x*ca+p.y*sa;
            double right=p.y*ca-p.x*sa,up=p.z*cb-forward*sb;
            double depth=forward*cb+p.z*sb;
            return Corner{width*.5+right*width*.5/depth,height*.5-up*width*.5/depth,depth};
        };
        quad[0]=camera(-1,1);quad[1]=camera(1,1);quad[2]=camera(1,-1);quad[3]=camera(-1,-1);
        frame=Frame::inscribe(quad[0],quad[1],quad[3],quad[2],width,height,std::max(1.,height*.87/720.)+1.);
    }
    void check(Point p)const{
        for(int i=0;i<4;i++){
            const auto a=quad[i],b=quad[(i+1)%4];
            const double d=((b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x))/std::hypot(b.y-a.y,b.x-a.x);
            assert(d>=1.);
        }
    }
};
static State example(){
    State s;
    s.heading=278.;s.tilt=7.;s.bank=12.*degree;s.fuel=81.;s.speed=233.;s.load=2.1;
    s.throttle=96.;s.altitude=1743.;s.climb=18.;s.aoa=2.6;
    s.fp=path(233.,-3.,-10.);s.bearing=20.;
    s.target=true;s.aim={28.,-27.};s.locked=true;s.range=1470.;
    s.weapon="120";s.rail=2;
    return s;
}
int main(){
    assert(std::abs(pitch(.5)-30.)<1.e-9 && std::abs(pitch(-.5)+30.)<1.e-9);
    assert(pitch(1.00001)==90. && pitch(-1.00001)==-90.);
    assert(path(500.,0.,0.).y==0. && path(120.,22.,-18.).x>0. && path(120.,22.,-18.).y>0.);
    assert(path(0.,0.,0.).x==0.);
    for(const char c:std::string("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ+-%./:")){
        const char* curve=strokes(c);assert(*curve);
        while(*curve){
            if(*curve==' '){curve++;continue;}
            assert(curve[0]>='0' && curve[0]<='4' && curve[1]>='0' && curve[1]<='6');
            curve+=2;
        }
    }
    Point a{-140.,-35.},b{140.,35.};
    assert(clip(a,b) && a.x==-98. && b.x==98.);
    a.x=std::numeric_limits<double>::quiet_NaN();assert(!clip(a,b));
    int visible=0,hidden=0,segments=0;
    for(bool imported:{true,false})for(const auto& resolution:std::vector<Point>{{960,540},{1280,720},{1920,1080},{1280,1024},{3440,1440},{3840,2160}})
    for(int yaw=-75;yaw<=75;yaw+=5)for(int look=-40;look<=50;look+=5){
        const Projection p(imported,int(resolution.x),int(resolution.y),yaw,look);
        State data=example();
        data.aim={double(yaw)*1.23,double(look)*1.8};data.guide={34.,-32.};data.landing=true;
        data.tilt=look*.52;data.heading=yaw*4.5;data.bank=yaw*degree;
        data.imperial=look%2!=0;data.full=yaw%2==0;data.warning="TURN BACK";
        data.altitude=9999.;data.climb=-130.;data.gear=true;
        int n=0;
        draw(p.frame,data,[&](Point u,Point v){
            p.check(u);p.check(v);++n;
            auto logical=p.frame.local(u.x,u.y);
            assert(std::abs(logical.x)<=98.001 && std::abs(logical.y)<=98.001);
        });
        if(!yaw && !look)assert(n>100);
        if(n){++visible;segments+=n;}else ++hidden;
    }
    assert(hidden>0 && visible>0);
    printf("HUD: %d projections, %d visible, %d hidden, %d clipped strokes OK\n",visible+hidden,visible,hidden,segments);
    // Standalone drawing of the exact stroke stream used in Unreal.
    if(std::ofstream f{"Builds/Combiner-lines.txt"}){
        auto state=example();
        for(int k=0;k<2;k++){
            if(k){
                state.heading=91.;state.tilt=3.2;state.bank=0.;state.bearing=0.;state.fp={1.,23.};state.aoa=6.;
                state.speed=74.;state.throttle=65.;state.altitude=118.;state.climb=-4.;state.load=1.;
                state.gear=state.landing=state.imperial=true;state.guide={-10.,11.};state.target=false;state.weapon=nullptr;
            }
            draw(Frame{340.+k*670.,354.,2.83,2.52},state,[&](Point u,Point v){
                f<<u.x<<' '<<u.y<<' '<<v.x<<' '<<v.y<<char(10);
            });
        }

    }
}
