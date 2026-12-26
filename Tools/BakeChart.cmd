@echo off
setlocal
cd /d "%~dp0.."
call D:\GameDev\Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat >nul || exit /b 1
cl /std:c++17 /EHsc /O2 /nologo /FoBuilds\BakeChart.obj /FeBuilds\BakeChart.exe Tools\BakeChart.cpp || exit /b 1
Builds\BakeChart.exe Builds\Theater.bgra Builds\Theater.r16 || exit /b 1
copy /y Builds\Theater.bgra Unreal\Skyfront\Content\FlightData\Theater.bgra
