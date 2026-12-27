#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// Normalized coordinates on the HUD combiner. Logical +Y points down the screen.
namespace SkyGlass {
struct Point {double x=0.,y=0.;};
struct Corner {double x=0.,y=0.,z=0.;};
struct Pane {
    // Centimetres from the pilot eye. The upper glass edge slopes toward the eye.
    static constexpr Corner corner(bool imported,int horizontal,int vertical){
        const double rise=(imported?8.85:7.45)*vertical;
        return {imported?80.1-.1035*rise:86.,horizontal*(imported?10.2:7.85),(imported?6.6:5.)+rise};
    }
};
struct Frame {
    double x=0.,y=0.,sx=0.,sy=0.;
    bool visible()const{return sx>=.39 && sy>=.39;}
    Point pixel(double u,double v)const{return {x+u*sx,y+v*sy};}
    Point local(double u,double v)const{return {(u-x)/sx,(v-y)/sy};}
    static Frame inscribe(Corner tl,Corner tr,Corner bl,Corner br,double width,double height,double margin){
        for(const auto& p:{tl,tr,bl,br})if(p.z<=0 || !std::isfinite(p.x+p.y+p.z))return {};
        const double left=std::max(tl.x,bl.x)+margin,right=std::min(tr.x,br.x)-margin;
        const double top=std::max(tl.y,tr.y)+margin,bottom=std::min(bl.y,br.y)-margin;
        if(left>=right || top>=bottom || left>=width || top>=height || right<0 || bottom<0)return {};
        return {(.5*(left+right)),(.5*(top+bottom)),(right-left)*.005,(bottom-top)*.005};
    }
};
inline double pitch(double forwardZ){return std::asin(std::clamp(forwardZ,-1.,1.))*57.29577951308232;}
inline Point path(double ahead,double right,double up){
    if(std::hypot(ahead,right,up)<2.)return {};
    constexpr double scale=4.*57.29577951308232;
    return {std::clamp(scale*std::atan2(right,ahead),-32.,32.),
            std::clamp(-scale*std::atan2(up,std::hypot(ahead,right)),-48.,48.)};
}
inline bool clip(Point& a,Point& b){
    if(!std::isfinite(a.x+a.y+b.x+b.y))return false;
    double enter=0.,leave=1.;
    auto axis=[&](double u,double v){
        if(std::abs(v-u)<1.e-9)return std::abs(u)<=98.;
        const double m=(-98.-u)/(v-u),n=(98.-u)/(v-u);
        enter=std::max(enter,std::min(m,n));leave=std::min(leave,std::max(m,n));
        return enter<=leave;
    };
    if(!axis(a.x,b.x)||!axis(a.y,b.y))return false;
    const Point d{b.x-a.x,b.y-a.y};
    b={a.x+d.x*leave,a.y+d.y*leave};
    a={a.x+d.x*enter,a.y+d.y*enter};
    return true;
}
// Original monoline alphabet. Each adjacent pair encodes one point in a 4 by 6 cell.
// Separate strokes use a space. The same clipping rule applies to every glyph.
inline const char* strokes(char c){
    switch(c){
    case '0':return "103041453616050110 0541";
    case '1':return "022026 0646";
    case '2':return "01103041420646";
    case '3':return "003041423344453606 1333";
    case '4':return "300444 3036";
    case '5':return "4000033344453606";
    case '6':return "30100105163645443303";
    case '7':return "004016";
    case '8':return "103041423313020110 1304051636454433";
    case '9':return "16364541301001021343";
    case 'A':return "060110304146 0343";
    case 'B':return "06003041423303 3344453606";
    case 'C':return "4030100105163646";
    case 'D':return "06002041452606";
    case 'E':return "40000646 0333";
    case 'F':return "400006 0333";
    case 'G':return "40301001051636454323";
    case 'H':return "0006 4046 0343";
    case 'I':return "0040 2026 0646";
    case 'J':return "004045361605";
    case 'K':return "0006 400346";
    case 'L':return "000646";
    case 'M':return "0600234046";
    case 'N':return "06004640";
    case 'O':return "103041453616050110";
    case 'P':return "06003041423303";
    case 'Q':return "103041453616050110 2446";
    case 'R':return "06003041423303 2346";
    case 'S':return "40100102133344453606";
    case 'T':return "0040 2026";
    case 'U':return "000516364540";
    case 'V':return "002640";
    case 'W':return "0006234640";
    case 'X':return "0046 4006";
    case 'Y':return "002340 2326";
    case 'Z':return "00400646";
    case '-':return "0343";
    case '+':return "0343 2125";
    case '.':return "2526";
    case '/':return "0640";
    case '%':return "0640 0010110100 3545463635";
    case ':':return "2122 2425";
    default:return "";
    }
}
template<class Line> void lettering(const char* label,double x,double y,double size,Line line){
    const double cell=size/6.;
    const auto count=std::strlen(label);
    if(!count)return;
    x-=(6.*double(count)-2.)*.5*cell;
    for(const char* c=label;*c;c++,x+=size){
        bool drawing=false;Point last;
        for(const char* p=strokes(*c);*p;){
            if(*p==' '){drawing=false;++p;continue;}
            const Point next{x+double(p[0]-'0')*cell,y+(double(p[1]-'0')-3.)*cell};
            if(drawing)line(last.x,last.y,next.x,next.y);
            last=next;drawing=true;p+=2;
        }
    }
}
struct State {
    double heading=0.,tilt=0.,bank=0.,fuel=0.,speed=0.,load=1.,throttle=0.,altitude=0.,climb=0.,aoa=0.;
    double range=0.,bearing=0.;
    Point fp,aim,guide;
    bool full=true,imperial=false,target=false,locked=false,landing=false,gear=false;
    const char* warning=nullptr;
    const char* weapon=nullptr;
    int rail=0;
};
template<class Draw> void draw(const Frame& f,const State& state,Draw output){
    if(!f.visible())return;
    auto line=[&](double x,double y,double u,double v){
        Point a{x,y},b{u,v};
        if(!clip(a,b))return;
        output(f.pixel(a.x,a.y),f.pixel(b.x,b.y));
    };
    auto label=[&](const char* text,double x,double y,double size,double maxWidth){
        const auto count=std::strlen(text);
        if(!count)return;
        size=std::min(std::max(size,5./f.sy),maxWidth/(double(count)-1./3.));
        if(size*f.sy<3.35)return;
        lettering(text,x,y,size,line);
    };
    auto number=[&](const char* format,double value,double x,double y,double size,double width){
        char text[32]={};std::snprintf(text,sizeof(text),format,value);label(text,x,y,size,width);
    };
    const int heading=(int(std::lround(std::remainder(state.heading,360.)))+360)%360;
    const double centre=std::round(state.heading/5.);
    for(int k=-7;k<=7;k++){
        const double x=((centre+k)*5.-state.heading)*2.25;
        if(std::abs(x)<21.)continue;
        line(x,-91.,x,(int(centre)+k)%2?-86.:-81.);
    }
    number("%03.0f",heading,0.,-85.,12.5,35.);
    const double bearing=std::clamp(std::remainder(state.bearing,360.)*2.25,-79.,79.);
    if(state.full){line(bearing-3,-71,bearing,-75);line(bearing,-75,bearing+3,-71);}
    // Do not run a ladder stroke through a flight path marker, a target or the landing diamond.
    auto nearSymbol=[&](Point a,Point b,Point marker,double radius){
        const Point d{b.x-a.x,b.y-a.y};
        const double t=std::clamp(((marker.x-a.x)*d.x+(marker.y-a.y)*d.y)/std::max(.0001,d.x*d.x+d.y*d.y),0.,1.);
        return std::hypot(a.x+t*d.x-marker.x,a.y+t*d.y-marker.y)<radius;
    };
    const double co=std::cos(state.bank),si=std::sin(state.bank);
    const double mark=5.*std::round(state.tilt/5.);
    for(int k=-2;k<=2;k++){
        const double angle=mark+5.*k;
        const double p=(state.tilt-angle)*4.;
        if(std::abs(p)>37.)continue;
        for(double sign:{-1.,1.}){
            const auto bar=[&](double a,double b){
                const Point u{a*sign*co+p*si,p*co-a*sign*si},v{b*sign*co+p*si,p*co-b*sign*si};
                if(nearSymbol(u,v,state.fp,9.) || (state.target && nearSymbol(u,v,state.aim,12.)) ||
                    (state.landing && nearSymbol(u,v,state.guide,8.)))return;
                line(u.x,u.y,v.x,v.y);
            };
            if(angle<0.){bar(10.,15.);bar(18.,23.);}
            else bar(10.,angle==0.?27.:23.);
        }
    }
    const auto fp=state.fp;
    for(int j=0;j<20;j++){
        const double a=j*.314159265359,b=a+.314159265359;
        line(fp.x+4.5*std::cos(a),fp.y+4.5*std::sin(a),fp.x+4.5*std::cos(b),fp.y+4.5*std::sin(b));
    }
    line(fp.x-12,fp.y,fp.x-4.5,fp.y);line(fp.x+4.5,fp.y,fp.x+12,fp.y);
    line(fp.x,fp.y-9.,fp.x,fp.y-4.5);
    if(state.full){
        for(double d:{-1.,1.})for(int j=-8;j<8;j++){
            auto arc=[&](int k){return d*(92.-.275*k*k);};
            line(arc(j),j*7.7,arc(j+1),(j+1)*7.7);
            if(j%2==0)line(arc(j),j*7.7,arc(j)-d*(j%4?2.5:5.),j*7.7);
        }
        number("F%.0f%%",state.fuel,-55.,-44.,10.5,42.);
        number("%.0f",state.speed*(state.imperial?1.943844:3.6),-58.,-5.,13.,45.);
        label(state.imperial?"KTS":"KM/H",-58.,10.,7.5,36.);
        number("%.1fG",state.load,-55.,44.,10.5,42.);
        number("T%.0f%%",state.throttle,55.,-44.,10.5,42.);
        number("%.0f",state.altitude*(state.imperial?3.28084:1.),58.,-5.,13.,47.);
        label(state.imperial?"FT":"M",58.,10.,7.5,32.);
        number("%+.0f",state.climb*(state.imperial?196.85:1.),55.,44.,10.5,44.);
        label(state.imperial?"FT/MIN":"M/S",52.,57.,7.,33.);
        number("AOA %.1f",state.aoa,0.,85.,9.5,84.);
        if(state.gear)label("DN",-58.,63.,8.,22.);
    }
    if(state.target && std::abs(state.aim.x)<94. && std::abs(state.aim.y)<94.){
        const double x=state.aim.x,y=state.aim.y;
        for(double dx:{-1.,1.})for(double dy:{-1.,1.}){
            line(x+dx*8.,y+dy*8.,x+dx*4.,y+dy*8.);
            line(x+dx*8.,y+dy*8.,x+dx*8.,y+dy*4.);
        }

    }
    if(state.landing){
        const auto g=state.guide;
        for(double d:{-1.,1.})for(double e:{-1.,1.})line(g.x+d*6.,g.y,g.x,g.y+e*6.);
    }
    if(state.warning)label(state.warning,0.,-63.,10.,87.);
    if(state.target){
        const char* format=state.imperial?(state.locked?"L %.1f NM":"T %.1f NM"):(state.locked?"L %.1f KM":"T %.1f KM");
        number(format,state.range/(state.imperial?1852.:1000.),0.,state.warning?65.:-61.,9.,76.);
    }
    if(state.weapon && !(state.target && state.warning)){
        char kit[24]={};std::snprintf(kit,sizeof(kit),"%s %d",state.weapon,state.rail+1);
        label(kit,0.,65.,9.,65.);
    }
}
}
