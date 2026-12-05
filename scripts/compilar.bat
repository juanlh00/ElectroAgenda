@echo off
REM ============================================================================
REM Compila ElectroAgenda y sus pruebas con g++ (MinGW-w64) en Windows.
REM Uso: doble clic o, desde la carpeta del proyecto, scripts\compilar.bat
REM ============================================================================
setlocal
cd /d "%~dp0.."
if not exist bin mkdir bin

set OPCIONES=-std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude
set NUCLEO=src\entity\*.cpp src\control\*.cpp src\repository\*.cpp src\util\*.cpp

echo Compilando la aplicacion...
g++ %OPCIONES% src\main.cpp src\boundary\*.cpp %NUCLEO% -o bin\electroagenda.exe || goto :error

echo Compilando las pruebas...
g++ %OPCIONES% -Itests tests\*.cpp src\boundary\LectorEntrada.cpp %NUCLEO% -o bin\pruebas.exe || goto :error

echo.
echo Compilacion exitosa.
echo   Aplicacion: bin\electroagenda.exe
echo   Pruebas:    bin\pruebas.exe
exit /b 0

:error
echo.
echo [!] Error de compilacion. Verifique que g++ (MinGW-w64, version 9 o superior) este instalado.
exit /b 1
