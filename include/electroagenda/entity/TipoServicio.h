/**
 * @file TipoServicio.h
 * @brief Enumeración del tipo de servicio técnico realizado.
 */
#ifndef ELECTROAGENDA_ENTITY_TIPO_SERVICIO_H
#define ELECTROAGENDA_ENTITY_TIPO_SERVICIO_H

#include <cstdint>
#include <string>

namespace electroagenda {

/** @brief <<enumeration>> Tipo de servicio técnico. */
enum class TipoServicio : std::uint8_t { PREVENTIVO, CORRECTIVO };

/** @brief Devuelve el nombre del tipo tal como se persiste y se muestra. */
[[nodiscard]] inline std::string aTexto(TipoServicio tipo) {
    return tipo == TipoServicio::PREVENTIVO ? "PREVENTIVO" : "CORRECTIVO";
}

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_TIPO_SERVICIO_H
