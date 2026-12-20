$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$project=Join-Path $root 'Unreal/Skyfront/Skyfront.uproject'
$dir=Join-Path $root 'Builds/Impact'
New-Item $dir -ItemType Directory -Force | Out-Null
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv.'}
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
$start=Get-Date
$p=Start-Process $editor -ArgumentList "`"$project`" -game -windowed -ResX=1280 -ResY=720 -ForceRes -dx11 -NoSplash -NoSound -NoLiveCoding -SkyCrashTest -unattended" -WindowStyle Hidden -PassThru -Wait
$log=Join-Path $dir 'Impact.log'
Copy-Item (Join-Path $root 'Unreal/Skyfront/Saved/Logs/Skyfront.log') $log
if($p.ExitCode -or (Select-String -LiteralPath $log -Pattern 'Error:|Failed to compile|Default Material will be used|Ensure condition failed' -Quiet)){throw "Unreal-Fehler, siehe $log"}
foreach($line in 'six probes passed','tree graze passed','second hit passed','wing web vertices=','systems passed','emergency touchdown=','repair passed','belly slide passed','kind=1 puffs=34 fragments=','free camera passed','debris settled=','reset passed','dive passed'){
    if(!(Select-String -LiteralPath $log -SimpleMatch -Pattern "SKYIMPACT $line" -Quiet)){throw "Test fehlgeschlagen: $line"}
}
$pieces=Select-String -LiteralPath $log -Pattern 'SKYIMPACT kind=1 puffs=34 fragments=(\d+)' | Select-Object -First 1
if(!$pieces -or [int]$pieces.Matches[0].Groups[1].Value -lt 30){throw 'Too few fragments'}
$pieces.Line
foreach($shot in 'Graze','SecondHit','Slide','Blast','Smoke','Wreck','Reset','Dive'){
    $file=Get-Item (Join-Path $dir "$shot.png")
    if($file.LastWriteTime -lt $start){throw "Bild fehlt: $shot"}
    $file.FullName
}
