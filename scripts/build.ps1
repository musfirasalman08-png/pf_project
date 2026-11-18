param(
    [string]$SfmlVersion = '3.1.0',
    [ValidateSet('17', '20', '23')]
    [string]$CppStandard = '17',
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',
    [ValidateSet('ON', 'OFF')]
    [string]$SharedLibraries = 'OFF'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$preset = if ($Configuration -eq 'Release') { 'mingw-release' } else { 'mingw-debug' }

Push-Location $root
try {
    Write-Host "Configuring SFML $SfmlVersion / C++$CppStandard / $Configuration..." -ForegroundColor Cyan
    & cmake --preset $preset "-DSFML_GIT_TAG=$SfmlVersion" "-DCMAKE_CXX_STANDARD=$CppStandard" "-DBUILD_SHARED_LIBS=$SharedLibraries"
    if ($LASTEXITCODE -ne 0) { throw "CMake configure failed (exit $LASTEXITCODE)." }

    Write-Host 'Building (the first run downloads and compiles SFML)...' -ForegroundColor Cyan
    & cmake --build --preset $preset --parallel
    if ($LASTEXITCODE -ne 0) { throw "Build failed (exit $LASTEXITCODE)." }

    Write-Host "Build completed: build/$preset/bin/SFMLStarter.exe" -ForegroundColor Green
    Write-Host "Run: .\scripts\run.ps1 -Configuration $Configuration"
}
finally {
    Pop-Location
}
