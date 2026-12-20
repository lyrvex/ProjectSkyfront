#include "Misc/FileHelper.h"
#include "SkyJet.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "Serialization/MemoryReader.h"

void ASkyJet::SetCockpit(bool Enabled)
{
    Cockpit=Enabled && Interior;
    Body->SetVisibility(!Cockpit);
    if(Interior) Interior->SetVisibility(Cockpit,true);
    LookYaw=LookPitch=0.;
}

void ASkyJet::BuildCockpit(UMaterialInterface* Base)
{
    TArray<uint8> Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*(FPaths::ProjectContentDir()/TEXT("FlightData/Station.bin")))){
        UE_LOG(LogTemp,Error,TEXT("Missing pilot station")); return;
    }
    FMemoryReader File(Bytes);
    uint32 Magic=0,Count=0;
    File<<Magic<<Count;
    if(Magic!=0x53463232 || Count!=9) return;
    auto* Mesh=NewObject<UProceduralMeshComponent>(this);
    Mesh->SetupAttachment(Body);
    Mesh->SetRelativeLocation(FVector(451,0,149));
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Mesh->SetCastShadow(false);
    Mesh->SetVisibility(false);
    for(uint32 Section=0;Section<Count;++Section){
        FLinearColor Color=FLinearColor::White;
        int32 NV=0,NI=0;
        File<<Color.R<<Color.G<<Color.B<<NV<<NI;
        if(File.IsError() || NV<3 || NV>200000 || NI<3 || NI>600000 || NI%3 ||
           File.TotalSize()-File.Tell()<NV*24+NI*4) return;
        TArray<FVector> P,N;
        TArray<int32> I;
        P.Reserve(NV); N.Reserve(NV); I.SetNumUninitialized(NI);
        for(int32 J=0;J<NV;++J){
            float V[6];
            File.Serialize(V,sizeof(V));
            P.Emplace(V[0],V[1],V[2]);
            N.Emplace(V[3],V[4],V[5]);
        }
        File.Serialize(I.GetData(),NI*4);
        for(int32 K:I) if(K<0 || K>=NV) return;
        Mesh->CreateMeshSection(Section,P,I,N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        auto* Finish=UMaterialInstanceDynamic::Create(Base,this);
        Finish->SetVectorParameterValue(TEXT("Color"),Color);
        Mesh->SetMaterial(Section,Finish);
    }
    Mesh->RegisterComponent();
    Interior=Mesh;

    // Dimensions are centimetres from the same eye datum as Station.bin.
    auto* Barrel=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    auto* Round=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    auto* Block=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
    auto FinishFor=[&](FLinearColor Tint){
        auto* Material=UMaterialInstanceDynamic::Create(Base,this);
        Material->SetVectorParameterValue(TEXT("Color"),Tint);
        return Material;
    };
    auto* Rubber=FinishFor({.013f,.018f,.024f});
    auto* Steel=FinishFor({.16f,.19f,.22f});
    auto* Red=FinishFor({.65f,.025f,.008f});
    auto* White=FinishFor({.72f,.81f,.75f});
    auto Part=[&](USceneComponent* Parent,UStaticMesh* Shape,UMaterialInterface* Material,
                  FVector At,FVector Size,FRotator Angle=FRotator::ZeroRotator){
        auto* Item=NewObject<UStaticMeshComponent>(this);
        Item->SetupAttachment(Parent);
        Item->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Item->SetCastShadow(false);
        Item->SetStaticMesh(Shape);
        Item->SetMaterial(0,Material);
        Item->SetRelativeLocationAndRotation(At,Angle);
        Item->SetRelativeScale3D(Size*.01);
        Item->RegisterComponent();
    };
    auto Pivot=[&](FVector At){
        auto* Node=NewObject<USceneComponent>(this);
        Node->SetupAttachment(Mesh);
        Node->SetRelativeLocation(At);
        Node->RegisterComponent();
        return Node;
    };
    ControlColumn=Pivot({33,0,-68});
    Part(Mesh,Barrel,Rubber,{33,0,-70},{15,15,6});
    Part(ControlColumn,Barrel,Steel,{0,0,11},{2.5,2.5,24});
    for(int J=0;J<5;++J)
        Part(ControlColumn,Round,Rubber,{0,0,1.8*J},{13.-J,13.-J,3.8});
    Part(ControlColumn,Round,Rubber,{0,0,24},{5,5,14});
    Part(ControlColumn,Round,Steel,{0,0,19},{6.7,6.7,1.3});
    Part(ControlColumn,Round,Rubber,{0,0,30},{7,8,7.5});
    Part(ControlColumn,Barrel,Red,{-3,-1.3,31},{2.2,2.2,1.6},{90,0,0});
    Part(ControlColumn,Barrel,Steel,{-3,1.8,30},{2,2,1.8},{90,0,0});
    Part(ControlColumn,Barrel,Rubber,{-4,1.8,30},{2.5,2.5,.7},{90,0,0});
    // Inboard of the existing left switch bank.
    ThrottleLever=Pivot({36,-23,-39});
    Part(Mesh,Block,Rubber,{36,-23,-37},{24,6,6});
    for(int J=-4;J<=4;++J) Part(Mesh,Block,White,{36+J*2.,-20.7,-33.95},{.24,1,.12});
    for(double Side:{-1.,1.}){
        Part(Mesh,Block,Rubber,{36,-23+Side*1.35,-33.95},{14,1.65,.18});
        Part(ThrottleLever,Block,Steel,{0,Side*1.35,6},{2,1.3,13});
        Part(ThrottleLever,Barrel,Rubber,{0,Side*2.35,13},{5,5,4.4},{0,0,90});
        Part(ThrottleLever,Barrel,Steel,{0,Side*4.6,13},{4.1,4.1,.42},{0,0,90});
        Part(ThrottleLever,Block,White,{0,Side*2.35,15.46},{.48,3.6,.18});
    }
    Part(ThrottleLever,Barrel,Red,{0,4.95,13},{1.6,1.6,.48},{0,0,90});
    PanelLight=NewObject<UPointLightComponent>(this);
    PanelLight->SetupAttachment(Mesh);
    PanelLight->SetRelativeLocation({45,0,-25});
    PanelLight->SetCastShadows(false);
    PanelLight->SetAttenuationRadius(60.f);
    PanelLight->SetIntensity(22.f);
    PanelLight->SetLightColor(FLinearColor(.24f,.89f,1.f));
    PanelLight->RegisterComponent();
    Mesh->SetVisibility(false,true);
    UE_LOG(LogTemp,Display,TEXT("SKYSTATION %d sections"),Mesh->GetNumSections());
}
void ASkyJet::AnimateControls(double RollCommand)
{
    if(!Cockpit || !ControlColumn) return;
    ControlColumn->SetRelativeRotation(FRotator(12.*Mouse.Pitch(),0.,16.*RollCommand));
    ThrottleLever->SetRelativeRotation(FRotator(27.-54.*Power,0.,0.));
    const bool Fire=Systems.Unit[0].Fire>0. || Systems.Unit[1].Fire>0.;
    PanelLight->SetLightColor(Fire?FLinearColor(1.f,.084f,.018f):FLinearColor(.24f,.89f,1.f));
}
