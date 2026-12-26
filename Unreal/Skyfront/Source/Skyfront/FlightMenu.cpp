#include "SkyJet.h"
#include "FlightUI.h"
#include "Camera/CameraComponent.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnrealClient.h"

namespace {
constexpr float IntroLength=5.f;
constexpr float Row=62.f, Top=255.f, OptionsTop=202.f, HelpTop=536.f;
constexpr float Left=66.f, Width=323.f, OptionsWidth=446.f;
}

bool ASkyJet::HandleMenu(APlayerController* PC,float Dt)
{
    const bool Test=FParse::Param(FCommandLine::Get(),TEXT("SkyMenuTest"));
    auto Press=[this,PC,Test](FKey K){return !ImpactTest && !Test && PC->WasInputKeyJustPressed(K);};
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
        const FVector Eye((2050.+570.*Ease)*cos(Angle),(2050.+570.*Ease)*sin(Angle),790.-320.*Ease);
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
    const int Count=OptionsOpen?7:WeatherOpen?4:Help?1:(Pause?6:5);
    int W=0,H=0;
    PC->GetViewportSize(W,H);
    float X=0,Y=0;
    int Hover=-1;
    float Pointer=0;
    if(!Test && PC->GetMousePosition(X,Y)){
        const float S=FlightUI::Scale(W,H);
        const float LocalX=X/S-Left, LocalY=(Y-H*.5f)/S+360-((OptionsOpen || WeatherOpen)?OptionsTop:Help?HelpTop:Top);
        Pointer=LocalX;
        const int I=FMath::FloorToInt(LocalY/Row);
        if(LocalX>=0 && LocalX<=((OptionsOpen || WeatherOpen)?OptionsWidth:Width) && I>=0 && I<Count && LocalY-I*Row<52) Hover=I;
        if(Hover>=0 && (Click || (LastX>=0 && (X!=LastX || Y!=LastY)))) Selection=Hover;
        LastX=X; LastY=Y;
    }
    if(Press(EKeys::Down) || Press(EKeys::S) || MenuFrame==365 || MenuFrame==427 || MenuFrame==433) Selection=(Selection+1)%Count;
    if(Press(EKeys::Up) || Press(EKeys::W)) Selection=(Selection+Count-1)%Count;
    if(WeatherOpen){
        const bool Pick=Click && Hover>=0;
        if(Escape || (Selection==3 && (Pick || Accept))){
            if(!Test) WeatherSettings(true);
            WeatherOpen=false;
            Selection=0;
        }else if(Selection<3){
            const int Change=Pick?(Pointer<300?-1:1):
                int(Accept || Press(EKeys::Right) || Press(EKeys::D))-int(Press(EKeys::Left) || Press(EKeys::A));
            if(Change && Selection==0) Weather.Mode=(Weather.Mode+5+Change)%5;
            if(Change && Selection==1){
                Weather.Hour=(int(Weather.Clock)+24+Change)%24;
                Weather.Clock=Weather.Hour;
            }
            if(Change && Selection==2) Weather.Rate=(Weather.Rate+3+Change)%3;
        }
        return true;
    }
    if(OptionsOpen){
        if(MenuFrame==451) Selection=5;
        const bool Pick=Click && Hover>=0;
        if(Escape || (Selection==6 && (Accept || Pick))){
            Settings(true);
            OptionsOpen=false;
            Selection=0;
        }else if(Selection==5){
            const int Step=int(Press(EKeys::Right) || Press(EKeys::D) || (Pick && Pointer>=330))
                -int(Press(EKeys::Left) || Press(EKeys::A) || (Pick && Pointer<330) || MenuFrame==454);
            Options[5]=Accept?(Options[5]+1)%DisplayModes.Num():FMath::Clamp(Options[5]+Step,0,MaxSetting(5));
        }else if(Selection<5){
            int Delta=int(Press(EKeys::Right) || Press(EKeys::D) || MenuFrame==450)
                -int(Press(EKeys::Left) || Press(EKeys::A));
            if(Pick && Pointer<=260){
                const int Unit=Selection==3?10:5;
                const float Ratio=FMath::Clamp((Pointer-16)/235,0.f,1.f);
                Options[Selection]=MinSetting(Selection)+Unit*FMath::RoundToInt(Ratio*(MaxSetting(Selection)-MinSetting(Selection))/Unit);
            }else if(Pick) Delta=Pointer<350?-1:1;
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
    if(Action==3){WeatherOpen=true;Selection=0;return true;}
    if(Action==Count-1){
        UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
        return true;
    }
    RestartFromMenu=Pause && Action==4;
    if(!Pause) SetCockpit(true);
    Screen=Flying;
    Cursor(false);
    return false;
}

void ASkyHUD::DrawMenu(const ASkyJet& J)
{
    using namespace FlightUI;
    FDisplay UI(Canvas);
    const float W=UI.W,H=UI.H,Y0=H*.5f-360;
    const bool Pause=J.Screen==ASkyJet::Paused, Sub=J.Help || J.OptionsOpen || J.WeatherOpen;
    const float Mid=W*.5f;
    if(J.Screen==ASkyJet::Intro){
        const float Progress=FMath::Clamp(J.MenuTime/IntroLength,0.f,1.f);
        UI.Fill(0,0,W,H,Alpha(Night,FMath::Max(.16f,1.f-J.MenuTime*1.35f)));
        UI.Fade(0,H-255,W,255,0,.92,true);
        UI.Fade(0,0,W,118,.57,0,true);
        UI.Wings(Mid,64,1.3,Signal);
        if(J.MenuTime>.6f) UI.Label(TEXT("SKYFRONT"),Mid,H-126,74,Paper,true,TEXT("BlackItalic"),true);
        UI.Fill(Mid-175,H-68,350,2,Alpha(Paper,.28f));
        UI.Fill(Mid-175,H-68,Progress*350,2,Signal);
        UI.Key(TEXT("ENTER"),W-212,H-42,55);
        UI.Label(TEXT("ÜBERSPRINGEN"),W-146,H-42,13,Paper);
        return;
    }
    const float Panel=Sub?535.f:402.f;
    if(Pause) UI.Fill(0,0,W,H,Alpha(Night,.43f));
    UI.Fade(0,0,Panel,H,.99,.86);
    UI.Fade(Panel,0,340,H,.86,0);
    UI.Fade(0,H-175,W,175,0,.94,true);
    UI.Fade(0,0,W,119,.44,0,true);
    UI.Wings(Left+26,Y0+70,1.04f,Signal);
    UI.Label(Pause?TEXT("NAVAL  E"):TEXT("FREIER FLUG"),Left+72,Y0+70,15,Paper);
    UI.Fill(Left+192,Y0+69,Sub?278:158,1,Alpha(Paper,.3));
    UI.Label(J.WeatherOpen?TEXT("WETTER & ZEIT"):J.Help?TEXT("STEUERUNG"):J.OptionsOpen?TEXT("EINSTELLUNGEN"):Pause?TEXT("PAUSE"):TEXT("SKYFRONT"),
             Left-3,Y0+(Sub?136:161),Sub?49:78,Paper,false,TEXT("BlackItalic"));
    if(!Sub){
        UI.Fill(Left,Y0+224,35,3,Signal);
        UI.Label(Pause?(J.Wrecked?TEXT("Freie Kamera"):FString::Printf(TEXT("%.0f km/h    /    %.0f m über Grund"),std::hypot(J.Flight.Speed,J.Flight.Climb)*3.6,J.Flight.Height-J.Ground)):TEXT("Inselgruppe    /    Startbahn  2 500 m"),
            Left+49,Y0+225,16,Mist,false,TEXT("Medium"));
    }
    auto RowButton=[&](int I,float TopY,float Wide,const FString& Title,int Icon){
        const float Y=Y0+TopY+26,X=Left+29;
        const bool On=J.Selection==I;
        const auto FG=On?Night:Paper;
        if(On){
            UI.Fill(Left-5,Y-26,Wide+5,52,Signal,11);
            UI.Fill(Left+Wide+3,Y-26,15,52,Signal,11);
            if(Icon!=5) UI.Stroke(Left+Wide-45,Y,Left+Wide-26,Y,FG,2);
            if(Icon!=5) for(float D:{-1.f,1.f}) UI.Stroke(Left+Wide-33,Y+D*7,Left+Wide-26,Y,FG,2);
        }else UI.Fill(Left+8,Y+29,Wide-19,1,Alpha(Paper,.13f));
        auto Line=[&](float A,float B,float C,float D){UI.Stroke(X+A,Y+B,X+C,Y+D,FG,1.8);};
        if(Icon==0){
            Line(-8,-9,11,0); Line(11,0,-8,9); Line(-8,9,-4,0); Line(-4,0,-8,-9);Line(-4,0,4,0);
        }else if(Icon==1){
            for(float D:{-1.f,1.f}){Line(-11,D*7,11,D*7); Line(D*11,7,D*11,-7);}
            for(int K=-1;K<=1;++K) Line(K*5-1,-2,K*5+1,-2);
            Line(-5,3,5,3);
        }else if(Icon==2){
            for(int K=-1;K<=1;++K){
                const float U=K==0?4:-4;
                Line(-10,K*7,U-2,K*7); Line(U+2,K*7,10,K*7);
                UI.Ring(X+U,Y+K*7,2.4,FG,1.6,0,360,12);
            }
        }else if(Icon==3){
            UI.Ring(X,Y,9,FG,2,-140,158,28);
            Line(-7,-12,-7,-5); Line(-7,-5,0,-5);
        }else if(Icon==4){
            UI.Ring(X,Y,9,FG,2,-55,235,30);Line(0,-11,0,0);
        }else{
            Line(-10,0,10,0); Line(-10,0,-3,-7); Line(-10,0,-3,7);
        }
        UI.Label(Title,Left+61,Y,19,FG,false,On?TEXT("Black"):TEXT("Bold"));
    };
    if(J.WeatherOpen){
        const auto& Sky=J.Weather;
        const TCHAR* Names[]={TEXT("Sonnig"),TEXT("Bewölkt"),TEXT("Regen"),TEXT("Nebel"),TEXT("Gewitter")};
        const TCHAR* Rates[]={TEXT("Anhalten"),TEXT("Echtzeit"),TEXT("120×")};
        const TCHAR* Titles[]={TEXT("Wetter"),TEXT("Uhrzeit"),TEXT("Zeitverlauf")};
        const FString Values[]={Names[Sky.Mode],FString::Printf(TEXT("%02d:%02d"),int(Sky.Clock),int(Sky.Clock*60)%60),Rates[Sky.Rate]};
        for(int I=0;I<3;++I){
            const float Y=Y0+OptionsTop+I*Row+26;
            const bool On=J.Selection==I;
            if(On) UI.Fill(Left-5,Y-26,OptionsWidth+5,52,Alpha(Paper,.12),10);
            UI.Label(Titles[I],Left+15,Y,18,Paper);
            UI.Label(Values[I],Left+300,Y,19,On?Gold:Paper,true);
            for(float D:{-1.f,1.f}) UI.Label(D<0?TEXT("−"):TEXT("+"),Left+300+D*104,Y,24,On?Gold:Mist,true);
        }
        RowButton(3,OptionsTop+3*Row,OptionsWidth,TEXT("Speichern und zurück"),5);
        UI.Label(FString::Printf(TEXT("SEITENWIND    %.0f M/S"),Sky.Wind()),Left+14,Y0+505,15,Paper);
        UI.Label(Sky.Mode==4?TEXT("Gewitter mit Blitzlicht und starken Böen"):Sky.Mode==3?
            TEXT("Geringe Sicht in Bodennähe"):TEXT("Die Vorschau zeigt die gewählten Bedingungen."),Left+14,Y0+541,15,Mist);
    }else if(J.OptionsOpen){
        const TCHAR* Labels[]={TEXT("Gesamtlautstärke"),TEXT("Menümusik"),TEXT("Fluggeräusche"),TEXT("Mausempfindlichkeit"),TEXT("Renderauflösung")};
        for(int I=0;I<5;I++){
            float Y=Y0+OptionsTop+I*Row+26;
            bool On=I==J.Selection;
            if(On) UI.Fill(Left-5,Y-26,OptionsWidth+5,52,Alpha(Paper,.105),10);
            UI.Label(I==4?FString::Printf(TEXT("3D-Auflösung  %d × %d"),J.DisplayModes[J.Options[5]].X*J.Options[4]/100,J.DisplayModes[J.Options[5]].Y*J.Options[4]/100):FString(Labels[I]),Left+15,Y-5,17,Paper);
            const float Ratio=float(J.Options[I]-J.MinSetting(I))/(J.MaxSetting(I)-J.MinSetting(I));
            UI.Fill(Left+16,Y+14,235,3,Alpha(Paper,.24));
            UI.Fill(Left+16,Y+14,235*Ratio,3,On?Signal:Mist);
            UI.Label(FString::Printf(TEXT("%d %%"),J.Options[I]),Left+350,Y,18,On?Gold:Paper,true);
            for(int D:{-1,1}) UI.Label(D<0?TEXT("−"):TEXT("+"),Left+350+D*58,Y,24,On?Gold:Mist,true);
        }
        const FIntPoint Size=J.DisplayModes[J.Options[5]];
        const float Y=Y0+OptionsTop+5*Row+26;
        const bool On=J.Selection==5;
        if(On) UI.Fill(Left-5,Y-26,OptionsWidth+5,52,Alpha(Paper,.105),10);
        UI.Label(Size==J.DisplayModes.Last()?TEXT("Vollbild (randlos)"):TEXT("Fenster"),Left+15,Y,17,Paper);
        UI.Label(FString::Printf(TEXT("‹   %d × %d   ›"),Size.X,Size.Y),Left+330,Y,17,On?Gold:Paper,true);
        RowButton(6,OptionsTop+6*Row,OptionsWidth,TEXT("Speichern und zurück"),5);
    }else if(J.Help){
        const TCHAR* Keys[]={TEXT("W / S"),TEXT("MAUS"),TEXT("LEERTASTE"),TEXT("A / D"),TEXT("Q / E"),TEXT("SHIFT"),TEXT("C / RMB"),TEXT("G / B"),TEXT("R / ESC"),TEXT("NACH CRASH"),TEXT("LMB / F"),TEXT("T"),TEXT("H"),TEXT("BILD ↑ / ↓"),TEXT("M / V")};
        const TCHAR* Actions[]={TEXT("Schub erhöhen oder senken"),TEXT("Nicken und rollen"),TEXT("Steuerung zentrieren"),TEXT("Rollen"),TEXT("Seitenruder"),TEXT("Nachbrenner bei Vollgas"),TEXT("Cockpit / freier Blick"),TEXT("Fahrwerk / Bremse"),TEXT("Neustart / Pause"),TEXT("WASD bewegen, Q / E Höhe"),TEXT("Bordkanone / Rakete"),TEXT("Übungsdrohne ein / aus"),TEXT("Visier voll / reduziert / aus"),TEXT("Visier heller / dunkler"),TEXT("Einsatzkarte / Funk")};
        for(int I=0;I<UE_ARRAY_COUNT(Keys);++I){
            UI.Key(Keys[I],Left,Y0+179+23*I,111);
            UI.Label(Actions[I],Left+134,Y0+179+23*I,16,Paper,false,TEXT("Medium"));
        }
        RowButton(0,HelpTop,Width,TEXT("Zurück"),5);
    }else{
        const TCHAR* Items[]={Pause?TEXT("Fortsetzen"):TEXT("Flug starten"),TEXT("Steuerung"),TEXT("Einstellungen"),TEXT("Wetter & Zeit"),Pause?TEXT("Neu starten"):TEXT("Beenden"),TEXT("Beenden")};
        for(int I=0;I<(Pause?6:5);++I) RowButton(I,Top+Row*I,Width,Items[I],I==3?2:I==4 && Pause?3:I>=4?4:I);
    }
    UI.Fill(Left,H-86,W-Left*2,1,Alpha(Paper,.27f));
    UI.Key(J.Help?TEXT("ENTER"):(J.OptionsOpen || J.WeatherOpen)?TEXT("A / D"):TEXT("W / S"),Left,H-47,52);
    UI.Label(J.Help?TEXT("ZURÜCK"):(J.OptionsOpen || J.WeatherOpen)?TEXT("ÄNDERN"):TEXT("AUSWAHL"),Left+64,H-47,13,Paper);
    UI.Key(Sub?TEXT("ESC"):TEXT("ENTER"),Left+168,H-47,56);
    UI.Label(Sub?TEXT("ZURÜCK"):TEXT("BESTÄTIGEN"),Left+237,H-47,13,Paper);
    UI.Label(TEXT("NAVAL  E"),W-137,H-48,20,Paper,true,TEXT("BlackItalic"));
    for(int I=0;I<3;++I) UI.Fill(W-84+I*9,H-55,9,15,Signal,4);
}
