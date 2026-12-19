$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
& $editor "$PWD\Unreal\Skyfront\Skyfront.uproject" -DisablePlugins=AndroidFileServer -run=pythonscript "-script=$PWD\Tools\CreateExhaust.py" -NullRHI -unattended -NoSound -stdout *> Builds/exhaust.log
if($LASTEXITCODE -ne 0){Get-Content Builds/exhaust.log -Tail 16;throw 'Material generation failed'}
Get-ChildItem Unreal/Skyfront/Content/Skyfront/Materials/*.uasset | Select-Object Name,Length
