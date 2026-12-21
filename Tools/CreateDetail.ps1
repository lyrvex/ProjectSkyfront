param([switch]$ImportOnly,[switch]$HillsOnly)
$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot\.."
if(Get-Process UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue){throw 'Unreal ist bereits aktiv.'}
${env:UE-ZenDataPath}='D:\GameDev\Cache\Zen'
${env:UE-LocalDataCachePath}='D:\GameDev\Cache\DerivedData'
$editor='D:\GameDev\UnrealEngine\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$flags=if($ImportOnly){'-ImportOnly'}elseif($HillsOnly){'-HillsOnly'}else{'-BuildDetail'}
& $editor "$PWD\Unreal\Skyfront\Skyfront.uproject" -DisablePlugins=AndroidFileServer -run=pythonscript "-script=$PWD\Tools\CreateDetail.py" $flags -NullRHI -unattended -NoSound -stdout *> Builds/detail.log
if($LASTEXITCODE -ne 0){Select-String 'Error:|Traceback' Builds/detail.log | Select-Object -Last 12;throw '4K material build failed'}
Select-String 'SFDETAIL' Unreal/Skyfront/Saved/Logs/Skyfront.log
