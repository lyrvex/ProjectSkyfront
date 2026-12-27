// Coordinates are eye-local centimetres on the imported F-16 front pane.
// Inscribe the symbology in its clear aperture. Do not pan it with the head.
if(Jet->FreeLook || FMath::Abs(Jet->LookYaw)>.2 || FMath::Abs(Jet->LookPitch)>.2) return;
const auto& Arms=Jet->Arms;
const auto Tint=FLinearColor::FromSRGBColor(Jet->Extra[9]?FColor(255,195,77):FColor(77,255,145))*float(.10*Jet->VisorGain);
const FLinearColor Ink(Tint.R,Tint.G,Tint.B,1.f);
auto Pane=[&](double X,double Y){
    return Project(Jet->GetActorTransform().TransformPosition({531.+Y*.1035,X,155.6+Y}));
};
const auto L=Pane(-9.45,0),R=Pane(9.45,0),TopEdge=Pane(0,8.85),Foot=Pane(0,-8.85);
if(L.Z<=0 || R.X-L.X<112 || Foot.Y-TopEdge.Y<100) return;
const double CX0=(L.X+R.X)*.5,CY0=(Foot.Y+TopEdge.Y)*.5;
const double SX=(R.X-L.X)/200.,SY=(Foot.Y-TopEdge.Y)/200.;
auto Line=[&](double X,double Y,double U,double V){
    // Parametric clip, including partially visible pitch lines.
    double Enter=0,Leave=1;
    auto AxisClip=[&](double A,double B){
        if(FMath::Abs(A-B)<1e-8) return FMath::Abs(A)<=98.;
        double P=(-98.-A)/(B-A),Q=(98.-A)/(B-A);
        Enter=FMath::Max(Enter,FMath::Min(P,Q)); Leave=FMath::Min(Leave,FMath::Max(P,Q));
        return Enter<=Leave;
    };
    if(!AxisClip(X,U) || !AxisClip(Y,V)) return;
    DrawLine(CX0+SX*(X+(U-X)*Enter),CY0+SY*(Y+(V-Y)*Enter),
             CX0+SX*(X+(U-X)*Leave),CY0+SY*(Y+(V-Y)*Leave),Ink,FMath::Max(1.f,S*.93f));
};
auto Txt=[&](FString T,double X,double Y,double Size=12.){
    const float Pixels=FMath::Max(8.,FMath::Min(SX,SY)*Size);
    if(FMath::Abs(X)*SX+Pixels*.47*T.Len()>SX*98 || FMath::Abs(Y)*SY+Pixels>SY*99) return;
    UI.Label(T,(CX0+X*SX)/S,(CY0+Y*SY)/S,Pixels/S,Ink,true,TEXT("Medium"));
};
for(int J=-7;J<=7;J++){
    double X=J*10.-FMath::Fmod(Heading,5.)*2.;
    if(FMath::Abs(X)>18) Line(X,-91,X,J%3?-86:-81);
}
Txt(FString::Printf(TEXT("%03d"),Wrap(FMath::RoundToInt(Heading))),0,-84,15);
const double Tilt=FMath::DegreesToRadians(FMath::Asin(FMath::Clamp(Jet->GetActorForwardVector().Z,-1.,1.)));
const double BankRad=FMath::DegreesToRadians(Jet->Bank);
for(int J=-2;J<=2;J++){
    const double P=(Tilt-5.*(J+FMath::RoundToInt(Tilt/5)))*4.;
    for(double D:{-1.,1.}){
        auto Mark=[&](double X){return FVector2D(X*cos(BankRad)+P*sin(BankRad),P*cos(BankRad)-X*sin(BankRad));};
        const auto A=Mark(D*11),B=Mark(D*24);
        Line(A.X,A.Y,B.X,B.Y);
    }
}
const double Path=atan2(F.Climb,FMath::Max(1.,F.Speed));
const double FP=FMath::Clamp((Tilt-FMath::RadiansToDegrees(Path))*4.,-60.,60.);
for(int J=0;J<18;J++) Line(5*cos(J*PI/9.),FP+5*sin(J*PI/9.),5*cos((J+1)*PI/9.),FP+5*sin((J+1)*PI/9.));
Line(-13,FP,-5,FP);Line(5,FP,13,FP);Line(0,FP-10,0,FP-5);
if(!Jet->VisorMode){
    for(double D:{-1.,1.}) for(int J=-8;J<8;J++){
        auto X=[&](int K){return D*(89.-.29*K*K);};
        Line(X(J),J*8,X(J+1),(J+1)*8);
        if(J%4==0) Line(X(J),J*8,X(J)-D*5,J*8);
    }
    Txt(FString::Printf(TEXT("F%.0f"),50.*(Jet->Systems.Unit[0].Fuel+Jet->Systems.Unit[1].Fuel)),-51,-43);
    Txt(FString::Printf(TEXT("%.0f"),std::hypot(F.Speed,F.Climb)*(Jet->Extra[7]?1.943844:3.6)),-55,0,15);
    Txt(FString::Printf(TEXT("%.1fG"),F.Load),-50,43);
    Txt(FString::Printf(TEXT("T%.0f"),Jet->Power*100.),51,-43);
    Txt(FString::Printf(TEXT("%.0f"),Altitude*(Jet->Extra[7]?3.28084:1.)),54,0,14);
    Txt(FString::Printf(TEXT("%+.0f"),F.Climb*(Jet->Extra[7]?196.85:1.)),50,43);
    Txt(FString::Printf(TEXT("AOA %.1f"),FMath::RadiansToDegrees(F.Incidence)),0,84);
}
if(!Jet->Battle.transport && Arms.Rockets>0){
    const TCHAR* Codes[]={TEXT("120"),TEXT("AGM"),TEXT("BMB"),TEXT("POD"),TEXT("EXT")};
    const int Rail=Jet->SelectedRail;
    Txt(FString::Printf(TEXT("%s %d"),Rail<2?TEXT("9X"):Codes[Jet->Sortie.type(Rail)],Rail+1),0,65);
}
if(Arms.Active){
    const auto Q=Project(Arms.Target*100.);
    const double X=(Q.X-CX0)/SX,Y=(Q.Y-CY0)/SY;
    if(Q.Z>0 && FMath::Abs(X)<84 && FMath::Abs(Y)<72){
        for(double D:{-1.,1.}) for(double E:{-1.,1.}){
            Line(X+D*10,Y+E*10,X+D*5,Y+E*10);
            Line(X+D*10,Y+E*10,X+D*10,Y+E*5);
        }
        Txt(FString::Printf(TEXT("%s %.1f"),Arms.Lock>=.55?TEXT("L"):TEXT("T"),
            FVector::Dist(Arms.Target,Jet->GetActorLocation()*.01)*.001),X,Y+20);
    }
}
auto Guide=SkyfrontSim::Runway::Approach(Jet->East,Jet->North,F.Height,Jet->Heading);
const auto DeckGuide=Jet->Carrier.guidance(Jet->East,Jet->North,F.Height,Jet->Heading);
if(DeckGuide.Visible)Guide=DeckGuide;
if(Guide.Visible && !F.Grounded && (!Low || DeckGuide.Visible)){
    const double X=std::clamp(Guide.AxisRight,-34.,34.),Y=std::clamp(Guide.Above*2.,-34.,34.);
    for(double D:{-1.,1.})for(double E:{-1.,1.})Line(X+D*6,Y,X,Y+E*6);
}
const TCHAR* Msg=Jet->Weather.Exposure>.55?TEXT("SURGE"):Jet->Weather.Ash>.38?TEXT("ASH"):Jet->Weather.Ice>.72?TEXT("ICE"):Jet->Carrier.phase==Naval::Deck::Caught?TEXT("WIRE"):
    Jet->Carrier.phase==Naval::Deck::Launch?TEXT("CAT"):
    Jet->Carrier.phase==Naval::Deck::Hold?(Jet->Weather.Closed(Vessel.x,Vessel.y)?TEXT("HOLD"):TEXT("W  CAT")):Low?TEXT("PULL UP"):F.Stall?TEXT("STALL"):Jet->Wheels.Collapsed?TEXT("GEAR FAIL"):
    Jet->Systems.Unit[0].Fire>0 || Jet->Systems.Unit[1].Fire>0?TEXT("FIRE"):Edge<1800?TEXT("TURN BACK"):
    Jet->Damaged?TEXT("CHECK SYS"):F.Grounded && F.Speed>74 && !Jet->HasFlown?TEXT("ROTATE"):nullptr;
if(Msg) Txt(Msg,0,-62);
else if(Jet->Battle.enabled && Jet->Battle.mission>=0)
    Txt(FString::Printf(TEXT("%hs %d"),Ops::Names[Jet->Battle.mission],int(Jet->Battle.hull)),0,-62);
