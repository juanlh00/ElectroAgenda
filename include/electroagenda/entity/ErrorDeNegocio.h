/**
 * @file ErrorDeNegocio.h
 * @brief Excepción que representa la violación de una regla de negocio.
 */
#ifndef ELECTROAGENDA_ENTITY_ERROR_DE_NEGOCIO_H
#define ELECTROAGENDA_ENTITY_ERROR_DE_NEGOCIO_H

#include <stdexcept>
#include <string>

namespace electroagenda {

/**
 * @brief Se lanza cuando una operación viola una regla del dominio
 *        (por ejemplo, una fecha inexistente o un costo negativo).
 *
 * La capa boundary la captura y muestra su mensaje al usuario sin cerrar el programa.
 */
class ErrorDeNegocio : public std::runtime_error {
public:
    /** @param mensaje Motivo legible para el usuario. */
    explicit ErrorDeNegocio(const std::string& mensaje) : std::runtime_error(mensaje) {}
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ERROR_DE_NEGOCIO_H
