@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0.." || exit /b 1
call D:\GameDev\Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat >nul || exit /b 1
if not exist Builds mkdir Builds
for %%i in (AirfieldSupport WeatherRadar Weather Farms JetSystems Smoke FlightEffects Combiner RiverFlights TerrainTiles Hazards Carrier Theater ReleaseTiming FlightDeck Takeoff LandingPractice FieldLanding RunwayChecks MenuLayout Approach Audio Flight02 Flight Assist Mouse Pilot Overrun LandingGear) do (
    cl /std:c++17 /utf-8 /EHsc /O2 /nologo /FoBuilds\%%i.obj /FeBuilds\%%i.exe Tests\%%i.cpp || exit /b 1
    Builds\%%i.exe
    if not "!errorlevel!"=="0" exit /b 1
    echo %%i OK
)
call Tools\TestOperations.cmd || exit /b 1
node Tools\CheckTheater.cjs || exit /b 1
if exist Unreal\Skyfront\Saved\Falcon\Station.bin node Tools\CheckFlightDeck.cjs || exit /b 1
echo SKYFRONT VERIFY COMPLETE
exit /b 0
