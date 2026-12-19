#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include "../Unreal/Skyfront/Source/Skyfront/MouseStick.h"
#include <cstdio>
using namespace SkyfrontSim;
int main(){
    constexpr double dt=1./120.;
    for(int dir:{-1,1,0}){
        FlightState f;
        f.Grounded=false;
        f.Height=450;
        f.Speed=150;
        MouseStick mouse;
        mouse.Move(dir?dir*180:6,dir?0:180);
        double heading=0, bank=0, rate=0;
        for(int i=1;i<=1080;i++){
            if(i==481) mouse.Center();
            RollStep(dt,mouse.Roll(),bank,rate);
            PilotStep(f,dt,1,mouse.Pitch(),false,bank*.01745329252,true,0);
            heading+=dt*f.TurnRate;
            if(i==180 && dir && heading*dir<.35) return 1;
            if(i==420) std::printf("dir %d course %.2f pitch %.4f horizontal %.4f climb %.2f\n",dir,heading*57.29578,f.Pitch*57.29578,f.Speed,f.Climb);
            if(i==420 && !dir && (f.Climb<100 || f.Speed!=0.)) return 2;
        }
        if(std::abs(f.Climb)>.01 || std::abs(bank)>.01 || f.Grounded) return 3;
    }
    for(int dir:{-1,1}){
        FlightState flat;
        flat.Height=500;
        flat.Speed=155;
        flat.Grounded=false;
        auto pulled=flat;
        MouseStick diagonal;
        diagonal.Move(dir*144,108);
        double a=0,b=0;
        for(int i=0;i<240;i++){
            const double bank=diagonal.Roll()*76.*.01745329252;
            PilotStep(flat,dt,1,0,false,bank,false,0);
            PilotStep(pulled,dt,1,diagonal.Pitch(),false,bank,false,0);
            a+=flat.TurnRate*dt;
            b+=pulled.TurnRate*dt;
        }
        std::printf("bank %d level %.1f pulled %.1f height %.1f speed %.1f\n",dir,a*57.29578,b*57.29578,pulled.Height,std::hypot(pulled.Speed,pulled.Climb));
        if((b-a)*dir<.3 || pulled.Height>570 || pulled.Height<=500) return 5;
    }
    FlightState launch;
    for(int i=0;i<2400;i++){
        PilotStep(launch,dt,std::min(i/300.,1.),i>1300?1.:0.,false,0,false,0);
    }
    std::printf("launch %.2f m pitch %.2f\n",launch.Height,launch.Pitch*57.29578);
    return launch.Height>100 && launch.Pitch>1.56 ? 0:4;
}
