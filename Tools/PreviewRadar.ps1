# Plot the four straight-alpha WX samples from Tests/WeatherRadar.cpp.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$root = Split-Path $PSScriptRoot
$radar = [IO.File]::ReadAllBytes((Join-Path $root 'Builds/WeatherRadar.bgra'))
$heightMap = [IO.File]::ReadAllBytes((Join-Path $root 'Unreal/Skyfront/Content/FlightData/Theater.bgra'))
if ($radar.Length -ne 1638400 -or $heightMap.Length -ne 16777216) {throw 'BGRA image dimensions do not match'}
function New-SkyfrontRadarBitmap([byte[]]$data,[int]$size,[int]$offset) {
    $bmp = [Drawing.Bitmap]::new($size,$size,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $block = $bmp.LockBits([Drawing.Rectangle]::new(0,0,$size,$size),[Drawing.Imaging.ImageLockMode]::WriteOnly,$bmp.PixelFormat)
    try {
        [Runtime.InteropServices.Marshal]::Copy($data,$offset,$block.Scan0,$size*$size*4)
    } finally { $bmp.UnlockBits($block) }
    return $bmp
}
$image = [Drawing.Bitmap]::new(1460,764)
$canvas = [Drawing.Graphics]::FromImage($image)
$canvas.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::AntiAlias
$canvas.TextRenderingHint = [Drawing.Text.TextRenderingHint]::AntiAliasGridFit
$canvas.Clear([Drawing.Color]::FromArgb(7,18,24))
$pen = [Drawing.Pen]::new([Drawing.Color]::FromArgb(210,205,237,240),1.2)
$grid = [Drawing.Pen]::new([Drawing.Color]::FromArgb(100,121,172,174),1.)
$mint = [Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(77,255,145))
$dim = [Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(153,183,193))
$bright = [Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(229,240,240))
$headline = [Drawing.Font]::new('Segoe UI Semibold',24,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
$heading = [Drawing.Font]::new('Segoe UI Semibold',21,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
$type = [Drawing.Font]::new('Consolas',16,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
$small = [Drawing.Font]::new('Segoe UI',17,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
$map = New-SkyfrontRadarBitmap $heightMap 2048 0
try {
    # Keep the full-size navigation plate in sync with the current heightfield.
    $map.Save((Join-Path $root 'Documentation/Theater.png'),[Drawing.Imaging.ImageFormat]::Png)
    $canvas.DrawString('WX   /   SKYFRONT',$headline,$mint,43,29)
    $canvas.DrawString('WETTERRADAR     80 x 80 KM     T + 441 s     250 M / PIXEL',$type,$dim,305,36)
    $canvas.DrawString('SCHWACH',$type,$dim,1105,36)
    $colors = '#2DE45F','#F9E12A','#FF4036','#F22ED7'
    for ($i=0; $i -lt 4; $i++) {
        $brush = [Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($colors[$i]))
        $canvas.FillRectangle($brush,(1180+$i*39),39,36,13)
        $brush.Dispose()
    }
    $canvas.DrawString('STARK',$type,$dim,1347,36)
    $canvas.DrawLine($grid,48,80,1412,80)
    $names = 'Gewitter','Hurrikan','Tornado','Vulkanasche'
    $notes = 'Wechselnde Zellen','Ruhiges Auge','Rotierender Haken','Fahne im Wind'
    $cx = 160. + (2600. + 24100.*[Math]::Sin(441.*.00117))/250.
    $cy = 160. + (1200. - 19700.*[Math]::Sin(441.*.0016))/250.
    for ($i=0; $i -lt 4; $i++) {
        $x = 48+$i*348
        $canvas.DrawString(('0'+($i+1)),$type,$mint,$x,112)
        $canvas.DrawString($names[$i],$heading,$bright,($x+36),105)
        $panel = New-SkyfrontRadarBitmap $radar 320 ($i*409600)
        try {
            $px = if ($i -eq 3) {262} else {[int]$cx}
            $py = if ($i -eq 3) {50} else {[int]$cy}
            $view = [Drawing.Rectangle]::new($x,151,320,320)
            $canvas.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
            $canvas.DrawImage($map,$view)
            $canvas.DrawImageUnscaled($panel,$x,151)
            $canvas.DrawRectangle($grid,$view)
            $canvas.DrawRectangle($pen,($x+$px-36),(151+$py-20),72,40)
            $canvas.DrawString($notes[$i],$small,$bright,($x-2),489)
            $clip = [Drawing.RectangleF]::new(($px-36),($py-20),72,40)
            $base = [Drawing.RectangleF]::new((($px-36)*6.4),(($py-20)*6.4),460.8,256)
            $detail = [Drawing.RectangleF]::new($x,529,320,178)
            $canvas.DrawImage($map,$detail,$base,[Drawing.GraphicsUnit]::Pixel)
            $canvas.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::Bilinear
            $canvas.DrawImage($panel,$detail,$clip,[Drawing.GraphicsUnit]::Pixel)
        } finally { $panel.Dispose() }
    }
    $canvas.DrawString('AUSSCHNITTE    18 x 10 KM',$type,$dim,45,724)
    $canvas.DrawString('SIMULATION    /    KEINE SPIELAUFNAHME',$type,$dim,1068,724)
    $image.Save((Join-Path $root 'Documentation/Radar.png'),[Drawing.Imaging.ImageFormat]::Png)
} finally {
    foreach ($obj in @($map,$small,$type,$heading,$headline,$bright,$mint,$dim,$pen,$grid,$canvas,$image)) {$obj.Dispose()}
}
