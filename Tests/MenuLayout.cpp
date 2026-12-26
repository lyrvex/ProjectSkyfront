#include "../Unreal/Skyfront/Source/Skyfront/MenuLayout.h"
#include <cassert>
#include <cstdio>

int main(){
    using namespace SkyMenu;
    struct Size {float WidthPx,HeightPx;};
    for(auto SizePx:{Size{1280,720},Size{1920,1080},Size{3440,1440},Size{1280,1024},Size{960,540}}){
        const float S=std::min(SizePx.WidthPx/1280,SizePx.HeightPx/720);
        const float W=SizePx.WidthPx/S,H=SizePx.HeightPx/S;
        const Rect Button=Action(W,H);
        assert(Button.X+Button.W<=W && Button.Y+Button.H<=H);
        auto Hit=[&](Rect R,bool Options,bool Help,bool Pause){
            const float X=(R.X+R.W/2)*S,Y=(R.Y+R.H/2)*S;
            return HoverAt(W,H,X/S,Y/S,Options,Help,Pause);
        };
        const Rect Mode=ModeButton(H);
        assert(Mode.Has(Margin+190,H-133) && Mode.Has(Margin+190,H-63));
        assert(Mode.Y>H-184 && Mode.X+Mode.W<W/2-12);
        for(bool Pause:{false,true}){
            assert(Hit(Mode,false,false,Pause)==-1);
            const int Count=Pause?5:4;
            assert(Hit(Button,false,false,Pause)==0);
            assert(Hit(Button,true,false,Pause)==5);
            assert(Hit(Button,false,true,Pause)==0);
            assert(HoverAt(W,H,W/2,H/2,false,false,Pause)==-1);
            for(int I=1;I<Count;I++){
                const auto T=Tab(W,I,Count);
                assert(T.X>240 && T.X+T.W<W && T.Y+T.H<86);
                assert(Hit(T,false,false,Pause)==I && Hit(T,true,false,Pause)==-1);
                if(I>1) assert(T.X>Tab(W,I-1,Count).X+T.W);
            }
            for(int I=0;I<5;I++){
                const auto R=OptionRow(W,H,I);
                assert(R.X>0 && R.X+R.W<W && R.Y+R.H<Button.Y);
                assert(Hit(R,true,false,Pause)==I);
                for(float D:{TrackLeft,TrackLeft+TrackWidth,MinusX,PlusX})
                    assert(HoverAt(W,H,R.X+D,R.Y+27,true,false,Pause)==I);
                assert(HoverAt(W,H,R.X+ValueX,R.Y+RowH+1,true,false,Pause)==-1);
            }
        }
        std::printf("%.0f x %.0f OK\n",SizePx.WidthPx,SizePx.HeightPx);
    }
    assert(Slider(-100,30,200,10)==30);
    assert(Slider(TrackLeft+TrackWidth*.5f,60,100,5)==80);
    assert(Slider(TrackLeft+.85f*TrackWidth,0,100,5)==85);
    assert(Slider(1000,30,200,10)==200);
}
