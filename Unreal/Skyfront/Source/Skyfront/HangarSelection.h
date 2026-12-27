#pragma once
#include "Sortie.h"

namespace SkyfrontSim::HangarSelection {
inline bool atlasAvailable(const Loadout& kit){
    return kit.Base==0 && kit.Team==0;
}
inline void aircraft(Loadout& kit,bool cargo){
    if(cargo){
        if(!atlasAvailable(kit))return;
        kit.Job=4;
        kit.Scenario=3;
    }else if(kit.Job==4){
        kit.Job=-1;
        kit.Scenario=0;
    }
}
inline void field(Loadout& kit,int base){
    kit.Base=base;
    if(base<2 || base==8)kit.Team=0;
    if(!atlasAvailable(kit))aircraft(kit,false);
}
inline void mission(Loadout& kit,int job){
    if(job==4){
        field(kit,0);
        aircraft(kit,true);
        return;
    }
    // Island missions belong to the western network. Leave conquest explicitly.
    if(kit.Team!=0)field(kit,0);
    kit.Job=job;
    kit.Scenario=job<0?0:1;
}
inline void mode(Loadout& kit,int scenario){
    kit.Team=0;
    kit.Base=scenario==2?2:0;
    kit.Scenario=scenario;
    kit.Job=scenario==3?4:scenario==1?0:-1;
}
}
