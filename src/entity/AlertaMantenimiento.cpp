/**
 * @file AlertaMantenimiento.cpp
 * @brief Implementación de AlertaMantenimiento.
 */
#include "electroagenda/entity/AlertaMantenimiento.h"

namespace electroagenda {

AlertaMantenimiento::AlertaMantenimiento(const Electrodomestico& equipo, const TareaMantenimiento& tarea,
                                         const Fecha& hoy)
    : Alerta(equipo, tarea.calcularProximaFecha(), hoy), tarea(&tarea), nivel(tarea.obtenerEstado(hoy)) {}

std::string AlertaMantenimiento::getMensaje() const {
    const std::string nombreTarea = "\"" + tarea->getNombre() + "\"";
    if (diasRestantes < 0) {
        return nombreTarea + " vencida hace " + std::to_string(-diasRestantes) + " dia(s)";
    }
    if (diasRestantes == 0) {
        return nombreTarea + " vence hoy";
    }
    return nombreTarea + " vence en " + std::to_string(diasRestantes) + " dia(s)";
}

}  // namespace electroagenda
