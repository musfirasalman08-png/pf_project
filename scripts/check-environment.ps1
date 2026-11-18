$ErrorActionPreference = 'Stop'

function Show-Tool([string]$Name, [string]$Command) {
    $found = Get-Command $Command -ErrorAction SilentlyContinue
    if ($null -eq $found) {
        Write-Host "MISSING: $Name ($Command is not on PATH)" -ForegroundColor Red
        return $false
    }
    Write-Host "FOUND:   $Name -> $($found.Source)" -ForegroundColor Green
    return $true
}

Write-Host 'SFML beginner environment check' -ForegroundColor Cyan
$ok = $true
$ok = (Show-Tool 'CMake' 'cmake') -and $ok
$ok = (Show-Tool 'Git' 'git') -and $ok
$ok = (Show-Tool 'MinGW GCC' 'g++') -and $ok
$ok = (Show-Tool 'MinGW Make' 'mingw32-make') -and $ok

if (-not $ok) {
    throw 'One or more required tools are missing. Install them or correct PATH, then open a new terminal.'
}

$cmakeVersionText = (& cmake --version | Select-Object -First 1)
if ($cmakeVersionText -match 'version ([0-9]+)\.([0-9]+)') {
    $major = [int]$Matches[1]
    $minor = [int]$Matches[2]
    if (($major -lt 3) -or (($major -eq 3) -and ($minor -lt 28))) {
        throw "CMake 3.28 or newer is required. Found: $cmakeVersionText"
    }
}

Write-Host ''
Write-Host 'Compiler selected by PATH:' -ForegroundColor Cyan
& g++ --version | Select-Object -First 1
Write-Host 'CMake:' -ForegroundColor Cyan
& cmake --version | Select-Object -First 1
Write-Host 'Environment check passed.' -ForegroundColor Green
