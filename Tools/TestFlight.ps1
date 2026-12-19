$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
$env:UE_ZenDataPath='D:\GameDev\Cache\Zen'
${env:UE-ZenDataPath}=$env:UE_ZenDataPath
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor="D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
& $editor "D:\GameDev\ProjectSkyfront\Unreal\Skyfront\Skyfront.uproject" -game -NullRHI -NoSound -unattended -NoSplash -NoLiveCoding -SkyTest -NoShaderCompile -NoLoadingScreen -stdout *> Builds/skytest.log;Get-Content Builds/skytest.log -Tail 6
if($LASTEXITCODE -ne 0 -or !(Select-String -Quiet -Path Builds/skytest.log -Pattern 'SKYTEST landed=1')){throw 'Landetest fehlgeschlagen'}
