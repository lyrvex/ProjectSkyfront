param([string]$Engine = "D:\GameDev\UnrealEngine\UE_5.7")
$ErrorActionPreference = "Stop"
$project = (Resolve-Path "$PSScriptRoot\..\Unreal\Skyfront\Skyfront.uproject").Path
$build = Join-Path $Engine "Engine\Build\BatchFiles\Build.bat"
if (!(Test-Path $build)) { throw "Unreal Build.bat fehlt unter $Engine" }
$env:UE_LocalDataCachePath = "D:\GameDev\Cache\DerivedData"
& $build SkyfrontEditor Win64 Development "-Project=$project" -WaitMutex -MaxParallelActions=1 -NoUBA
if ($LASTEXITCODE) { throw "UE Build fehlgeschlagen ($LASTEXITCODE)" }

