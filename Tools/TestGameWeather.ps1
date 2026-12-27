param([ValidateSet(1080,2160)][int]$Height=2160,[int]$TimeoutSeconds=360,[switch]$Performance)
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
$folder=Join-Path $root 'Builds\FastGame\Windows\Skyfront'
$exe=Join-Path $folder 'Binaries\Win64\Skyfront.exe'
if(Get-Process UnrealEditor,UnrealEditor-Cmd,Skyfront -ErrorAction SilentlyContinue){throw 'Spiel oder Unreal ist aktiv.'}
$width=if($Height -eq 2160){3840}else{1920}
$archive=Join-Path $root ("Builds\Weather-$Height-"+(Get-Date -Format 'yyyyMMdd-HHmmss'))
$log=Join-Path $archive 'Flight.log'
$images=Join-Path $root 'Builds\FastGame\Builds\Weather'
New-Item -ItemType Directory -Force -Path $archive,$images|Out-Null
$flags=@('-dx11','-NoSplash','-NoLiveCoding','-NoSaveConfig','-NoSound','-unattended','-RenderOffscreen','-windowed',
    '-ForceRes',"-ResX=$width","-ResY=$Height",'-SkyWeatherTest',('-abslog="'+$log+'"'))
if($Performance){$flags+=(& "$PSScriptRoot\Performance.ps1")}
else{$flags+='-ExecCmds="r.ScreenPercentage 100"'}
$begin=Get-Date
$p=Start-Process -FilePath $exe -WorkingDirectory (Split-Path $exe) -ArgumentList $flags -WindowStyle Hidden -PassThru
Write-Host "SkyWeatherTest PID $($p.Id) / $archive"
if(!$p.WaitForExit($TimeoutSeconds*1000)){
    if(!$p.HasExited){Stop-Process -InputObject $p}
    throw 'Zeitlimit im Wettertest'
}
if($p.ExitCode){throw "Wettertest Exit $($p.ExitCode)"}
$lines=Get-Content -LiteralPath $log
if($lines -match 'Error:|Ensure condition failed|Failed to compile|missing bUsedWith|Default Material will be used|Missing surface'){throw 'Ladefehler im Wettertest'}
foreach($shot in 'Dawn','Sunset','Overcast','Fog','Rain','Storm','Night','FlyRain','SideRain'){
    $result=$lines -match "SKYRENDER $shot "
    if(!$result -or !($lines -match "SKYWEATHER $shot ")){throw "Messung fehlt $shot"}
    $pic=Get-Item -LiteralPath "$images\$shot.png"
    if($pic.LastWriteTime -lt $begin){throw "Alte Aufnahme $shot"}
    $bytes=[IO.File]::ReadAllBytes($pic.FullName)
    if([Net.IPAddress]::NetworkToHostOrder([BitConverter]::ToInt32($bytes,16)) -ne $width -or
       [Net.IPAddress]::NetworkToHostOrder([BitConverter]::ToInt32($bytes,20)) -ne $Height){throw "Aufloesung $shot"}
    Copy-Item -LiteralPath $pic.FullName -Destination $archive
    $result
}
