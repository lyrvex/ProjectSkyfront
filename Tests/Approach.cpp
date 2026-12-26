#include "../Unreal/Skyfront/Source/Skyfront/Runway.h"
#include "../Unreal/Skyfront/Source/Skyfront/Archipelago.h"
#include <cassert>
#include <cstdio>

using namespace SkyfrontSim;
int main(){
    constexpr double Pi=3.141592653589793;
    assert(Runway::Contains(-50.,0.) && Runway::Contains(2450.,29.9));
    assert(!Runway::Contains(1200.,-30.) && !Runway::Contains(2450.1,0.));
    assert(!Runway::Approach(1200.,0.,15.,0.).Visible);
    for(double Dir:{1.,-1.}){
        const double Threshold=Dir>0.?-50.:2450.;
        const double Heading=Dir>0.?0.:Pi;
        const double X=Threshold-Dir*1000.;
        const auto High=Runway::Approach(X,40.,77.407779,Heading);
        assert(High.Visible && High.Distance==1000. && High.AxisRight==-40.*Dir);
        assert(std::abs(High.Above-10.)<.001);
        const auto Low=Runway::Approach(X,-20.,55.,Heading+.4);
        assert(Low.Visible && Low.Above<0. && Low.AxisRight==20.*Dir);
        assert(!Runway::Approach(X,0.,65.,Heading+Pi).Visible);
        assert(!Runway::Approach(X,0.,65.,Heading-.53).Visible);
        assert(!Runway::Approach(X,-201.,65.,Heading).Visible);
        assert(!Runway::Approach(Threshold-Dir*3501.,0.,200.,Heading).Visible);
        assert(!Runway::Approach(Threshold+Dir,0.,15.,Heading).Visible);
        const auto Over=Runway::Approach(Threshold,0.,15.,Heading);
        assert(Over.Visible && Over.Distance==0. && Over.Above==0.);
        // Compare runway-relative guidance against the actual triangulated terrain.
        double Clearance=1000.;
        for(int D=0;D<=3500;D+=10){
            for(int Y=-200;Y<=200;Y+=10){
                const double East=Threshold-Dir*D;
                const double Floor=GroundAt(East,Y);
                const auto G=Runway::Approach(East,Y,Floor,Heading);
                assert(G.Visible && G.Distance==D);
                Clearance=std::min(Clearance,-G.Above);
            }
        }
        assert(Clearance>=15.);
        std::printf("Heading %.0f: minimum sampled terrain clearance %.2f m\n",Heading*180./Pi,Clearance);
    }
}
