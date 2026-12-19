$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
$p=Start-Process $editor -ArgumentList "$PWD\Unreal\Skyfront\Skyfront.uproject -game -windowed -ResX=1280 -ResY=720 -dx11 -NoSplash -NoSound -NoLiveCoding -SkyVisual -unattended" -PassThru -Wait
if($p.ExitCode){throw "SkyVisual $($p.ExitCode)"}
Select-String Unreal/Skyfront/Saved/Logs/Skyfront.log -Pattern 'SKYVISUAL .* FPS|Screenshot captured'
