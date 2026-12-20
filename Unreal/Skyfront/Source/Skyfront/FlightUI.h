#pragma once
#include "CanvasItem.h"
#include "Engine/Engine.h"
#include "Engine/Canvas.h"
#include "Styling/CoreStyle.h"

namespace FlightUI {
inline const FLinearColor Night(.003f,.007f,.016f),Paper(.97f,.975f,.96f),Mist(.56f,.66f,.74f),
    Signal(1.f,.187f,.034f),Gold(1.f,.365f,.065f);
inline FLinearColor Alpha(FLinearColor C,float A){C.A=A;return C;}
inline float Scale(float W,float H){return FMath::Max(.01f,FMath::Min(W/1280.f,H/720.f));}

// Author in logical pixels, rasterise the type at the actual viewport resolution.
struct FDisplay {
    UCanvas* Canvas;
    float S,W,H;
    FCanvasTileItem WhiteTile;
    explicit FDisplay(UCanvas* In):Canvas(In),S(Scale(In->SizeX,In->SizeY)),W(In->SizeX/S),H(In->SizeY/S),
        WhiteTile(FVector2D::ZeroVector,FVector2D(1,1),FLinearColor::White){}
    void Label(const FString& T,float X,float Y,float Size,FLinearColor C,bool Centre=false,
               FName Face=TEXT("Bold"),bool Shadow=false) const {
        auto Font=FCoreStyle::GetDefaultFontStyle(Face,FMath::Max(6,FMath::RoundToInt(Size*S*.75f)));
        FCanvasTextItem Item({FMath::RoundToDouble(X*S),FMath::RoundToDouble(Y*S)},FText::FromString(T),Font,C);
        // Canvas requires a runtime UFont as well as the Slate typeface.
        Item.Font=GEngine->GetSmallFont();
        Item.bCentreX=Centre;
        Item.bCentreY=true;
        if(Shadow) Item.EnableShadow(Alpha(Night,.95f),FVector2D(1,1)*S);
        Canvas->DrawItem(Item);
    }
    void Stroke(double X,double Y,double A,double B,FLinearColor C,float Weight=1.f) const {
        Canvas->K2_DrawLine({X*S,Y*S},{A*S,B*S},FMath::Max(1.f,Weight*S),C);
    }
    void Ring(float X,float Y,float R,FLinearColor C,float Weight=1.f,float Start=0,float End=360,int N=40) const {
        for(int I=0;I<N;I++){
            const double A=(Start+(End-Start)*I/N)*PI/180.,B=(Start+(End-Start)*(I+1)/N)*PI/180.;
            Stroke(X+cos(A)*R,Y+sin(A)*R,X+cos(B)*R,Y+sin(B)*R,C,Weight);
        }
    }
    void Tri(FVector2D A,FVector2D B,FVector2D D,FLinearColor CA,FLinearColor CB,FLinearColor CD) const {
        FCanvasTriangleItem Item(A*S,B*S,D*S,WhiteTile.Texture);
        Item.BlendMode=SE_BLEND_Translucent;
        auto& T=Item.TriangleList[0];
        T.V0_Color=CA; T.V1_Color=CB; T.V2_Color=CD;
        Canvas->DrawItem(Item);
    }
    void Fill(float X,float Y,float Width,float Height,FLinearColor C,float Slant=0) const {
        Tri({X+Slant,Y},{X+Width,Y},{X,Y+Height},C,C,C);
        Tri({X+Width,Y},{X+Width-Slant,Y+Height},{X,Y+Height},C,C,C);
    }
    void Fade(float X,float Y,float Width,float Height,float From,float To,bool Vertical=false) const {
        const auto A=Alpha(Night,From),B=Alpha(Night,To);
        const FVector2D P(X,Y),Q(X+Width,Y),R(X+Width,Y+Height),U(X,Y+Height);
        Tri(P,Q,R,A,Vertical?A:B,B);
        Tri(P,R,U,A,B,Vertical?B:A);
    }
    void Key(FString T,float X,float Y,float Width) const {
        Fill(X,Y-11,Width,22,Alpha(Paper,.19f),4);
        Label(T,X+Width*.5f,Y,12,Paper,true);
    }
    void Wings(float X,float Y,float K,FLinearColor C) const {
        for(double D:{-1.,1.}){
            auto P=[&](double A,double B){return FVector2D(X+A*D*K,Y+B*K);};
            Tri(P(0,9),P(0,-12),P(28,-2),C,C,C);
            Tri(P(0,9),P(6,-6),P(28,-2),Night,Night,Night);
            Tri(P(0,14),P(7,0),P(17,2),C,C,C);
        }
    }
};
}
