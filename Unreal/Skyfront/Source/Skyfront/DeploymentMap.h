#pragma once
#include "HangarSelection.h"
#include "Operations.h"
#include "Theater.h"

// Same 80 km chart orientation as F8. Indices 0..8 match Loadout::Base.
// EAST (9) is shown for orientation only. It has no player spawn.
namespace SkyfrontSim::DeploymentMap {
constexpr int Count=10;
constexpr double Left=24,Top=32,Size=440,RowX=492,RowY=65,Step=35;
struct Marker { const char* name; double x,y; };
inline Marker marker(int id,double shipX,double shipY){
    const auto point=[](const char* name,double x,double y){
        return Marker{name,Left+Size*(.5+y/80000.),Top+Size*(.5+(1200.-x)/80000.)};
    };
    if(id==8)return point("RESOLUTE",shipX,shipY);
    if(id>=2 && id<8){
        const auto& site=RiverOps::Ports[id-2];
        return point(site.name,site.x,site.y);
    }
    const auto& site=Ops::Sites[id==9?2:id];
    return point(site.name,site.x,0.);
}
inline int hit(double x,double y,double shipX,double shipY){
    int selected=-1;
    double best=11.*11.;
    for(int k=0;k<Count;k++){
        if(x>=RowX && x<RowX+424 && y>=RowY+k*Step && y<RowY+k*Step+32)return k;
        const auto m=marker(k,shipX,shipY);
        const double d=(x-m.x)*(x-m.x)+(y-m.y)*(y-m.y);
        if(d<best){best=d;selected=k;}
    }
    return selected;
}
}
