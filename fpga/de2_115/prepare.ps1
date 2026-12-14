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
    # Copy current sources, excluding generated simulation libraries and caches.
    $files = git ls-files --cached --others --exclude-standard -- rtl tb host tests configs model runs/20261212-193805_questa
    if ($LASTEXITCODE) { throw 'Cannot list project sources' }
    foreach ($file in ($files | Sort-Object -Unique)) {
        $target = Join-Path $dest $file
        New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
        Copy-Item -LiteralPath $file -Destination $target
    }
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
