# Program volatile SRAM only. Never write configuration flash.
[CmdletBinding()]
param([switch]$CheckOnly)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$out = Join-Path $root 'build/demo-p0/fpga/de2_115/output_files'
$manifest = Join-Path $root 'runs/20261216_demo/sha256.txt'
$bin = 'D:\quartus2\quartus\bin64'
if (!(Test-Path "$bin/quartus_pgm.exe")) {
    $bin = Split-Path (Get-Command quartus_pgm.exe).Source
}

function Test-DemoImage([string]$name) {
    $path = Join-Path $out "$name.sof"
    if (!(Test-Path -LiteralPath $path)) {
        throw "Missing $path. Extract the demo package or use Quartus Programmer with your own build."
    }
    $hash = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
    if ((Get-Content $manifest) -notcontains "$hash  $name.sof") {
        throw "SHA-256 mismatch: $path"
    }
    Write-Host "SHA-256 OK  $name.sof"
}

if ($CheckOnly) {
    Test-DemoImage 'de2_115'
    Test-DemoImage 'selftest'
    & "$bin/jtagconfig.exe"
    exit $LASTEXITCODE
}

Write-Host 'DE2-115  |  EP4CE115F29C7  |  JTAG SRAM'
Write-Host 'Check SW19 RUN, JP7 3.3 V and USB-Blaster. Power off before changing jumpers.'
Write-Host '1  P0 UART  - Demo_OTFS.cmd, 115200 8N1'
Write-Host '2  Selftest - KEY1, LEDG5 PASS, no UART'
$choice = Read-Host 'Select 1 or 2 to program, Enter to cancel'
if ($choice -notin '1','2') { exit 0 }
$rev = if ($choice -eq '1') { 'de2_115' } else { 'selftest' }
Test-DemoImage $rev
$chain = @(& "$bin/jtagconfig.exe")
$status = $LASTEXITCODE
$chain | Out-Host
$cables = @($chain | Where-Object { $_ -match '^\s*\d+\)' })
$devices = @($chain | Where-Object { $_ -match '^\s*[0-9A-F]{8}\s' })
if ($status -or $cables.Count -ne 1 -or $cables[0] -notmatch 'USB-Blaster' -or
    $devices.Count -ne 1 -or $devices[0] -notmatch 'EP4CE115') {
    throw 'Expected one USB-Blaster with one EP4CE115. Check power, cable, driver and JTAG chain.'
}
$cable = ($cables[0] -replace '^\s*\d+\)\s*','').Trim()
Push-Location $out
try {
    & "$bin/quartus_pgm.exe" -c $cable -m JTAG -o "P;$rev.sof@1"
    if ($LASTEXITCODE) { throw 'Programming failed. Check the Quartus output above.' }
} finally { Pop-Location }
Write-Host 'OK. Press and release KEY0. LEDG0 should blink at 1 Hz.'
if ($choice -eq '1') { Write-Host 'Open Demo_OTFS.cmd, select Board DE2-115, COM and HELLO.' }
else { Write-Host 'Press KEY1. LEDG5 lights on PASS.' }
