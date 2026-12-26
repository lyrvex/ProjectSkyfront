// Standalone map bake. RGB(A) relief, plus signed decimetres in little-endian.
#include "../Unreal/Skyfront/Source/Skyfront/Archipelago.h"
#include <cstdio>
#include <vector>
#include <cstdint>
#include <cstdlib>
int main(int argc,char** argv){
    using namespace SkyfrontSim;
    if(argc!=3)return 1;
    constexpr int N=2048;
    constexpr double step=2.*Half/N;
    std::vector<int16_t> h(N*N);
    for(int r=0;r<N;r++)for(int c=0;c<N;c++){
        h[r*N+c]=int16_t(std::round(10*GroundAt(1200+Half-(r+.5)*step,(c+.5)*step-Half)));
    }
    auto* out=std::fopen(argv[1],"wb");if(!out)return 2;
    std::vector<unsigned char> row(4*N);
    for(int r=0;r<N;r++){
        for(int c=0;c<N;c++){
            const int i=r*N+c;
            const double x=1200+Half-(r+.5)*step,y=(c+.5)*step-Half,z=h[i]*.1;
            const int a=r?i-N:i,b=c?i-1:i;
            const bool sea=z<=Sea,shore=(h[a]<=Sea*10)!=sea || (h[b]<=Sea*10)!=sea;
            const double slope=std::clamp((h[a]+h[b]-2*h[i])/(step*18.),-.47,.65);
            const double light=1.+slope+z*.00017;
            int red=sea?7:42*light,green=sea?30:87*light,blue=sea?44:86*light;
            if(shore){red=94;green=171;blue=169;}
            if(Developed(x,y)||Developed(x+16,y+16)||Developed(x-16,y-16)){red=142;green=153;blue=142;}
            if(RiverOps::Highway(x,y)||RiverOps::Highway(x-10,y-10)||RiverOps::Highway(x+10,y+10)){red=192;green=174;blue=140;}
            if(OnRunway(x,y)||OnRunway(x,y-12)||OnRunway(x,y+12)){red=146;green=254;blue=186;}
            row[c*4]=blue;row[c*4+1]=green;row[c*4+2]=red;row[c*4+3]=255;
        }
        if(std::fwrite(row.data(),1,row.size(),out)!=row.size())return 3;
    }
    if(std::fclose(out))return 4;
    out=std::fopen(argv[2],"wb");if(!out)return 5;
    if(std::fwrite(h.data(),2,h.size(),out)!=h.size())return 6;
    return std::fclose(out);
}
