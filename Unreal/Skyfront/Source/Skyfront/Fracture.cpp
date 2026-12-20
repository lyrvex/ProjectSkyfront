#include "SkyJet.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"

namespace {
// Clip triangles in aircraft space. Reuse the resulting sections on every restart.
using FPanel=TArray<FProcMeshVertex,TInlineAllocator<12>>;
struct FCut { int Axis; double Station, Slope; };
constexpr FCut Cuts[]={
    {1,-449,.044},{1,-198,-.033},{1,0.,0.},{1,198,.033},{1,449,-.044},
    {0,-542,.08},{0,-321,-.06},{0,-32,.093},{0,240,-.12},{0,537,.075},{0,775,-.053},
    {2,104,.014}
};

FProcMeshVertex SplitEdge(const FProcMeshVertex& A,const FProcMeshVertex& B,double U)
{
    FProcMeshVertex C=A;
    C.Position=FMath::Lerp(A.Position,B.Position,U);
    C.Normal=FMath::Lerp(A.Normal,B.Normal,U).GetSafeNormal();
    C.UV0=FMath::Lerp(A.UV0,B.UV0,U);
    C.UV1=FMath::Lerp(A.UV1,B.UV1,U);
    C.UV2=FMath::Lerp(A.UV2,B.UV2,U);
    C.UV3.X=1.;
    return C;
}

void StorePanel(FProcMeshSection& Out,const FPanel& Poly)
{
    const int Base=Out.ProcVertexBuffer.Num();
    Out.ProcVertexBuffer.Append(Poly);
    for(int I=2;I<Poly.Num();++I)
        Out.ProcIndexBuffer.Append({uint32(Base),uint32(Base+I-1),uint32(Base+I)});
}

void FracturePanel(TMap<int,FProcMeshSection>& Out,const FPanel& Poly,int Step=0,int Key=0)
{
    for(;Step<UE_ARRAY_COUNT(Cuts);++Step){
        const FCut Cut=Cuts[Step];
        auto Distance=[Cut](const FVector& P){
            return P[Cut.Axis]-Cut.Station+Cut.Slope*P[Cut.Axis==0?1:0];
        };
        bool Above=false,Below=false;
        for(const auto& V:Poly){
            double D=Distance(V.Position);
            Above|=D>1.e-5;
            Below|=D< -1.e-5;
        }
        const int Bit=1<<Step;
        if(!Above) continue;
        if(!Below){Key|=Bit;continue;}
        FPanel Low,High;
        auto* Prev=&Poly.Last();
        for(const auto& V:Poly){
            double A=Distance(Prev->Position), B=Distance(V.Position);
            if((A>0 && B<0)||(A<0 && B>0)){
                const auto Edge=SplitEdge(*Prev,V,A/(A-B));
                High.Add(Edge);
                Low.Add(Edge);
            }
            if(B<=0) Low.Add(V);
            if(B>=0) High.Add(V);
            Prev=&V;
        }
        FracturePanel(Out,Low,Step+1,Key);
        FracturePanel(Out,High,Step+1,Key|Bit);
        return;
    }
    StorePanel(Out.FindOrAdd(Key),Poly);
}

// Curl torn skin inwards. UV0..2 stay in the original paint space.
FVector FoldSkin(FProcMeshSection& Section)
{
    FBox Box(ForceInit);
    for(auto& V:Section.ProcVertexBuffer) Box+=V.Position;
    const FVector Centre=Box.GetCenter();
    for(auto& V:Section.ProcVertexBuffer){
        FVector P=V.Position-Centre;
        const double Tear=V.UV3.X;
        const double Ripple=sin(P.X*.135+P.Y*.241+P.Z*.39)*cos(P.Z*.11-P.Y*.32);
        P*=.965-Tear*(.105+.065*Ripple);
        P.Z=P.Z*.84+Tear*12.*Ripple+3.*sin(P.X*.04+P.Y*.025);
        P.X+=Tear*9.*sin(P.Y*.32+P.Z*.19);
        V.Position=P;
        Section.SectionLocalBox+=P;
    }
    return Centre;
}
}

void ASkyJet::PrepareWreck()
{
    auto* Skin=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Skyfront/Materials/M_SF_Wreck.M_SF_Wreck"));
    Burn=UMaterialInstanceDynamic::Create(Skin?Skin:Body->GetMaterial(0),this);
    TMap<int,FProcMeshSection> Pieces;
    auto CutMesh=[&](UProceduralMeshComponent* Mesh,int Independent){
        for(int S=0;S<Mesh->GetNumSections();++S){
            const auto* Section=Mesh->GetProcMeshSection(S);
            if(!Section) continue;
            const auto& Indices=Section->ProcIndexBuffer;
            for(int T=0;T<Indices.Num();T+=3){
                FPanel Poly;
                for(int J=0;J<3;++J){
                    auto& V=Poly.Add_GetRef(Section->ProcVertexBuffer[Indices[T+J]]);
                    V.UV3.Y=Independent?.56:S==6?0.:S==8?1.:.12;
                }
                if(Independent) StorePanel(Pieces.FindOrAdd(Independent),Poly);
                else FracturePanel(Pieces,Poly);
            }
        }
    };
    CutMesh(Body,0);
    int Id=-1;
    for(auto* Group:{&Legs,&Stabilators,&Ailerons,&Slats,&Flaps,&Rudders})
        for(auto& Panel:*Group) CutMesh(Panel.Get(),Id--);
    for(auto& Pair:Pieces){
        auto& Section=Pair.Value;
        FShard& D=Shards.AddDefaulted_GetRef();
        D.Offset=FoldSkin(Section);
        // Extremal support points give rotating pieces a contact footprint.
        for(int X=-1;X<=1;X++) for(int Y=-1;Y<=1;Y++) for(int Z=-1;Z<=1;Z++){
            if(!X && !Y && !Z) continue;
            const FVector Axis(X,Y,Z);
            FVector Best=Section.ProcVertexBuffer[0].Position;
            for(const auto& V:Section.ProcVertexBuffer)
                if((Axis|V.Position)>(Axis|Best)) Best=V.Position;
            D.Hull.AddUnique(Best);
            D.Radius=FMath::Max(D.Radius,Best.Size());
        }
        auto* Chunk=NewObject<UProceduralMeshComponent>(this);
        Chunk->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Chunk->SetVisibility(false);
        Chunk->SetProcMeshSection(0,Section);
        Chunk->SetMaterial(0,Burn);
        Chunk->RegisterComponent();
        Fragments.Add(Chunk);
    }
}
