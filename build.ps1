param(
    [string]$Output = "build\bin\EFactory.exe",
    [int]$Jobs = [Environment]::ProcessorCount,
    [switch]$Windowed,
    [string]$SDL2Root = "C:\Libraries\SDL2-2.32.10"
)

$ErrorActionPreference = "Stop"

trap {
    $message = $_.Exception.Message
    Write-Host ""
    Write-Host "[ERROR] $message" -ForegroundColor Red

    if ($_.InvocationInfo -and $_.InvocationInfo.ScriptLineNumber) {
        Write-Host "[ERROR] build.ps1 line $($_.InvocationInfo.ScriptLineNumber)" -ForegroundColor DarkRed
    }

    exit 1
}

$incRoot = Join-Path $PSScriptRoot "src"

if ($Jobs -lt 1) {
    throw "Jobs must be at least 1."
}

$compiler = Get-Command g++ -ErrorAction SilentlyContinue
if (-not $compiler) {
    throw "g++ was not found. Install MinGW-w64 and add its bin directory to PATH."
}

$pkgConfig = Get-Command pkg-config -ErrorAction SilentlyContinue
if (-not $pkgConfig) {
    throw "pkg-config was not found. Install it and add its bin directory to PATH."
}

$target = & $compiler.Source -dumpmachine
if ($LASTEXITCODE -ne 0) {
    throw "Could not determine the compiler target."
}

$sdl2Prefix = Join-Path $SDL2Root $target
$sdl2PkgConfig = Join-Path $sdl2Prefix "lib\pkgconfig"
if (Test-Path $SDL2Root) {
    if (-not (Test-Path (Join-Path $sdl2PkgConfig "sdl2.pc"))) {
        throw "SDL2 pkg-config metadata was not found for target '$target' under '$SDL2Root'."
    }

    if ($env:PKG_CONFIG_PATH) {
        $env:PKG_CONFIG_PATH = "$sdl2PkgConfig;$env:PKG_CONFIG_PATH"
    }
    else {
        $env:PKG_CONFIG_PATH = $sdl2PkgConfig
    }
}

function Test-PkgConfigPackage {
    param([string]$Package)

    & $pkgConfig.Source --exists $Package
    return ($LASTEXITCODE -eq 0)
}

function Get-PkgConfigFlags {
    param(
        [string]$Mode,
        [string[]]$Packages
    )

    $output = & $pkgConfig.Source $Mode @Packages
    if ($LASTEXITCODE -ne 0) {
        throw "pkg-config could not get $Mode flags for: $($Packages -join ', ')."
    }

    if (-not $output) {
        return @()
    }

    return @([regex]::Matches(($output -join " "), '(?:[^\s"]+|"[^"]*")+') | ForEach-Object {
        $_.Value.Trim('"')
    })
}

$sources = @()
$sources += Get-ChildItem -File -Path $PSScriptRoot |
    Where-Object { $_.Extension -in @(".cc", ".cpp", ".cxx") }
$sources += Get-ChildItem -Path (Join-Path $PSScriptRoot "src") -Recurse -File -ErrorAction SilentlyContinue |
    Where-Object { $_.Extension -in @(".cc", ".cpp", ".cxx") }
$sources = @($sources | Sort-Object -Property FullName -Unique)

if ($sources.Count -eq 0) {
    throw "No C++ source files (.cc, .cpp, .cxx) were found."
}

$usesSDLImage = $false
foreach ($source in $sources) {
    if (Select-String -LiteralPath $source.FullName -Pattern 'SDL_image\.h|\bIMG_[A-Za-z0-9_]+' -Quiet) {
        $usesSDLImage = $true
        break
    }
}

$requiredPackages = @("sdl2")
if ($usesSDLImage) {
    $requiredPackages += "SDL2_image"
}

$missingPackages = $requiredPackages | Where-Object { -not (Test-PkgConfigPackage $_) }
if ($missingPackages.Count -gt 0) {
    throw "Missing required SDL development package(s): $($missingPackages -join ', '). Install the matching development package(s), including headers and import libraries."
}

$packages = @("sdl2")
if ($usesSDLImage) {
    $packages += "SDL2_image"
}
$ttfAvailable = Test-PkgConfigPackage "SDL2_ttf"
if ($ttfAvailable) {
    $packages += "SDL2_ttf"
}

$outputPath = $Output
if (-not [IO.Path]::IsPathRooted($outputPath)) {
    $outputPath = Join-Path $PSScriptRoot $outputPath
}
$outputPath = [IO.Path]::GetFullPath($outputPath)
$outputDirectory = Split-Path -Parent $outputPath
$objectDirectory = Join-Path $PSScriptRoot "build\obj"
New-Item -ItemType Directory -Force -Path $objectDirectory | Out-Null
New-Item -ItemType Directory -Force -Path $outputDirectory | Out-Null

$includeFlags = Get-PkgConfigFlags "--cflags" $packages
$linkFlags = Get-PkgConfigFlags "--libs" $packages
$objects = @()
$activeJobs = @()

for ($index = 0; $index -lt $sources.Count; $index++) {
    $source = $sources[$index]
    $object = Join-Path $objectDirectory "$index.o"
    $objects += $object
    $arguments = @(
        "-std=c++17",
        "-O3",
        "-march=native",
        "-DNDEBUG",
        "-flto=auto",
        "-pipe"
    ) + $includeFlags + @("-I", $PSScriptRoot, "-I", $incRoot, "-c", $source.FullName, "-o", $object)

    if ($sources.Count -eq 1) {
        & $compiler.Source @arguments
        if ($LASTEXITCODE -ne 0) {
            throw "Compilation failed for '$($source.FullName)' (exit code $LASTEXITCODE)."
        }
    }
    else {
        $argumentJson = ConvertTo-Json -InputObject $arguments -Compress
        $job = Start-Job -ArgumentList $compiler.Source, $argumentJson -ScriptBlock {
            param($CompilerPath, $ArgumentsJson)
            $CompilerArguments = @(ConvertFrom-Json $ArgumentsJson)
            $output = @(& $CompilerPath @CompilerArguments 2>&1)
            $exitCode = $LASTEXITCODE
            [PSCustomObject]@{
                ExitCode = $exitCode
                Output = @($output | ForEach-Object { $_.ToString() })
            }
        }

        $activeJobs = @($activeJobs) + [PSCustomObject]@{
            Job = $job
            Source = $source.FullName
        }
        if ($activeJobs.Count -ge $Jobs -or $index -eq ($sources.Count - 1)) {
            $jobs = @($activeJobs | ForEach-Object { $_.Job })
            Wait-Job -Job $jobs | Out-Null
            foreach ($activeJob in $activeJobs) {
                $completedJob = $activeJob.Job
                $result = Receive-Job -Job $completedJob

                if ($completedJob.State -ne "Completed") {
                    $failure = $completedJob.ChildJobs[0].JobStateInfo.Reason
                    Remove-Job -Job $jobs
                    throw "Parallel compilation failed for '$($activeJob.Source)': $failure"
                }

                if ($null -ne $result -and $result.ExitCode -ne 0) {
                    foreach ($line in $result.Output) {
                        if ($line) {
                            Write-Host $line
                        }
                    }
                    Remove-Job -Job $jobs
                    throw "Compilation failed for '$($activeJob.Source)' (exit code $($result.ExitCode))."
                }
            }
            Remove-Job -Job $jobs
            $activeJobs = @()
        }
    }
}

$subsystemFlag = if ($Windowed) { "-mwindows" } else { "-mconsole" }
$linkArguments = @("-O3", "-march=native", "-flto=auto") + $objects + $linkFlags + @($subsystemFlag, "-o", $outputPath)
& $compiler.Source @linkArguments
if ($LASTEXITCODE -ne 0) {
    throw "Linking failed (exit code $LASTEXITCODE)."
}

$binDirectory = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot "src\bin"))
if ([string]::Equals($outputDirectory, $binDirectory, [StringComparison]::OrdinalIgnoreCase)) {
    foreach ($entry in Get-ChildItem -LiteralPath $binDirectory -Force) {
        if ($entry.Name -notin @("dat", "lib", (Split-Path -Leaf $outputPath))) {
            Remove-Item -LiteralPath $entry.FullName -Recurse -Force
        }
    }
}

$enabled = if ($ttfAvailable) { "SDL_ttf enabled" } else { "SDL_ttf not installed; continuing without it" }
$imageStatus = if ($usesSDLImage) { "SDL2_image enabled" } else { "SDL2_image skipped (no SDL2_image use in source)" }
Write-Host "Built $outputPath ($imageStatus; $enabled; $($sources.Count) source file(s), up to $Jobs parallel jobs)."

$runtimeLibraryDirectory = Join-Path $outputDirectory "lib"
$previousPath = $env:PATH
try {
    if (Test-Path -LiteralPath $runtimeLibraryDirectory) {
        $env:PATH = "$runtimeLibraryDirectory;$previousPath"
    }

    $process = Start-Process -FilePath $outputPath -WorkingDirectory $outputDirectory -PassThru -ErrorAction Stop
}
finally {
    $env:PATH = $previousPath
}

Write-Host "Started $outputPath (PID $($process.Id))."