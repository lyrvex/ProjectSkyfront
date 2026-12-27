#include "../Unreal/Skyfront/Source/Skyfront/TerrainTiles.h"
#include <cassert>
#include <map>
#include <cstdio>

int main(){
    using namespace SkyTiles;
    for(int stride:{1,2,4}){
        std::map<std::pair<int,int>,int> edges;
        int n=0,area=0,border=0;
        visit(stride,[&](int a,int b,int c){
            const int w=Side+1;
            const int d=(b%w-a%w)*(c/w-a/w)-(c%w-a%w)*(b/w-a/w);
            assert(d>0);area+=d;n++;
            for(auto e:{std::minmax(a,b),std::minmax(b,c),std::minmax(c,a)}){
                assert(e.first>=0 && e.second<w*w);
                edges[e]++;
            }
        });
        for(auto& entry:edges){
            if(entry.second==1){
                const int gap=entry.first.second-entry.first.first;
                assert(gap==1 || gap==Side+1);border++;
            }else assert(entry.second==2);
        }
        assert(area==2*Side*Side && border==4*Side);
        printf("terrain stride %d: %d triangles, %d shared edge segments\n",stride,n,border);
    }
    assert(desired(10,10,1200,0,0,1)==1);
    assert(desired(10,10,1200,0,10000,1)==2);
    for(int last:{1,2,4}){
        const double a=last==1?6800.:5500.,b=last<=2?19800.:18000.;
        assert(desired(10,10,1200,0,2000+a-.01,last)==1);
        assert(desired(10,10,1200,0,2000+a,last)==2);
        assert(desired(10,10,1200,0,2000+b-.01,last)==2);
        assert(desired(10,10,1200,0,2000+b,last)==4);
    }
    assert(desired(0,0,1200,0,0,1)==4);
}