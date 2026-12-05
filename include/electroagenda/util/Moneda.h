/**
 * @file Moneda.h
 * @brief Formato de valores monetarios en pesos colombianos.
 */
#ifndef ELECTROAGENDA_UTIL_MONEDA_H
#define ELECTROAGENDA_UTIL_MONEDA_H

#include <string>

namespace electroagenda {

/** @brief <<utility>> Formato de montos en pesos, compartido por la consola y los documentos PDF. */
class Moneda final {
public:
    Moneda() = delete;  // Clase utilitaria: solo métodos estáticos.

    /** @brief Redondea al peso y agrega separador de miles: 150000.4 -> "$150.000". */
    [[nodiscard]] static std::string formatear(double valor);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_UTIL_MONEDA_H
