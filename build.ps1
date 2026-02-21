param(
    [switch]$run,
    [switch]$clean,
    [switch]$build,
    [switch]$vs
)

if (-not ($run -or $clean -or $build -or $vs)) {
    Write-Host "Usage: build.ps1 -build | -run | -clean | -vs" -ForegroundColor Yellow
    return
}

# CHANGE NAME HERE IF NEEDED
$exeName  = "BasicWindow"
$root     = $PSScriptRoot
$buildDir = "$root\build"
$ErrorActionPreference = "Stop"

# Clean
if ($clean) {
    if (Test-Path $buildDir) {
        Write-Host "-- Cleaning build directory ..." -ForegroundColor Yellow
        Remove-Item $buildDir -Recurse -Force
    }
    # Clean VS-generated files from project root
    $vsJunk = @(
        "$root\*.vcxproj", "$root\*.vcxproj.filters", "$root\*.vcxproj.user",
        "$root\*.sln", "$root\cmake_install.cmake", "$root\CMakeCache.txt"
    )
    $vsDirs = @("$root\CMakeFiles", "$root\Debug", "$root\Release", "$root\x64", "$root\_deps", "$root\$exeName.dir")
    $found = $false
    foreach ($pattern in $vsJunk) {
        Get-Item $pattern -ErrorAction SilentlyContinue | ForEach-Object {
            $found = $true; Remove-Item $_ -Force
        }
    }
    foreach ($dir in $vsDirs) {
        if (Test-Path $dir) {
            $found = $true; Remove-Item $dir -Recurse -Force
        }
    }
    if ($found) { Write-Host "-- Cleaned VS files from project root" -ForegroundColor Yellow }
    Write-Host "-- Clean complete" -ForegroundColor Green
    return
}

# Generate Visual Studio solution in project root
if ($vs) {
    Write-Host "-- Generating Visual Studio solution ..." -ForegroundColor Cyan
    cmake -S $root -B $root -G "Visual Studio 17 2022" -A x64
    if ($LASTEXITCODE -ne 0) { throw "VS solution generation failed" }
    Write-Host "-- $exeName.sln created in project root" -ForegroundColor Green
    return
}

# Configure
if (!(Test-Path "$buildDir\build.ninja")) {
    Write-Host "-- Configuring with Ninja + MSVC ..." -ForegroundColor Cyan
    cmake -S $root -B $buildDir -G Ninja `
        -DCMAKE_BUILD_TYPE=Debug `
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    if ($LASTEXITCODE -ne 0) { throw "CMake configure failed" }
}

# Build
Write-Host "-- Building ..." -ForegroundColor Cyan
cmake --build $buildDir
if ($LASTEXITCODE -ne 0) { throw "Build failed" }

# Copy shaders
$shadersDir = "$root\shaders"
if (!(Test-Path $shadersDir)) { New-Item -ItemType Directory -Path $shadersDir | Out-Null }
Copy-Item "$shadersDir\*" $buildDir -Recurse -Force
Write-Host "-- Shaders copied to build" -ForegroundColor Cyan

Write-Host "-- Build succeeded" -ForegroundColor Green

# Run
if ($run) {
    Write-Host "-- Running $exeName ..." -ForegroundColor Cyan
    & "$buildDir\$exeName.exe"
}
