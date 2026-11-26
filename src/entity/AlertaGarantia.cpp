/**
 * @file AlertaGarantia.cpp
 * @brief Implementación de AlertaGarantia.
 */
#include "electroagenda/entity/AlertaGarantia.h"

namespace electroagenda {

AlertaGarantia::AlertaGarantia(const Electrodomestico& equipo, const Garantia& garantia, const Fecha& hoy)
    : Alerta(equipo, garantia.getFechaVencimiento(), hoy) {}

std::string AlertaGarantia::getMensaje() const {
    return "La garantia vence en " + std::to_string(diasRestantes) + " dia(s)";
}

}  // namespace electroagenda
