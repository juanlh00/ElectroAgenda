/**
 * @file Sha256.h
 * @brief Función resumen SHA-256 (FIPS 180-4) y generación de sal aleatoria.
 */
#ifndef ELECTROAGENDA_UTIL_SHA256_H
#define ELECTROAGENDA_UTIL_SHA256_H

#include <string>

namespace electroagenda {

/** @brief <<utility>> Servicios criptográficos sin dependencias externas. */
class Sha256 final {
public:
    Sha256() = delete;  // Clase utilitaria: solo métodos estáticos.

    /** @brief Calcula el resumen SHA-256 de @p datos y lo devuelve en hexadecimal (64 caracteres). */
    [[nodiscard]] static std::string calcularHex(const std::string& datos);

    /** @brief Genera @p bytes bytes aleatorios y los devuelve en hexadecimal. */
    [[nodiscard]] static std::string generarSalHex(int bytes);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_UTIL_SHA256_H
