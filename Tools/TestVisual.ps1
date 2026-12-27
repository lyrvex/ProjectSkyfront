param(
    [ValidateSet(720,1080,2160)][int]$Height=720,
    [switch]$Orbit,
    [switch]$Ground,
    [switch]$Hud,
    [switch]$RollMovie,
    [switch]$BankMovie
)
$width=[int]($Height*16/9)
$extra=if($Orbit){'-SkyOrbit'}else{''}
$scenes=@('Runway','Coast','Gear','Flyby','Sea','Hangar','Canopy')
if($Orbit){$scenes+='Orbit'}
if($RollMovie){
    $Hud=$true
    $extra="-SkyRollMovie"
    New-Item -ItemType Directory -Force "$PSScriptRoot/../Builds/RollMovie" |Out-Null
}
if($BankMovie){
    $Hud=$true
    $extra='-SkyBankMovie'
    New-Item -ItemType Directory -Force "$PSScriptRoot/../Builds/BankMovie" |Out-Null
}
if($Hud -and $Orbit){throw 'HUD und Orbit getrennt testen'}
$mode=if($Hud){'-SkyHUDTest'}else{'-SkyVisual'}
if($Hud){$scenes=@('GroundHUD','AirHUD','LowHUD','TurnHUD','CockpitHUD','PanelHUD','LookHUD','DiveLeft','DiveRight','BankEntry','BankPush','BankHold','BankRecover','OrbitHUD','LoopHUD','LevelHUD','VerticalHUD','GearHalf','GearUp','GearDown')}
if($Ground){
    if($Hud -or $Orbit){throw 'Bodentest einzeln ausführen.'}
    $extra='-SkyGroundTest'
    $scenes=@('Shoulder','Junction','Road','Verge','Airfield','WestField','EastField','SouthTown','NorthTown','Control','Shed','Threshold','Market','Farmland','Harvest','Hedge','Outcrop','ValleyPass')
}
$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv. Kein paralleler Grafiktest.'}
if($Ground){New-Item Builds/Ground -ItemType Directory -Force | Out-Null}
$started=Get-Date
$p=Start-Process $editor -ArgumentList "$PWD\Unreal\Skyfront\Skyfront.uproject -game -windowed -ResX=$width -ResY=$Height -ForceRes -ExecCmds=`"r.ScreenPercentage 100`" $extra -dx11 -NoSplash -NoSound -NoLiveCoding $mode -unattended" -PassThru -Wait -WindowStyle Hidden
if($p.ExitCode){throw "SkyVisual $($p.ExitCode)"}
$log='Unreal/Skyfront/Saved/Logs/Skyfront.log'
$dir=Join-Path 'Builds/Visual' ($started.ToString('yyyyMMdd-HHmmss'))
New-Item $dir -ItemType Directory -Force | Out-Null
$metrics=Select-String $log -Pattern 'SKYNATURE|SKYISLAND|Description : NVIDIA|SKYNAVAL |degenerate triangles|SKYSTATION |SKYHUD |SKYORBIT |ScreenPercentage =|SKYVISUAL shaders ready|SKYFOREST|SKYFLY|SKYRENDER|Failed to compile|Error:|Missing surface|missing bUsedWith|Default Material will be used' | ForEach-Object Line
$metrics|Set-Content "$dir/Metrics.txt"
$metrics
if($Ground -and !($metrics -match 'SKYISLAND fields=3 villages=2 homes=348 modules=30')){throw 'Siedlungen fehlen'}
if($Ground){
    if(@($metrics -match 'SKYNATURE .* count=[1-9]').Count -ne 15){throw 'Naturmodelle fehlen'}
    foreach($view in 'Harvest','Hedge','Outcrop','ValleyPass'){
        if(!($metrics -match "SKYRENDER $view ")){throw "Messung fehlt $view"}
    }
}
foreach($scene in $scenes){
    $shot=if($Ground){Get-Item "Builds/Ground/$scene.png"}else{Get-Item "Builds/$scene.png"}
    if($shot.LastWriteTime -lt $started -or (!$Ground -and !($metrics -match "SKYRENDER $scene "))){throw "Fehlende Aufnahme oder Messung $scene"}
    Copy-Item -LiteralPath $shot.FullName -Destination $dir
    $png=[IO.File]::ReadAllBytes($shot.FullName)
    $w=[Net.IPAddress]::NetworkToHostOrder([BitConverter]::ToInt32($png,16))
    $h=[Net.IPAddress]::NetworkToHostOrder([BitConverter]::ToInt32($png,20))
    "$scene PNG ${w}x${h}"|Add-Content "$dir/Metrics.txt"
    if($w -ne $width -or $h -ne $Height){throw "Bildgröße $scene ${w}x${h} weicht vom Soll ab"}
}
if($metrics -match 'degenerate triangles|Failed to compile|Error:|Missing surface|missing bUsedWith|Default Material will be used'){throw "Grafikfehler. Siehe $dir/Metrics.txt"}
if(!$Ground -and !$Hud -and !($metrics -match 'SKYFLY airborne=1 .*boost=1.00')){throw 'Überflug fehlgeschlagen'}
if($Orbit -and !($metrics -match 'SKYORBIT .* 60\.\d+ seconds')){throw 'Dauertest unvollständig'}
if($Hud -and (!($metrics -match 'SKYHUD GroundHUD ground=1') -or !($metrics -match 'SKYHUD AirHUD ground=0 boost=1.00'))){throw 'HUD-Szenen nicht erreicht'}
if($Hud -and !($metrics -match 'SKYHUD low_warning=1')){throw 'Höhenwarnung fehlt'}
if($Hud){
    function ReadFlightValue($scene,$field){
        $line=$metrics | Where-Object {$_ -match "SKYHUD $scene ground=0"} | Select-Object -First 1
        if($line -notmatch "$field=(-?[0-9.]+)"){throw "Messwert fehlt $scene $field"}
        [double]::Parse($Matches[1],[cultureinfo]::InvariantCulture)
    }
    $yaw=ReadFlightValue TurnHUD yaw
    if($yaw -lt 1 -or $yaw -gt 12 -or (ReadFlightValue TurnHUD bank) -lt 55 -or (ReadFlightValue TurnHUD camera) -lt 32){throw 'Kurve oder Kamerarolle unplausibel'}
    foreach($side in 'DiveLeft','DiveRight'){
        $sign=if($side -eq 'DiveLeft'){-1}else{1}
        if((ReadFlightValue $side yaw)*$sign -lt 3 -or (ReadFlightValue $side climb) -gt -25 -or (ReadFlightValue $side pitch) -gt -12 -or (ReadFlightValue $side altitude) -gt 1170){throw "Diagonale fehlt $side"}
    }
    function RollSample($frame,$field){
        $line=$metrics | Where-Object {$_ -match "SKYHUD FreeRoll frame=$frame "} |Select-Object -First 1
        if($line -notmatch "$field=(-?[0-9.]+)"){throw "Messwert fehlt Rolle $frame $field"}
        [double]::Parse($Matches[1],[cultureinfo]::InvariantCulture)
    }
    if([math]::Abs((RollSample 162 up)) -gt .15 -or (RollSample 290 up) -gt -.98 -or
       [math]::Abs((RollSample 719 bank)-360) -gt 6 -or (RollSample 719 up) -lt .99 -or
       [math]::Abs((RollSample 719 rate)) -gt .1){throw 'Volle Rolle oder Abbremsen nicht verifiziert'}
    if($RollMovie -and @(Get-ChildItem Builds/RollMovie/F????.png | Where-Object LastWriteTime -ge $started).Count -ne 180){
        throw 'Unvollständige Rollenaufnahme'
    }
    function ReadControl($frame,$field){
        $line=$metrics | Where-Object {$_ -match "SKYHUD Controls frame=$frame "} |Select-Object -First 1
        if($line -notmatch "$field=(-?[0-9.]+)"){throw "Messwert fehlt Steuerung $frame $field"}
        [double]::Parse($Matches[1],[cultureinfo]::InvariantCulture)
    }
    if((ReadControl 4381 arrow) -gt .08 -or [math]::Abs((ReadControl 4392 arrow)-.722) -gt .01 -or
       [math]::Abs((ReadControl 4404 arrow)-.955) -gt .01 -or (ReadControl 5100 arrow) -ne 0){
        throw 'Dämpfung des Mauspfeils fehlerhaft'
    }
    if((ReadControl 300 droop) -lt 12 -or (ReadControl 1260 aileron) -lt 14 -or
       (ReadControl 3300 aileron) -gt -8 -or [math]::Abs((ReadControl 5100 aileron)) -gt .1){
        throw 'Flügelsteuerung fehlerhaft'
    }
    # Pixel positions normalized to a 720-line frame. Require both a change
    # in framing and an actual dip relative to the engine exhausts.
    $nose=(ReadFlightValue BankPush noseY)-(ReadFlightValue BankEntry noseY)
    $tail=(ReadFlightValue BankPush tailY)-(ReadFlightValue BankEntry tailY)
    if((ReadFlightValue BankEntry bank) -gt -65 -or $nose -lt 28 -or ($nose-$tail) -lt 25 -or
       (ReadFlightValue BankPush incidence) -gt -4 -or (ReadFlightValue BankPush pitch) -gt -2 -or
       (ReadFlightValue BankHold climb) -gt -12 -or (ReadFlightValue BankRecover incidence) -lt 3 -or
       (ReadFlightValue BankRecover climb) -le (ReadFlightValue BankHold climb)){
        throw "Fehlende Nickbewegung im Kurvenflug. Nase $nose, Heck $tail"
    }
    if($BankMovie){
        $frames=Get-ChildItem Builds/BankMovie/F????.png | Where-Object LastWriteTime -ge $started
        if($frames.Count -ne 180){throw "Unvollständige Aufnahme. $($frames.Count) von 180 Bildern"}
    }
    if(!($metrics -match 'SKYHUD VerticalHUD ground=0 .*pitch=(8|9)\d\.\d eastSpeed=-?\d{1,2}\.\d climb=1\d\d\.')){throw 'Senkrechtflug fehlt'}
    if(!($metrics -match 'SKYSTATION 9 sections')){throw 'Blender-Cockpit fehlt'}
    if(!($metrics -match 'SKYHUD LoopHUD ground=0 .*eastSpeed=-')){throw 'Rückenflug fehlt'}
    if(!($metrics -match 'SKYHUD LevelHUD ground=0 .*eastSpeed=[12]\d\d')){throw 'Looping nicht beendet'}
    if(!($metrics -match 'SKYNAVAL 24 sections')){throw 'Naval E fehlt'}
    if(!($metrics -match 'SKYHUD station SystemsHUD.png fuel=0.62 thrust=0.35 stick=0.0 lever=-10.8')){
        throw 'Cockpit mit rechtem Triebwerksausfall fehlt'
    }
    if(!($metrics -match 'SKYHUD station ControlsHUD.png .*stick=[1-9][0-9]*[.][0-9] lever=-10.8')){
        throw 'Bewegung des Steuerknüppels oder Schubhebels fehlt'
    }
    foreach($name in 'SystemsHUD','ControlsHUD','RudderLeft','RudderNeutral','RudderRight'){
        $image=Get-Item "Builds/$name.png"
        if($image.LastWriteTime -lt $started){throw "Missing rear view $name"}
        Copy-Item -LiteralPath $image.FullName -Destination $dir
    }
    foreach($pose in 'GearHalf extension=0.50 flap=16.00 rudder=-24.80',
                     'GearUp extension=0.00 flap=0.00 rudder=-?0.00',
                     'GearDown extension=1.00 flap=32.00 rudder=24.80'){
        if(!($metrics -match "SKYHUD $pose")){throw "Fahrwerkstest fehlgeschlagen $pose"}
    }
}
Write-Host "Archiv $dir"
