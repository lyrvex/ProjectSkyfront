#include "../Unreal/Skyfront/Source/Skyfront/Runway.h"
#include "../Unreal/Skyfront/Source/Skyfront/Sortie.h"
#include "../Unreal/Skyfront/Source/Skyfront/Operations.h"
#include "../Unreal/Skyfront/Source/Skyfront/WeatherModel.h"
#include "../Unreal/Skyfront/Source/Skyfront/DeploymentMap.h"
#include <cassert>
#include <cstdio>
using namespace RiverOps;
using namespace SkyfrontSim;
int main(){
    namespace Map=SkyfrontSim::DeploymentMap;
    for(int id=0;id<Map::Count;id++){
        auto marker=Map::marker(id,-6000,-21800);
        assert(Map::hit(marker.x,marker.y,-6000,-21800)==id);
        assert(Map::hit(Map::RowX+20,Map::RowY+id*Map::Step+16,-6000,-21800)==id);
    }
    assert(Map::hit(488,128,-6000,-21800)==-1);
    assert(Map::hit(32,40,-6000,-21800)==-1);
    constexpr int width=GridRadius*2+1;
    auto read=[=](int index){
        assert(index>=0 && index<width*width);
        const double z=Elevation(1200.+Grid(index/width-GridRadius),Grid(index%width-GridRadius));
        return z*100.*.01;
    };
    for(int k=-GridRadius;k<=GridRadius;++k)assert(GridIndex(Grid(k))==k+GridRadius);
    auto compare=[&](double x,double y){
        assert(std::abs(GroundFromGrid(x,y,read)-GroundAt(x,y))<1.e-8);
    };
    for(double a:{-60000.,-30000.,-15000.,0.,15000.,30000.,60000.})
        for(double b:{-60000.,-30000.,-15000.,0.,15000.,30000.,60000.})
            for(double d:{-.001,0.,.001})compare(1200.+a+d,b-d);
    for(int k=0;k<20000;k++)compare(1200.+((k*7919)%120000)-59999.7,((k*5471)%120000)-59999.3);
    std::puts("terrain placement: 801 nodes and 20147 probes OK");
    for(int i=0;i<6;i++){
        auto& p=Ports[i];
        Loadout kit;kit.Base=i+2;assert(kit.Valid());
        for(double x=-p.half();x<=p.half();x+=5)for(double y:{-p.width()+.01,0.,p.width()-.01}){
            assert(Landing(p.x+x,p.y+y)==i && Runway::Surface(p.x+x,p.y+y).Paved);
            assert(std::abs(GroundAt(p.x+x,p.y+y)+.012)<1.e-6);
        }
        for(double d=25;d<=3000;d+=25)for(double dir:{-1.,1.}){
            double x=p.x+(p.half()+d)*dir;
            assert(GroundAt(x,p.y)<Runway::GlideHeight(d)-10);
            auto g=Runway::Approach(x,p.y,Runway::GlideHeight(d),dir>0?180*Runway::Degree:0.);
            assert(g.Visible && g.Distance==d && g.Above==0);
        }
    }
    for(int k=0;k<3;k++){
        for(double y=South;y<=North;y+=5){
            auto h=GroundAt(Crossing(k),y);
            if(std::abs(y-SpanCentre(k))>=450)assert(std::abs(h+.012)<.00001);
            if(std::abs(y-SpanCentre(k))<=150)assert(h==Sea);
        }
        Network n;
        assert(n.strike(Crossing(k),SpanCentre(k),0));
        for(int t=0;t<5000;t++)n.step(.1);
        assert(n.trucks[k].halt && n.trucks[k+3].halt);
        assert(n.strike(n.lane(k),n.trucks[k].y,2) && !n.trucks[k].alive);
    }
    Network travel;
    for(int tick=0;tick<8000;tick++){
        travel.step(.1);
        for(int i=0;i<6;i++)for(int slot=0;slot<3;slot++){
            auto p=travel.vehicle(i,slot);
            assert(Highway(p.x,p.y));
            if(tick%20==0 && std::abs(p.y-SpanCentre(i%3))>450)
                assert(std::abs(GroundAt(p.x,p.y)+.012)<.00001);
        }
    }
    Ops::World combat;
    assert(combat.hot({1200,27000,350},0));
    combat.earlyWarning[4]=false;
    assert(!combat.hot({1200,27000,350},0));
    Conditions storm;storm.Mode=6;storm.Seconds=1040;
    assert(storm.CentreY()>24000 && storm.Closed(storm.CentreX(),storm.CentreY()));
    Network n;
    assert(n.strike(1200,12000,0) && !n.stock[1].launch(100,6));
    for(int t=0;t<1300;t++)n.step(.1);
    assert(n.stock[1].launch(100,6));
    n.stock[3].parts=0;
    for(int t=0;t<14000;t++)n.step(.1);
    assert(n.stock[3].owner==0 && n.shipments);
    // Reed uses a low bladder. A shot eight metres up must pass over it.
    assert(!n.strike(Ports[1].x-340,Ports[1].y+355,8) && n.stock[1].refinery);
    assert(n.strike(Ports[1].x-340,Ports[1].y+355,1.5) && !n.stock[1].refinery);
    assert(n.strike(Ports[0].x-340,Ports[0].y+355,8) && !n.stock[0].refinery);
    puts("6 fields / 12 approaches / 3 crossings / interdiction / repair / capture OK");
}
