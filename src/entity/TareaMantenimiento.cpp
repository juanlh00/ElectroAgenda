/**
 * @file TareaMantenimiento.cpp
 * @brief Implementación de la entidad TareaMantenimiento.
 */
#include "electroagenda/entity/TareaMantenimiento.h"

#include <string>
#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

TareaMantenimiento::TareaMantenimiento(int id, std::string nombre, int frecuenciaDias, const Fecha& fechaUltimo)
    : id(id), nombre(std::move(nombre)), frecuenciaDias(frecuenciaDias), fechaUltimo(fechaUltimo) {
    if (this->nombre.empty()) {
        throw ErrorDeNegocio("El nombre de la tarea es obligatorio.");
    }
    if (frecuenciaDias < 1 || frecuenciaDias > FRECUENCIA_MAXIMA) {
        throw ErrorDeNegocio("La frecuencia debe estar entre 1 y 3650 dias.");
    }
}

Fecha TareaMantenimiento::calcularProximaFecha() const {
    return fechaUltimo.sumarDias(frecuenciaDias);
}

int TareaMantenimiento::diasParaVencer(const Fecha& hoy) const {
    return hoy.diasHasta(calcularProximaFecha());
}

EstadoTarea TareaMantenimiento::obtenerEstado(const Fecha& hoy) const {
    const int dias = diasParaVencer(hoy);
    if (dias < 0) {
        return EstadoTarea::VENCIDA;
    }
    if (dias <= DIAS_ANTICIPACION) {
        return EstadoTarea::PROXIMA;
    }
    return EstadoTarea::AL_DIA;
}

void TareaMantenimiento::registrarCumplimiento(const Fecha& fecha) {
    if (fecha < fechaUltimo) {
        throw ErrorDeNegocio("La fecha del servicio (" + fecha.aTexto() +
                             ") es anterior al ultimo mantenimiento de la tarea (" + fechaUltimo.aTexto() + ").");
    }
    fechaUltimo = fecha;
    pospuestaHasta.reset();  // Cumplida la tarea, la posposición deja de tener sentido.
}

void TareaMantenimiento::posponer(int dias, const Fecha& hoy) {
    if (dias < 1 || dias > DIAS_MAXIMOS_POSPOSICION) {
        throw ErrorDeNegocio("Una alerta se puede posponer de 1 a " + std::to_string(DIAS_MAXIMOS_POSPOSICION) +
                             " dias.");
    }
    if (obtenerEstado(hoy) == EstadoTarea::AL_DIA) {
        throw ErrorDeNegocio("Solo se pueden posponer tareas vencidas o proximas: \"" + nombre + "\" esta al dia.");
    }
    pospuestaHasta = hoy.sumarDias(dias);
}

bool TareaMantenimiento::estaPospuesta(const Fecha& hoy) const {
    return pospuestaHasta.has_value() && hoy < *pospuestaHasta;
}

}  // namespace electroagenda
