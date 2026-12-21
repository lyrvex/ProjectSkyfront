#pragma once
#include <cmath>
#include <algorithm>
namespace SkyfrontSim
{
constexpr int Cell=75, Half=15000;
constexpr double Sea=-22;
struct Airfield { double Centre,HalfLength; };
constexpr Airfield Fields[]={{1200.,1250.},{-2700.,900.},{5100.,900.}};
inline Airfield NearestField(double X)
{
    return X < -750. ? Fields[1] : X > 3150. ? Fields[2] : Fields[0];
}
inline bool OnRunway(double X,double Y)
{
    const auto F=NearestField(X);
    return std::abs(Y)<30. && std::abs(X-F.Centre)<=F.HalfLength;
}
struct Village { double X,Y; };
constexpr Village Towns[]={{900.,-870.},{2150.,870.}};
inline bool Developed(double X,double Y)
{
    for(auto T:Towns)
        if((std::abs(X-T.X)<213 && std::abs(Y-T.Y)<213) ||
            (std::abs(X-T.X)<10 && std::abs(Y)<870 && T.Y*Y>0)) return true;
    return Y>0 && Y<630 && (std::abs(X-705)<10 || std::abs(std::abs(X-1200.)-3900.)<10);
}
inline double Ridge(double X,double Y,double A,double B,double W,double H)
{
    const double U=(X-A)/W,V=(Y-B)/H;
    return std::exp(-U*U-V*V);
}
inline double Elevation(double X,double Y)
{
    const double Coast=std::max(0.,std::hypot((X-1000)/8500,Y/4400)-.66);
    const double Shore=std::sin(.001*X+.0008*Y)+.44*std::sin(.0024*Y-.0012*X);
    const double Hills=730*Ridge(X,Y,3900,-2850,2600,1350)
        +440*Ridge(X,Y,5700,2440,1900,1100)
        +880*Ridge(X,Y,-3300,2700,2300,1600)
        +980*Ridge(X,Y,9000,-8200,3000,2300)
        +500*Ridge(X,Y,-9600,-6700,1600,3100)
        +710*Ridge(X,Y,500,9800,3200,1750);
    const double Detail=.82+.14*Shore+.085*std::sin(.006*X+.002*Y)*std::cos(.004*Y)
        +.038*std::sin(.017*X+.011*Y);
    const double Clear=std::clamp((std::abs(Y)-550.)/1250.,0.,1.);
    // Keep an approach corridor, but break up the far skyline with glacial ridges.
    const double Fold=Y+540.*std::sin(.0013*X)+170.*std::sin(.0031*X+.0005*Y);
    const double Peaks=1160.*Ridge(X,Fold,8600,-1550,1800,2750)
        +850.*Ridge(X,Y,9650,1900,1650,2150)
        +615.*Ridge(X,Y,7350,3400,2100,1400)
        +640.*Ridge(X,Y,2300,-3850,3200,1060)
        +850.*Ridge(X,Y,-5500,2300,1600,2600);
    const double Warp=Fold+132.*std::sin(.0041*X+.0023*Y)+71.*std::cos(.0062*Y-.0035*X);
    const double Crags=.95-.11*std::abs(std::sin(.0048*X+.0022*Warp))
        +.072*std::sin(.007*X-.0053*Warp)*std::cos(.0028*Y)
        -.045*std::abs(std::sin(.011*X-.009*Warp))+.064*Shore
        +.13*std::cos(.002*Y+.001*X);
    const double Buffer=std::clamp((std::hypot((X-1200.)*.6,Y)-1400.)/1200.,0.,1.);
    // Grade the infield to 12 mm below the paving, then ease back to the valley floor.
    const double Infield=std::clamp((480.-std::abs(Y))/180.,0.,1.)
        *std::clamp((1740.-std::abs(X-1200.))/300.,0.,1.);
    const double Natural=-.15+.138*Infield+Peaks*Crags*Buffer+Hills*Detail*Clear-std::min(95.,Coast*95.*(1.+.27*Shore));
    // Keep an extra grid cell under each paved edge and ease into the foothills.
    double D=std::max(std::abs(std::abs(X-1200.)-3900.)-1000.,std::abs(Y)-240.);
    for(auto T:Towns)
        D=std::min(D,std::max(std::abs(X-T.X),std::abs(Y-T.Y))-300.);
    const double U=std::clamp(D/630.,0.,1.);
    return -.012+(Natural+.012)*U*U*(3.-2.*U);
}
// Match the two triangles used for each rendered cell.
inline double GroundAt(double X,double Y)
{
    const double A=std::floor(X/Cell)*Cell,B=std::floor(Y/Cell)*Cell;
    const double U=(X-A)/Cell,V=(Y-B)/Cell;
    const double C=Elevation(A+Cell,B),D=Elevation(A,B+Cell);
    const double Z=U+V<=1?Elevation(A,B)*(1-U-V)+C*U+D*V:
        Elevation(A+Cell,B+Cell)*(U+V-1)+C*(1-V)+D*(1-U);
    return std::max(Sea,Z);
}
}
