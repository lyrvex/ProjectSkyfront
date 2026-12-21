#include "../Unreal/Skyfront/Source/Skyfront/Archipelago.h"
#include <cassert>
#include <cstdio>

struct Plot { double x,y,c,s,w,h; int wheat; };
constexpr Plot plots[]={
#include "../Unreal/Skyfront/Source/Skyfront/FarmPlots.inl"
};

int main(){
    int quarters[4]={}, samples=0, wheat=0;
    for(const auto& p:plots){
        ++quarters[(p.x>1200)*2+(p.y>0)];
        wheat+=p.wheat;
        assert(std::abs(p.c*p.c+p.s*p.s-1)<1e-6);
        for(int i=-int(p.w*2);i<=int(p.w*2);i+=4){
            for(int j=-int(p.h*2);j<=int(p.h*2);j+=4){
                const double x=p.x+(p.c*i-p.s*j)*.5,y=p.y+(p.s*i+p.c*j)*.5;
                ++samples;
                assert(!SkyfrontSim::Developed(x,y) && !SkyfrontSim::OnRunway(x,y));
                assert(x<-3800 || x>6200 || y<-120 || y>235);
                const double road=470+98*sin(.00125*x)+43*sin(.0031*x);
                assert(std::abs(x-1200)>4860 || std::abs(std::abs(y)-road)>20);
                assert(SkyfrontSim::GroundAt(x,y)>-12);
                for(const auto& q:plots){
                    if(&p==&q) continue;
                    const double dx=x-q.x,dy=y-q.y;
                    assert(std::abs(dx*q.c+dy*q.s)>q.w+3 || std::abs(dy*q.c-dx*q.s)>q.h+3);
                }
            }
        }
    }
    for(int count:quarters) assert(count>=18);
    printf("Samples %d, wheat %d, quadrants %d %d %d %d\n",samples,wheat,quarters[0],quarters[1],quarters[2],quarters[3]);
}
