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

// Close both skins against a recessed web. Match the dihedral stations in naval_wing.py.
void WingWeb(FProcMeshSection& Out,FProcMeshVertex A,FProcMeshVertex B,double Side)
{
    auto Inner=[Side](FProcMeshVertex V){
        const double Y=FMath::Abs(V.Position.Y);
        V.Position.Z=Y<456.?43.7-(Y-196.)*15.3/260.:28.4-(Y-456.)*13.8/212.1;
        V.Position.Z+=3.*sin(V.Position.X*.27);
        // Leave raised stiffeners between the recessed panels.
        V.Position.Y-=Side*(1.+4.*FMath::Abs(sin(V.Position.X*.078)));
        V.UV3={.25,.78};
        return V;
    };
    A.Normal=B.Normal=FVector(.038,Side,0.).GetSafeNormal();
    A.UV3=B.UV3=FVector2D(1.,.2);
    const auto C=Inner(B),D=Inner(A);
    FPanel Quad;
    Quad.Append({A,B,C,D});
    StorePanel(Out,Quad);
    // Upper and lower contour edges may be wound in either direction.
    Quad.Reset();
    Quad.Append({D,C,B,A});
    StorePanel(Out,Quad);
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
    Burn->SetScalarParameterValue(TEXT("Cooling"),0.f);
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
        }
        // A folded skin can lie entirely to one side of the original box centre.
        // Place the pivot inside its support hull without moving the rendered mesh.
        FVector Pivot=FVector::ZeroVector;
        for(const auto& P:D.Hull) Pivot+=P;
        Pivot/=D.Hull.Num();
        D.Offset+=Pivot;
        D.Radius=0.;
        for(auto& P:D.Hull){
            P-=Pivot;
            D.Radius=FMath::Max(D.Radius,P.Size());
        }
        for(auto& V:Section.ProcVertexBuffer) V.Position-=Pivot;
        Section.SectionLocalBox=Section.SectionLocalBox.ShiftBy(-Pivot);
        auto* Chunk=NewObject<UProceduralMeshComponent>(this);
        Chunk->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Chunk->SetVisibility(false);
        Chunk->SetProcMeshSection(0,Section);
        Chunk->SetMaterial(0,Burn);
        Chunk->RegisterComponent();
        Fragments.Add(Chunk);
    }
    LooseStart=Fragments.Num();
}

void ASkyJet::ClearShards()
{
    for(auto* Part:Fragments) Part->DestroyComponent();
    Fragments.Reset();
    Shards.Reset();
}

void ASkyJet::RepairJet()
{
    Systems={};
    for(int K=0;K<2;++K) Nozzles->SetMeshSectionVisible(K,true);
    for(auto& Fire:Flames) Fire->SetVisibility(false);
    if(!Damaged) return;
    ClearShards();
    for(auto& S:SavedSkin){
        if(S.Original.ProcIndexBuffer.IsEmpty()) S.Mesh->ClearMeshSection(S.Index);
        else S.Mesh->SetProcMeshSection(S.Index,S.Original);
    }
    SavedSkin.Reset();
    for(int K=0;K<2;++K){
        SpanLeft[K]=6.85;
        LostFin[K]=LostTail[K]=false;
    }
    Damaged=false;
    PrepareWreck();
}

// Region 0 is a spanwise wing station, 1 the fin, 2 the stabilator.
void ASkyJet::CutPart(int Side,int Region,double Limit,FQuat Pose)
{
    const double Sign=Side?1.:-1.;
    auto* Piece=NewObject<UProceduralMeshComponent>(this);
    Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    FBox Box(ForceInit);
    auto Split=[&](UProceduralMeshComponent* Mesh){
        FProcMeshSection RootWeb,TipWeb;
        for(int I=0;I<Mesh->GetNumSections();++I){
            auto* Src=Mesh->GetProcMeshSection(I);
            if(!Src || Src->ProcIndexBuffer.IsEmpty()) continue;
            FProcMeshSection Kept,Lost;
            auto Distance=[&](FVector P){
                if(Region==2) return 1.;
                if(Region==1) return FMath::Min(P.Z-92.,P.Y*Sign-60.);
                return P.Y*Sign-Limit*100.+.038*(P.X+180.);
            };
            for(int T=0;T<Src->ProcIndexBuffer.Num();T+=3){
                auto V=[&](int J)->const FProcMeshVertex& {return Src->ProcVertexBuffer[Src->ProcIndexBuffer[T+J]];};
                FPanel A,B,Edges;
                const double X=(V(0).Position.X+V(1).Position.X+V(2).Position.X)/3.;
                if(Mesh==Body && (Region==1?X> -340.:X< -400.)){
                    A.Append({V(0),V(1),V(2)});
                }else for(int J=0;J<3;J++){
                    auto& Prev=V((J+2)%3);
                    auto& Cur=V(J);
                    const double U=Distance(Prev.Position),W=Distance(Cur.Position);
                    if((U>0)!=(W>0)){
                        auto Edge=SplitEdge(Prev,Cur,U/(U-W));
                        Edge.Position.Z+=3.*sin(Edge.Position.X*.27);
                        A.Add(Edge); B.Add(Edge); Edges.Add(Edge);
                    }
                    (W>0?B:A).Add(Cur);
                }
                if(Region==0 && Edges.Num()==2 && Mesh->GetMaterial(I)!=Burn.Get()){
                    WingWeb(RootWeb,Edges[0],Edges[1],Sign);
                    WingWeb(TipWeb,Edges[0],Edges[1],-Sign);
                }
                if(A.Num()>=3) StorePanel(Kept,A);
                if(B.Num()>=3) StorePanel(Lost,B);
            }
            if(Lost.ProcIndexBuffer.IsEmpty()) continue;
            if(!SavedSkin.ContainsByPredicate([&](const FSavedSkin& S){return S.Mesh==Mesh && S.Index==I;}))
                SavedSkin.Add(FSavedSkin{Mesh,I,*Src});
            for(auto& V:Kept.ProcVertexBuffer) Kept.SectionLocalBox+=V.Position;
            if(Kept.ProcVertexBuffer.IsEmpty()) Kept.SectionLocalBox+=FVector::ZeroVector;
            Mesh->SetProcMeshSection(I,Kept);
            for(auto& V:Lost.ProcVertexBuffer){
                if(Mesh!=Body) V.Position=Mesh->GetRelativeTransform().TransformPosition(V.Position);
                Box+=V.Position;
            }
            const int N=Piece->GetNumSections();
            Piece->SetProcMeshSection(N,Lost);
            Piece->SetMaterial(N,Mesh->GetMaterial(I));
        }
        if(!RootWeb.ProcIndexBuffer.IsEmpty()){
            int Slot=0;
            while(Slot<Mesh->GetNumSections()){
                auto* Saved=SavedSkin.FindByPredicate([&](const FSavedSkin& S){return S.Mesh==Mesh && S.Index==Slot;});
                if(Mesh->GetProcMeshSection(Slot)->ProcIndexBuffer.IsEmpty() && (!Saved || Saved->Original.ProcIndexBuffer.IsEmpty())) break;
                ++Slot;
            }
            if(!SavedSkin.ContainsByPredicate([&](const FSavedSkin& S){return S.Mesh==Mesh && S.Index==Slot;}))
                SavedSkin.Add(FSavedSkin{Mesh,Slot,{}});
            for(auto& V:RootWeb.ProcVertexBuffer) RootWeb.SectionLocalBox+=V.Position;
            Mesh->SetProcMeshSection(Slot,RootWeb);
            Mesh->SetMaterial(Slot,Burn);
            if(Mesh!=Body) for(auto& V:TipWeb.ProcVertexBuffer)
                V.Position=Mesh->GetRelativeTransform().TransformPosition(V.Position);
            const int N=Piece->GetNumSections();
            Piece->SetProcMeshSection(N,TipWeb);
            Piece->SetMaterial(N,Burn);
            if(ImpactTest && Mesh==Body)
                UE_LOG(LogTemp,Display,TEXT("SKYIMPACT wing web vertices=%d"),RootWeb.ProcVertexBuffer.Num());
        }
    };
    if(Region!=2) Split(Body);
    if(Region==0){
        Split(Ailerons[Side]); Split(Slats[Side]); Split(Flaps[Side]);
    }else if(Region==1) Split(Rudders[Side]);
    else Split(Stabilators[Side]);
    if(!Box.IsValid){Piece->DestroyComponent();return;}
    auto& D=Shards.AddDefaulted_GetRef();
    D.Offset=Box.GetCenter();
    D.Radius=Box.GetExtent().Size();
    for(int I=0;I<Piece->GetNumSections();I++){
        FProcMeshSection Section=*Piece->GetProcMeshSection(I);
        for(auto& V:Section.ProcVertexBuffer){
            V.Position-=D.Offset;
            Section.SectionLocalBox+=V.Position;
        }
        Piece->SetProcMeshSection(I,Section);
    }
    for(int I=0;I<8;I++) D.Hull.Add(Box.GetExtent()*FVector(I&1?1.:-1.,I&2?1.:-1.,I&4?1.:-1.));
    D.Position=FVector(East,North,Flight.Height+1.6)*100.+Pose.RotateVector(D.Offset);
    D.Rotation=Pose;
    D.Velocity=CrashVelocity*.24+Pose.RotateVector({0,Sign*410.,135.});
    D.Spin=Pose.RotateVector({Sign*5.,2.,-Sign*3.});
    Piece->SetWorldLocationAndRotation(D.Position,D.Rotation);
    Piece->RegisterComponent();
    Fragments.Add(Piece);
}

bool ASkyJet::Strike(FVector Local,EHitKind Kind,FQuat Pose)
{
    const int K=Local.Y>0;
    const double Span=FMath::Abs(Local.Y);
    if(Span<1.1) return true;
    if(Local.X< -4.){
        const bool Fin=Local.Z>1.;
        bool& Lost=Fin?LostFin[K]:LostTail[K];
        if(Lost) return false;
        Lost=true;
        CutPart(K,Fin?1:2,0.,Pose);
    }else{
        const double Severity=FMath::Clamp(CrashVelocity.Size()/18000.,.1,1.4);
        const double Tear=Severity*(Kind==EHitKind::Tree?.39:Kind==EHitKind::Ground?.25:.75);
        const double Limit=FMath::Clamp(Span-.3-Tear,2.1,6.45);
        if(Span<1.95 && Kind!=EHitKind::Tree) return true;
        if(Limit>=SpanLeft[K]-.01) return false;
        SpanLeft[K]=Limit;
        Systems.WingHit(K,Limit);
        CutPart(K,0,Limit,Pose);
    }
    Damaged=true;
    Flight.Speed*=Kind==EHitKind::Tree?.986:.952;
    if(ImpactTest) UE_LOG(LogTemp,Display,TEXT("SKYIMPACT local side=%d span=%.2f"),K,SpanLeft[K]);
    return false;
}
