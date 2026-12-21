param([ValidateSet(1080,2160)][int]$Height=2160)
$Width=if($Height -eq 2160){3840}else{1920}
$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv.'}
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
New-Item -ItemType Directory -Force Builds/Weather | Out-Null
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
$start=Get-Date
$p=Start-Process $editor -ArgumentList "$PWD\Unreal\Skyfront\Skyfront.uproject -game -windowed -ResX=$Width -ResY=$Height -ExecCmds=`"r.ScreenPercentage 100`" -ForceRes -dx11 -NoSplash -NoLiveCoding -SkyWeatherTest -unattended" -WindowStyle Hidden -PassThru -Wait
$log='Builds/Weather/Weather.log'
Copy-Item Unreal/Skyfront/Saved/Logs/Skyfront.log $log
if($p.ExitCode -or (Select-String 'Error:|Ensure condition failed|Failed to compile|missing bUsedWith|Default Material will be used|Missing surface' $log -Quiet)){throw 'Unreal-Fehler im Wettertest'}
foreach($shot in 'Dawn','Sunset','Overcast','Fog','Rain','Storm','Night','FlyRain','SideRain'){
    $file=Get-Item "Builds/Weather/$shot.png"
    if($file.LastWriteTime -lt $start -or !(Select-String "SKYWEATHER $shot " $log -Quiet)){throw "Fehlende Aufnahme $shot"}
    $png=[IO.File]::ReadAllBytes($file.FullName)
    $w=[Net.IPAddress]::NetworkToHostOrder([BitConverter]::ToInt32($png,16))
    $h=[Net.IPAddress]::NetworkToHostOrder([BitConverter]::ToInt32($png,20))
    if($w -ne $Width -or $h -ne $Height){throw "Bildgroesse $w x $h"}
    if(!(Select-String "SKYRENDER $shot " $log -Quiet)){throw "Messung fehlt: $shot"}
    $file.FullName
}
