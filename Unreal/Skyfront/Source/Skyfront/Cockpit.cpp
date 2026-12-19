#include "Misc/FileHelper.h"
#include "SkyJet.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "Serialization/MemoryReader.h"

void ASkyJet::SetCockpit(bool Enabled)
{
    Cockpit=Enabled && Interior;
    Body->SetVisibility(!Cockpit);
    if(Interior) Interior->SetVisibility(Cockpit);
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
    UE_LOG(LogTemp,Display,TEXT("SKYSTATION %d sections"),Mesh->GetNumSections());
}