$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$project=Join-Path $root 'Unreal/Skyfront/Skyfront.uproject'
$dir=Join-Path $root 'Builds'
New-Item $dir -ItemType Directory -Force | Out-Null
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv.'}
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
$start=Get-Date
$p=Start-Process $editor -ArgumentList "`"$project`" -game -windowed -ResX=1920 -ResY=1080 -ForceRes -dx11 -NoSplash -NoSound -NoLiveCoding -SkyOpsTest -unattended" -WindowStyle Hidden -PassThru -Wait
$log=Join-Path $dir 'Operations.log'
Copy-Item (Join-Path $root 'Unreal/Skyfront/Saved/Logs/Skyfront.log') $log
if($p.ExitCode -or (Select-String -LiteralPath $log -Pattern 'Error:|Failed to compile|Default Material will be used|Ensure condition failed' -Quiet)){throw "Unreal-Fehler, siehe $log"}
if(!(Select-String -LiteralPath $log -Pattern "SKYOPS 32 objects" -Quiet)){throw "KI-Modelle fehlen"}
foreach($name in 'OpsMap','OpsRadio','OpsTransport'){
    if((Get-Item (Join-Path $dir "$name.png")).LastWriteTime -lt $start){throw "Bild fehlt $name"}
}
Select-String -LiteralPath $log -Pattern 'SKYOPS '
