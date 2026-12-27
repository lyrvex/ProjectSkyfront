#include "SkyJet.h"
#include "DrawDebugHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Serialization/MemoryReader.h"

bool ASkyJet::DeploymentReady() const
{
    if(!Sortie.Valid())return false;
    if(Sortie.Base<2)return !Weather.Closed(Ops::Sites[Sortie.Base].x,0.);
    if(Sortie.Base==8){
        const auto Vessel=Carrier.ship();
        return RiverModels.Num()==40 && Carrier.supply.launch(Sortie.Fuel,Sortie.Count()) && !Weather.Closed(Vessel.x,Vessel.y);
    }
    const int Id=Sortie.Base-2;
    const auto& Depot=Network.stock[Id];
    return RiverModels.Num()==40 && Depot.launch(Sortie.Fuel,Sortie.Count()) && RiverOps::launchAllowed(Id,Sortie.Team,Network,Weather);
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
    if(!Basic || Groups>128)return;
    struct FModuleSection {
        TArray<FVector> P,N;
        TArray<int32> I;
        UMaterialInstanceDynamic* Mat=nullptr;
    };
    TArray<FModuleSection> Library[18];
    for(uint32 G=0;G<Groups;G++){
        uint32 Tag=0,Size=0;FLinearColor Shade=FLinearColor::White;
        File<<Tag<<Size<<Shade.R<<Shade.G<<Shade.B;
        if(File.IsError() || Tag>=18 || !Size || Size>200000 || Size%3 || File.TotalSize()-File.Tell()<Size*24)return;
        auto& Section=Library[Tag].AddDefaulted_GetRef();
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
        PlaceModule(4,{X-340,Y+355,0},0.,I);
        PlaceModule(5,{X+340,Y+355,0},0.,6+I);
        PlaceModule(6,{X+105,Y+360,0},0.,12+I);
        PlaceModule(16,{X+180,Y+453,0},45.);
        PlaceModule(16,{X-180,Y+453,0},135.);
        PlaceModule(17,{X-142,Y+349,0},0.);
        RegisterObstacle({X-142,Y+349,3.2},{28.,5.,3.2},EHitKind::Building);
        RegisterObstacle({X-142,Y+380,3.},{33.,5.,3.},EHitKind::Building);
        for(int Slot=0;Slot<3;Slot++){
            auto Unit=Network.vehicle(I,Slot);
            PlaceModule(Slot==0?14:Slot==1?15:7,{Unit.x,Unit.y,.03},Unit.yaw,Slot==0?18+I:28+(Slot-1)*6+I);
        }
    }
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
        Regional.step(Dt,Occupied,Network,Weather);
        DrawRiverTraffic();
    }
    if(!Served && Flight.Grounded && std::abs(Flight.Speed)<2. && Pad>=0 && !Battle.transport){
        auto& Stock=Network.stock[Pad];
        if(Stock.owner==Sortie.Team && Stock.runway>=72 && Stock.parts>=2 && Stock.ammo>=Sortie.Count() && Stock.fuel>=Sortie.Fuel){
            GroundService+=Dt;
            if(GroundService>=(Stock.refinery && Stock.factory?6.:18.)){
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
    for(int I=0;I<6;I++){
        const auto& Site=RiverOps::Ports[I];
        const auto& Store=Network.stock[I];
        auto& Hauler=Network.trucks[I];
        Battle.territory[I]=Store.owner^Sortie.Team;
        Battle.earlyWarning[I]=Store.radar;
        if(Weather.Mode==6 && Weather.CellAt(Network.lane(I),Hauler.y)>.85)Hauler.alive=false;
        RiverModels[I]->SetVisibility(Store.refinery);
        RiverModels[I+6]->SetVisibility(Store.factory);
        RiverModels[I+12]->SetVisibility(Store.radar);
        if(Store.radar)RiverModels[I+12]->SetWorldRotation(FRotator(0,FMath::Fmod(Network.time*24.,360.),0));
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
            DrawDebugSphere(GetWorld(),FVector(X+105,Y+360,30)*100.,Store.radar?510000.f:95000.f,24,Tint);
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
