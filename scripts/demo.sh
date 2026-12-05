#!/usr/bin/env bash
# =============================================================================
# Ejecuta ElectroAgenda en modo demostracion con la fecha fijada en 2026-11-25
# y una carpeta de datos limpia (datos_demo), tal como en el video de la entrega final.
# =============================================================================
set -euo pipefail
cd "$(dirname "$0")/.."
[ -x bin/electroagenda ] || ./scripts/compilar.sh
rm -rf datos_demo && mkdir datos_demo && cd datos_demo
ELECTROAGENDA_HOY=2026-11-25 ../bin/electroagenda
