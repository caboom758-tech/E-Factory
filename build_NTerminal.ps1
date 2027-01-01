param(
    [string]$Output = "build\bin\EFactory.exe",
    [int]$Jobs = [Environment]::ProcessorCount
)

$ErrorActionPreference = "Stop"
$buildScript = Join-Path $PSScriptRoot "build.ps1"

try {
    & $buildScript -Output $Output -Jobs $Jobs -Windowed
    if ($LASTEXITCODE -ne 0) {
        throw "Build failed (exit code $LASTEXITCODE)."
    }
}
catch {
    Write-Host ""
    Write-Host "[ERROR] $($_.Exception.Message)" -ForegroundColor Red
    exit 1
}
