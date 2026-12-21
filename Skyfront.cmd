@echo off
setlocal
cd /d "%~dp0"
set "UE-LocalDataCachePath=D:\GameDev\Cache\DerivedData"
set "UE-ZenDataPath=D:\GameDev\Cache\Zen"
set "EDITOR=D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe"
if not exist "%EDITOR%" goto missing
if not exist "Unreal\Skyfront\Binaries\Win64\UnrealEditor-Skyfront.dll" goto missing
set "SIZE=-ResX=1920 -ResY=1080"
if /i "%~1"=="4k" set "SIZE=-ResX=3840 -ResY=2160"
if /i "%~1"=="720p" set "SIZE=-ResX=1280 -ResY=720"
start "" "%EDITOR%" "%CD%\Unreal\Skyfront\Skyfront.uproject" -game -windowed %SIZE% -dx11 -NoSplash -NoLiveCoding
exit /b
:missing
echo Unreal Engine oder das Skyfront-Modul fehlt. Siehe README.md.
pause
