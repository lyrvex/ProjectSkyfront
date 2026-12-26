// Blender modules, metres. Included in ASkyJet::BeginPlay after the terrain.
auto* FinishKit=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/District/M_District.M_District"));
check(FinishKit);
TMap<FString,UInstancedStaticMeshComponent*> DistrictGroups;
auto Model=[&](const FString& Name,FVector At,double Yaw=0.,FVector Scale=FVector(1.),UMaterialInterface* Special=nullptr){
    if(Special==WetSurface){
        const FString DeckPath=FString::Printf(TEXT("/Game/Skyfront/District/%s.%s"),*Name,*Name);
        auto* Deck=NewObject<UStaticMeshComponent>(Field);
        Deck->SetupAttachment(Root);
        Deck->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,*DeckPath));
        check(Deck->GetStaticMesh());
        Deck->SetMaterial(0,Special);
        Deck->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Deck->SetRelativeLocation(At*100.);
        Deck->RegisterComponent();
        return;
    }
    auto*& Group=DistrictGroups.FindOrAdd(Name);
    if(!Group){
        const FString Path=FString::Printf(TEXT("/Game/Skyfront/District/%s.%s"),*Name,*Name);
        auto* Mesh=LoadObject<UStaticMesh>(nullptr,*Path);
        if(!Mesh){
            UE_LOG(LogTemp,Error,TEXT("Missing Blender module %s"),*Name);
            return;
        }
        Group=NewObject<UInstancedStaticMeshComponent>(Field);
        Group->SetupAttachment(Root);
        Group->SetStaticMesh(Mesh);
        Group->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Group->SetMaterial(0,Special?Special:FinishKit);
        if(Name.StartsWith(TEXT("Mark")) || Name.StartsWith(TEXT("Beacon"))) Group->SetCastShadow(false);
        if(Name.StartsWith(TEXT("Row"))) Group->SetCullDistances(510000,650000);
        if(Name.StartsWith(TEXT("Estate")) || Name==TEXT("Streetlight")) Group->SetCullDistances(130000,215000);
    }
    Group->AddInstance(FTransform(FRotator(0,Yaw,0),At*100,Scale));
};
auto Tower=[&](double X,double Y,double S){
    Model(TEXT("Control"),{X,Y,0},0.,FVector(S));
    RegisterObstacle({X,Y,12.5*S},FVector(5.5,5.9,12.5)*S,EHitKind::Tower);
    RegisterObstacle({X,Y,30.5*S},FVector(9.46,9.46,5.6)*S,EHitKind::Tower);
    RegisterObstacle({X,Y,40.5*S},FVector(.34,.34,4.6)*S,EHitKind::Tower);
};
auto Shed=[&](int Type,double X,double Y,FVector S){
    Model(Type?TEXT("Vault1"):TEXT("Vault0"),{X,Y,0},0.,S);
    RegisterObstacle({X,Y,7*S.Z},FVector(30.2,23.,7)*S,EHitKind::Hangar);
    for(int Band=-5;Band<=5;Band++){
        const double DX=Band*5.5;
        const double Roof=18.1-3.45*DX*DX/900.;
        RegisterObstacle({X+DX*S.X,Y,(14.+Roof)*.5*S.Z},FVector(2.75,23.5,(Roof-14.)*.5)*S,EHitKind::Hangar);
    }
};
for(auto Air:SkyfrontSim::Fields){
    const double C=Air.Centre;
    const bool Main=C==1200.;
    const FString Length=Main?TEXT("2500"):TEXT("1800");
    Model(TEXT("RW")+Length,{C,0,0},0.,FVector(1.),WetSurface);
    Model(TEXT("Mark")+Length,{C,0,0},0.,FVector(1.),White);
    Model(TEXT("Beacon")+Length,{C,0,0});
    for(double Side:{-1.,1.}){
        for(int J=0;J<=(Main?50:36);J++){
            const double X=C-Air.HalfLength+J*50.;
            if(Side>0 && (Main?(X==50 || X==650 || X==2350 || X==2300):X==C)) continue;
            Model(TEXT("EdgeLamp"),{X,Side*30.7,0});
        }
    }
    if(Main){
        for(int K=0;K<6;K++) Shed(K%2,200.+K*90,160.,FVector(1.));
        Tower(100,140,1.);
    }else{
        Box({C,106,-.06},{350,92,.12},Apron);
        Box({C,45,-.06},{28,30,.12},Apron);
        for(double Side:{-1.,1.}){
            Shed(0,C+Side*63.,121.,{.83,.72,.69});
            Shed(1,C+Side*132.,121.,{.83,.72,.69});
        }
        Tower(C+(C<0?-23.:23.),137,.66);
    }
}

FRandomStream Lots(1725);
int Homes=0;
constexpr double Heights[]={15.,18.71,16.3,18.8,18.71,13.24,15.,15.74,13.24,21.12,15.65,15.74};
for(auto Town:SkyfrontSim::Towns){
    const bool South=Town.Y<0;
    for(int A=-2;A<2;++A) for(int B=-2;B<2;++B){
        const double CX=Town.X+96.*A+48,CY=Town.Y+96.*B+48;
        Model(TEXT("Pavement"),{CX,CY,0});
        const bool Square=A==(South?-1:0) && B==(South?0:-1);
        const bool Core=A>=-1 && A<=0 && B>=-1 && B<=0;
        auto Tree=[&](double X,double Y){
            const double S=Lots.FRandRange(.76,1.26);
            Model(Lots.RandRange(0,1)?TEXT("Linden0"):TEXT("Linden1"),{X,Y,0},Lots.FRandRange(0,360),FVector(S));
            RegisterObstacle({X,Y,5*S},FVector(2.55,2.55,4.72)*S,EHitKind::Tree);
        };
        if(Square){
            Model(TEXT("Piazza"),{CX,CY,0});
            Model(TEXT("GuildHall"),{CX,CY,.04},South?0.:180.);
            RegisterObstacle({CX,CY,8.9},{22,15.8,8.9},EHitKind::Building);
            RegisterObstacle({CX,CY,29.7},{5.1,5.1,12.},EHitKind::Building);
            for(double Side:{-1.,1.}) for(int J=-2;J<=2;J++) Tree(CX+J*11.,CY+Side*31.);
        }else{
            // Four connected houses on each long face, two on the returns.
            // Alternate open courtyards on the outside of the district.
            const bool Turn=(A+B+(South?1:0))%2!=0;
            for(int Face=0;Face<4;Face++){
                const bool AlongX=(Face<2)!=Turn;
                const double D=Face%2?1.:-1.;
                const int Count=Face<2?4:2;
                for(int J=0;J<Count;J++){
                    const double Offset=Face<2?(J-1.5)*19.45:(J-.5)*22.;
                    const double X=CX+(AlongX?Offset:D*31.);
                    const double Y=CY+(AlongX?D*31.:Offset);
                    if(!Core && Face==3 && J==1 && (A-B)%2){
                        Tree(X-4,Y);
                        Tree(X+4,Y);
                        continue;
                    }
                    int Id=Lots.RandRange(0,11);
                    if(Core && J%2==0) Id=South?3:9;
                    if(!Core && Id==9) Id=South?8:5;
                    const double H=Lots.FRandRange(.92,1.05)*(South?.94:1.04);
                    const double W=Face<2?.972:1.096;
                    Model(FString::Printf(TEXT("Row%02d"),Id),{X,Y,0},AlongX?(D<0?0.:180.):D*90.,{W,1,H});
                    const double Z=Heights[Id]*H*.5;
                    RegisterObstacle({X,Y,Z},AlongX?FVector(10*W,8.25,Z):FVector(8.25,10*W,Z),EHitKind::Building);
                    ++Homes;
                }
            }
            for(int K=0;K<6;K++)
                Tree(CX+(K%3-1)*11.+Lots.FRandRange(-2,2),CY+(K<3?-9.:9.)+Lots.FRandRange(-3,3));
        }
        for(double Side:{-1.,1.}){
            for(double J:{-31.,0.,31.}){
                Model(TEXT("Streetlight"),{CX+J,CY+Side*42.1,.1},Side*90.);
                Model(TEXT("Streetlight"),{CX+Side*42.1,CY+J,.1},Side>0?0.:180.);
            }
            for(int J=-3;J<=3;J++){
                if(Lots.FRand()<.36) continue;
                const double X=CX+Side*43.46,Y=CY+J*7.7;
                Model(FString::Printf(TEXT("Estate%d"),Lots.RandRange(0,3)),{X,Y,.11},Side>0?0.:180.);
                RegisterObstacle({X,Y,.86},{1.11,2.26,.83},EHitKind::Building);
            }
        }
    }
}
for(auto& Air:RiverOps::Ports){
    Tower(Air.x-135,Air.y+261,Air.shortField?.48:.89);
    for(double Side:{-1.,1.}){
        for(int K=0;K<(Air.shortField?1:4);K++)
            Shed(K%2,Air.x+Side*(K+.5)*84.,Air.y+208.,FVector(Air.shortField?.67:1.));
        for(int K=0;K<=(Air.shortField?21:52);K++){
            const double Off=K*50.-Air.half();
            if(Side>0 && (std::abs(std::abs(Off)-Air.half()+70)<40 || std::abs(std::abs(Off)-Air.half()*.38)<88))continue;
            Model(TEXT("EdgeLamp"),{Air.x+Off,Air.y+Side*(Air.width()+.7),0.});
        }
    }
}
for(auto& Pair:DistrictGroups) if(Pair.Value) Pair.Value->RegisterComponent();
UE_LOG(LogTemp,Display,TEXT("SKYISLAND fields=9 villages=2 homes=%d modules=%d"),Homes,DistrictGroups.Num());
