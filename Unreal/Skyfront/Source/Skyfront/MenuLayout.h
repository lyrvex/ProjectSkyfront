#pragma once
#include <algorithm>
#include <cmath>

namespace SkyMenu
{
// Logical pixels, shared by canvas drawing and pointer input.
constexpr float Margin=50, ActionW=255, ActionH=62, TabStep=158;
constexpr float PanelW=934, RowsY=-125, RowStep=60, RowH=54;
constexpr float TrackLeft=316, TrackWidth=406, MinusX=772, ValueX=838, PlusX=905;

struct Rect {
    float X,Y,W,H;
    bool Has(float PX,float PY) const {return PX>=X && PY>=Y && PX<X+W && PY<Y+H;}
};
inline Rect ModeButton(float H){return {Margin+180,H-165,340,122};}
inline Rect Action(float W,float H){return {W-Margin-ActionW,H-137,ActionW,ActionH};}
inline Rect Tab(float W,int I,int Count){return {W-Margin-124-(Count-1-I)*TabStep,17,144,54};}
inline Rect OptionRow(float W,float H,int I){
    return {(W-PanelW)*.5f,H*.5f+RowsY+I*RowStep,PanelW,RowH};
}
inline int HoverAt(float W,float H,float X,float Y,bool Options,bool Help,bool Pause){
    if(Action(W,H).Has(X,Y)) return Options?5:0;
    if(Options){
        for(int I=0;I<5;I++) if(OptionRow(W,H,I).Has(X,Y)) return I;
    }else if(!Help){
        const int Count=Pause?5:4;
        for(int I=1;I<Count;I++) if(Tab(W,I,Count).Has(X,Y)) return I;
    }
    return -1;
}
inline int Slider(float X,int Min,int Max,int Unit){
    const float T=std::clamp((X-TrackLeft)/TrackWidth,0.f,1.f);
    return Min+Unit*int(std::round(T*(Max-Min)/Unit));
}
}
