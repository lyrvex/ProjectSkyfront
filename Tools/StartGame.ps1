param([switch]$EditorGame,[switch]$CheckOnly,[switch]$Intro,[switch]$MeasureStart,[switch]$Performance)
$ErrorActionPreference='Stop'
$root=Split-Path $PSScriptRoot
$project=Join-Path $root 'Unreal\Skyfront'
$uproject=Join-Path $project 'Skyfront.uproject'
$folder=Join-Path $root 'Builds\FastGame\Windows\Skyfront'
$game=Join-Path $folder 'Binaries\Win64\Skyfront.exe'
$stamp=Join-Path $folder 'Verified.txt'
$gate=[Threading.Mutex]::new($false,'Local\SkyfrontDesktopLaunch')
try {
    try { $locked=$gate.WaitOne(0) } catch [Threading.AbandonedMutexException] { $locked=$true }
    if(!$locked){ Write-Host 'Skyfront startet bereits.'; return }
    if(!$CheckOnly -and (Get-Process Skyfront,UnrealEditor -ErrorAction SilentlyContinue)){
        foreach($p in Get-CimInstance Win32_Process -Filter "Name='Skyfront.exe' OR Name='UnrealEditor.exe'"){
            if($p.ExecutablePath -eq $game -or ($p.CommandLine -like "*$uproject*" -and $p.CommandLine -match '(?i)\s-game\b')){
                Write-Host "Skyfront ist bereits aktiv (PID $($p.ProcessId))."
                return
            }
        }
    }
    $params=@('-dx11','-NoSplash','-NoLiveCoding')
    if($Performance){$params+=(& "$PSScriptRoot\Performance.ps1")}
    if(!$Intro){$params+='-SkyDirectMenu'}
    $fast=(!$EditorGame -and (Test-Path -LiteralPath $game) -and (Test-Path -LiteralPath $stamp))
    if($fast){
        try{$fast=(& "$PSScriptRoot\GameStamp.ps1" -Package) -eq [IO.File]::ReadAllText($stamp).Trim()}
        catch{$fast=$false}
    }
    if($fast){
        $exe=$game
        $cwd=Split-Path $exe
        $params+=('-GameUserSettingsINI="'+$project+'\Saved\Config\WindowsEditor\GameUserSettings.ini"')
        Write-Host 'Skyfront startet direkt ...'
    }else{
        $exe='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor.exe'
        $cwd=$root
        $params=@(('"'+$uproject+'"'),'-game')+$params
        if(!(Test-Path -LiteralPath "$project\Binaries\Win64\UnrealEditor-Skyfront.dll")){throw 'Spielmodul fehlt. Siehe README.md.'}
        Write-Host 'Skyfront startet im Unreal-Spielmodus ...'
    }
    if(!(Test-Path -LiteralPath $exe)){throw "Fehlt: $exe"}
    if($CheckOnly){Write-Output $exe;return}
    if($MeasureStart){
        $log=Join-Path $root ('Builds\Desktop-'+(Get-Date -Format 'yyyyMMdd-HHmmss')+'.log')
        $params+=@('-SkyStartupTest','-NoSaveConfig','-NoSound','-unattended',('-abslog="'+$log+'"'))
        Write-Host "Starttest $log"
    }
    $process=Start-Process -FilePath $exe -WorkingDirectory $cwd -ArgumentList $params -WindowStyle Normal -PassThru
    if($MeasureStart){
        $gate.ReleaseMutex()
        $locked=$false
        if(!$process.WaitForExit(240000)){
            if(!$process.HasExited){Stop-Process -InputObject $process}
            throw 'Zeitlimit im Starttest'
        }
        if($process.ExitCode -or !(Select-String -Path $log -Pattern 'SKYSTART menu ready' -Quiet)){throw 'Menue nicht erreicht'}
    }
} finally {
    if($locked){$gate.ReleaseMutex()}
    $gate.Dispose()
}
