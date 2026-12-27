# Plot the line stream produced by Tests/Combiner.cpp. No editor or game needed.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$root = Split-Path $PSScriptRoot
$lines = Get-Content -LiteralPath (Join-Path $root 'Builds/Combiner-lines.txt')
if ($lines.Count -lt 250) {throw 'Combiner-Linien fehlen'}
$image = [Drawing.Bitmap]::new(1350,700)
$canvas = [Drawing.Graphics]::FromImage($image)
$canvas.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::AntiAlias
$canvas.TextRenderingHint = [Drawing.Text.TextRenderingHint]::AntiAliasGridFit
$canvas.Clear([Drawing.Color]::FromArgb(7,18,24))
$pen = [Drawing.Pen]::new([Drawing.Color]::FromArgb(77,255,145),2)
$grid = [Drawing.Pen]::new([Drawing.Color]::FromArgb(34,61,68),1)
$label = [Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(194,217,222))
$font = [Drawing.Font]::new("Consolas",14,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
try {
    $canvas.DrawString('01   ZIELVERFOLGUNG      /      KM/H + M',$font,$label,61,42)
    $canvas.DrawString('02   ENDANFLUG      /      KTS + FT',$font,$label,731,42)
    $canvas.DrawString('SKYFRONT    /    SIMULIERTE INSTRUMENTENDATEN    /    STRICHPROBE OHNE UNREAL',$font,$label,61,646)
    foreach ($x in 57,727) {
        $canvas.DrawRectangle($grid,$x,102,566,504)
        $canvas.DrawLine($grid,$x-12,354,$x,354)
        $canvas.DrawLine($grid,$x+566,354,$x+578,354)
        $canvas.DrawLine($grid,$x+283,90,$x+283,102)
        $canvas.DrawLine($grid,$x+283,606,$x+283,618)
    }
    foreach ($row in $lines) {
        [single[]]$a = $row.Split(' ')
        if ($a.Length -ne 4) {throw 'Ungültige Koordinaten'}
        $canvas.DrawLine($pen,$a[0],$a[1],$a[2],$a[3])
    }
    $image.Save((Join-Path $root 'Documentation/Glass.png'),[Drawing.Imaging.ImageFormat]::Png)
} finally {
    $font.Dispose()
    $label.Dispose()
    $grid.Dispose()
    $pen.Dispose()
    $canvas.Dispose()
    $image.Dispose()
}
