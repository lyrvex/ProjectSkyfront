# One-shot local build after the Epic launcher registers a complete engine.
$ErrorActionPreference = 'Stop'
$root = 'D:\GameDev\UnrealEngine\UE_5.7'
$log = Join-Path $PSScriptRoot '..\Builds\FirstBuild.log'
$end = (Get-Date).AddHours(12)
"$(Get-Date) Warte auf Epic-Registrierung von UE 5.7" | Set-Content $log
while ((Get-Date) -lt $end) {
    $installed = $false
    try {
        $manifest = Get-Content 'C:\ProgramData\Epic\UnrealEngineLauncher\LauncherInstalled.dat' -Raw | ConvertFrom-Json
        $installed = $manifest.InstallationList | Where-Object { $_.AppName -eq 'UE_5.7' -and $_.InstallLocation.TrimEnd('\') -eq $root }
    } catch { $installed = $false }
    if ($installed -and (Test-Path "$root\Engine\Binaries\Win64\UnrealEditor.exe") -and (Test-Path "$root\Engine\Build\BatchFiles\Build.bat")) {
        try {
            & "$PSScriptRoot\BuildEditor.ps1" *>&1 | Out-File $log -Append
            "$(Get-Date) Build erfolgreich" | Add-Content $log
        } catch { "$_" | Add-Content $log; exit 1 }
        exit 0
    }
    Start-Sleep -Seconds 90
}
'Zeitlimit erreicht. Build manuell starten.' | Add-Content $log
