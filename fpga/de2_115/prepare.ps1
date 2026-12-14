# Prepare a disposable integration tree without changing the Git index or branches.
[CmdletBinding()]
param([string]$Name = "integration-$(Get-Date -Format yyyyMMdd-HHmmss)")
$ErrorActionPreference = 'Stop'
if ($Name -notmatch '^[a-zA-Z0-9_-]+$') { throw 'Use a new directory name under build/' }
Push-Location (Join-Path $PSScriptRoot '../..')
try {
    $dest = Join-Path $PWD "build/$Name"
    if (Test-Path -LiteralPath $dest) { throw "Directory already exists: $dest" }
    New-Item -ItemType Directory "$dest/fpga/de2_115" | Out-Null
    # Use the board endpoint including response serialization and the matching tests.
    git archive --format=zip -o "$dest/board.zip" 58703c9 rtl/board rtl/transport tb
    if ($LASTEXITCODE) { throw 'Fetch origin/thanh/board-uart (58703c9) first' }
    Expand-Archive "$dest/board.zip" -DestinationPath $dest
    git archive --format=zip -o "$dest/model.zip" 19417c6 tb/tb_vectors_p0.v tb/vectors/p0 model configs tests
    if ($LASTEXITCODE) { throw 'Fetch origin/huy (19417c6) first' }
    Expand-Archive "$dest/model.zip" -DestinationPath $dest
    Copy-Item rtl/common,rtl/tx,rtl/rx -Recurse -Destination "$dest/rtl"
    Copy-Item tb/tb_*.v -Exclude tb_packet_endpoint.v -Destination "$dest/tb"
    Copy-Item tb/*.do,tb/questa.tcl,tb/host_uart.py -Destination "$dest/tb"
    Copy-Item host -Destination $dest -Recurse
    Copy-Item tests/test_g0_protocol.py,tests/test_g4_transport.py -Destination "$dest/tests"
    Copy-Item configs/channel_cases.json -Destination "$dest/configs"
    Copy-Item model/channel.py -Destination "$dest/model"

    # Apply Khoi's handoff to the isolated copy only. Never publish CAPS=7
    # with the default TRAIN_EN=0 core and truncated RAM addresses.
    $top = "$dest/rtl/board/de2_115_top.v"
    $lines = (Get-Content $top) -replace 'LCP\(LCP\)\) u_core', 'LCP(LCP), .TRAIN_EN(TRAIN_EN)) u_core'
    if (!($lines -match 'TRAIN_EN\(TRAIN_EN\)\) u_core')) { throw 'Check u_core parameters' }
    $lines | Where-Object { $_ -notmatch 'TRAIN_EN must stay 0' } | Set-Content $top -Encoding utf8

    $project = "$dest/fpga/de2_115"
    Copy-Item fpga/de2_115/de2_115.qpf,fpga/de2_115/de2_115.qsf,fpga/de2_115/de2_115.sdc -Destination $project
    $qsf = Get-Content "$project/de2_115.qsf"
    $qsf -replace 'PROFILE_ID 0','PROFILE_ID 2' | Set-Content "$project/p2.qsf" -Encoding ascii
    $qsf -replace 'SELFTEST 0','SELFTEST 1' -replace 'TRAIN_EN 1','TRAIN_EN 0' -replace 'CAPS 7','CAPS 0' |
        Set-Content "$project/selftest.qsf" -Encoding ascii
    foreach ($rev in 'p2','selftest') {
        "PROJECT_REVISION = `"$rev`"" | Set-Content "$project/$rev.qpf" -Encoding ascii
    }
    Write-Output $dest
} finally {
    Pop-Location
}
