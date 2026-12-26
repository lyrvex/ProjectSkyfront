@echo off
setlocal DisableDelayedExpansion
cd /d "%~dp0.." || exit /b 1
if not defined UE_ROOT (
    set "UE_ROOT=D:\GameDev\UnrealEngine\UE_5.7"
    if not exist "D:\GameDev\UnrealEngine\UE_5.7\Engine\Build\BatchFiles\Build.bat" set "UE_ROOT=%ProgramFiles%\Epic Games\UE_5.7"
)
if exist "D:\GameDev\Cache\" (
    set "UE-LocalDataCachePath=D:\GameDev\Cache\DerivedData"
    set "UE-ZenDataPath=D:\GameDev\Cache\Zen"
)
set "EDITOR=%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe"
set "BUILD_SCRIPT=%UE_ROOT%\Engine\Build\BatchFiles\Build.bat"
set "PROJECT=%CD%\Unreal\Skyfront\Skyfront.uproject"
if not exist "%EDITOR%" goto missing
if not exist "%BUILD_SCRIPT%" goto missing
if not exist "%PROJECT%" exit /b 1
echo Skyfront prueft und kompiliert das Spielmodul ...
call "%BUILD_SCRIPT%" SkyfrontEditor Win64 Development "-Project=%PROJECT%" -WaitMutex -MaxParallelActions=1 -NoUBA
if errorlevel 1 exit /b 1
if not exist "%~dp0..\Unreal\Skyfront\Binaries\Win64\UnrealEditor-Skyfront.dll" exit /b 1
start "" "%EDITOR%" "%PROJECT%" -game -windowed -ResX=1280 -ResY=720 -dx11 -NoSplash -NoLiveCoding
exit /b %errorlevel%
:missing
echo Unreal Engine 5.7 fehlt unter "%UE_ROOT%". Bitte UE_ROOT pruefen.
exit /b 1
