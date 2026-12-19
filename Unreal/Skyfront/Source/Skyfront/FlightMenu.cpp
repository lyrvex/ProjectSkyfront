#include "SkyJet.h"
#include "Camera/CameraComponent.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnrealClient.h"

namespace {
constexpr float IntroLength=5.f;
constexpr float Row=59.f;
constexpr float Top=291.f;
constexpr float OptionsTop=225.f;
constexpr float Left=70;
constexpr float Width=335.f;
float ScaleFor(float W,float H){return FMath::Max(.01f,FMath::Min(W/1280.f,H/720.f));}
}

bool ASkyJet::HandleMenu(APlayerController* PC,float Dt)
{
    auto Press=[PC](FKey K){return PC->WasInputKeyJustPressed(K);};
    const bool Test=FParse::Param(FCommandLine::Get(),TEXT("SkyMenuTest"));
    if(Test){
        ++MenuFrame;
        const TCHAR* Shot=nullptr;
        switch(MenuFrame){
        case 165: Shot=TEXT("Intro"); break;
        case 350: Shot=TEXT("Start"); break;
        case 400: Shot=TEXT("Controls"); break;
        case 461: Shot=TEXT("Settings"); break;
        case 490: Shot=TEXT("Flight"); break;
        case 550: Shot=TEXT("Pause"); break;
        case 620: Shot=TEXT("Resume"); break;
        case 650: FPlatformMisc::RequestExit(false); break;
        }
        if(Shot) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(
            FPaths::ProjectDir()/TEXT("../../Builds/Menu")/(FString(Shot)+TEXT(".png"))),false,false);
        Dt=1.f/60;
    }
    const bool Escape=Press(EKeys::Escape) || MenuFrame==420 || MenuFrame==470 || MenuFrame==520 || MenuFrame==580;
    const bool Click=Press(EKeys::LeftMouseButton);
    const bool Accept=Press(EKeys::Enter) || Press(EKeys::SpaceBar) || MenuFrame==370 || MenuFrame==440 || MenuFrame==480;
    auto Cursor=[PC](bool Show){
        PC->bShowMouseCursor=Show;
        if(Show) PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false).SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock));
        else PC->SetInputMode(FInputModeGameOnly());
    };
    if(Screen==Flying){
        if(!Escape) return false;
        Screen=Paused;
        Selection=0;
        Cursor(true);
        return true;
    }
    if(!MenuInitialized){Cursor(true);MenuInitialized=true;}
    if(Screen!=Paused){
        MenuTime+=FMath::Min(Dt,.1f);
        const float T=FMath::Clamp(MenuTime/IntroLength,0.f,1.f);
        const double Ease=T*T*(3.-2.*T);
        const double Angle=FMath::DegreesToRadians(-137.+95.*Ease+4.*FMath::Sin(FMath::Max(0.f,MenuTime-IntroLength)*.2f));
        const FVector Eye(2050.*cos(Angle),2050.*sin(Angle),790.-420.*Ease);
        const FRotator Aim=(FVector(0,0,180)-Eye).Rotation();
        View->SetWorldLocationAndRotation(Eye,Aim+FRotator(0,-12.*Ease,0));
        View->SetFieldOfView(57.f+8.f*Ease);
        if(Screen==Intro){
            if(T>=1 || Escape || Click || Accept){
                MenuTime=IntroLength;
                Screen=Start;
            }
            return true;
        }
    }
    const bool Pause=Screen==Paused;
    const int Count=OptionsOpen?6:Help?1:(Pause?5:4);
    int W=0,H=0;
    PC->GetViewportSize(W,H);
    float X=0,Y=0;
    int Hover=-1;
    float Pointer=0;
    if(PC->GetMousePosition(X,Y)){
        const float S=ScaleFor(W,H);
        const float LocalX=X/S-Left, LocalY=(Y-H*.5f)/S+360-(OptionsOpen?OptionsTop:Help?531:Top);
        Pointer=LocalX;
        const int I=FMath::FloorToInt(LocalY/Row);
        if(LocalX>=0 && LocalX<=(OptionsOpen?425.f:Width) && I>=0 && I<Count && LocalY-I*Row<49) Hover=I;
        if(Hover>=0 && (X!=LastX || Y!=LastY || Click)) Selection=Hover;
        LastX=X; LastY=Y;
    }
    if(Press(EKeys::Down) || Press(EKeys::S) || MenuFrame==365 || MenuFrame==427 || MenuFrame==433) Selection=(Selection+1)%Count;
    if(Press(EKeys::Up) || Press(EKeys::W)) Selection=(Selection+Count-1)%Count;
    if(OptionsOpen){
        const bool Pick=Click && Hover>=0;
        if(Escape || (Selection==5 && (Accept || Pick))){
            Settings(true);
            OptionsOpen=false;
            Selection=0;
        }else if(Selection<5){
            int Delta=int(Press(EKeys::Right) || Press(EKeys::D) || MenuFrame==450)
                -int(Press(EKeys::Left) || Press(EKeys::A));
            if(Pick) Delta=Pointer<298?-1:1;
            if(Delta){
                int& Level=Options[Selection];
                Level=FMath::Clamp(Level+Delta*(Selection==3?10:5),MinSetting(Selection),MaxSetting(Selection));
            }
        }
        return true;
    }
    if(!Accept && !(Click && Hover>=0) && !Escape) return true;
    if(Help){Help=false;Selection=0;return true;}
    if(Escape && !Pause) return true;
    const int Action=Escape?0:Selection;
    if(Action==1){Help=true;Selection=0;return true;}
    if(Action==2){
        Options[3]=FMath::RoundToInt(Sensitivity*100.);
        OptionsOpen=true;
        Selection=0;
        return true;
    }
    if(Action==Count-1){
        UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
        return true;
    }
    RestartFromMenu=Pause && Action==3;
    Screen=Flying;
    Cursor(false);
    return false;
}

void ASkyHUD::DrawMenu(const ASkyJet& J)
{
    const float W=Canvas->SizeX,H=Canvas->SizeY,S=ScaleFor(W,H),Y0=H*.5f-360*S;
    const FLinearColor Ink(.004f,.012f,.022f), Ice(.83f,.94f,1.f), Mint(.15f,.93f,.77f), Muted(.49f,.65f,.73f);
    auto Box=[&](float X,float Y,float A,float B,FLinearColor C){DrawRect(C,X*S,Y0+Y*S,A*S,B*S);};
    auto Text=[&](const FString& T,float X,float Y,float K,FLinearColor C){DrawText(T,C,X*S,Y0+Y*S,nullptr,K*S);};
    auto Line=[&](float A,float B,float X,float Y,float D,FLinearColor C){DrawLine(A*S,Y0+B*S,X*S,Y0+Y*S,C,D*S);};
    // Slanted monoline lettering in a 6 x 9 unit grid.
    auto Logo=[&](float X,float Y,float K){
        const char* Strokes[]={"60100103145465685909","0009:600469","003439:6034","600009:0454","09005061645404:3469","105061685919080110","09006960","0060:3039"};
        for(auto Path:Strokes){
            float PX=0,PY=0;bool Pen=false;
            while(*Path){
                if(*Path==':'){++Path;Pen=false;continue;}
                float U=*Path++-'0',V=*Path++-'0';
                float A=X+(U+(9-V)*.18f)*K,B=Y+V*K;
                if(Pen) Line(PX,PY,A,B,1.25f*K,Ice);
                PX=A;PY=B;Pen=true;
            }
            X+=9*K;
        }
    };
    if(J.Screen==ASkyJet::Intro){
        const float T=J.MenuTime;
        DrawRect({0,0,0,FMath::Clamp(1.f-T*1.6f,0.f,1.f)},0,0,W,H);
        DrawRect(Ink,0,0,W,H*.085f);
        DrawRect(Ink,0,H*.915f,W,H*.085f);
        Box(0,718,W/S*T/IntroLength,2,Mint);
        Text(TEXT("ENTER   /   ÜBERSPRINGEN"),W/S-235,679,1.05f,Muted);
        if(T>1.3f){
            DrawRect({.001f,.005f,.011f,.52f},0,0,W,H);
            Logo(W/S*.5f-280,312,8);
            Box(W/S*.5f-140,422,FMath::Min(280.f,(T-1.3f)*160),2,Mint);
        }
        return;
    }
    const bool Pause=J.Screen==ASkyJet::Paused;
    if(Pause) DrawRect({0,.004f,.01f,.56f},0,0,W,H);
    for(int I=0;I<160;++I){
        auto C=Ink;
        C.A=.97f*(1.f-FMath::SmoothStep(.25f,1.f,I/160.f));
        DrawRect(C,I*5*S,0,5*S+.25f,H);
    }
    Box(Left,71,31,3,Mint);
    Text(Pause?TEXT("FLUGPAUSE"):TEXT("NAVAL  E     /     FREIER FLUG"),Left+46,62,1.12f,Mint);
    Logo(Left,122,5.6f);
    const TCHAR* Items[]={Pause?TEXT("Weiterfliegen"):TEXT("Flug starten"),TEXT("Steuerung"),TEXT("Einstellungen"),Pause?TEXT("Neu starten"):TEXT("Beenden"),TEXT("Beenden")};
    if(J.OptionsOpen){
        const TCHAR* Labels[]={TEXT("Gesamtlautstärke"),TEXT("Menümusik"),TEXT("Fluggeräusche"),TEXT("Mausempfindlichkeit"),TEXT("Renderauflösung"),TEXT("Speichern und zurück")};
        for(int I=0;I<6;++I){
            const float Y=OptionsTop+I*Row;
            const bool Active=J.Selection==I;
            const auto FG=Active?Ink:Ice;
            Box(Left,Y,425,49,Active?Mint:FLinearColor(.017f,.039f,.059f,.97f));
            Text(Labels[I],Left+15,Y+10,1.42f,FG);
            if(I==5) continue;
            const float Ratio=float(J.Options[I]-J.MinSetting(I))/(J.MaxSetting(I)-J.MinSetting(I));
            Box(Left+15,Y+40,190,2,Active?FLinearColor(.04f,.47f,.4f):Muted);
            Box(Left+15,Y+40,190*Ratio,2,Active?Ink:Mint);
            Text(TEXT("-"),Left+241,Y+7,1.8f,FG);
            Text(FString::Printf(TEXT("%3d %%"),J.Options[I]),Left+282,Y+10,1.4f,FG);
            Text(TEXT("+"),Left+387,Y+7,1.8f,FG);
        }
        Text(TEXT("A / D   ÄNDERN       ESC   SPEICHERN UND ZURÜCK"),Left,612,1.05f,Ice);
        return;
    }
    if(J.Help){
        const TCHAR* Keys[]={TEXT("W / S"),TEXT("MAUS"),TEXT("LEERTASTE"),TEXT("A / D"),TEXT("Q / E"),TEXT("SHIFT"),TEXT("C / RMB"),TEXT("G / B"),TEXT("R / ESC")};
        const TCHAR* Functions[]={TEXT("Schub erhöhen / senken"),TEXT("Nicken und rollen"),TEXT("Steuerung zentrieren"),TEXT("Rollen"),TEXT("Seitenruder"),TEXT("Nachbrenner bei Vollgas"),TEXT("Cockpit / freier Blick"),TEXT("Fahrwerk / Bremse"),TEXT("Neustart / Pause")};
        for(int I=0;I<9;++I){
            Text(Keys[I],Left,210+33*I,1.12f,Mint);
            Text(Functions[I],Left+132,208+33*I,1.29f,Ice);
        }
    }else{
        Text(Pause?TEXT("Flug angehalten"):TEXT("Inselgruppe    /    Startbahn  2 500 m"),Left,203,1.24f,Muted);
    }
    for(int I=0;I<(J.Help?1:(Pause?5:4));++I){
        const bool Active=J.Selection==I;
        const float Y=(J.Help?531:Top)+I*Row;
        auto Color=Active?Ink:Ice;
        Box(Left,Y,Width,49,Active?Mint:FLinearColor(.025f,.054f,.074f,.94f));
        Text(J.Help?TEXT("Zurück"):Items[I],Left+21,Y+9,1.65f,Color);
        if(Active){
            Line(Left+301,Y+18,Left+308,Y+25,2,Ink);
            Line(Left+308,Y+25,Left+301,Y+32,2,Ink);
        }
    }
    Box(Left,634,Width,1,{.25f,.47f,.56f,.6f});
    Text(TEXT("W / S   AUSWAHL        ENTER   BESTÄTIGEN"),Left,649,1.f,Muted);
}
