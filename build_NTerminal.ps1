param(
    [string]$Output = "build\bin\EFactory.exe",
    [int]$Jobs = [Environment]::ProcessorCount
)

$ErrorActionPreference = "Stop"
$buildScript = Join-Path $PSScriptRoot "build.ps1"
& $buildScript -Output $Output -Jobs $Jobs -Windowed
