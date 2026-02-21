param(
    [switch]$run,
    [switch]$clean,
    [switch]$build
)

if (-not ($run -or $clean -or $build)) {
    Write-Host "Usage: build.ps1 -build | -run | -clean" -ForegroundColor Yellow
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
    Write-Host "-- Clean complete" -ForegroundColor Green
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
