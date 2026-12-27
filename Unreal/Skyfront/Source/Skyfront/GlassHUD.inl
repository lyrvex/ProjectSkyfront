// The glass is fixed to the airframe. Reproject its four corners for each head pose.
const float GlassPen=FMath::Max(1.f,S*.87f);
auto CornerOnScreen=[&](int Horizontal,int Vertical){
    const auto Corner=SkyGlass::Pane::corner(Jet->GlassDeck,Horizontal,Vertical);
    const auto World=Jet->GetActorTransform().TransformPosition({451.+Corner.x,Corner.y,149.+Corner.z});
    const auto Q=Project(World);
    return SkyGlass::Corner{Q.X,Q.Y,Q.Z};
};
const auto Aperture=SkyGlass::Frame::inscribe(CornerOnScreen(-1,1),CornerOnScreen(1,1),
    CornerOnScreen(-1,-1),CornerOnScreen(1,-1),W,H,GlassPen+1.);
if(!Aperture.visible())return;
const auto& Arms=Jet->Arms;
const auto Tint=FLinearColor::FromSRGBColor(Jet->Extra[9]?FColor(255,195,77):FColor(77,255,145))*float(.10*Jet->VisorGain);
const FLinearColor Ink(Tint.R,Tint.G,Tint.B,1.f);
SkyGlass::State Data;
Data.full=Jet->VisorMode==0;
Data.imperial=Jet->Extra[7]!=0;
Data.heading=Heading;
Data.bearing=Delta;
Data.tilt=SkyGlass::pitch(Jet->GetActorForwardVector().Z);
Data.bank=std::atan2(-Jet->GetActorRightVector().Z,Jet->GetActorUpVector().Z);
Data.fuel=50.*(Jet->Systems.Unit[0].Fuel+Jet->Systems.Unit[1].Fuel);
Data.speed=std::hypot(F.Speed,F.Climb);
Data.load=F.Load;
Data.throttle=Jet->Power*100.;
Data.altitude=Altitude;
Data.climb=F.Climb;
Data.aoa=FMath::RadiansToDegrees(F.Incidence);
Data.gear=Jet->Wheels.Extension>.99;
double DriftRate=0.,UnusedVertical=0.;
if(!F.Grounded)Jet->Weather.Drift(1.,Jet->Weather.Seconds,DriftRate,UnusedVertical);
const FVector Velocity(cos(Jet->Heading)*F.Speed,sin(Jet->Heading)*F.Speed+DriftRate,F.Climb);
const FVector LocalVelocity=Jet->GetActorQuat().UnrotateVector(Velocity);
Data.fp=SkyGlass::path(LocalVelocity.X,LocalVelocity.Y,LocalVelocity.Z);
if(!Jet->Battle.transport && Arms.Rockets>0){
    constexpr const char* Codes[]={"120","AGM","BMB","POD","EXT"};
    Data.rail=Jet->SelectedRail;
    Data.weapon=Data.rail<2?"9X":Codes[Jet->Sortie.type(Data.rail)];
}
if(Arms.Active){
    const auto Q=Project(Arms.Target*100.);
    Data.target=Q.Z>0.;
    Data.aim=Aperture.local(Q.X,Q.Y);
    Data.locked=Arms.Lock>=.55;
    Data.range=FVector::Dist(Arms.Target,Jet->GetActorLocation()*.01);
}
auto Guide=SkyfrontSim::Runway::Approach(Jet->East,Jet->North,F.Height,Jet->Heading);
const auto DeckGuide=Jet->Carrier.guidance(Jet->East,Jet->North,F.Height,Jet->Heading);
if(DeckGuide.Visible)Guide=DeckGuide;
Data.landing=Guide.Visible && !F.Grounded && (!Low || DeckGuide.Visible);
Data.guide={std::clamp(Guide.AxisRight,-34.,34.),std::clamp(Guide.Above*2.,-34.,34.)};
Data.warning=Low && !DeckGuide.Visible?"PULL UP":F.Stall?"STALL":
    Jet->Systems.Unit[0].Fire>0 || Jet->Systems.Unit[1].Fire>0?"FIRE":
    Jet->Weather.Exposure>.55?"SURGE":Jet->Weather.Ash>.38?"ASH":Jet->Weather.Ice>.72?"ICE":
    Jet->Carrier.phase==Naval::Deck::Caught?"WIRE":Jet->Carrier.phase==Naval::Deck::Launch?"CAT":
    Jet->Carrier.phase==Naval::Deck::Hold?(Jet->Weather.Closed(Vessel.x,Vessel.y)?"HOLD":"W CAT"):
    Jet->Wheels.Collapsed?"GEAR FAIL":Edge<1800?"TURN BACK":Data.fuel<15.?"FUEL LOW":
    Jet->Damaged?"CHECK SYS":Jet->Landed?"LANDED R":F.Grounded && F.Speed>74 && !Jet->HasFlown?"ROTATE":nullptr;
char MissionText[32]={};
if(!Data.warning && Jet->Battle.enabled && Jet->Battle.mission>=0){
    std::snprintf(MissionText,sizeof(MissionText),"%s %d",Ops::Names[Jet->Battle.mission],int(Jet->Battle.hull));
    Data.warning=MissionText;
}
SkyGlass::draw(Aperture,Data,[&](SkyGlass::Point From,SkyGlass::Point To){
    DrawLine(From.x,From.y,To.x,To.y,Ink,GlassPen);
});
