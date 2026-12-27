#include "SkyJet.h"
#include "Archipelago.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"
#include "RHITypes.h"
#include "Misc/ConfigCacheIni.h"
#include "UnrealClient.h"

void ASkyJet::WeatherSettings(bool Save)
{
    const TCHAR* Section=TEXT("Skyfront.Weather");
    auto Option=[&](const TCHAR* Key,int& Value,int MaxValue){
        if(Save) GConfig->SetInt(Section,Key,Value,GGameUserSettingsIni);
        else GConfig->GetInt(Section,Key,Value,GGameUserSettingsIni);
        Value=FMath::Clamp(Value,0,MaxValue);
    };
    Option(TEXT("Preset"),Weather.Mode,10);
    Option(TEXT("Hour"),Weather.Hour,23);
    Option(TEXT("ClockRate"),Weather.Rate,2);
    if(Save) GConfig->Flush(false,GGameUserSettingsIni);
    else Weather.Clock=Weather.Hour;
}

void ASkyJet::UpdateRadar()
{
    using namespace SkyfrontSim::WX;
    if(!WX || !Extra[11] || !Cockpit || Screen!=Flying){
        RadarRow=0;
        NextSweep=0.;
        return;
    }
    if(RadarScan.Mode!=Weather.Mode){RadarRow=0;NextSweep=0.;}
    if(!RadarRow){
        if(Weather.Seconds<NextSweep)return;
        RadarScan=Weather;
        RadarPixels.SetNumUninitialized(Size*Size);
        NextSweep=Weather.Seconds+.64;
    }
    // A single frozen weather sample per scan. Publish all rows together.
    const int EndRow=FMath::Min(Size,RadarRow+32);
    paint(RadarScan,RadarPixels.GetData(),RadarRow,EndRow);
    RadarRow=EndRow;
    if(RadarRow<Size)return;
    RadarRow=0;
    if(!RadarOverlay){
        const auto Pixels=MakeArrayView(reinterpret_cast<uint8*>(RadarPixels.GetData()),Size*RowBytes);
        RadarOverlay=UTexture2D::CreateTransient(Size,Size,PF_B8G8R8A8,NAME_None,Pixels);
        if(!RadarOverlay)return;
        RadarOverlay->NeverStream=true;
        RadarOverlay->AddressX=RadarOverlay->AddressY=TA_Clamp;
        RadarOverlay->UpdateResource();
    }else if(RadarOverlay->GetResource()){
        // Both the region and the bytes must survive until the render thread consumes them.
        static const FUpdateTextureRegion2D Entire(0,0,0,0,Size,Size);
        auto Copy=MakeShared<TArray<Pixel>,ESPMode::ThreadSafe>(RadarPixels);
        RadarOverlay->UpdateTextureRegions(0,1,&Entire,RowBytes,4,reinterpret_cast<uint8*>(Copy->GetData()),
            [Copy](uint8*,const FUpdateTextureRegion2D*){});
    }else return;
    RadarMode=RadarScan.Mode;
}

void ASkyJet::UpdateWeather(double Dt)
{
    auto& Sky=Weather;
    Sky.Sample(East,North,Flight.Height,Dt);
    const bool InEye=Sky.Mode==5 && std::hypot(East-Sky.CentreX(),North-Sky.CentreY())<1430.;
    const int Mode=Sky.Mode<5?Sky.Mode:InEye?0:Sky.Local<.18?1:Sky.Mode==7 || Sky.Mode==8 || Sky.Mode==10?3:4;
    Sky.Advance(Dt,Flight.Height,Screen==Flying);
    Sky.discharge(East,North,Flight.Height);
    UpdateRadar();
    if(!LandingBeam){
        LandingBeam=NewObject<USpotLightComponent>(this);
        LandingBeam->SetupAttachment(Body);
        LandingBeam->SetRelativeLocationAndRotation({510,0,-58},FRotator(-4,0,0));
        LandingBeam->SetAttenuationRadius(13500.f);
        LandingBeam->SetOuterConeAngle(21.f);
        LandingBeam->SetInnerConeAngle(9.f);
        LandingBeam->SetCastShadows(false);
        LandingBeam->SetIntensityUnits(ELightUnits::Candelas);
        LandingBeam->SetIntensity(5800.f);
        LandingBeam->RegisterComponent();
        for(int K=0;K<2;++K){
            auto* Nav=NewObject<UPointLightComponent>(this);
            Nav->SetupAttachment(Body);
            Nav->SetRelativeLocation({-224,K?658.:-658.,26});
            Nav->SetLightColor(K?FLinearColor(.025f,1.f,.31f):FLinearColor(1.f,.018f,.006f));
            Nav->SetIntensity(95.f);
            Nav->SetAttenuationRadius(155.f);
            Nav->SetCastShadows(false);
            Nav->RegisterComponent();
            PositionLights.Add(Nav);
        }
    }
    const bool Dim=Sky.Sun()<.22 || Mode>=2;
    LandingBeam->SetVisibility(Dim && !Wrecked && Wheels.Extension>.6);
    for(int K=0;K<2;++K) PositionLights[K]->SetVisibility(!Wrecked && SpanLeft[K]>6.6);
    if(LastCloudSteps==Extra[2] && Sky.Mode<5 && LastSky==Mode && (LastLoad==Flight.Load || (std::abs(LastLoad)<2.7 && std::abs(Flight.Load)<2.7)) && LastGEffect==Detail[4] && FMath::Abs(LastClock-Sky.Clock)<.012 && LastFlash==Sky.Flash) return;
    const bool Changed=LastSky!=Mode;
    LastSky=Mode;
    LastClock=Sky.Clock;LastLoad=Flight.Load;LastGEffect=Detail[4];
    LastFlash=Sky.Flash;
    const float Dark=float(Sky.Night);
    const float SunUp=FMath::Max(0.f,float(Sky.Sun()));
    const float Warm=FMath::Clamp(1.f-SunUp*2.35f,0.f,1.f);
    const float Density[]={.006f,.014f,.029f,.095f,.042f};
    const float Energy[]={1.f,.56f,.31f,.45f,.13f};
    const float CloudBase[]={1.8f,1.05f,.7f,1.25f,.54f};
    const float Pulse=float(Sky.Flash);
    const auto Moon=FLinearColor(.29f,.49f,1.f);
    const auto Day=FMath::Lerp(FLinearColor(1.f,.94f,.85f),FLinearColor(1.f,.38f,.115f),Warm);
    const float Pitch=SunUp*49.f+5.f+Dark*21.f;
    Daylight->SetWorldRotation(FRotator(-Pitch,180.+(18.-Sky.Clock)*15.,0));
    Daylight->SetIntensity((2.4f+5.5f*SunUp)*Energy[Mode]*(1.f-Dark)+.51f*Dark+Pulse*4.f);
    Daylight->SetLightColor(FMath::Lerp(FMath::Lerp(Day,Moon,Dark),FLinearColor(.72f,.81f,1.f),Pulse));
    SkylightFill->SetIntensity((1.05f-.56f*Dark)*(Mode==4?.52f:1.f)+Pulse*.8f);
    if(Changed || Sky.Mode>=5 || LastCloudSteps!=Extra[2]){
        LastCloudSteps=Extra[2];
        WeatherCloud->SetViewSampleCountScale(.5f+.5f*Extra[2]);
        WeatherCloud->SetLayerBottomAltitude(CloudBase[Mode]);
        WeatherCloud->SetLayerHeight(Mode==0?2.45f:6.25f);
        WeatherFog->SetFogDensity(Density[Mode]+float(Sky.Mode>=5?.14*Sky.Local:0.));
        WeatherFog->SetFogHeightFalloff(Mode==3?.42f:.085f);
        const bool Whiteout=Sky.Mode==7 || Sky.Mode==8;
        WeatherFog->SetStartDistance(Mode==0?20000.f:Whiteout?FMath::Lerp(1800.f,12.f,float(Sky.Local)):2200.f);
    }
    const auto MistTint=Sky.Mode==10?FLinearColor(.29,.26,.24):Sky.Mode==7?FLinearColor(.85,.33,.09):Sky.Mode==8?FLinearColor(.92,.95,1.):FMath::Lerp(FLinearColor(.32f,.42f,.54f),FLinearColor(.68f,.27f,.12f),Warm);
    WeatherFog->SetFogInscatteringColor(FMath::Lerp(MistTint*Energy[Mode],Moon*.044f,Dark));
    auto& Grade=View->PostProcessSettings;
    Grade.AutoExposureBias=-.42f-.71f*Dark+.42f*Warm*(1.f-Dark)-.36f*(Mode==4)-.35f*(Mode==2)+.32f*Pulse;
    Grade.bOverride_ColorOffset=true;
    const double Lift=.019*Dark+.009*Warm;
    Grade.ColorOffset=FVector4(Lift*.45,Lift*.69,Lift,0.);
    Grade.bOverride_BloomIntensity=true;
    Grade.BloomIntensity=.42f+.48f*Dark;
    Grade.ColorSaturation=FVector4(1.,1.,1.,Mode==2 || Mode==4?.52:Mode>=1?.8:.99);
    Grade.bOverride_ColorGain=true;
    const double Blackout=Cockpit && Detail[4]?std::clamp((Flight.Load-5.8)/4.,0.,.86):0.;
    const double Redout=Cockpit && Detail[4]?std::clamp((-Flight.Load-2.7)/3.,0.,.77):0.;
    Grade.ColorGain=FVector4((1.-Dark*.37)*(1.-Blackout),(1.-Dark*.18)*(1.-Blackout-Redout),1.-Blackout-Redout,1.);
}

void ASkyJet::WeatherTrial()
{
    const int N=WeatherFrame++;
    const int Index=(N-1)/130;
    if(Index>=9){FPlatformMisc::RequestExit(false);return;}
    const int Modes[]={0,0,1,3,2,4,0,2,2};
    const int Hours[]={6,18,14,9,13,16,23,14,14};
    const TCHAR* Shots[]={TEXT("Dawn"),TEXT("Sunset"),TEXT("Overcast"),TEXT("Fog"),
                          TEXT("Rain"),TEXT("Storm"),TEXT("Night"),TEXT("FlyRain"),TEXT("SideRain")};
    if(N%130==1){
        Screen=Index==0?Start:Flying;
        WeatherOpen=Screen==Start;
        MenuTime=5.f;
        Weather.Mode=Modes[Index];
        Weather.Clock=Hours[Index];
        if(Index<8) Weather.Seconds=Index==5?14.16:4.;
        if(Index==0){View->SetWorldLocationAndRotation({-2450,-1260,565},FRotator(-8,14,0));}
        SetCockpit(Index==4 || Index==8);
        if(Index==7){
            Flight={}; Flight.Speed=153.; Flight.Height=360.; Flight.Grounded=false;
            Flight.Axes.Reset(0.,0.);
            East=-1300.; North=0.; Power=.76;
        }
    }
    if(N%130==116){
        UE_LOG(LogTemp,Display,TEXT("SKYWEATHER %s preset=%d hour=%.1f"),Shots[Index],Weather.Mode,Weather.Clock);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/
            TEXT("../../Builds/Weather")/(FString(Shots[Index])+TEXT(".png"))),false,false);
    }
}


// Every weather primitive has a depth-tested world position. UVs describe only
// the local cross-section of a falling drop, ripple, bead, star or discharge.
void ASkyJet::PlaceWeather()
{
    if(!WeatherFX) return;
    const auto& Sky=Weather;
    const double T=Sky.Seconds;
    const FVector Eye=View->GetComponentLocation();
    const auto Airframe=Body->GetComponentTransform();
    const double Wet=Sky.Rain;
    if(WetSurface){
        const double Wetness=Sky.Mode==4?1.:Sky.Mode==2?.82:Sky.Mode==8?.36*Sky.Local:Wet;
        WetSurface->SetScalarParameterValue(TEXT("Wetness"),float(Wetness));
        if(Wetness>0.)WetSurface->SetScalarParameterValue(TEXT("Seconds"),float(T));
    }
    const bool Stars=Sky.Night>.05 && Sky.Mode==0;
    bool FirePlume=false;
    for(const auto& Depot:Network.stock)FirePlume|=!Depot.refinery;
    WeatherFX->SetVisibility(FirePlume || Sky.Mode==10 || Sky.Mode==7 || Sky.Ice>.02 || Wet>0 || Stars || Sky.Flash>0. || Sky.Mode==6 || Sky.Mode==5);
    if(!WeatherFX->IsVisible()) return;
    TArray<FVector> P;
    TArray<FVector2D> UV,Style;
    P.Reserve(32000); UV.Reserve(32000); Style.Reserve(32000);
    auto Quad=[&](FVector Centre,FVector U,FVector V,double Type,double Opacity){
        const FVector C=Centre-Eye;
        P.Append({C-U-V,C+U-V,C+U+V,C-U+V});
        UV.Append({{0,0},{1,0},{1,1},{0,1}});
        for(int J=0;J<4;++J) Style.Emplace(Type,Opacity);
    };
    FRandomStream Random(56839);
    // Follow the same moving centre as the WX map and local wind sampler.
    if(Sky.Mode==6 || Sky.Mode==5){
        const double X=Sky.CentreX(),Y=Sky.CentreY();
        const double Z=SkyfrontSim::GroundAt(X,Y);
        const bool Funnel=Sky.Mode==6;
        const int Samples=(Funnel?1700:2700)>>(2-Extra[2]);
        for(int I=0;I<Samples;I++){
            const double U=Random.FRand();
            const double A=Funnel?Random.FRand()*2*PI+T*(1.9-U)+U*5.:
                (I%3)*2.*PI/3.+U*5.7+T*.022+.14*Random.FRand();
            const double R=Funnel?(52.+U*U*371.+23.*Random.FRand()):2300.+U*10000.+Random.FRand()*485.;
            const double H=Funnel?U*930.:180.+Random.FRand()*810.;
            const FVector Centre((X+R*cos(A)+U*110.)*100.,(Y+R*sin(A))*100.,(Z+H)*100.);
            const FVector Axis=FVector::CrossProduct(Centre-Eye,FVector::UpVector).GetSafeNormal();
            const double Size=Funnel?2600.+U*5300.:37000.;
            Quad(Centre,Axis*Size,FVector::UpVector*Size*.76,0,Funnel?.095:.074);
        }
    }
    // Condensation, spray and dust share world coordinates with the weather model.
    if(Sky.Mode==6){
        const double X=Sky.CentreX(),Y=Sky.CentreY(),Z=SkyfrontSim::GroundAt(X,Y);
        const bool AtSea=Z<=SkyfrontSim::Sea;
        for(int I=0;I<(820>>(2-Extra[2]));I++){
            const double Age=std::fmod(T*.34+Random.FRand(),1.);
            const double Theta=I*2.39+T*(1.9-Age);
            const double Radius=(80.+Random.FRand()*185.)*(1.-Age*.65);
            const FVector At=FVector(X+Radius*cos(Theta),Y+Radius*sin(Theta),Z+Age*(AtSea?160.:78.))*100.;
            const FVector Axis=FVector::CrossProduct(At-Eye,FVector::UpVector).GetSafeNormal();
            Quad(At,Axis*(AtSea?370.:120.),FVector::UpVector*(AtSea?1800.:250.),0,.47*(1.-Age));
        }
    }
    if(Sky.Mode==7){
        for(int I=0;I<(1450>>(2-Extra[2]));I++){
            const double Y=Eye.Y*.01+Random.FRandRange(-7800,7800);
            const double Z=Random.FRand()*1450.;
            const double X=Sky.front(Y)+460.*sin(.004*Z+T*.13)+Random.FRandRange(-550,550);
            Quad({100.*X,100.*Y,Z*100.},{0.,23000.,0.},{0.,0.,29000.},0,.065);
        }
    }
    auto Plume=[&](double X,double Y,double BaseZ,double Scale){
        if(std::hypot(X-Eye.X*.01,Y-Eye.Y*.01)>36000.)return;
        for(int I=0;I<(650>>(2-Extra[2]));I++){
            const double Age=std::fmod(T*.024+Random.FRand(),1.);
            const double H=4000.*Age,R=(100.+H*.31)*Random.FRand(),Theta=T*.21+I*2.39;
            const FVector At=FVector(X+Scale*(.3*H+R*cos(Theta)),Y+Scale*(1.5*H+R*sin(Theta)),BaseZ+Scale*H)*100.;
            const FVector Axis=FVector::CrossProduct(At-Eye,FVector::UpVector).GetSafeNormal();
            const double Size=(22000.+H*26.)*Scale;
            Quad(At,Axis*Size,FVector::UpVector*Size*.85,0,.13*(1.-Age));
        }
    };
    if(Sky.Mode==10)Plume(Sky.VentX,Sky.VentY,Sky.ventAltitude(),1.);
    for(int K=0;K<6;K++)if(!Network.stock[K].refinery)
        Plume(RiverOps::Ports[K].x-340.,RiverOps::Ports[K].y+355.,1.,.17);
    if(Sky.Mode==5 && Eye.Z<150000. && Sky.Local>.2){
        const double SeaZ=SkyfrontSim::Sea*100.;
        for(int I=0;I<(520>>(2-Extra[2]));I++){
            const double X=Eye.X+Random.FRandRange(-180000,180000);
            const double Y=Eye.Y+Random.FRandRange(-180000,180000);
            if(SkyfrontSim::GroundAt(X*.01,Y*.01)>SkyfrontSim::Sea)continue;
            const double Age=std::fmod(T*.7+Random.FRand(),1.);
            const double H=Sky.Local*sin(Age*PI);
            Quad({X,Y+Age*1900.,SeaZ+H*290.},{1600.,0.,0.},{0.,330.,H*400.},0,.6*H);
        }
    }
    if(Cockpit && Sky.Ice>.02){
        for(int I=0;I<310;I++){
            const double A=(I%2?1.:-1.)*(1.02-.21*Sky.Ice*Random.FRand());
            const double B=Random.FRandRange(-.15,.84);
            const FVector Axis=Airframe.TransformVectorNoScale({-sin(A),cos(A),0.});
            const FVector Pos=Airframe.TransformPosition({451.+81.*cos(A)*cos(B),81.*sin(A)*cos(B),149.+81.*sin(B)});
            Quad(Pos,Axis*1.6,Airframe.TransformVectorNoScale(FVector::UpVector)*3.,2,.76*Sky.Ice);
        }
    }
    if(Stars){
        for(int I=0;I<2200;++I){
            const double Phi=Random.FRand()*2.*PI;
            const double Z=.08+.92*Random.FRand(),R=sqrt(1.-Z*Z);
            const FVector Ray(R*cos(Phi),R*sin(Phi),Z);
            const double Radius=1500.+2500.*Random.FRand();
            const auto Axis=FVector::CrossProduct(Ray,FVector::UpVector).GetSafeNormal();
            Quad(Eye+Ray*2400000.,Axis*Radius,FVector::CrossProduct(Axis,Ray)*Radius,3,Sky.Night*.6);
        }
    }
    if(Wet>0){
        // Tile two independent rain volumes in world space. Their wrapping
        // boundaries follow the eye, but motion within the cells never does.
        const FVector Relative(Sky.AlongWind()*100.,Sky.Wind()*100.,Sky.Mode==8?-180.:-1050.);
        const auto AircraftVelocity=FVector(cos(Heading)*Flight.Speed,sin(Heading)*Flight.Speed,Flight.Climb)*100.;
        for(int Layer=0;Layer<2;++Layer){
            const double Span=Layer?5800.:1450.;
            auto Wrap=[Span](double D){ return D-Span*floor(D/Span+.5); };
            const int Count=(Layer?3800:2700)>>(2-Extra[2]);
            for(int I=0;I<Count;++I){
                const double Speed=.73+.58*Random.FRand();
                const FVector Velocity=Relative*Speed;
                const double X=Span*Random.FRand()+36.*sin(.75*T+I);
                const double Y=Span*Random.FRand()+Velocity.Y*T;
                const double Z=Span*Random.FRand()+Velocity.Z*T;
                const FVector D(Wrap(X-Eye.X),Wrap(Y-Eye.Y),Wrap(Z-Eye.Z));
                FVector Centre=Eye+D;
                // Empty cockpit volume, including when looking down at the panel.
                const bool Inside=Cockpit && FVector::DistSquared(Centre,Eye)<105.*105.;
                const double Atten=FMath::Clamp((.51-D.GetAbsMax()/Span)*9.,0.,1.);
                const double Fade=Inside?0.:Atten*(Layer?.47:.73)*sqrt(Wet);
                FVector Trail=(Velocity-AircraftVelocity).GetClampedToMaxSize(4700.)*.006;
                const FVector Width=FVector::CrossProduct(D,Trail).GetSafeNormal()*(Layer?1.32:.55);
                if(Sky.Mode==8) Trail=Trail.GetClampedToMaxSize(3.);
                Quad(Centre,Width,Trail,0,Fade);
            }
        }
        // Short-lived expanding impact crowns on the actual runway plane.
        if(Eye.Z<11000. && SkyfrontSim::OnRunway(.01*Eye.X,.01*Eye.Y)){
            for(int I=0;I<850;++I){
                const double Phase=T*2.9+Random.FRand();
                const double Age=Phase-floor(Phase);
                const double X=Random.FRand()*9200.+floor(Phase)*2833.;
                const double Y=Random.FRand()*6000.+floor(Phase)*1333.;
                const double PX=X-9200.*floor((X-Eye.X)/9200.+.5);
                const double PY=Y-6000.*floor((Y-Eye.Y)/6000.+.5);
                const double Radius=1.+Age*15.;
                Quad({PX,PY,2.4},{Radius,0,0},{0,Radius,0},1,
                     !SkyfrontSim::OnRunway(.01*PX,.01*PY) ?0.:Wet*.72*(1.-Age));
            }
        }
        if(Cockpit){
            // Spherical cap in eye-local aircraft coordinates, independent of free look.
            Random.Initialize(782);
            for(int I=0;I<425;++I){
                const double Azimuth=(Random.FRand()-.5)*2.12;
                const double Cycle=T*(.08+Random.FRand()*.22)+Random.FRand();
                const double Age=Cycle-floor(Cycle);
                const double Slope=FMath::Clamp(Flight.Speed/80.,0.,1.);
                const double Tilt=.04+Random.FRand()*.62+(.5-Age)*(.12-.28*Slope+.018*std::clamp(Flight.Load-1.,-4.,6.));
                const double Radius=.065+.37*FMath::Square(Random.FRand());
                const FVector Ray(cos(Azimuth)*cos(Tilt),sin(Azimuth)*cos(Tilt),sin(Tilt));
                const FVector Side(-sin(Azimuth),cos(Azimuth),0.);
                const FVector Centre=Airframe.TransformPosition(FVector(451,0,149)+Ray*73.);
                Quad(Centre,Airframe.TransformVectorNoScale(Side)*Radius,
                     Airframe.TransformVectorNoScale(FVector::CrossProduct(Ray,Side))*Radius*(1.+Slope),
                     2,sqrt(Wet)*FMath::Min(1.,sin(PI*Age)*2.5));
            }
        }
    }
    if(Sky.Flash>0.){
        Random.Initialize(7421+int(T/16.));
        const FVector Start(Sky.boltX*100.,Sky.boltY*100.,Sky.boltTop*100.);
        const FVector EndPoint=Sky.sheet?FVector(Start.X-124000.,Start.Y+56000.,Sky.boltBase*100.):
            FVector(Start.X,Start.Y,Sky.boltBase*100.);
        FVector A=Start;
        const FVector ToEye=(Eye-Start).GetSafeNormal();
        const FVector Side=FVector::CrossProduct(ToEye,(EndPoint-Start).GetSafeNormal()).GetSafeNormal();
        const FVector Across=FVector::CrossProduct(Side,ToEye).GetSafeNormal();
        for(int I=0;I<32;++I){
            const double U=(I+1)/32.;
            const FVector Offset(Random.FRandRange(-2600,2600),Random.FRandRange(-1850,1850),Random.FRandRange(-900,900));
            const FVector B=FMath::Lerp(Start,EndPoint,U)+Offset*std::sin(U*PI);
            Quad((A+B)*.5,Side*184.,(B-A)*.56,4,Sky.Flash);
            if(I<20 && I%5==1){
                const double Width=47900.-I*1170.;
                Quad(A,Side*Width,Across*Width,0,.26*Sky.Flash);
            }
            if(I%5==1){
                FVector Fork=A;
                for(int J=0;J<6;++J){
                    const FVector End=Fork+FVector(250,Random.FRandRange(380,1650),-1400);
                    Quad((Fork+End)*.5,Side*74.,(End-Fork)*.54,4,Sky.Flash*.46);
                    Fork=End;
                }
            }
            A=B;
        }
    }
    WeatherFX->SetWorldLocation(Eye);
    auto* Old=WeatherFX->GetProcMeshSection(0);
    if(!Old || Old->ProcVertexBuffer.Num()!=P.Num()){
        TArray<int32> Faces;
        Faces.Reserve(P.Num()/4*6);
        for(int I=0;I<P.Num();I+=4) Faces.Append({I,I+2,I+1,I,I+3,I+2});
        WeatherFX->CreateMeshSection(0,P,Faces,{},UV,Style,{},{},{},{},false);
    }else WeatherFX->UpdateMeshSection(0,P,{},UV,Style,{},{},{},{});
}
