@echo off
setlocal
cd /d "%~dp0.."
call D:\GameDev\Tools\VS2022\VC\Auxiliary\Build\vcvars64.bat >nul || exit /b 1
cl /std:c++20 /EHsc /nologo /W4 /FoBuilds\Ops.obj /FeBuilds\Ops.exe Tools\TestOperations.cpp || exit /b 1
Builds\Ops.exe
