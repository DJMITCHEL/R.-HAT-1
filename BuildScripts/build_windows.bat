@echo off
REM M-HAT VST3 Build Script for Windows
REM Requiere: Visual Studio 2022 17.8+ con "Desktop development with C++"
REM           CMake 3.25+ (incluido en VS Installer)

echo ============================================
echo M-HAT — DJ MICHEL Hi-Hat Creation Studio
echo Build Script for Windows x64
echo ============================================

REM Verificar CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo ERROR: CMake no encontrado en PATH.
    echo Instala Visual Studio 2022 con "Desktop development with C++"
    echo o instala CMake desde https://cmake.org/download/
    pause
    exit /b 1
)

REM Crear directorio de build
if not exist build mkdir build

cd build

echo.
echo Configurando con CMake...
cmake -G "Visual Studio 17 2022" -A x64 ..

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Configuracion CMake fallida.
    pause
    exit /b 1
)

echo.
echo Compilando en modo Release...
cmake --build . --config Release

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Compilacion fallida.
    pause
    exit /b 1
)

echo.
echo ============================================
echo BUILD EXITOSO!
echo VST3 generado en: .\M-HAT_artefacts\Release\VST3\M-HAT.vst3
echo.
echo Para instalar en FL Studio:
echo 1. Copia M-HAT.vst3 a:
echo    C:\Program Files\Common Files\VST3\
echo 2. En FL Studio: Options > Manage plugins > Refresh
echo ============================================

pause