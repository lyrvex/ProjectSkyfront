@echo off
setlocal
cd /d "%~dp0" || exit /b 1
set "UE-LocalDataCachePath=D:\GameDev\Cache\DerivedData"
set "UE-ZenDataPath=D:\GameDev\Cache\Zen"
echo Skyfront wird geladen ...
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0Tools\StartGame.ps1" %*
if not errorlevel 1 exit /b 0
echo Fehler beim Start. Siehe README.md.
pause
exit /b 1
