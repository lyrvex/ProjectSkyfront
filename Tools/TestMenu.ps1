param([int]$Width=1280,[int]$Height=720)
$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv.'}
New-Item -ItemType Directory -Force Builds/Menu | Out-Null
$start=Get-Date
$p=Start-Process $editor -ArgumentList "$PWD\Unreal\Skyfront\Skyfront.uproject -game -windowed -ResX=$Width -ResY=$Height -ForceRes -dx11 -NoSplash -NoLiveCoding -SkyMenuTest -unattended" -PassThru -Wait -WindowStyle Hidden
if($p.ExitCode){throw "SkyMenuTest $($p.ExitCode)"}
foreach($shot in 'Intro','Start','Controls','Settings','Flight','Pause','Resume','Practice','Approach000','Approach180','RunwayReset'){
    $file=Get-Item "Builds/Menu/$shot.png"
    if($file.LastWriteTime -lt $start){throw "Aufnahme fehlt: $shot"}
    $file.FullName
}

$log='Unreal/Skyfront/Saved/Logs/Skyfront.log'
if(!(Select-String -Quiet -Path $log -Pattern 'SKYAUDIO first buffer')){throw 'Audiowiedergabe nicht nachgewiesen'}
