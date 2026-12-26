#pragma once
#include "FlightUI.h"
#include "MenuLayout.h"
#include "Archipelago.h"
#include <vector>

namespace SkyMenu
{
using FlightUI::FDisplay;
using FlightUI::Alpha;
inline const FLinearColor Ink(.004f,.008f,.014f), White(.95f,.97f,1.f),
    Mist(.55f,.65f,.73f), Lime(.074f,1.f,.283f);
inline void Shade(const FDisplay& UI,float Y,float H,float From,float To){
    const auto A=Alpha(Ink,From), B=Alpha(Ink,To);
    const FVector2D P(0,Y),Q(UI.W,Y),R(UI.W,Y+H),U(0,Y+H);
    UI.Tri(P,Q,R,A,A,B);
    UI.Tri(P,R,U,A,B,B);
}

inline void Brand(const FDisplay& UI,float X,float Y,float K){
    auto P=[&](float A,float B){return FVector2D(X+A*K,Y+B*K);};
    // Split delta wing with the negative space of the fuselage.
    UI.Tri(P(0,10),P(21,-14),P(15,6),White,White,White);
    UI.Tri(P(42,10),P(21,-14),P(27,6),White,White,White);
    UI.Tri(P(17,11),P(21,-5),P(25,11),Lime,Lime,Lime);
    UI.Label(TEXT("SKYFRONT"),X+52*K,Y,23*K,White,false,TEXT("Black"));
}

inline void MouseIcon(const FDisplay& UI,float X,float Y,int Index){
    UI.Ring(X,Y-4,7,Mist,1.3f,180,360,12);
    UI.Ring(X,Y+4,7,Mist,1.3f,0,180,12);
    for(float D:{-7.f,7.f}) UI.Stroke(X+D,Y-4,X+D,Y+4,Mist,1.3f);
    if(Index==0) UI.Fill(X-5,Y-7,4,6,Lime);
    else UI.Fill(X-1.5f,Y-7,3,6,Lime);
    if(Index==1){
        for(float D:{-1.f,1.f}) for(float K:{-1.f,1.f})
            UI.Stroke(X+13+K*3,Y+D*4,X+13,Y+D*7,Mist,1.3f);
    }
}

// One logical pixel represents 714 m.
// Cache the coast and elevation runs once, with world +X up the chart.
struct Strip {int X,Y,Length,Band;};
inline const std::vector<Strip>& Chart(){
    static const auto Lines=[](){
        std::vector<Strip> Out;
        bool Above[160]={};
        for(int J=0;J<112;J++){
            int Start=0,Last=0;
            bool Prev=false;
            for(int I=0;I<=160;I++){
                int Band=0;
                if(I<160){
                    const double Z=SkyfrontSim::GroundAt(1200.+(56-J)*714.285714,(I-80)*714.285714);
                    const bool Land=Z>SkyfrontSim::Sea;
                    if((I && Land!=Prev) || (J && Land!=Above[I])) Band=4;
                    else if(Land) Band=Z<70.?1:Z<330.?2:3;
                    Above[I]=Prev=Land;
                }
                if(Band==Last) continue;
                if(Last) Out.push_back({Start,J,I-Start,Last});
                Start=I;Last=Band;
            }
        }
        return Out;
    }();
    return Lines;
}
inline void Map(const FDisplay& UI,float X,float Y){
    const FLinearColor Bands[]={{.01f,.025f,.039f},{.054f,.098f,.12f},{.072f,.138f,.17f},{.105f,.186f,.22f},{.24f,.37f,.41f}};
    UI.Fill(X,Y,160,112,Bands[0]);
    for(const auto& S:Chart()) UI.Stroke(X+S.X,Y+S.Y+.5f,X+S.X+S.Length,Y+S.Y+.5f,Bands[S.Band],1.f);
    for(int I=1;I<8;I++) UI.Fill(X+I*20,Y,1,112,Alpha(Mist,.13f));
    for(int I=1;I<6;I++) UI.Fill(X,Y+I*20-4,160,1,Alpha(Mist,.13f));
    UI.Ring(X+80,Y+56,13,Lime,1.3f,0,360,24);
    UI.Fill(X+78,Y+48,4,17,Lime);
    for(float D:{-1.f,1.f}) UI.Stroke(X+80+D*10,Y+56,X+80+D*17,Y+56,Lime,1.2f);
    for(float D:{-1.f,1.f}) for(float E:{-1.f,1.f}){
        const float A=X+80+D*80,B=Y+56+E*56;
        UI.Stroke(A,B,A-D*9,B,Mist,1.4f);
        UI.Stroke(A,B,A,B-E*9,Mist,1.4f);
    }
}
}
