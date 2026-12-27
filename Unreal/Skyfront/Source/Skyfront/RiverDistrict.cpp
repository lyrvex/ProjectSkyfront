#include "SkyJet.h"
#include "DrawDebugHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Serialization/MemoryReader.h"

const TCHAR* ASkyJet::BaseBlock(int Id) const
{
    if(Id<0 || Id>8)return TEXT("GESPERRT");
    if(Id<2)return Weather.Closed(Ops::Sites[Id].x,0.)?TEXT("WETTER"):nullptr;
    if(RiverModels.Num()!=40)return TEXT("LÄDT");
    if(Id==8){
        const auto Vessel=Carrier.ship();
        if(Weather.Closed(Vessel.x,Vessel.y))return TEXT("WETTER");
        return Carrier.supply.launch(Sortie.Fuel,Sortie.Count())?nullptr:TEXT("VORRAT");
    }
    const int Port=Id-2;
    const auto& Depot=Network.stock[Port];
    if(Depot.owner!=Sortie.Team)return TEXT("GEGNER");
    if(Depot.runway<72)return TEXT("BAHN");
    if(!Depot.launch(Sortie.Fuel,Sortie.Count()))return TEXT("VORRAT");
    return RiverOps::launchAllowed(Port,Sortie.Team,Network,Weather)?nullptr:TEXT("WETTER");
}

bool ASkyJet::DeploymentReady() const
{
    return Sortie.Valid() && !BaseBlock(Sortie.Base);
}

void ASkyJet::PrepareNetwork()
{
    TArray<uint8> Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*(FPaths::ProjectContentDir()/TEXT("FlightData/Theater.bin")))){
        UE_LOG(LogTemp,Error,TEXT("Missing Theater.bin"));return;
    }
    auto* Basic=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    FMemoryReader File(Bytes);
    uint32 Groups=0;File<<Groups;
    if(!Basic || Groups>256)return;
    struct FModuleSection {
        TArray<FVector> P,N;
        TArray<int32> I;
        UMaterialInstanceDynamic* Mat=nullptr;
    };
    constexpr int ModuleCount=31;
    TArray<FModuleSection> Library[ModuleCount];
    for(uint32 G=0;G<Groups;G++){
        uint32 Tag=0,Size=0;FLinearColor Shade=FLinearColor::White;
        File<<Tag<<Size<<Shade.R<<Shade.G<<Shade.B;
        if(File.IsError() || Tag>=ModuleCount || !Size || Size>200000 || Size%3 || File.TotalSize()-File.Tell()<Size*24)return;
        auto& Section=Library[Tag].AddDefaulted_GetRef();
        Section.P.Reserve(Size);Section.N.Reserve(Size);Section.I.Reserve(Size);
        for(uint32 K=0;K<Size;K++){
            float X,Y,Z,A,B,C;File<<X<<Y<<Z<<A<<B<<C;
            Section.P.Emplace(X,Y,Z);Section.N.Emplace(A,B,C);Section.I.Add(K);
        }
        Section.Mat=UMaterialInstanceDynamic::Create(Basic,this);
        Section.Mat->SetVectorParameterValue(TEXT("Color"),Shade);
    }
    for(auto& List:Library)if(List.IsEmpty())return;
    // 0..5 tanks, 6..11 factories, 12..17 radar, 18..23 trucks, 24..26 bridges, 27 ship.
    RiverModels.SetNum(40);
    auto PlaceModule=[&](int Type,FVector Pos,double Yaw,int Id=-1,double ScaleX=1.){
        auto* Mesh=NewObject<UProceduralMeshComponent>(this);
        Mesh->SetAbsolute(true,true,true);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetWorldLocationAndRotation(Pos*100.,FRotator(0,Yaw,0));
        Mesh->SetWorldScale3D({ScaleX,1.,1.});
        Mesh->SetCullDistance(Type==7?550000.f:Type>=4 && Type<8?1550000.f:4200000.f);
        Mesh->SetCastShadow(Type>=3);
        for(auto& Section:Library[Type]){
            const int Index=Mesh->GetNumSections();
            Mesh->CreateMeshSection(Index,Section.P,Section.I,Section.N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
            Mesh->SetMaterial(Index,Section.Mat);
        }
        Mesh->RegisterComponent();
        if(Type>=10 && Type<=13){Stores.Add(Mesh);Mesh->SetVisibility(false);}
        else if(Id>=0)RiverModels[Id]=Mesh;
        return Mesh;
    };
    auto Support=[&](int Type,int Id,double Yaw,bool Turn=false){
        const auto Part=RiverOps::facility(Id);
        const double Z=Id>=163?RiverOps::Summits[(Id-163)/3].z:0.;
        auto* Item=PlaceModule(Type,{Part.x,Part.y,Z},Yaw);
        Installations.Add(Item);
        InstallationId.Add(Id);
        Rotating.Add(Turn);
        if(Turn){Remnants.Add(nullptr);return;}
        RegisterObstacle({Part.x,Part.y,Part.z},{Part.rx,Part.ry,Part.rz},EHitKind::Building,Id);
        auto* Ruins=PlaceModule(30,{Part.x,Part.y,Z},Yaw);
        Ruins->SetVisibility(false);
        Remnants.Add(Ruins);
    };
    for(int Type=10;Type<14;Type++)for(int Slot=0;Slot<4;Slot++)PlaceModule(Type,{0.,0.,0.},0.);
    auto Road=[&](double X,double Y,double Length,bool Vertical){
        const int Segments=FMath::CeilToInt(Length/2000.);
        for(int I=0;I<Segments;I++){
            const double D=(I+.5)*Length/Segments;
            PlaceModule(2,{X+(Vertical?0.:D),Y+(Vertical?D:0.),Vertical?.004:0.},Vertical?90.:0.,-1,Length/(Segments*1200.));
        }
    };
    for(int I=0;I<6;I++){
        auto& BaseSite=RiverOps::Ports[I];
        const double X=BaseSite.x,Y=BaseSite.y;
        PlaceModule(BaseSite.shortField?1:0,{X,Y,0},0.);
        const bool ForwardBase=BaseSite.shortField;
        PlaceModule(ForwardBase?23:4,{X-340,Y+355,0},0.,I);
        PlaceModule(ForwardBase?29:5,{X+340,Y+355,0},0.,6+I);
        PlaceModule(ForwardBase?28:6,{X+105,Y+360,0},0.,12+I);
        if(ForwardBase)Support(27,100+5*I,0.);
        for(int J=ForwardBase?1:0;J<3;J++){
            const int Id=100+I*5+J;
            const auto Part=RiverOps::facility(Id);
            RegisterObstacle({Part.x,Part.y,Part.z},{Part.rx,Part.ry,Part.rz},EHitKind::Building,Id);
        }
        const int Auxiliary=133+5*I;
        Support(ForwardBase?22:17,Auxiliary,0.);
        Support(18,Auxiliary+1,0.);
        Support(19,Auxiliary+2,0.);
        Support(16,Auxiliary+3,45.);
        Support(24,Auxiliary+4,135.);
        if(!ForwardBase)for(int Bay=0;Bay<4;Bay++)for(double Side:{-1.,1.}){
            const bool Open=Bay==0 || Bay==3;
            const double U=X+Side*(Bay+.5)*84.,V=Y+208.,Width=Open?28.:17.5,Depth=Open?22.:20.;
            PlaceModule(Open?21:20,{U,V,0},0.);
            // Leave a clear entrance instead of filling the interior with a collision box.
            RegisterObstacle({U,V+Depth,5.},{Width,.65,5.},EHitKind::Hangar);
            for(double Edge:{-1.,1.}){
                RegisterObstacle({U+Edge*(Open?25.:19.),V,Open?6.:4.},
                    {Open?3.5:6.,Depth,Open?6.:4.},EHitKind::Hangar);
            }
            RegisterObstacle({U,V,Open?14.:11.},{Width,Depth,Open?2.45:2.7},EHitKind::Hangar);
        }
        for(int Slot=0;Slot<3;Slot++){
            auto Unit=Network.vehicle(I,Slot);
            PlaceModule(Slot==0?14:Slot==1?15:7,{Unit.x,Unit.y,.03},Unit.yaw,Slot==0?18+I:28+(Slot-1)*6+I);
        }
    }
    for(int K=0;K<RiverOps::SummitCount;K++){
        const int Id=163+K*3;
        const auto& Summit=RiverOps::Summits[K];
        Support(25,Id,0.);
        Support(26,Id,0.,true);
        Support(16,Id+1,4.);
        Support(24,Id+2,-32.);
        for(double Sign:{-1.,1.})
            RegisterObstacle({Summit.x+Sign*20.,Summit.y,Summit.z+3.8},{6.,8.,3.8},EHitKind::Building,Id);
    }
    UE_LOG(LogTemp,Display,TEXT("SKYBASE modules=%d groups=%u installations=%d"),ModuleCount,Groups,Installations.Num());
    for(double Y:{RiverOps::South,RiverOps::North})Road(-17400,Y,39300,false);
    for(int I=0;I<3;I++){
        const double X=RiverOps::Crossing(I),Y=RiverOps::SpanCentre(I);
        Road(X,RiverOps::South,Y-450-RiverOps::South,true);
        PlaceModule(3,{X,Y,0},90.,24+I);
        Road(X,Y+450,RiverOps::North-Y-450,true);
    }
    PlaceModule(8,{12800,12772,0},0.);
    PlaceModule(9,{0,-28000,SkyfrontSim::Sea},0.,27);
    UpdateNetwork(0.);
}

void ASkyJet::UpdateNetwork(double Dt)
{
    Network.step(Dt);
    if(!Flight.Grounded){Served=false;GroundService=0.;}
    const int Pad=RiverOps::Landing(East,North);
    if(Battle.enabled && RiverModels.Num()==40){
        int Occupied=Flight.Grounded?Pad:-1;
        if(!Flight.Grounded && Flight.Height<150. && Flight.Climb<0. && Wheels.Extension>.65){
            for(int K=0;K<RiverOps::PortCount;K++){
                const auto& RunwaySite=RiverOps::Ports[K];
                if(std::abs(East-RunwaySite.x)<RunwaySite.half()+2100. && std::abs(North-RunwaySite.y)<100.)Occupied=K;
            }
        }
        Regional.team=Sortie.Team;Regional.onGround=Flight.Grounded || Failed;
        Regional.leader={East,North,Flight.Height};
        const auto Direction=GetActorForwardVector();
        Regional.leaderV={Direction.X*Flight.Speed,Direction.Y*Flight.Speed,Flight.Climb};
        Regional.step(Dt,Occupied,Network,Weather);
        DrawRiverTraffic();
    }
    if(!Served && Flight.Grounded && std::abs(Flight.Speed)<2. && Pad>=0 && !Battle.transport){
        auto& Stock=Network.stock[Pad];
        if(Stock.owner==Sortie.Team && Stock.runway>=72 && Stock.parts>=2 && Stock.ammo>=Sortie.Count() && Stock.fuel>=Sortie.Fuel){
            GroundService+=Dt;
            if(GroundService>=Stock.serviceTime()){
                Served=true;Stock.parts-=2;Stock.fuel-=Sortie.Fuel;Stock.ammo-=Sortie.Count();
                for(auto& Tank:Systems.Unit)Tank.Fuel=Sortie.Fuel*.01;
                ResetWeapons();RepairJet();Flares=Sortie.Decoys;Battle.hull=100;Battle.say("Service abgeschlossen");
            }
        }else GroundService=0.;
    }else GroundService=0.;
    if(RiverModels.Num()!=40)return;
    auto Route=[&](FVector A,FVector B,FColor Tint){
        DrawDebugLine(GetWorld(),A*100.,B*100.,Tint,false,-1.f,0,45.f);
    };
    Battle.team=Sortie.Team;
    Battle.mountainDefense=Sortie.Scenario==2;
    for(int K=0;K<RiverOps::SummitCount;K++){
        Battle.highRadar[K]=Network.summitRadar[K];
        Battle.highSam[K]=Network.summitSam[K];
        Battle.highGun[K]=Network.summitGun[K];
        if(ShowRoutes && Battle.highSam[K]){
            const auto& Hill=RiverOps::Summits[K];
            DrawDebugSphere(GetWorld(),FVector(Hill.x,Hill.y,Hill.z+37.)*100.,Battle.highRadar[K]?1050000.f:180000.f,
                28,Hill.side==Sortie.Team?FColor::Green:FColor::Red);
        }
    }
    for(int K=0;K<Installations.Num();K++){
        const bool Active=Network.online(InstallationId[K]);
        auto* Item=Installations[K].Get();
        if(Item->IsVisible()!=Active){
            Item->SetVisibility(Active);
            if(Remnants[K])Remnants[K]->SetVisibility(!Active);
        }
        if(Active && Rotating[K])Item->SetWorldRotation(FRotator(0.,FMath::Fmod(Network.time*15.+K*61.,360.),0.));
    }
    for(int I=0;I<6;I++){
        const auto& Site=RiverOps::Ports[I];
        const auto& Store=Network.stock[I];
        auto& Hauler=Network.trucks[I];
        Battle.territory[I]=Store.owner^Sortie.Team;
        Battle.earlyWarning[I]=Store.scans();
        Battle.samOperational[I]=Store.sam;
        Battle.gunOperational[I]=Store.gun;
        if(Site.shortField && Weather.Mode==6 && Weather.CellAt(Site.x-142.,Site.y+349.)>.91)
            Network.disable(133+I*5);
        if(Weather.Mode==6 && Weather.CellAt(Network.lane(I),Hauler.y)>.85)Hauler.alive=false;
        RiverModels[I]->SetVisibility(Store.refinery);
        RiverModels[I+6]->SetVisibility(Store.factory);
        RiverModels[I+12]->SetVisibility(Store.radar);
        if(Store.scans())RiverModels[I+12]->SetWorldRotation(FRotator(0,FMath::Fmod(Network.time*24.,360.),0));
        for(int Slot=0;Slot<3;Slot++){
            auto* TruckBody=RiverModels[Slot==0?18+I:28+(Slot-1)*6+I].Get();
            TruckBody->SetVisibility(Hauler.alive);
            auto Unit=Network.vehicle(I,Slot);
            if(Hauler.alive)TruckBody->SetWorldLocationAndRotation(FVector(Unit.x,Unit.y,.03)*100.,FRotator(0,Unit.yaw,0));
        }
        if(I<3)RiverModels[24+I]->SetVisibility(Network.intact[I]);
        if(ShowRoutes){
            const auto Tint=Store.owner!=Sortie.Team?FColor::Red:FColor::Green;
            const double X=Site.x,Y=Site.y,R=Site.half();
            Route({X-R,Y,4},{X+R,Y,4},Tint);
            Route({X-R+70,Y+88,6},{X+R-70,Y+88,6},FColor::Yellow);
            for(double D:{-1.,1.}){
                Route({X+D*R,Y,15},{X+D*(R+3000),Y,172},Tint);
                Route({X+D*(R-70),Y,6},{X+D*(R-70),Y+88,6},FColor::Yellow);
            }
            if(Store.sam)DrawDebugSphere(GetWorld(),FVector(X+105,Y+360,30)*100.,Store.scans()?510000.f:95000.f,24,Tint);
            if(I<3){
                const double U=RiverOps::Crossing(I);
                Route({U,RiverOps::South,15},{U,RiverOps::North,15},Network.intact[I]?FColor::Cyan:FColor::Red);
            }
        }
    }
    const auto Vessel=Carrier.ship();
    RiverModels[27]->SetWorldLocationAndRotation(FVector(Vessel.x,Vessel.y,SkyfrontSim::Sea)*100.,
        FRotator(0,FMath::RadiansToDegrees(Vessel.yaw),0));
    if(ShowRoutes){
        auto A=Vessel.world({-105.,Naval::stripe(-105.)}),B=Vessel.world({-3105.,Naval::stripe(-3105.)});
        Route({A.x,A.y,Naval::Level},{B.x,B.y,Naval::Level+186.},FColor::Yellow);
    }
}
