param([int]$Width=1280,[int]$Height=720,[int]$TimeoutSeconds=360)
# A single unattended game process. Performs no input injection or config writes.
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
$project=Join-Path $root 'Unreal/Skyfront/Skyfront.uproject'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv.'}
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$archive=Join-Path $root ('Builds/District-'+(Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path $archive | Out-Null
$log=Join-Path $archive 'Flight.log'
$argsList=@("`"$project`"",'-game','-dx11','-NoSplash','-NoSound','-NoLiveCoding','-NoSaveConfig',
    '-unattended','-windowed','-RenderOffscreen','-ForceRes',"-ResX=$Width","-ResY=$Height",
    '-SkyHUDTest','-SkyDistrictTest',"-abslog=`"$log`"")
$start=Get-Date
$process=Start-Process -FilePath $editor -ArgumentList $argsList -WorkingDirectory $root -WindowStyle Hidden -PassThru
Write-Output "SkyDistrictTest PID $($process.Id) / $archive"
if(!$process.WaitForExit($TimeoutSeconds*1000)){
    # Only the game launched by this run is eligible for cancellation.
    if(!$process.HasExited){Stop-Process -InputObject $process}
    throw 'Zeitlimit im Testflug'
}
if($process.ExitCode -ne 0){throw "SkyDistrictTest $($process.ExitCode)"}
Add-Type -AssemblyName System.Drawing
foreach($name in 'Apron','Forward','Summit','Cockpit','Map','Start','Hangar','Airborne','Deployment'){
    $photo=Get-Item -LiteralPath (Join-Path $root "Builds/District-$name.png")
    if($photo.LastWriteTime -lt $start){throw "Alte Aufnahme $name"}
    $pic=[Drawing.Bitmap]::new($photo.FullName)
    try{
        if($pic.Width -ne $Width -or $pic.Height -ne $Height){throw "Aufloesung $name"}
        $colors=[Collections.Generic.HashSet[int]]::new()
        for($x=8;$x -lt $Width;$x+=23){for($y=8;$y -lt $Height;$y+=19){
            [void]$colors.Add($pic.GetPixel($x,$y).ToArgb())
        }}
        if($colors.Count -lt 40){throw "Zu wenige Farben $name"}
        Write-Output "$name $($pic.Width)x$($pic.Height) $($colors.Count) Farben"
    }finally{$pic.Dispose()}
    Copy-Item -LiteralPath $photo.FullName -Destination $archive
}
$lines=Get-Content -LiteralPath $log -Raw
if($lines -notmatch 'SKYBASE modules=31 groups=\d+ installations=48'){throw 'Installation unvollstaendig'}
if($lines -notmatch 'SKYBASE frame=District-Map.png .*radar=5'){throw 'WX fehlt'}
if($lines -notmatch 'SKYBASE lift=532\.3 speed=[1-9][0-9.]+ height=[1-9]'){throw 'Abheben nicht bestaetigt'}
if($lines -match 'Fatal error:|Ensure condition failed|Unhandled Exception'){throw 'Unreal meldet Laufzeitfehler'}
Write-Output 'SKYBASE OK'
