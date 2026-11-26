/**
 * @file Alerta.cpp
 * @brief Implementación de la parte común de las alertas.
 */
#include "electroagenda/entity/Alerta.h"

namespace electroagenda {

Alerta::Alerta(const Electrodomestico& equipo, const Fecha& fechaObjetivo, const Fecha& hoy)
    : equipo(&equipo), fechaObjetivo(fechaObjetivo), diasRestantes(hoy.diasHasta(fechaObjetivo)) {}

}  // namespace electroagenda
