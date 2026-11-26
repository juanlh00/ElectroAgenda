/**
 * @file Garantia.cpp
 * @brief Implementación de la entidad Garantia.
 */
#include "electroagenda/entity/Garantia.h"

namespace electroagenda {

Garantia::Garantia(const Fecha& fechaVencimiento) : fechaVencimiento(fechaVencimiento) {}

bool Garantia::estaVigente(const Fecha& hoy) const {
    return hoy <= fechaVencimiento;
}

int Garantia::diasRestantes(const Fecha& hoy) const {
    return hoy.diasHasta(fechaVencimiento);
}

bool Garantia::requiereAviso(const Fecha& hoy) const {
    const int dias = diasRestantes(hoy);
    return dias >= 0 && dias <= DIAS_AVISO;
}

}  // namespace electroagenda
