/**
 * @file EstadoTarea.h
 * @brief Enumeración del estado de una tarea de mantenimiento frente a la fecha actual.
 */
#ifndef ELECTROAGENDA_ENTITY_ESTADO_TAREA_H
#define ELECTROAGENDA_ENTITY_ESTADO_TAREA_H

#include <cstdint>
#include <string>

namespace electroagenda {

/** @brief <<enumeration>> Estado de una tarea o nivel de una alerta. */
enum class EstadoTarea : std::uint8_t { AL_DIA, PROXIMA, VENCIDA };

/** @brief Devuelve el nombre legible del estado. */
[[nodiscard]] inline std::string aTexto(EstadoTarea estado) {
    switch (estado) {
        case EstadoTarea::AL_DIA:
            return "AL DIA";
        case EstadoTarea::PROXIMA:
            return "PROXIMA";
        case EstadoTarea::VENCIDA:
            return "VENCIDA";
    }
    return "";
}

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ESTADO_TAREA_H
