param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$preset = if ($Configuration -eq 'Release') { 'mingw-release' } else { 'mingw-debug' }
$exe = Join-Path $root "build\$preset\bin\SFMLStarter.exe"

if (-not (Test-Path $exe)) {
    throw "Executable not found: $exe`nBuild first with .\scripts\build.ps1 -Configuration $Configuration"
}

& $exe
if ($LASTEXITCODE -ne 0) { throw "Demo exited with code $LASTEXITCODE." }
