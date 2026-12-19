#pragma once
#include <cmath>
#include <algorithm>
namespace SkyfrontSim
{
constexpr int Cell=100, Half=15000;
constexpr double Sea=-22;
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
    return -.15+Hills*Detail*Clear-std::min(95.,Coast*95.*(1.+.27*Shore));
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
