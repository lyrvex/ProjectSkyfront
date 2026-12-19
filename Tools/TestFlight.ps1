$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$project = Join-Path $root 'Unreal\Skyfront\Skyfront.uproject'
$log = Join-Path $root 'Builds\skytest.log'
$editor = 'D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$env:UE_ZenDataPath = 'D:\GameDev\Cache\Zen'
${env:UE-ZenDataPath} = $env:UE_ZenDataPath
${env:UE-LocalDataCachePath} = 'D:\GameDev\Cache\DerivedData'

& $editor $project -game -NullRHI -NoSound -unattended -NoSplash -NoLiveCoding -SkyTest -NoShaderCompile -NoLoadingScreen -stdout *> $log
$exitCode = $LASTEXITCODE
Get-Content -LiteralPath $log -Tail 6
if ($exitCode -ne 0 -or !(Select-String -Quiet -LiteralPath $log -SimpleMatch 'SKYTEST landed=1')) {
    throw "Landetest fehlgeschlagen. Siehe $log"
}
