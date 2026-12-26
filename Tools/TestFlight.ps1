param([string]$Engine = $env:UE_ROOT)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$project = Join-Path $root 'Unreal\Skyfront\Skyfront.uproject'
$log = Join-Path $root 'Builds\skytest.log'
New-Item -ItemType Directory -Force -Path (Split-Path $log) | Out-Null
if (!$Engine) {
    $Engine = 'D:\GameDev\UnrealEngine\UE_5.7'
    if (!(Test-Path $Engine)) { $Engine = Join-Path $env:ProgramFiles 'Epic Games\UE_5.7' }
}
$editor = Join-Path $Engine 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
if (!(Test-Path -LiteralPath $editor)) { throw "Unreal Editor fehlt: $editor" }
if (Test-Path 'D:\GameDev\Cache') {
    ${env:UE-ZenDataPath} = 'D:\GameDev\Cache\Zen'
    ${env:UE-LocalDataCachePath} = 'D:\GameDev\Cache\DerivedData'
}
& $editor $project -game -NullRHI -NoSound -unattended -NoSplash -NoLiveCoding -SkyTest -SkyRunwayChecks -NoShaderCompile -NoLoadingScreen -stdout *> $log
$exitCode = $LASTEXITCODE
$cases = 'Bremsen 000', 'Bremsen 180', 'Abheben 000', 'Abheben 180', 'Gras 3 m/s', 'Gras 5 m/s', 'Asphalt 5 m/s'
$lines = Get-Content -LiteralPath $log
if ($exitCode -ne 0 -or ($lines -match 'SKYSURFACE .*pass=0|SKYSURFACE reset failed')) {
    throw "Flugtest fehlgeschlagen. Siehe $log"
}
for ($i=0; $i -lt $cases.Count; $i++) {
    $result = $lines -match "SKYSURFACE case=$i pass=1 "
    if (!$result) { throw "Pruefung fehlt: $($cases[$i]). Siehe $log" }
    "$($cases[$i]) OK"
}
if (!($lines -match 'SKYTEST landed=1 ')) { throw "Landetest fehlgeschlagen. Siehe $log" }
$lines -match 'SKYTEST landed=1 '
