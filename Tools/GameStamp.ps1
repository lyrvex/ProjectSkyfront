param([switch]$Package)
# Cheap change detection on the local PC. No hashing of hundreds of MB on every launch.
$ErrorActionPreference='Stop'
$project=Join-Path (Split-Path $PSScriptRoot) 'Unreal\Skyfront'
$items=@(Get-Item -LiteralPath "$project\Skyfront.uproject")
$items+=Get-ChildItem -LiteralPath "$project\Source","$project\Config","$project\Content" -File -Recurse
if(Test-Path -LiteralPath "$project\Saved\Falcon\Station.bin"){$items+=Get-Item -LiteralPath "$project\Saved\Falcon\Station.bin"}
if($Package){
    $app=Join-Path (Split-Path $PSScriptRoot) 'Builds\FastGame\Windows\Skyfront'
    $items+=Get-Item -LiteralPath "$app\Binaries\Win64\Skyfront.exe"
    foreach($part in 'global.ucas','global.utoc','Skyfront-Windows.pak','Skyfront-Windows.ucas','Skyfront-Windows.utoc'){
        $items+=Get-Item -LiteralPath "$app\Content\Paks\$part"
    }
    if(Test-Path -LiteralPath "$project\Saved\Falcon\Station.bin"){$items+=Get-Item -LiteralPath "$app\Saved\Falcon\Station.bin"}
}
$rows=foreach($item in ($items|Sort-Object FullName)){
    "$($item.FullName) $($item.Length) $($item.LastWriteTimeUtc.Ticks)"
}
$sha=[Security.Cryptography.SHA256]::Create()
try{[BitConverter]::ToString($sha.ComputeHash([Text.Encoding]::UTF8.GetBytes(($rows -join "|"))))}finally{$sha.Dispose()}
