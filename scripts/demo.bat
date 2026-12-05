@echo off
REM ============================================================================
REM Ejecuta ElectroAgenda en modo demostracion con la fecha fijada en 2026-11-25
REM y una carpeta de datos limpia (datos_demo), tal como en el video de la entrega final.
REM ============================================================================
setlocal
cd /d "%~dp0.."
if not exist bin\electroagenda.exe call scripts\compilar.bat || exit /b 1
if exist datos_demo rmdir /s /q datos_demo
mkdir datos_demo
cd datos_demo
set ELECTROAGENDA_HOY=2026-11-25
..\bin\electroagenda.exe
