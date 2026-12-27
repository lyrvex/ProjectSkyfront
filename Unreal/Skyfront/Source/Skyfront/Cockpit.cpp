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
    // Optional, locally converted cockpit. Keep the original data as a fallback.
    const FString Variant=FPaths::ProjectSavedDir()/TEXT("Falcon/Station.bin");
    GlassDeck=!FParse::Param(FCommandLine::Get(),TEXT("NavalDeck")) &&
        FFileHelper::LoadFileToArray(Bytes,*Variant) && Bytes.Num()>8 && Bytes[0]==0x33 && Bytes[1]==0x33 && Bytes[2]==0x46 && Bytes[3]==0x53;
    if(!GlassDeck && !FFileHelper::LoadFileToArray(Bytes,*(FPaths::ProjectContentDir()/TEXT("FlightData/Station.bin")))){
        UE_LOG(LogTemp,Error,TEXT("Missing pilot station")); return;
    }
    FMemoryReader File(Bytes);
    uint32 Magic=0,Count=0;
    File<<Magic<<Count;
    if(Magic!=0x53463333 || Count<9 || Count>27){
        UE_LOG(LogTemp,Error,TEXT("Rebuild Station.bin with naval_station.py"));
        return;
    }
    auto* Surface=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Materials/M_SF_Cockpit.M_SF_Cockpit"));
    const FVector Offset[]={{0,0,0},{33,0,-68},{36,-23,-39}};
    UProceduralMeshComponent* Groups[3]={};
    for(int K=0;K<3;K++){
        auto* Part=NewObject<UProceduralMeshComponent>(this);
        Part->SetupAttachment(K?Groups[0]:Body.Get());
        Part->SetRelativeLocation(K?Offset[K]:FVector(451,0,149));
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCastShadow(false);
        Part->SetVisibility(false);
        Part->RegisterComponent();
        Groups[K]=Part;
    }
    for(uint32 Section=0;Section<Count;++Section){
        FLinearColor Color=FLinearColor::White;
        uint32 Group=0,Slot=0;
        int32 NV=0,NI=0;
        File<<Group<<Slot<<Color.R<<Color.G<<Color.B<<NV<<NI;
        if(File.IsError() || Group>2 || Slot>8 || NV<3 || NV>400000 || NI<3 || NI>1500000 || NI%3 ||
           File.TotalSize()-File.Tell()<NV*24+NI*4) return;
        TArray<FVector> P,N;
        TArray<FVector2D> XY,ZH,Empty;
        TArray<int32> I;
        P.Reserve(NV); N.Reserve(NV); I.SetNumUninitialized(NI);
        XY.Reserve(NV); ZH.Reserve(NV);
        for(int32 J=0;J<NV;++J){
            float V[6];
            File.Serialize(V,sizeof(V));
            P.Add(FVector(V[0],V[1],V[2])-Offset[Group]);
            N.Emplace(V[3],V[4],V[5]);
            XY.Emplace(V[0],V[1]); ZH.Emplace(V[2],Slot);
        }
        File.Serialize(I.GetData(),NI*4);
        for(int32 K:I) if(K<0 || K>=NV) return;
        auto* Part=Groups[Group];
        const int Index=Part->GetNumSections();
        Part->CreateMeshSection(Index,P,I,N,XY,ZH,Empty,Empty,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
        auto* Finish=UMaterialInstanceDynamic::Create(Surface?Surface:Base,this);
        Finish->SetVectorParameterValue(TEXT("Color"),Color);
        Part->SetMaterial(Index,Finish);
    }
    auto* Mesh=Groups[0];
    Interior=Mesh;
    ControlColumn=Groups[1];
    ThrottleLever=Groups[2];
    PanelLight=NewObject<UPointLightComponent>(this);
    PanelLight->SetupAttachment(Mesh);
    PanelLight->SetRelativeLocation({45,0,-25});
    PanelLight->SetCastShadows(false);
    PanelLight->SetAttenuationRadius(60.f);
    PanelLight->SetIntensity(46.f);
    PanelLight->SetLightColor(FLinearColor(.68f,.84f,1.f));
    PanelLight->RegisterComponent();
    Mesh->SetVisibility(false,true);
    UE_LOG(LogTemp,Display,TEXT("SKYSTATION %d sections deck=%s"),Mesh->GetNumSections(),GlassDeck?TEXT("Falcon"):TEXT("Naval"));
}
void ASkyJet::AnimateControls(double RollCommand)
{
    if(!Cockpit || !ControlColumn) return;
    ControlColumn->SetRelativeRotation(FRotator(12.*Mouse.Pitch(),0.,16.*RollCommand));
    ThrottleLever->SetRelativeRotation(FRotator(27.-54.*Power,0.,0.));
    const bool Fire=Systems.Unit[0].Fire>0. || Systems.Unit[1].Fire>0.;
    PanelLight->SetLightColor(Fire?FLinearColor(1.f,.084f,.018f):FLinearColor(.68f,.84f,1.f));
}
