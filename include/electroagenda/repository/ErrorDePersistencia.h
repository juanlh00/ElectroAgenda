/**
 * @file ErrorDePersistencia.h
 * @brief Excepción para fallos de lectura o escritura de los archivos de datos.
 */
#ifndef ELECTROAGENDA_REPOSITORY_ERROR_DE_PERSISTENCIA_H
#define ELECTROAGENDA_REPOSITORY_ERROR_DE_PERSISTENCIA_H

#include <stdexcept>
#include <string>

namespace electroagenda {

/** @brief Se lanza cuando un archivo de datos no se puede crear, leer o reemplazar. */
class ErrorDePersistencia : public std::runtime_error {
public:
    /** @param mensaje Descripción del archivo o la operación que falló. */
    explicit ErrorDePersistencia(const std::string& mensaje) : std::runtime_error(mensaje) {}
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_ERROR_DE_PERSISTENCIA_H
