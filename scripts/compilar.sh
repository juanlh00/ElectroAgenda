#!/usr/bin/env bash
# =============================================================================
# Compila ElectroAgenda y sus pruebas con g++ (Linux, macOS o Git Bash).
# Uso: ./scripts/compilar.sh
# =============================================================================
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p bin

OPCIONES=(-std=c++17 -Wall -Wextra -Wpedantic -O2 -Iinclude)
NUCLEO=(src/entity/*.cpp src/control/*.cpp src/repository/*.cpp src/util/*.cpp)

echo "Compilando la aplicacion..."
g++ "${OPCIONES[@]}" src/main.cpp src/boundary/*.cpp "${NUCLEO[@]}" -o bin/electroagenda

echo "Compilando las pruebas..."
g++ "${OPCIONES[@]}" -Itests tests/*.cpp src/boundary/LectorEntrada.cpp "${NUCLEO[@]}" -o bin/pruebas

echo
echo "Compilacion exitosa."
echo "  Aplicacion: bin/electroagenda"
echo "  Pruebas:    bin/pruebas"
