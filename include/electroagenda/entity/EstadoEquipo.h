/**
 * @file EstadoEquipo.h
 * @brief Enumeración del estado de un electrodoméstico en el inventario.
 */
#ifndef ELECTROAGENDA_ENTITY_ESTADO_EQUIPO_H
#define ELECTROAGENDA_ENTITY_ESTADO_EQUIPO_H

#include <cstdint>
#include <string>

namespace electroagenda {

/** @brief <<enumeration>> Estado del electrodoméstico dentro del inventario. */
enum class EstadoEquipo : std::uint8_t { ACTIVO, DADO_DE_BAJA };

/** @brief Devuelve el nombre del estado tal como se persiste y se muestra. */
[[nodiscard]] inline std::string aTexto(EstadoEquipo estado) {
    return estado == EstadoEquipo::ACTIVO ? "ACTIVO" : "DADO_DE_BAJA";
}

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ESTADO_EQUIPO_H
