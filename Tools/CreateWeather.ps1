$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
& $editor "$PWD\Unreal\Skyfront\Skyfront.uproject" -DisablePlugins=AndroidFileServer -run=pythonscript "-script=$PWD\Tools\CreateWeather.py" -NullRHI -unattended -NoSound -stdout *> Builds/weather-material.log
if($LASTEXITCODE -ne 0){Get-Content Builds/weather-material.log -Tail 16;throw 'Material generation failed'}
Get-ChildItem Unreal/Skyfront/Content/Skyfront/Materials/M_SF_*recip.uasset | Select-Object Name,Length
