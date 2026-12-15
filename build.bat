@echo off
REM ==========================================
REM Build direto com cl.exe (MSVC) - sem CMake
REM ==========================================

set BUILD_CONFIG=Release
set OUT_DIR=build\%BUILD_CONFIG%
set SRC_DIR=src
set INCLUDE_DIR=obs-headers
set SHADER_DIR=shaders

echo ==========================================
echo Building obs-anime-filter (%BUILD_CONFIG%)
echo ==========================================

REM Cria diretórios
if not exist %OUT_DIR% mkdir %OUT_DIR%
if not exist %OUT_DIR%\shaders mkdir %OUT_DIR%\shaders

REM Compila
echo Compilando...
cl /nologo /W4 /permissive- /MP /O2 /DNDEBUG ^
   /I"%INCLUDE_DIR%" /I"%SRC_DIR%" ^
   /D_CRT_SECURE_NO_WARNINGS ^
   /DWIN32 /D_WIN32 /D_WINDOWS /D_USRDLL ^
   /c %SRC_DIR%\anime_filter.c /Fo%OUT_DIR%\anime_filter.obj
if errorlevel 1 (echo ERRO ao compilar anime_filter.c & exit /b 1)

cl /nologo /W4 /permissive- /MP /O2 /DNDEBUG ^
   /I"%INCLUDE_DIR%" /I"%SRC_DIR%" ^
   /D_CRT_SECURE_NO_WARNINGS ^
   /DWIN32 /D_WIN32 /D_WINDOWS /D_USRDLL ^
   /c %SRC_DIR%\plugin.c /Fo%OUT_DIR%\plugin.obj
if errorlevel 1 (echo ERRO ao compilar plugin.c & exit /b 1)

REM Linka DLL
echo Linkando DLL...
link /nologo /DLL /OPT:REF /OPT:ICF /DELAYLOAD:obs.dll ^
   /OUT:%OUT_DIR%\obs-anime-filter.dll ^
   %OUT_DIR%\anime_filter.obj %OUT_DIR%\plugin.obj ^
   delayimp.lib
if errorlevel 1 (echo ERRO no link & exit /b 1)

REM Copia shader
copy /Y %SHADER_DIR%\anime_filter.hlsl %OUT_DIR%\shaders\ >nul

echo ==========================================
echo Build concluido com sucesso!
echo DLL: %OUT_DIR%\obs-anime-filter.dll
echo ==========================================