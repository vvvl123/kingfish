$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath $PSScriptRoot
try {
    $keilBin = 'C:\Keil\C51\BIN'
    if (-not (Test-Path -LiteralPath (Join-Path $keilBin 'C51.EXE'))) {
        $keilBin = 'C:\Keil_v5\C51\BIN'
    }
    if (-not (Test-Path -LiteralPath (Join-Path $keilBin 'C51.EXE'))) {
        throw 'Keil C51 not found. Set $keilBin to your C51 BIN folder.'
    }
    $includeDir = Join-Path (Split-Path $keilBin) 'INC'
    foreach ($sourceName in @('home_monitor.c', 'control.c')) {
        & (Join-Path $keilBin 'C51.EXE') $sourceName 'OPTIMIZE(8,SPEED)' "INCDIR($includeDir)"
        if ($LASTEXITCODE -ne 0) { throw "C51 failed: $sourceName" }
    }
    & (Join-Path $keilBin 'A51.EXE') 'STARTUP.A51'
    if ($LASTEXITCODE -ne 0) { throw 'Assembler failed.' }
    & (Join-Path $keilBin 'BL51.EXE') 'home_monitor.OBJ,control.OBJ,STARTUP.OBJ' 'TO' 'home_monitor' 'RAMSIZE(256)'
    if ($LASTEXITCODE -ne 0) { throw 'Linker failed.' }
    & (Join-Path $keilBin 'OH51.EXE') 'home_monitor'
    if ($LASTEXITCODE -ne 0) { throw 'HEX conversion failed.' }
    Write-Host 'Built home_monitor.hex'
} finally {
    Pop-Location
}
