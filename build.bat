@echo off
REM ==========================================
REM Build script para obs-anime-filter (cmd/bat)
REM ==========================================
REM Requer: Visual Studio 2022, CMake 3.20+, OBS Studio 29+ (64-bit)

set OBS_INSTALL_DIR=C:\Program Files\obs-studio
set BUILD_CONFIG=Release
set DO_INSTALL=0
set DO_CLEAN=0

REM Parse args
:parse_args
if "%~1"=="" goto :build_start
if /i "%~1"=="--obs" (
    set OBS_INSTALL_DIR=%~2
    shift & shift & goto :parse_args
)
if /i "%~1"=="--config" (
    set BUILD_CONFIG=%~2
    shift & shift & goto :parse_args
)
if /i "%~1"=="--install" (
    set DO_INSTALL=1
    shift & goto :parse_args
)
if /i "%~1"=="--clean" (
    set DO_CLEAN=1
    shift & goto :parse_args
)
echo Argumento desconhecido: %~1
echo Uso: build.bat [--obs "C:\Path\To\obs-studio"] [--config Release|Debug] [--install] [--clean]
exit /b 1

:build_start
echo ==========================================
echo  obs-anime-filter Build Script (cmd)
echo ==========================================
echo OBS Install Dir: %OBS_INSTALL_DIR%
echo Config: %BUILD_CONFIG%
echo.

REM Verifica CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERRO] CMake nao encontrado no PATH.
    echo Instale em https://cmake.org/download/
    exit /b 1
)

REM Verifica OBS
if not exist "%OBS_INSTALL_DIR%\bin\64bit\obs64.exe" (
    echo [ERRO] OBS Studio nao encontrado em: %OBS_INSTALL_DIR%
    echo Ajuste com --obs "C:\Caminho\Para\obs-studio"
    exit /b 1
)

REM Limpa se pedido
if %DO_CLEAN%==1 (
    echo Limpando build anterior...
    if exist build rmdir /s /q build
)

REM Configura CMake
echo Configurando CMake...
cmake -B build -G "Visual Studio 17 2022" -A x64 -DOBS_INSTALL_DIR="%OBS_INSTALL_DIR%"
if errorlevel 1 (
    echo [ERRO] CMake configure falhou
    exit /b 1
)

REM Compila
echo Compilando (%BUILD_CONFIG%)...
cmake --build build --config %BUILD_CONFIG%
if errorlevel 1 (
    echo [ERRO] Build falhou
    exit /b 1
)

REM Instala
if %DO_INSTALL%==1 (
    echo Instalando no OBS (requer Admin)...
    cmake --install build --config %BUILD_CONFIG%
    if errorlevel 1 (
        echo [ERRO] Install falhou. Rode cmd como Administrador.
        exit /b 1
    )
    echo Plugin instalado com sucesso!
)

REM Copia shader manualmente
set PLUGIN_SHADER_DIR=%OBS_INSTALL_DIR%\obs-plugins\obs-anime-filter\shaders
set SHADER_SRC=shaders\anime_filter.hlsl
if not exist "%PLUGIN_SHADER_DIR%" mkdir "%PLUGIN_SHADER_DIR%"
copy /Y "%SHADER_SRC%" "%PLUGIN_SHADER_DIR%\" >nul
echo Shader copiado para: %PLUGIN_SHADER_DIR%

echo.
echo ==========================================
echo Build concluido!
echo DLL: build\%BUILD_CONFIG%\obs-anime-filter.dll
if %DO_INSTALL%==1 echo Reinicie o OBS e adicione o filtro "Anime/Toon Filter".
echo ==========================================