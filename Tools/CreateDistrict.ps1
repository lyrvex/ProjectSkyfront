$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
& $editor "$PWD\Unreal\Skyfront\Skyfront.uproject" -DisablePlugins=AndroidFileServer -ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0 -run=pythonscript "-script=$PWD\Tools\CreateDistrict.py" @args -NullRHI -unattended -NoSound -stdout *> Builds/district.log
if($LASTEXITCODE -ne 0){Get-Content Builds/district.log -Tail 16;throw 'Material generation failed'}
$kit=if($args -contains '-Weapons'){'Weapons'}elseif($args -contains '-Nature'){'Nature'}else{'District'}
Get-ChildItem Unreal/Skyfront/Content/Skyfront/$kit/*.uasset | Select-Object Name,Length
