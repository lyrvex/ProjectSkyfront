// Blender vegetation kits. All coordinates in metres until instancing.
{
    const TCHAR* Names[]={TEXT("Oak"),TEXT("Birch"),TEXT("Beech"),TEXT("Pine0"),TEXT("Pine1"),
        TEXT("Briar0"),TEXT("Briar1"),TEXT("Briar2"),TEXT("Rock0"),TEXT("Rock1"),TEXT("Rock2"),
        TEXT("Grass0"),TEXT("Grass1"),TEXT("Grass2"),TEXT("Wheat")};
    TArray<FTransform> Plants[UE_ARRAY_COUNT(Names)];
    FRandomStream Flora(84561);
    auto Range=[&](float Low,float High){ return double(Flora.FRandRange(Low,High)); };
    auto Place=[&](int Type,double X,double Y,double Size,double Yaw){
        const double Z=SkyfrontSim::GroundAt(X,Y);
        if(Z<-12 || Z>770) return;
        const double BaseZ=Z-(Type<11?.085:0.);
        FQuat Turn(FVector::UpVector,Yaw);
        if(Type>=5){
            const double DX=SkyfrontSim::GroundAt(X+1,Y)-SkyfrontSim::GroundAt(X-1,Y);
            const double DY=SkyfrontSim::GroundAt(X,Y+1)-SkyfrontSim::GroundAt(X,Y-1);
            Turn=FQuat::FindBetweenNormals(FVector::UpVector,FVector(-DX,-DY,2.).GetSafeNormal())*Turn;
        }
        Plants[Type].Emplace(Turn,FVector(X,Y,BaseZ)*100,FVector(Size));
        if(Type<5){
            RegisterObstacle({X,Y,Z+4*Size},FVector(.28,.28,4.2)*Size,EHitKind::Tree);
            const double Radius=Type==0 || Type==2?4.:2.85;
            RegisterObstacle({X,Y,Z+8.5*Size},FVector(Radius,Radius,4.3)*Size,EHitKind::Tree);
            RegisterObstacle({X,Y,Z+13.*Size},FVector(Radius*.54,Radius*.54,1.74)*Size,EHitKind::Tree);
        }else if(Type>=8 && Type<=10){
            RegisterObstacle({X,Y,Z+.61*Size},FVector(1.57,1.38,.79)*Size,EHitKind::Ground);
        }
    };
    auto Meadow=[&](double X,double Y,double Size){
        Place(Flora.RandRange(11,13),X,Y,Size,Range(0,6.28));
    };
    // Mown margins. Leave the entire apron side clear of the service roads.
    for(auto Air:SkyfrontSim::Fields){
        for(double X=Air.Centre-Air.HalfLength;X<Air.Centre+Air.HalfLength;X+=3.65){
            for(int J=0;J<6;++J){
                const double GrassSize=Range(.83,1.18);
                Meadow(X+Range(-.49,.49),-36.-J*3.86+Range(-.55,.55),GrassSize);
                if(J>1 && Flora.FRand()<.53)
                    Meadow(X,-59.-J*Range(5.,11.),Range(.86,1.41));
                if(Air.Centre==1200. ? std::abs(X-50)>18 && std::abs(X-650)>18 && std::abs(X-2330)>18 :
                    std::abs(X-Air.Centre)>19)
                    Meadow(X,36.+J*3.68,GrassSize);
            }
        }
    }
    // Use the same rotated plot axes as the ground shader, including tractor lanes.
    for(const auto& P:Plots){
        const double Angle=std::atan2(P.S,P.C);
        if(P.Wheat){
            for(double CropDepth=4.;CropDepth<2.*P.H-3.;CropDepth+=3.88){
                if(std::abs(std::fmod(CropDepth,21.)-10.5)<1.76) continue;
                for(double U=4.-P.W;U<P.W-3.;U+=3.91){
                    const double A=U+Range(-.21,.21),B=CropDepth-P.H+Range(-.17,.17);
                    Place(14,P.X+A*P.C-B*P.S,P.Y+A*P.S+B*P.C,Range(.88,1.08),
                        Angle+Range(-.17,.17)+(Flora.FRand()<.5?PI:0.));
                }
            }
        }
        if(Flora.FRand()<.28) continue;
        const double Side=Flora.FRand()<.5?-1.:1.;
        for(double Along=3.-P.H;Along<P.H-3.;Along+=3.74){
            const double U=Side*(P.W+Range(-.65,.65));
            const double X=P.X+U*P.C-Along*P.S,Y=P.Y+U*P.S+Along*P.C;
            if(Flora.FRand()<.81) Place(Flora.RandRange(5,7),X,Y,Range(.69,1.44),Range(0,6.28));
            if(Flora.FRand()<.077) Place(Flora.RandRange(0,2),X,Y,Range(.58,1.08),Range(0,6.28));
        }
    }
    auto Wild=[&](double X,double Y){
        const double RoadY=470.+98.*sin(.00125*X)+43.*sin(.0031*X);
        return !RiverOps::summitPad(X,Y) && (Y>245 || Y< -125) && !InFarm(X,Y) && !SkyfrontSim::Developed(X,Y)
            && std::abs(std::abs(Y)-RoadY)>12.;
    };
    for(int RoadSide=0;RoadSide<2;++RoadSide){
        for(double X=-3530;X<5960;X+=4.5){
            const double EdgeY=(RoadSide?1.:-1.)*(470.+98.*sin(.00125*X)+43.*sin(.0031*X));
            if(!SkyfrontSim::Developed(X,EdgeY)){
                for(double D:{-1.,1.}) Meadow(X,EdgeY+D*Range(8.,10.),Range(.76,1.13));
            }
            const double Y=EdgeY+(RoadSide?1.:-1.)*Range(16.,32.);
            if(!Wild(X,Y)) continue;
            if(Flora.FRand()<.27) Place(Flora.RandRange(5,7),X,Y,Range(.74,1.47),Range(0,6.28));
            if(Flora.FRand()<.19) Place(Flora.RandRange(0,4),X,Y,Range(.74,1.28),Range(0,6.28));
        }
    }
    // Mixed trees, layered undergrowth and outcrops on the outer edge of groves.
    for(auto Key:Occupied){
        if(Flora.FRand()>.058) continue;
        const double X=5.*Key.X+Range(-17,17),Y=5.*Key.Y+Range(-17,17);
        if(!Wild(X,Y)) continue;
        if(SkyfrontSim::GroundAt(X,Y)>100. || Flora.FRand()<.42)
            Place(Flora.RandRange(3,4),X,Y,Range(.74,1.36),Range(0,6.28));
        else Place(Flora.RandRange(0,2),X,Y,Range(.71,1.32),Range(0,6.28));
        for(int J=0;J<3;J++){
            const double BX=X+Range(-12,12),BY=Y+Range(-12,12);
            if(Wild(BX,BY)) Place(Flora.RandRange(5,7),BX,BY,Range(.72,1.54),Range(0,6.28));
        }
    }
    for(int Spur=0;Spur<480;++Spur){
        const double X=Range(-5100,7300),Y=Range(-3900,3900);
        const double Height=SkyfrontSim::GroundAt(X,Y);
        if(Height>0 && Height<62) continue;
        for(int J=0;J<9;J++){
            const double RX=X+J*5.+Range(-4,4),RY=Y+J*2.+Range(-7,7);
            if(Wild(RX,RY)) Place(Flora.RandRange(8,10),RX,RY,Range(1.1,4.2),Range(0,6.28));
        }
    }
    for(int K=0;K<15;K++){
        const double X=108.+K*3.8,Y=-530.+Range(-3,3);
        for(int J=0;J<9;J++) Meadow(X+Range(-8.,8.),Y+Range(-8.,7.),Range(.72,1.23));
        Place(Flora.RandRange(8,10),X,Y,Range(.59,1.52),Range(0,6.28));
        Place(Flora.RandRange(5,7),X,Y-3.,Range(.79,1.41),Range(0,6.28));
    }
    auto* Leaf=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Nature/M_Nature.M_Nature"));
    auto* Stems=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Nature/M_Meadow.M_Meadow"));
    check(Leaf && Stems);
    for(int K=0;K<int(UE_ARRAY_COUNT(Names));K++){
        const FString Path=FString::Printf(TEXT("/Game/Skyfront/Nature/%s.%s"),Names[K],Names[K]);
        auto* Asset=LoadObject<UStaticMesh>(nullptr,*Path);
        if(!Asset || Plants[K].IsEmpty()){
            UE_LOG(LogTemp,Error,TEXT("Missing nature group %s"),Names[K]);
            continue;
        }
        auto* Patch=NewObject<UHierarchicalInstancedStaticMeshComponent>(Field);
        Patch->SetupAttachment(Root);
        Patch->SetStaticMesh(Asset);
        Patch->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Patch->SetMaterial(0,K>=11?Stems:Leaf);
        Patch->InstancingRandomSeed=5129+K;
        Patch->SetCastShadow(K<11);
        const int Reach=K<5?240000:K<8?52000:K<11?180000:K==14?12300:8800;
        Patch->SetCullDistances(Reach*3/4,Reach);
        Patch->AddInstances(Plants[K],false,false,false);
        Patch->RegisterComponent();
        UE_LOG(LogTemp,Display,TEXT("SKYNATURE %s count=%d"),Names[K],Plants[K].Num());
    }
}
