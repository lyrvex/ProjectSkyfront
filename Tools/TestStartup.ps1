param([switch]$EditorGame,[switch]$Intro,[switch]$NavalDeck,[switch]$District,[switch]$Radio,[int]$TimeoutSeconds=240)
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
$project=Join-Path $root 'Unreal\Skyfront'
$folder=Join-Path $root 'Builds\FastGame\Windows\Skyfront'
$game=Join-Path $folder 'Binaries\Win64\Skyfront.exe'
$kind='Package'
$cwd=Split-Path $game
$flags=@('-dx11','-NoSplash','-NoLiveCoding','-NoSaveConfig','-unattended','-RenderOffscreen','-windowed','-ForceRes','-ResX=1280','-ResY=720','-NoSound')
if($EditorGame){
    $kind='Editor'
    $game='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
    $cwd=$root
    $flags=@(('"' + $project + '\Skyfront.uproject"'),'-game')+$flags
    if(Test-Path D:\GameDev\Cache){
        ${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
        ${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
    }
}else{
    $flags+=('-GameUserSettingsINI="'+$project+'\Saved\Config\WindowsEditor\GameUserSettings.ini"')
}
if($Radio){$District=$true;$flags+="-SkyRadioTest";$kind+="Radio"}
if($District){$flags+=@('-SkyDistrictTest','-SkyHUDTest');$kind+='District'}
else{$flags+='-SkyStartupTest';if(!$Intro){$flags+='-SkyDirectMenu'}}
if($NavalDeck){$flags+='-NavalDeck'}
if(Get-Process UnrealEditor,Skyfront -ErrorAction SilentlyContinue){throw 'Skyfront oder der Editor ist aktiv.'}
$log=Join-Path $root ("Builds\Start-$kind-"+(Get-Date -Format 'yyyyMMdd-HHmmss')+'.log')
$flags+=('-abslog="'+$log+'"')
$start=[datetime]::UtcNow
$proc=Start-Process -FilePath $game -WorkingDirectory $cwd -ArgumentList $flags -PassThru -WindowStyle Hidden
Write-Host "$kind PID $($proc.Id) $log"
if(!$proc.WaitForExit($TimeoutSeconds*1000)){
    if(!$proc.HasExited){Stop-Process -InputObject $proc}
    throw 'Zeitlimit im Starttest'
}
if($proc.ExitCode -ne 0){throw "Exit $($proc.ExitCode)"}
$lines=Get-Content -LiteralPath $log
$fail=$lines|Where-Object {$_ -match 'Fatal error:|Ensure condition failed|Unhandled Exception|LogTemp: Error:|Failed to find object|Failed to load package'}
if($fail){$fail|Select-Object -First 8;throw 'Ladefehler'}
function Measure-SkyPhase([string]$marker){
    $row=$lines|Where-Object {$_ -match $marker}|Select-Object -First 1
    if(!$row){throw "Fehlt $marker"}
    $end=[datetime]::ParseExact($row.Substring(1,23),'yyyy.MM.dd-HH.mm.ss:fff',[cultureinfo]::InvariantCulture)
    [Math]::Round(($end-$start).TotalSeconds,3)
}
$world=Measure-SkyPhase 'SKYFRONT READY'
$engine=Measure-SkyPhase 'Engine is initialized'
$menu=Measure-SkyPhase 'SKYSTART menu ready'
if($District){
    $expected=9
    if($Radio){
        $expected=10
        if(!($lines -match 'SKYRADIO selected=[0-5] accepted=1') -or !($lines -match 'frame=District-Radio.png')){throw 'Funkauftrag fehlt'}
    }
    if(($lines -match 'SKYBASE frame=').Count -ne $expected -or !($lines -match 'SKYBASE lift=532.3') -or !($lines -match 'District-Map.png .*radar=5')){throw 'Flugprobe fehlgeschlagen'}
}
[pscustomobject]@{Mode=$kind;WorldSeconds=$world;EngineSeconds=$engine;MenuSeconds=$menu;Log=$log}
