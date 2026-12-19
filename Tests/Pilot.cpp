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
    void tick(bool fixedBank=false){
        if(!fixedBank)RollStep(dt,m.Roll(),bank,rate,std::hypot(f.Speed,f.Climb));

        PilotStep(f,dt,1,m.Pitch(),false,bank/deg,true,0);
        yaw+=f.TurnRate*dt*deg;
        total+=f.PitchRate*dt*deg;
    }
};
int main(){
    for(int dir:{-1,1}){
        // Steady 850 km/h turn first. Deflect the stick around the rim
        // without passing through centre, like the short pulses in the clip.
        for(int y:{-24,-56,-135}){
            Trial turn(236.);
            turn.bank=dir*76.;
            turn.f.TurnRate=dir*.09;
            turn.m.Move(dir*180.,0.);
            const double x=std::sqrt(180.*180.-y*y);
            turn.m.Move(dir*(x-180.),y);
            for(int i=0;i<36;i++)turn.tick(true);

            const double dip=turn.f.Incidence*deg;
            std::printf("bank %d y %d 300ms incidence %.2f path %.2f vs %.2f ",dir,y,dip,turn.total,turn.f.Climb);
            for(int i=0;i<84;i++)turn.tick(true);
            std::printf("1s vs %.2f yaw %.2f\n",turn.f.Climb,turn.yaw);
            if(y==-56 && (dip> -3. || turn.f.Climb> -14.))return 7;
            if(y==-135 && (dip> -5. || turn.f.Climb> -30.))return 8;
            if(y==-24 && (dip> -.6 || turn.f.Climb> -3.))return 9;
            if(dir*turn.yaw<2.)return 10;
            turn.m.Move(0.,-2.*y);
            for(int i=0;i<60;i++)turn.tick(true);
            if(turn.f.Incidence<=0. || turn.f.PitchRate<=0.)return 11;
        }
        // Change from an established climbing turn to a diagonal push.
        // The nose should lead the vertical velocity through the reversal.
        Trial climb(250.);
        climb.f.Climb=55.;
        climb.f.Pitch=std::atan2(climb.f.Climb,climb.f.Speed);
        climb.f.PitchRate=.054;
        climb.f.Incidence=.055;
        climb.f.TurnRate=dir*.15;
        climb.bank=dir*67.;
        climb.m.Move(dir*156.,90.);
        climb.m.Move(0.,-180.);
        for(int i=0;i<36;i++)climb.tick(true);

        if(climb.f.Climb<=0. || climb.f.PitchRate>=0. || climb.f.Incidence>-.04)return 12;
        std::printf("climb reversal %d 300ms incidence %.2f vs %.2f ",dir,climb.f.Incidence*deg,climb.f.Climb);
        for(int i=36;i<300;i++)climb.tick(true);
        std::printf("2.5s vs %.2f yaw %.2f\n",climb.f.Climb,climb.yaw);
        if(climb.f.Climb>=0. || dir*climb.yaw<=5.)return 13;
        for(double v:{85.,150.,295.}){
            double angle=0,omega=0;
            int ticks=0;
            while(angle*dir<720. && ticks<2400){
                RollStep(dt,dir,angle,omega,v); ++ticks;
            }
            std::printf("two rolls %.0f m/s time %.2f rate %.1f\n",v,dt*ticks,omega);
            if(ticks>=2400 || (v==295. && std::abs(omega)>65.))return 15;
            for(int k=0;k<240;++k)RollStep(dt,0.,angle,omega,v);
            if(std::abs(omega)>.01 || dir*angle<720.)return 16;
        }
        for(int axis=0;axis<3;++axis){
            FlightState f;
            f.Speed=175.; f.Height=6000.; f.Grounded=false;
            double sum=0.;
            bool reversed=false;
            for(int j=0;j<6000 && sum*dir<360.;++j){
                PilotStep(f,dt,.5,axis==1?0.:dir,false,axis==2?3.141592653589793:0.,false,0,axis==1?dir:0.);
                reversed|=f.Axes.East()<-.99;
                sum+=(axis==1?f.TurnRate:axis==2?-f.PitchRate:f.PitchRate)*dt*deg;
            }
            std::printf("axis %d dir %d angle %.1f east %.3f\n",axis,dir,sum,f.Axes.East());
            if(!reversed || !std::isfinite(sum) || sum*dir<360. || f.Axes.East()<.99 || f.Grounded)return 17;
        }
        Trial inverted;
        inverted.bank=dir*180.;
        inverted.m.Move(0.,-180.);
        for(int j=0;j<90;++j) inverted.tick();
        if(inverted.f.Climb<12.)return 18;
        // A combined roll, pitch and yaw crossing multiple revolutions.
        Trial combo(180.);
        combo.f.Height=8000.;
        combo.m.Move(dir*157.,84.);
        for(int j=0;j<1800;++j){
            combo.tick();
            const auto& q=combo.f.Axes;
            const double n=q.x*q.x+q.y*q.y+q.z*q.z+q.w*q.w;
            if(!std::isfinite(n) || std::abs(n-1.)>1.e-8 || combo.f.Grounded)return 19;
        }
        if(combo.bank*dir<360.)return 20;
        FlightState flare;
        flare.Grounded=false; flare.Height=19.; flare.Speed=85.;
        flare.Axes.Reset(0.,3.141592653589793); flare.Tracking=true;
        PilotStep(flare,dt,.4,0.,false,dir*3.141592653589793,false,0.);
        if(flare.Axes.UpZ()>-.99)return 21;
        // A ground roll starts with the wheels level, even after an Immelmann.
        flare.Grounded=true; flare.Climb=0.; flare.Height=0.;
        PilotStep(flare,dt,.4,0.,false,0.,false,0.);
        if(flare.Axes.UpZ()<.99 || flare.Axes.East()>-.99)return 23;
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
        if(dir*roll.bank<180.)return 14;
        roll.m.Move(-dir*360,0);
        int i=0;
        while(roll.rate*dir> -45 && ++i<600)roll.tick();
        std::printf("reversal %.2fs\n",i*dt);
        if(i*dt<.5 || i*dt>1.5)return 3;
        down.m.Center();
        for(int j=0;j<1200;j++)down.tick();
        std::printf("bank after 10s %.1f climb %.3f height %.1f\n",down.bank,down.f.Climb,down.f.Height);
        if(std::abs(down.f.Climb)>.3 || down.f.Grounded || std::abs(down.rate)>.1) return 4;
    }
    for(double speed:{150.,175.}){
        Trial loop(speed);
        loop.m.Move(0,180);
        bool inverted=false;
        for(int i=1;i<=3600;i++){
            loop.tick();
            if(i%120==0)std::printf("%.0f t=%.1f pitch=%.1f h=%.1f v=%.1f\n",speed,i*dt,loop.total,loop.f.Height,loop.f.Speed);
            if(loop.f.Axes.East()<-.9)inverted=true;
            if(loop.total>=360){
                std::printf("complete t %.3f speed %.1f alt %.1f\n",i*dt,loop.f.Speed,loop.f.Height);
                break;
            }
        }
        if(!inverted || loop.total<360 || loop.f.Grounded || loop.f.Speed<75 || loop.f.Axes.East()<.99)return 5;
    }
    FlightState clean,loaded;
    clean.Grounded=loaded.Grounded=false;
    clean.Speed=loaded.Speed=240.;
    clean.Height=loaded.Height=1500.;
    for(int k=0;k<240;++k){
        PilotStep(clean,dt,.5,0.,false,0.,false,0.);
        PilotStep(loaded,dt,.5,0.,false,0.,false,0.,0.,84.);
    }
    if(loaded.Speed>=clean.Speed)return 22;
    std::printf("drag %.2f vs %.2f m/s\n",loaded.Speed,clean.Speed);
    FlightState launch;
    for(int i=0;i<2400;i++)
        PilotStep(launch,dt,std::min(i/300.,1.),i>1300?1.:0.,false,0,false,0);
    std::printf("launch %.2f m pitch %.2f\n",launch.Height,launch.Pitch*deg);
    return launch.Height>100 && !launch.Grounded ? 0:6;
}
