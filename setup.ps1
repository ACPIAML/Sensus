# Builds the SDK and installs it in a folder, for apps in other repositories:
#
#   setup.ps1 -Output C:\Sensus
#
# They then use C:\Sensus\Lib\cmake\Sensus\windows.cmake as their toolchain file.
param(
    [Parameter(Mandatory)][string]$Output,
    [string]$CeSdk = "C:\WINCE700",
    [string]$Qt = "C:\Qt\5.1.0",      # the Qt headers are downloaded to here if they are missing
    [string]$Build = (Join-Path ([IO.Path]::GetTempPath()) "sensus-build"),
    [switch]$Apps                       # build the samples and tools too
)
$ErrorActionPreference = "Stop"
$ProgressPreference = "SilentlyContinue"    # makes downloads a lot faster
$source = $PSScriptRoot

function Run($Program) {
    & $Program @args
    if ($LASTEXITCODE) { throw "$Program failed ($LASTEXITCODE)" }
}

if (-not (Test-Path "$CeSdk\sdk\bin\i386\arm\cl.exe")) {
    throw "No Windows CE compilers in $CeSdk"
}
$CeSdk = (Resolve-Path $CeSdk).Path
$env:SENSUS_CE_SDK = $CeSdk
$paths = "$CeSdk\sdk\bin\i386\arm", "$CeSdk\sdk\bin\i386"
$env:PATH = ($paths + $env:PATH) -join ";"

$hashes = @{
    qtbase = "be4a7c93e5ca0e1c581946b7b94749a48b332493cad3a14d6ed572216753c2f6"
    qtdeclarative = "71374c3a178d656aac0d3e634cbc472fecdcae8bcb2bf900b3f85ca04603d5d3"
}
New-Item -ItemType Directory -Force $Qt | Out-Null
$Qt = (Resolve-Path $Qt).Path
foreach ($module in $hashes.Keys) {
    $name = "$module-opensource-src-5.1.0"
    if (Test-Path "$Qt\$name\include") { continue }
    $zip = "$Qt\$name.zip"
    if (-not (Test-Path $zip)) {
        Write-Host "Downloading $name"
        Invoke-WebRequest -UseBasicParsing -OutFile $zip `
            "https://download.qt.io/archive/qt/5.1/5.1.0/submodules/$name.zip"
    }
    if ((Get-FileHash $zip).Hash -ne $hashes[$module]) { throw "$zip is damaged" }
    # Only what the SDK needs, the rest is a lot
    Run "$env:SystemRoot\System32\tar.exe" -xf $zip -C $Qt "$name/include" "$name/src/*.h" `
        "$name/LICENSE*" "$name/LGPL*"
}

$with = if ($Apps) { "ON" } else { "OFF" }
Run cmake -S $source -B $Build -G Ninja -DCMAKE_BUILD_TYPE=Release `
    "-DCMAKE_TOOLCHAIN_FILE=$source\cmake\windows.cmake" "-DCE_SDK=$($CeSdk -replace '\\', '/')" `
    "-DSENSUS_QT_DIR=$Qt\qtbase-opensource-src-5.1.0" `
    "-DSENSUS_QTDECLARATIVE_DIR=$Qt\qtdeclarative-opensource-src-5.1.0" "-DSENSUS_BUILD_APPS=$with"
Run cmake --build $Build
Run cmake --install $Build --prefix $Output | Out-Null
$Output = (Resolve-Path $Output).Path

Write-Host "The SDK is in $Output"
