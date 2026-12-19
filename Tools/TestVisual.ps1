$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv. Kein paralleler Grafiktest.'}
$started=Get-Date
$p=Start-Process $editor -ArgumentList "$PWD\Unreal\Skyfront\Skyfront.uproject -game -windowed -ResX=1280 -ResY=720 -dx11 -NoSplash -NoSound -NoLiveCoding -SkyVisual -unattended" -PassThru -Wait
if($p.ExitCode){throw "SkyVisual $($p.ExitCode)"}
$log='Unreal/Skyfront/Saved/Logs/Skyfront.log'
$dir=Join-Path 'Builds/Visual' ($started.ToString('yyyyMMdd-HHmmss'))
New-Item $dir -ItemType Directory -Force | Out-Null
$metrics=Select-String $log -Pattern 'Description : NVIDIA|SKYVISUAL shaders ready|SKYFOREST|SKYFLY|SKYRENDER|Failed to compile|Error:|Missing surface|missing bUsedWith|Default Material will be used' | ForEach-Object Line
$metrics|Set-Content "$dir/Metrics.txt"
$metrics
foreach($scene in 'Runway','Coast','Gear','Flyby','Sea','Hangar','Canopy'){
    $shot=Get-Item "Builds/$scene.png"
    if($shot.LastWriteTime -lt $started -or !($metrics -match "SKYRENDER $scene ")){throw "Fehlende Aufnahme oder Messung $scene"}
    Copy-Item -LiteralPath $shot.FullName -Destination $dir
}
if($metrics -match 'Failed to compile|Error:|Missing surface|missing bUsedWith|Default Material will be used'){throw "Grafikfehler. Siehe $dir/Metrics.txt"}
if(!($metrics -match 'SKYFLY airborne=1 .*boost=1.00')){throw 'Überflug fehlgeschlagen'}
Write-Host "Archiv $dir"
