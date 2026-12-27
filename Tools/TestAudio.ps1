# Run in a Visual Studio Developer PowerShell with cl.exe on PATH.
$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/.."
try {
    New-Item -ItemType Directory -Force Builds | Out-Null
    & cl.exe /nologo /EHsc /std:c++17 /O2 /FoBuilds\Audio.obj /FeBuilds\Audio.exe Tests\Audio.cpp
    if($LASTEXITCODE){throw 'Audio test build failed'}
    & ./Builds/Audio.exe
    if($LASTEXITCODE){throw 'Audio test failed'}
    foreach($name in "Skyfront-Audio","Weapons","Burner"){
    $inputFile=if($name -eq "Skyfront-Audio"){"SkySound"}else{$name}
    $writer=[IO.BinaryWriter]::new([IO.File]::Create("$PWD/Builds/$name.wav"))
    try {
        $pcm=[IO.File]::ReadAllBytes("$PWD/Builds/$inputFile.pcm")
        $writer.Write([Text.Encoding]::ASCII.GetBytes('RIFF'))
        $writer.Write([int](36+$pcm.Length))
        $writer.Write([Text.Encoding]::ASCII.GetBytes('WAVEfmt '))
        $writer.Write(16)
        $writer.Write([int16]1)
        $writer.Write([int16]1)
        $writer.Write(32000)
        $writer.Write(64000)
        $writer.Write([int16]2)
        $writer.Write([int16]16)
        $writer.Write([Text.Encoding]::ASCII.GetBytes('data'))
        $writer.Write($pcm.Length)
        $writer.Write($pcm)
    } finally { $writer.Dispose() }
    }
} finally { Pop-Location }
