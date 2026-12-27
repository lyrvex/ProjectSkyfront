param([string]$Engine='D:\GameDev\UnrealEngine\UE_5.7')
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
$project=Join-Path $root 'Unreal\Skyfront'
$target=Join-Path $root 'Builds\FastGame'
$game=Join-Path $target 'Windows\Skyfront'
$stamp=Join-Path $game 'Verified.txt'
$uat=Join-Path $Engine 'Engine\Build\BatchFiles\RunUAT.bat'
if(Get-Process UnrealEditor,UnrealEditor-Cmd,Skyfront -ErrorAction SilentlyContinue){throw 'Bitte Skyfront und den Editor zuerst schliessen.'}
if(Test-Path -LiteralPath $stamp){Remove-Item -LiteralPath $stamp}
$signature=& "$PSScriptRoot\GameStamp.ps1"
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
& $uat BuildCookRun "-project=$project\Skyfront.uproject" -noP4 -platform=Win64 -clientconfig=Development -build -cook -map=/Engine/Maps/Entry -stage -pak -archive "-archivedirectory=$target" -unattended -utf8output -noeditorcompile -nocompileeditor -ubtargs="-MaxParallelActions=3" '-AdditionalCookerOptions=-DisablePlugins=AndroidFileServer'
if($LASTEXITCODE){throw "Paketbau fehlgeschlagen ($LASTEXITCODE)"}
if((Get-FileHash "$game\Binaries\Win64\Skyfront.exe").Hash -ne (Get-FileHash "$project\Binaries\Win64\Skyfront.exe").Hash){throw 'Veraltetes Spielmodul im Paket'}
$deck='Naval'
$local=Join-Path $project 'Saved\Falcon\Station.bin'
$destination=Join-Path $game 'Saved\Falcon\Station.bin'
if(Test-Path -LiteralPath $local){
    $deck='Falcon'
    New-Item -ItemType Directory -Force -Path (Split-Path $destination)|Out-Null
    Copy-Item -LiteralPath $local -Destination $destination -Force
    if((Get-FileHash $local).Hash -ne (Get-FileHash $destination).Hash){throw 'Cockpit-Kopie fehlerhaft'}
}elseif(Test-Path -LiteralPath $destination){throw 'Alte lokale Cockpitkopie im Paket. Bitte vor dem Wechsel sichern.'}
$check=& "$PSScriptRoot\TestStartup.ps1"
$check
if(!(Select-String -Path $check.Log -Pattern "SKYSTATION .*deck=$deck" -Quiet)){throw 'Cockpit fehlt'}
if($signature -ne (& "$PSScriptRoot\GameStamp.ps1")){throw 'Projekt wurde beim Bauen geaendert. Paket bleibt deaktiviert.'}
[IO.File]::WriteAllText($stamp,(& "$PSScriptRoot\GameStamp.ps1" -Package))
