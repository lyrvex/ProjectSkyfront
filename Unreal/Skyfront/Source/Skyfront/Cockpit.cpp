#include "SkyJet.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"

void ASkyJet::SetCockpit(bool Enabled)
{
    Cockpit=Enabled;
    Body->SetVisibility(!Enabled);
    for(const auto& Element : Interior) Element->SetVisibility(Enabled);
}

void ASkyJet::BuildCockpit(UStaticMesh* Cube,UMaterialInterface* Base)
{
    auto Finish=[&](FLinearColor Shade){
        auto* M=UMaterialInstanceDynamic::Create(Base,this);
        M->SetVectorParameterValue(TEXT("Color"),Shade);
        return M;
    };
    auto* Black=Finish({.012f,.018f,.024f});
    auto* Grey=Finish({.065f,.084f,.10f});
    auto* Rim=Finish({.19f,.22f,.24f});
    auto* Guard=Finish({.56f,.085f,.022f});
    auto Box=[&](FVector Pos,FVector Size,UMaterialInterface* M,double Roll=0.){
        auto* Part=NewObject<UStaticMeshComponent>(this);
        Part->SetupAttachment(Body);
        Part->SetStaticMesh(Cube);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCastShadow(false);
        Part->SetMaterial(0,M);
        Part->SetRelativeLocationAndRotation(FVector(380,0,85)+Pos,FRotator(0,0,Roll));
        Part->SetRelativeScale3D(Size*.01);
        Part->SetVisibility(false);
        Part->RegisterComponent();
        Interior.Add(Part);
    };
    // Centimetres from the pilot's eye. Three recessed instrument bays.
    Box({86,0,-45},{18,96,50},Grey);
    Box({80,0,-19.5},{22,89,3},Black);
    Box({72,0,-21.2},{4,85,.6},Rim);
    for(double Y:{-28.,0.,28.}){
        Box({76,Y,-32},{5,26,21},Black);
        for(int J=-2;J<=2;++J)
            Box({73,Y+J*4.,-22.6},{1.4,2.4,.95},Grey);
        for(double Sign:{-1.,1.})
            Box({73,Y+Sign*11.7,-23},{2,1.1,1.1},Rim);
    }
    for(double Sign:{-1.,1.}){
        Box({74,Sign*45,-33},{18,8,27},Black,Sign*19);
        Box({70,Sign*45,-28},{13,3,5},Guard,Sign*19);
        Box({44,Sign*47,-27},{85,19,20},Grey);
        Box({46,Sign*40,-18},{84,4,3},Black);
        Box({46,Sign*41,-16.5},{84,1,.6},Rim);
        for(int J=0;J<6;++J) Box({30.+J*6,Sign*39,-19},{2,2,1.5},Grey);
    }
    // Laminated windscreen arch, swept outboard near the sill.
    auto Arc=[](double A){return FVector(62,61*std::sin(A),42*std::cos(A)-12);};
    for(int J=-12;J<12;++J){
        const auto A=Arc(J*.14),B=Arc((J+1)*.14);
        const double Roll=FMath::RadiansToDegrees(std::atan2(A.Z-B.Z,B.Y-A.Y));
        Box((A+B)*.5,{3.,(B-A).Size()+.45,2.7},Black,Roll);
        Box((A+B)*.5-FVector(1.55,0,0),{.22,(B-A).Size()+.1,.42},Grey,Roll);
    }
}