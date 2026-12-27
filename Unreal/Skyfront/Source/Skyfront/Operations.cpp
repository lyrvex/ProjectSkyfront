#include "SkyJet.h"
#include "Engine/Texture2D.h"
#include "FlightUI.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Serialization/MemoryReader.h"
#include "Camera/CameraComponent.h"
#include "UnrealClient.h"
static FVector Metres(Ops::Point P){return {P.x,P.y,P.z};}
static Ops::Point Coords(FVector P){return {P.X,P.Y,P.Z};}

void ASkyJet::PrepareTraffic()
{
    TArray<uint8> Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*(FPaths::ProjectContentDir()/TEXT("FlightData/Operations.bin")))){
        UE_LOG(LogTemp,Error,TEXT("Missing Operations.bin"));return;
    }
    auto* Basic=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    auto Make=[&](){
        auto* Mesh=NewObject<UProceduralMeshComponent>(this);
        Mesh->SetAbsolute(true,true,true);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetVisibility(false);Mesh->RegisterComponent();
        Traffic.Add(Mesh);return Mesh;
    };
    // Each unit owns its transform independently of the player's camera and damage.
    for(int K=0;K<Ops::Count;K++){
        auto* Missile=NewObject<UStaticMeshComponent>(this);
        Missile->SetAbsolute(true,true,true);
        Missile->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Missile->SetStaticMesh(WeaponParts[0]->GetStaticMesh());
        Missile->SetMaterial(0,WeaponParts[0]->GetMaterial(0));
        Missile->SetVisibility(false);Missile->RegisterComponent();
        Interceptors.Add(Missile);
        auto* Unit=Make();
        if(K==4 || K==5)continue;
        auto Copy=[&](UProceduralMeshComponent* Source){
            for(int N=0;N<Source->GetNumSections();N++){
                int Id=Unit->GetNumSections();
                Unit->SetProcMeshSection(Id,*Source->GetProcMeshSection(N));
                Unit->SetMaterial(Id,Source->GetMaterial(N));
            }
        };
        Copy(Body);
        for(auto* List:{&Stabilators,&Flaps,&Rudders,&Slats,&Ailerons})
            for(auto& Panel:*List)Copy(Panel.Get());
    }
    for(int K=0;K<21;K++)Make(); // gear, three ground objects per field, three drops
    Make();Make(); // player transport and its undercarriage
    FMemoryReader File(Bytes);
    uint32 Groups=0;File<<Groups;
    if(Groups>64)return;
    for(uint32 G=0;G<Groups;G++){
        uint32 Tag=0,Size=0;FLinearColor Shade=FLinearColor::White;
        File<<Tag<<Size<<Shade.R<<Shade.G<<Shade.B;
        if(File.IsError() || Tag>4 || Size>200000 || Size%3 || File.TotalSize()-File.Tell()<Size*24)return;
        TArray<FVector> P,N;TArray<int32> I;
        for(uint32 K=0;K<Size;K++){
            float X,Y,Z,A,B,C;File<<X<<Y<<Z<<A<<B<<C;
            P.Emplace(X,Y,Z);N.Emplace(A,B,C);I.Add(K);
        }
        auto* Mat=UMaterialInstanceDynamic::Create(Basic,this);
        Mat->SetVectorParameterValue(TEXT("Color"),Shade);
        for(int K=0;K<Traffic.Num();K++){
            int Kind=K==30?0:K==31?4:K<9?(K==4 || K==5?0:-1):K<18?4:K<27?((K-18)%3==0?3:1):2;
            if(Kind!=int(Tag))continue;
            auto* Mesh=Traffic[K].Get();int Id=Mesh->GetNumSections();
            Mesh->CreateMeshSection(Id,P,I,N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Mesh->SetMaterial(Id,Mat);
        }
    }
    UE_LOG(LogTemp,Display,TEXT("SKYOPS %d objects"),Traffic.Num());
    for(const auto& A:Ops::Sites)UE_LOG(LogTemp,Display,TEXT("SKYOPS %hs threshold %.0f dir %.0f glide %.0f/148 touch %.0f taxi %.0f/73"),
        A.name,A.threshold().x,A.dir,A.gate().x,A.touch().x,A.exitX);
}
void ASkyJet::DrawRiverTraffic()
{
    if(Traffic.Num()!=32)return;
    if(RiverTraffic.IsEmpty()){
        // Reuse the exported aircraft and gear, leaving island traffic untouched.
        auto DuplicateMesh=[&](int Source){
            auto* Mesh=NewObject<UProceduralMeshComponent>(this);
            Mesh->SetAbsolute(true,true,true);
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Mesh->SetCullDistance(1900000.f);
            Mesh->SetVisibility(false);
            auto* Original=Traffic[Source].Get();
            for(int N=0;N<Original->GetNumSections();N++){
                Mesh->SetProcMeshSection(N,*Original->GetProcMeshSection(N));
                Mesh->SetMaterial(N,Original->GetMaterial(N));
            }
            Mesh->RegisterComponent();
            RiverTraffic.Add(Mesh);
        };
        for(const auto& Unit:Regional.flights){
            DuplicateMesh(Unit.cargo?4:0);
            DuplicateMesh(9);
        }
    }
    for(int K=0;K<RiverOps::AirCount;K++){
        const auto& Unit=Regional.flights[K];
        auto* Hull=RiverTraffic[2*K].Get();
        auto* GearMesh=RiverTraffic[2*K+1].Get();
        Hull->SetVisibility(Unit.visible());
        GearMesh->SetVisibility(Unit.visible() && Unit.gear>.01);
        if(!Unit.visible())continue;
        const double Nose=std::atan2(Unit.v.z,std::hypot(Unit.v.x,Unit.v.y));
        const FRotator Orientation(FMath::Clamp(FMath::RadiansToDegrees(Nose),-10.,15.),FMath::RadiansToDegrees(Unit.yaw),Unit.bank);
        const FVector Centre=Metres(Unit.p)*100.;
        Hull->SetWorldLocationAndRotation(Centre,Orientation);
        GearMesh->SetWorldLocationAndRotation(Centre+Orientation.RotateVector({0.,0.,(1.-Unit.gear)*150.}),Orientation);
    }
}

void ASkyJet::UpdateTraffic(double Dt,APlayerController* PC)
{
    auto& O=Battle;
    O.weather=Weather;
    O.pilot=Coords(GetActorLocation()*.01);
    O.velocity=Coords(GetActorForwardVector()*Flight.Speed);O.velocity.z=Flight.Climb;
    O.ground=Flight.Grounded;
    auto Key=[&](FKey K){return Screen==Flying && PC->WasInputKeyJustPressed(K);};
    if(!Cockpit || Key(Controls[14]) || Key(Controls[15]))RegionMap=false;
    if(Cockpit && Key(EKeys::F8)){RegionMap=!RegionMap;O.map=O.radio=false;}
    if(!Cockpit)O.map=O.radio=false;
    if(Cockpit && Key(Controls[14])){O.map=!O.map;O.radio=false;if(O.map)O.choice=O.mission>=0?O.mission:O.recommend();}
    if(Cockpit && Key(Controls[15])){
        O.radio=!O.radio;O.map=false;RegionMap=false;
        if(O.radio && Regional.com2 && !Regional.eligible(Regional.selected))Regional.selectNext();
    }
    const FKey Numbers[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight};
    if(O.map){
        for(int K=0;K<8;K++)if(Key(Numbers[K]))O.choice=K;
        if(Key(EKeys::Enter)){O.accept(O.choice);WeaponCues|=16;}
    }else if(O.radio && O.enabled){
        if(Key(EKeys::Six)){
            Regional.com2=!Regional.com2;
            if(Regional.com2 && !Regional.eligible(Regional.selected))Regional.selectNext();
        }
        if(Regional.com2){
            if(Key(EKeys::Tab))Regional.selectNext();
            if(Key(EKeys::Y)){
                Regional.pattern=(Regional.pattern+1)%5;
                for(auto& Unit:Regional.flights)if(Unit.side==Sortie.Team && Unit.order!=Ops::Auto)Unit.form=Regional.pattern;
            }
            for(int K=0;K<5;K++)if(Key(Numbers[K])){
                Regional.request(Ops::Order(K+1),Network);
                WeaponCues|=16;
            }
        }else{
            if(Key(EKeys::Tab))O.wing=(O.wing+1)%4;
            if(Key(EKeys::Y))O.formation=(O.formation+1)%5;
            for(int K=0;K<5;K++)if(Key(Numbers[K])){
                O.command(Ops::Order(K+1),Arms.Lock>=.55?O.target:-1);
                WeaponCues|=16;
            }
        }
    }
    if(OpsFrame){
        if(OpsFrame==1){O.accept(0);O.map=true;}
        if(OpsFrame==12){
            O.ground=false;
            for(int K=0;K<1750;K++)O.step(.05);
        }
        if(OpsFrame==58){O.map=false;O.radio=true;O.command(Ops::Cover,-1);}
        if(OpsFrame==91){O.radio=false;SetCockpit(false);}
        if(OpsFrame>=91){
            auto& J=O.jets[4];
            FVector At=Metres(J.p);
            FVector Eye=At+FVector(32,26,10);
            View->SetWorldLocationAndRotation(Eye*100.,(At-Eye).Rotation());
        }
        if(OpsFrame==46 || OpsFrame==81 || OpsFrame==109){
            FString Label=OpsFrame==46?TEXT("OpsMap"):OpsFrame==81?TEXT("OpsRadio"):TEXT("OpsTransport");
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("../../Builds")/Label)+TEXT(".png"),false,false);
        }
        if(++OpsFrame==122)FPlatformMisc::RequestExit(false);
    }
    if(!O.enabled)return;
    if(Traffic.IsEmpty())PrepareTraffic();
    if(Traffic.Num()!=32)return;
    for(int K=0;K<3;++K){
        O.bases[K].sampleApproach(Ops::Sites[K],Weather);
    }
    if(FlareTime>.4 || ChaffTimer>.15) for(auto& R:O.rounds) if(R.id==-2 && (R.p-O.pilot).len()<(ChaffTimer>.15?690.:440.)) R.life=0.;
    while(Dt>0){double StepTime=FMath::Min(.04,Dt);O.step(StepTime);Dt-=StepTime;}
    if(O.hull<=0){Failed=true;HitKind=EHitKind::None;}
    if(O.restock){
        if(O.ground){ResetWeapons();RepairJet();Flares=Sortie.Decoys;}
        for(auto& Tank:Systems.Unit)Tank.Fuel=1.;
        O.restock=false;
    }
    auto Place=[&](int Id,Ops::Point P,bool Visible,FRotator Rot=FRotator::ZeroRotator){
        auto* Mesh=Traffic[Id].Get();Mesh->SetVisibility(Visible);
        if(Visible)Mesh->SetWorldLocationAndRotation(Metres(P)*100.,Rot);
    };
    const bool TransportVisible=O.transport && !Cockpit && !Failed;
    Place(30,O.pilot,TransportVisible,GetActorRotation());
    Place(31,O.pilot+Ops::Point{0,0,(1.-Wheels.Extension)*1.5},TransportVisible && Wheels.Extension>.01,GetActorRotation());
    Body->SetVisibility(!Cockpit && !O.transport);
    for(int I=0;I<Ops::Count;I++){
        auto& J=O.jets[I];
        auto& Missile=O.rounds[I];
        Interceptors[I]->SetVisibility(Missile.life>0);
        if(Missile.life>0)Interceptors[I]->SetWorldLocationAndRotation(Metres(Missile.p)*100.,Metres(Missile.v).Rotation());
        const double Angle=FMath::RadiansToDegrees(J.yaw);
        const FRotator Rot(FMath::Clamp(FMath::RadiansToDegrees(std::atan2(J.v.z,std::hypot(J.v.x,J.v.y))),-10.,15.),Angle,0.);
        Place(I,J.p,J.phase!=Ops::Idle,Rot);
        Place(9+I,J.p+Ops::Point{0,0,(1-J.gear)*1.5},J.phase!=Ops::Idle && J.gear>.01,Rot);
    }
    for(int B=0;B<3;B++){
        for(int K=1;K<4;K++){
            const int Id=Ops::Count+B*4+K;
            auto P=O.pos(Id);P.z=SkyfrontSim::GroundAt(P.x,P.y);
            Place(18+B*3+K-1,P,O.valid(Id));
        }
        Place(27+B,O.loads[B].p,O.loads[B].base>=0);
    }
}

bool ASkyHUD::DrawOperations(const ASkyJet& J){
    using namespace FlightUI;
    const auto& O=J.Battle;
    FDisplay D(Canvas);
    const float X=D.W*.5f-498,Y=D.H*.5f-284;
    const FLinearColor Aqua(.14,.86,.73),Dim(.36,.51,.58),Panel(.008,.023,.032,.962);
    auto Txt=[&](FString T,float A,float B,float Size,FLinearColor C){
        D.Label(T,X+A,Y+B,Size,C,false,TEXT("Medium"),true);
    };
    if(J.RegionMap && J.Theater){
        D.Fill(X,Y,996,568,Panel);
        Canvas->K2_DrawTexture(J.Theater,FVector2D((X+22)*D.S,(Y+22)*D.S),FVector2D(524*D.S,524*D.S),
            FVector2D(0,0),FVector2D(1,1),FLinearColor::White);
        const bool Forecast=J.WX && J.Extra[11];
        if(Forecast && J.RadarOverlay && J.RadarMode==J.Weather.Mode)
            Canvas->K2_DrawTexture(J.RadarOverlay,FVector2D((X+22)*D.S,(Y+22)*D.S),FVector2D(524*D.S,524*D.S),
                FVector2D(0,0),FVector2D(1,1),FLinearColor::White,BLEND_Translucent);
        auto PlotArea=[&](double A,double B){return FVector2D(X+284+B*.00655,Y+284+(1200.-A)*.00655);};
        auto Marker=[&](double A,double B,double R,FLinearColor C){
            const auto P=PlotArea(A,B);D.Ring(P.X,P.Y,R,C,1.8);
        };
        Txt(TEXT("F8     /     TAL UND KÜSTE"),572,43,20,Paper);
        if(Forecast){
            const auto& Air=J.Weather;
            if(Air.Mode==5 || Air.Mode==6){
                const auto Centre=PlotArea(Air.CentreX(),Air.CentreY());
                D.Ring(Centre.X,Centre.Y,Air.Mode==5?9.:7.,Paper,1.3);
                D.Label(Air.Mode==5?TEXT("EYE"):TEXT("ROT"),Centre.X+10,Centre.Y-9,11,Paper);
            }
            if(Air.Mode==10){
                const auto Vent=PlotArea(Air.VentX,Air.VentY);
                D.Label(TEXT("ASH"),Vent.X-26,Vent.Y-6,12,Paper);
            }
            const double Levels[]={.32,.56,.78,.95};
            for(int K=0;K<4;K++){
                const auto Shade=SkyfrontSim::WX::swatch(Levels[K]);
                D.Fill(X+896+K*17,Y+39,15,7,FLinearColor::FromSRGBColor(FColor(Shade.r,Shade.g,Shade.b)));
            }
            Txt(TEXT("WX"),861,43,13,Aqua);
        }
        Txt(TEXT("PLATZ              BAHN    FUEL    AMMO    JETS"),572,86,14,Dim);
        for(int I=0;I<6;I++){
            const auto& Site=RiverOps::Ports[I];
            const auto& S=J.Network.stock[I];
            const auto Tint=S.owner!=J.Sortie.Team?Signal:Aqua;
            const bool Closed=RiverOps::stripClosed(I,J.Weather) || S.runway<72;
            Marker(Site.x,Site.y,6.,Tint);
            const auto P=PlotArea(Site.x,Site.y);
            D.Label(FString::Printf(TEXT("%hs"),Site.name),P.X+9,P.Y,12,Tint);
            const int Row=122+I*43;
            Txt(FString::Printf(TEXT("%hs"),Site.name),572,Row,15,Tint);
            Txt(Closed?TEXT("HOLD"):FString::Printf(TEXT("%d %%"),S.runway),695,Row,14,Closed?Gold:Paper);
            Txt(FString::FromInt(S.fuel),770,Row,15,Paper);
            Txt(FString::FromInt(S.ammo),846,Row,15,Paper);
            Txt(FString::FromInt(S.planes),926,Row,15,Paper);
            const int FlightId=J.Regional.slot[I];
            if(O.enabled && FlightId>=0){
                const auto& Slot=J.Regional.flights[FlightId];
                Txt(FString::Printf(TEXT("%s  %hs"),Slot.cargo?TEXT("ATLAS"):TEXT("JET"),RiverOps::legName(Slot.leg)),572,Row+16,11,Dim);
            }else if(O.enabled && !Closed && J.Regional.approach[I].unsafe)Txt(TEXT("ANFLUG GESPERRT"),572,Row+16,11,Gold);
            if(S.serviceTime()>6.)Txt(FString::Printf(TEXT("Service %.0f s"),S.serviceTime()),776,Row+16,11,Gold);
            const auto& Truck=J.Network.trucks[I];
            if(Truck.alive)Marker(J.Network.lane(I),Truck.y,2.4,Truck.halt?Gold:Tint);
        }
        if(O.enabled){
            for(const auto& Unit:J.Regional.flights)if(Unit.airborne()){
                const auto P=PlotArea(Unit.p.x,Unit.p.y);
                const auto C=Unit.side==J.Sortie.Team?Aqua:Signal;
                D.Ring(P.X,P.Y,Unit.cargo?4.:2.6,C,1.4);
                D.Stroke(P.X,P.Y,P.X+sin(Unit.yaw)*10.,P.Y-cos(Unit.yaw)*10.,C,1.35);
            }
            Txt(FString::Printf(TEXT("Luftverkehr  %d     Fracht  %d     Umleitungen  %d"),
                J.Regional.active(),J.Regional.deliveries,J.Regional.diversions),572,427,14,Mist);
        }
        if(J.Sortie.Scenario==2 || J.ShowRoutes)for(int K=0;K<RiverOps::SummitCount;K++){
            const auto& Summit=RiverOps::Summits[K];
            const auto P=PlotArea(Summit.x,Summit.y);
            const auto Shade=Summit.side==J.Sortie.Team?Aqua:Signal;
            const bool Full=J.Network.summitRadar[K];
            if(J.Network.summitSam[K]){
                const double Reach=Full?68.775:11.79;
                const auto Tint=FLinearColor(Shade.R,Shade.G,Shade.B,.38);
                // Only draw arcs inside the map, never over the adjacent status panel.
                auto Last=P+FVector2D(Reach,0.);
                for(int Step=1;Step<=120;Step++){
                    const double Angle=Step*PI/60.;
                    const auto Next=P+FVector2D(std::cos(Angle),std::sin(Angle))*Reach;
                    auto Within=[&](FVector2D V){return V.X>X+22 && V.X<X+546 && V.Y>Y+22 && V.Y<Y+546;};
                    if(Within(Last) && Within(Next))D.Stroke(Last.X,Last.Y,Next.X,Next.Y,Tint,1.);
                    Last=Next;
                }
            }
            D.Ring(P.X,P.Y,4.,Full?Shade:Dim,1.3);
            D.Label(Full?TEXT("EWR"):TEXT("OFF"),P.X+6,P.Y,11,Full?Shade:Dim);
        }
        for(const auto& Field:Ops::Sites)Marker(Field.x,0.,5.,Field.side?Signal:Aqua);
        for(int I=0;I<3;I++){
            const bool Open=J.Network.intact[I];
            Marker(RiverOps::Crossing(I),RiverOps::SpanCentre(I),4.,Open?Paper:Signal);
            Txt(FString::Printf(TEXT("B%d   %s"),I+1,Open?TEXT("OFFEN"):TEXT("DEFEKT")),572+I*133,398,14,Open?Paper:Signal);
        }
        const auto Vessel=J.Carrier.ship();
        Marker(Vessel.x,Vessel.y,6.,Aqua);
        const auto Dock=PlotArea(Vessel.x,Vessel.y);
        D.Label(TEXT("RESOLUTE"),Dock.X+9,Dock.Y,12,Aqua);
        Txt(FString::Printf(TEXT("Deck   %03d°    Anflug   %03d°"),(360+FMath::RoundToInt(FMath::RadiansToDegrees(Vessel.yaw)))%360,
            (369+FMath::RoundToInt(FMath::RadiansToDegrees(Vessel.yaw)))%360),572,485,14,Paper);
        Marker(J.East,J.North,9.,Gold);
        int Held=0;
        for(auto& Depot:J.Network.stock)Held+=Depot.owner==J.Sortie.Team;
        Txt(FString::Printf(TEXT("Lieferungen  %d    /    %d von 6    %s"),J.Network.shipments,Held,
            J.Sortie.Scenario==2?(Held==6?TEXT("SIEG"):Held==0?TEXT("VERLOREN"):TEXT("EROBERUNG")):TEXT("")),572,455,16,Aqua);
        Txt(TEXT("M    Einsätze       V    Funk       F9    Routen"),572,519,14,Dim);
        return true;
    }
    if(O.map){
        D.Fill(X,Y,996,568,Panel);
        D.Fill(X,Y,996,3,Aqua);
        Txt(TEXT("SKYFRONT    /    EINSATZKARTE"),25,34,21,Paper);
        Txt(O.enabled?TEXT("LIVE"):TEXT("TRAINING"),525,34,14,Aqua);
        D.Stroke(X+640,Y+25,X+640,Y+533,Dim);
        for(int I=0;I<3;I++){
            const int B=I==0?1:I==1?0:2;
            auto& A=O.bases[B];
            float U=23+I*204;
            Txt(FString::Printf(TEXT("%hs   %s"),Ops::Sites[B].name,A.open()?TEXT("OPEN"):TEXT("HOLD")),U,83,16,B==2?Signal:A.open()?Aqua:Gold);
            Txt(FString::Printf(TEXT("RWY %3.0f%%     JET %d"),A.health,A.planes),U,108,14,Paper);
            Txt(FString::Printf(TEXT("F %.0f   A %d   REP %.0f"),A.fuel,A.ammo,A.parts),U,130,13,Mist);
        }
        // Rotate the central chart crop to match east-right plotting.
        if(J.Theater){
            const double U=90./(.061*80000.),V=296./(.043*80000.);
            Canvas->K2_DrawTexture(J.Theater,FVector2D((X+229)*D.S,(Y-51)*D.S),FVector2D(180*D.S,592*D.S),
                FVector2D(.5-U,.5-V),FVector2D(U*2,V*2),FLinearColor::White,BLEND_Translucent,90.f,FVector2D(.5,.5));
        }
        auto Plot=[&](Ops::Point P){return FVector2D(X+319+FMath::Clamp((P.x-1200)*.043,-287.,287.),Y+245+FMath::Clamp(P.y*.061,-80.,80.));};
        for(int K=-4;K<=4;K++)D.Stroke(X+319+K*68,Y+157,X+319+K*68,Y+337,Alpha(Dim,.16));
        for(auto& A:Ops::Sites){
            auto P=Plot(A.threshold());
            D.Stroke(P.X,P.Y,P.X+A.dir*A.half*.086,P.Y,A.side?Signal:Aqua,4);
        }
        for(int I=0;I<Ops::Count;I++){
            auto& A=O.jets[I];
            const auto C=A.side?Signal:Aqua;
            if(A.phase!=Ops::Idle){
                auto P=Plot(A.p),Q=Plot(A.goal);
                D.Stroke(P.X,P.Y,Q.X,Q.Y,Alpha(C,.49));
                D.Ring(P.X,P.Y,5,C,2);
            }
            float U=24+(I%3)*204,V=366+(I/3)*53;
            Txt(FString::Printf(TEXT("%hs   %hs"),Ops::Calls[I],Ops::Names[A.job]),U,V,15,C);
            Txt(FString::Printf(TEXT("%hs    %.0f%%"),Ops::Stages[A.phase],A.fuel),U,V+20,13,Mist);
        }
        auto P=Plot(O.pilot);D.Ring(P.X,P.Y,8,Paper,2);
        P=Plot(O.objective(Ops::Task(O.choice),0));D.Ring(P.X,P.Y,12,Gold,2);
        Txt(TEXT("WEISS   DU       GOLD   AUFTRAG       LINIE   KURS"),23,534,13,Mist);
        Txt(TEXT("AUFTRAG WÄHLEN"),669,38,19,Paper);
        Txt(FString::Printf(TEXT("Empfehlung    %hs"),Ops::Names[O.recommend()]),669,60,13,Aqua);
        const TCHAR* Jobs[]={TEXT("Sektor sichern"),TEXT("Konvoi stoppen"),TEXT("Bahn sperren"),TEXT("Radar ausschalten"),
            TEXT("Lieferung West"),TEXT("Fracht abwerfen"),TEXT("Tanker treffen"),TEXT("Kurzlandung West")};
        for(int I=0;I<8;I++){
            const float V=90+I*45;
            if(O.choice==I)D.Fill(X+660,Y+V-18,316,37,Alpha(Aqua,.14));
            Txt(FString::Printf(TEXT("%d   %hs"),I+1,Ops::Names[I]),672,V,15,O.choice==I?Aqua:Dim);
            Txt(Jobs[I],776,V,15,Paper);
        }
        Txt(O.hot(O.objective(Ops::Task(O.choice),0),0)?TEXT("HOT   /   SEAD empfohlen"):TEXT("COLD   /   Sektor frei"),670,458,16,Gold);
        Txt(TEXT("ENTER   Annehmen      M   Schließen"),670,505,15,Paper);
        Txt(O.notice>0?UTF8_TO_TCHAR(O.reply):TEXT("V   Funk     T   Ziel wählen"),670,535,13,Aqua);
        return true;
    }
    if(!O.enabled && !O.radio)return false;
    if(O.radio && O.enabled && J.Regional.com2){
        const auto& R=J.Regional;
        D.Fill(X+612,Y+50,383,312,Panel);
        const int Id=R.selected;
        const bool Valid=Id>=0 && Id<RiverOps::PortCount && R.flights[Id].side==J.Sortie.Team && R.flights[Id].visible();
        Txt(FString::Printf(TEXT("COM 2    /    TAL      %hs"),RiverOps::RiverFlights::call(Valid?Id:-1)),630,76,18,Aqua);
        if(Valid){
            const auto& Unit=R.flights[Id];
            const double Range=Ops::dist(O.pilot,Unit.p);
            Txt(FString::Printf(TEXT("%.1f km   F %.0f%%   A %d   ETA %.0fs"),Range*.001,100.*Unit.fuel/65.,Unit.ammo,Range/Unit.speed()),630,104,15,Mist);
            const TCHAR* Orders[]={TEXT("FREI"),TEXT("FORMATION"),TEXT("DECKUNG"),TEXT("ANGRIFF")};
            Txt(FString::Printf(TEXT("%hs   /   %s   /   %.0f%%"),RiverOps::legName(Unit.leg),Unit.evasion>0.?TEXT("AUSWEICHEN"):Orders[int(Unit.order)],Unit.hp),630,129,14,Aqua);
        }else Txt(TEXT("TAB sucht Piloten im Flug"),630,105,15,Mist);
        Txt(FString::Printf(TEXT("1   Aufschließen   /   %hs"),Ops::Patterns[R.pattern]),630,162,16,Paper);
        Txt(TEXT("2   Deckung        3   Luftziel"),630,191,16,Paper);
        Txt(TEXT("4   Rückkehr       5   Freigabe"),630,220,16,Paper);
        Txt(TEXT("6   Inseln     TAB   Pilot     Y   Formation"),630,255,14,Dim);
        Txt(R.time<R.contactUntil && R.track(R.contact,J.Sortie.Team)?FString::Printf(TEXT("Ziel %d   /   %.0f s"),R.contact,R.contactUntil-R.time):FString(TEXT("Kein übergebenes Luftziel")),630,283,14,Mist);
        Txt(UTF8_TO_TCHAR(R.message),630,329,15,Gold);
    }else if(O.radio){
        D.Fill(X+650,Y+50,345,258,Panel);
        auto& A=O.jets[O.wing];double R=dist(O.pilot,A.p);
        Txt(FString::Printf(TEXT("COM 1    /    %hs      %hs"),Ops::Calls[O.wing],Ops::Stages[A.phase]),668,77,18,Aqua);
        Txt(FString::Printf(TEXT("%.1f km   F %.0f%%    A %d    ETA %.0fs"),R*.001,A.fuel,A.ammo,R/A.type().speed),668,107,15,Mist);
        Txt(FString::Printf(TEXT("1   Aufschließen    /    %hs"),Ops::Patterns[O.formation]),668,146,16,Paper);
        Txt(TEXT("2   Deckung          3   Angriff"),668,180,16,Paper);
        Txt(TEXT("4   Rückkehr         5   Freigabe"),668,214,16,Paper);
        Txt(TEXT("TAB   Pilot    Y   Formation    6   Tal"),668,254,14,Dim);
        if(J.Extra[10])Txt(O.enabled?UTF8_TO_TCHAR(O.reply):TEXT("Zuerst mit M Einsatz starten"),668,284,15,Gold);
    }
    if(O.enabled){
        FString Task=FString::Printf(TEXT("OPS    %d    /    %.0f%%"),O.score,O.hull);
        if(O.mission>=0){
            auto Goal=O.mission==Ops::Tanker?O.jets[5].p:O.objective(Ops::Task(O.mission),0);
            auto P=Project(Metres(Goal)*100.);
            if(FParse::Param(FCommandLine::Get(),TEXT("LegacyVisor")) && P.Z>0 && P.Y/D.S<D.H*.46 && !O.radio && J.VisorMode!=2)
                D.Ring(P.X/D.S,P.Y/D.S,13,Gold,1.4);
            auto Delta=Goal-O.pilot;
            int Brg=(360+FMath::RoundToInt(FMath::RadiansToDegrees(std::atan2(-Delta.y,Delta.x))))%360;
            Task=FString::Printf(TEXT("%hs    %03d°    %.1f KM    /    %.0f%%"),Ops::Names[O.mission],Brg,Delta.len()*.001,O.hull);
        }
        if(FParse::Param(FCommandLine::Get(),TEXT("LegacyVisor")) && J.VisorMode!=2 && J.LookPitch>=-9.)D.Label(Task,D.W*.5,D.H*.117,15,Aqua,true,TEXT("Bold"),true);
        if(J.Extra[10] && FParse::Param(FCommandLine::Get(),TEXT("LegacyVisor")) && O.notice>0 && !O.radio)D.Label(UTF8_TO_TCHAR(O.reply),D.W*.5,D.H*.157,15,Gold,true,TEXT("Bold"),true);
    }
    return false;
}
