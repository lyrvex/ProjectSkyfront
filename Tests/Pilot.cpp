#include "../Unreal/Skyfront/Source/Skyfront/Pilot.h"
#include "../Unreal/Skyfront/Source/Skyfront/MouseStick.h"
#include <cstdio>
using namespace SkyfrontSim;
constexpr double dt=1./120., deg=57.29577951308232;
struct Trial {
    FlightState f;
    MouseStick m;
    double bank=0,rate=0,yaw=0,total=0;
    Trial(double v=150){f.Grounded=false;f.Speed=v;f.Height=1200;}
    void tick(){
        RollStep(dt,m.Roll(),bank,rate);
        const double a=f.Pitch;
        PilotStep(f,dt,1,m.Pitch(),false,bank/deg,true,0);
        yaw+=f.TurnRate*dt*deg;
        total+=std::remainder(f.Pitch-a,6.28318530718)*deg;
    }
};
int main(){
    for(int dir:{-1,1}){
        Trial roll,down,up;
        roll.m.Move(dir*180,0);
        down.m.Move(dir*127,-127);
        up.m.Move(dir*127,127);
        for(int i=1;i<=360;i++){
            roll.tick();down.tick();up.tick();
            if(i==180)std::printf("1.5s bank %.1f heading %.2f\n",roll.bank,roll.yaw);
            if(i==180 && (std::abs(roll.bank)<55 || std::abs(roll.yaw)>12))return 1;
            if(i==240) {
                std::printf("2s diagonal yaw %.1f pitch %.1f sink %.1f loss %.1f vs up %.1f\n",down.yaw,down.total,down.f.Climb,1200-down.f.Height,up.total);
                if(down.yaw*dir<3 || down.f.Climb> -24 || down.f.Height>1175 || up.f.Climb<25)return 2;
            }
        }
        roll.m.Move(-dir*360,0);
        int i=0;
        while(roll.bank*dir> -65 && ++i<600)roll.tick();
        std::printf("reversal %.2fs\n",i*dt);
        if(i*dt<2.1 || i*dt>3.7)return 3;
        down.m.Center();
        for(int j=0;j<1200;j++)down.tick();
        if(std::abs(down.f.Climb)>.3 || down.f.Grounded) return 4;
    }
    for(double speed:{150.,175.}){
        Trial loop(speed);
        loop.m.Move(0,180);
        bool inverted=false;
        for(int i=1;i<=3600;i++){
            loop.tick();
            if(i%120==0)std::printf("%.0f t=%.1f pitch=%.1f h=%.1f v=%.1f\n",speed,i*dt,loop.total,loop.f.Height,loop.f.Speed);
            if(loop.f.Speed< -65)inverted=true;
            if(loop.total>=360){
                std::printf("complete t %.3f speed %.1f alt %.1f\n",i*dt,loop.f.Speed,loop.f.Height);
                break;
            }
        }
        if(!inverted || loop.total<360 || loop.f.Grounded || loop.f.Speed<75)return 5;
    }
    FlightState launch;
    for(int i=0;i<2400;i++)
        PilotStep(launch,dt,std::min(i/300.,1.),i>1300?1.:0.,false,0,false,0);
    std::printf("launch %.2f m pitch %.2f\n",launch.Height,launch.Pitch*deg);
    return launch.Height>100 && !launch.Grounded ? 0:6;
}
