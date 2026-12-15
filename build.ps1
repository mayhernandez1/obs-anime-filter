<# 
.SYNOPSIS
    Build script para obs-anime-filter (Windows PowerShell)
.DESCRIPTION
    Compila o plugin OBS nativo e instala na pasta de plugins do OBS Studio.
    Requer: Visual Studio 2022, CMake 3.20+, OBS Studio 29+ (64-bit).
#>

param(
    [string]$ObsInstallDir = "C:\Program Files\obs-studio",
    [string]$BuildConfig = "Release",
    [switch]$Install,
    [switch]$Clean
)

$ErrorActionPreference = "Stop"
$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Definition
$buildDir = Join-Path $scriptDir "build"

Write-Host "=== obs-anime-filter Build Script ===" -ForegroundColor Cyan
Write-Host "OBS Install Dir: $ObsInstallDir" -ForegroundColor Gray
Write-Host "Config: $BuildConfig" -ForegroundColor Gray
Write-Host ""

# Verifica pré-requisitos
function Check-Prereqs {
    Write-Host "Verificando pré-requisitos..." -ForegroundColor Yellow
    
    # CMake
    $cmake = Get-Command cmake -ErrorAction SilentlyContinue
    if (-not $cmake) {
        Write-Error "CMake não encontrado no PATH. Instale em https://cmake.org/download/"
        exit 1
    }
    Write-Host "  CMake: $($cmake.Version)" -ForegroundColor Green
    
    # Visual Studio (msbuild)
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $vs = & $vswhere -latest -requires Microsoft.Component.MSBuild -property installationPath
        if ($vs) {
            Write-Host "  Visual Studio: $vs" -ForegroundColor Green
        } else {
            Write-Warning "Visual Studio com MSBuild não detectado automaticamente."
        }
    }
    
    # OBS
    if (-not (Test-Path $ObsInstallDir)) {
        Write-Error "OBS Studio não encontrado em: $ObsInstallDir"
        Write-Host "  Ajuste com -ObsInstallDir 'C:\Caminho\Para\obs-studio'" -ForegroundColor Yellow
        exit 1
    }
    $obsExe = Join-Path $ObsInstallDir "bin\64bit\obs64.exe"
    if (Test-Path $obsExe) {
        Write-Host "  OBS Studio: OK" -ForegroundColor Green
    } else {
        Write-Warning "obs64.exe não encontrado em $ObsInstallDir\bin\64bit\"
    }
}

# Limpa build anterior
if ($Clean) {
    Write-Host "Limpando build anterior..." -ForegroundColor Yellow
    if (Test-Path $buildDir) { Remove-Item $buildDir -Recurse -Force }
}

Check-Prereqs

# Configura CMake
Write-Host "`nConfigurando CMake..." -ForegroundColor Yellow
$cmakeArgs = @(
    "-B", $buildDir,
    "-G", "Visual Studio 17 2022",
    "-A", "x64",
    "-DOBS_INSTALL_DIR=$ObsInstallDir"
)
& cmake @cmakeArgs
if ($LASTEXITCODE -ne 0) { Write-Error "CMake configure falhou"; exit $LASTEXITCODE }

# Compila
Write-Host "`nCompilando ($BuildConfig)..." -ForegroundColor Yellow
& cmake --build $buildDir --config $BuildConfig
if ($LASTEXITCODE -ne 0) { Write-Error "Build falhou"; exit $LASTEXITCODE }

# Instala
if ($Install) {
    Write-Host "`nInstalando no OBS (requer Admin)..." -ForegroundColor Yellow
    & cmake --install $buildDir --config $BuildConfig
    if ($LASTEXITCODE -ne 0) { 
        Write-Error "Install falhou. Rode o PowerShell como Administrador."
        exit $LASTEXITCODE 
    }
    Write-Host "Plugin instalado com sucesso!" -ForegroundColor Green
}

# Copia shader manualmente se não instalou
$pluginDir = Join-Path $ObsInstallDir "obs-plugins\obs-anime-filter\shaders"
$shaderSrc = Join-Path $scriptDir "shaders\anime_filter.hlsl"
$shaderDst = Join-Path $pluginDir "anime_filter.hlsl"

if (Test-Path $shaderSrc) {
    if (-not (Test-Path $pluginDir)) { New-Item -ItemType Directory -Path $pluginDir -Force | Out-Null }
    Copy-Item $shaderSrc $shaderDst -Force
    Write-Host "Shader copiado para: $shaderDst" -ForegroundColor Green
}

Write-Host "`n=== Build concluído ===" -ForegroundColor Cyan
Write-Host "DLL: $buildDir\$BuildConfig\obs-anime-filter.dll" -ForegroundColor Gray
if ($Install) {
    Write-Host "Reinicie o OBS Studio e adicione o filtro 'Anime/Toon Filter' na sua camera." -ForegroundColor Green
}