#pragma once
#include "Archipelago.h"

namespace SkyTiles {
constexpr int Side=40,Count=2*SkyfrontSim::GridRadius/Side,Width=2*SkyfrontSim::GridRadius+1;
static_assert(Count*Side==Width-1);
inline int desired(int i,int j,double x,double y,double z,int last){
    const auto coord=[](int n){return SkyfrontSim::Grid(n*Side-SkyfrontSim::GridRadius);};
    const double dx=std::max({coord(i)-x+1200.,x-1200.-coord(i+1),0.});
    const double dy=std::max({coord(j)-y,y-coord(j+1),0.});
    const double dz=std::max(0.,z-2000.);
    const double distance2=dx*dx+dy*dy+dz*dz;
    const double nearLimit=last==1?6800.:5500.;
    const double farLimit=last<=2?19800.:18000.;
    if(distance2<nearLimit*nearLimit)return 1;
    return distance2<farLimit*farLimit?2:4;
}
// Preserve all four boundary polylines, even when the adjacent tile is finer.
// Never split a high-detail cell on a different diagonal from GroundAt.
template<class Emit>void visit(int stride,Emit emit){
    for(int u=0;u<Side;u+=stride)for(int v=0;v<Side;v+=stride){
        int a=u*(Side+1)+v,b=a+stride,c=a+stride*(Side+1),d=c+stride;
        if(stride==1 || (u && v && u+stride!=Side && v+stride!=Side)){
            emit(a,b,c);emit(d,c,b);continue;
        }
        const int centre=(a+d)/2;
        auto edge=[&](int from,int to,bool boundary){
            const int n=boundary?stride:1;
            for(int k=0;k<n;k++)emit(centre,from+(to-from)*k/n,from+(to-from)*(k+1)/n);
        };
        edge(a,b,u==0);edge(b,d,v+stride==Side);
        edge(d,c,u+stride==Side);edge(c,a,v==0);
    }
}
}