/**
 * @file Moneda.cpp
 * @brief Implementación de Moneda.
 */
#include "electroagenda/util/Moneda.h"

#include <cmath>

namespace electroagenda {

std::string Moneda::formatear(double valor) {
    const long long entero = std::llround(valor);
    const std::string digitos = std::to_string(entero < 0 ? -entero : entero);
    std::string resultado;
    int contador = 0;
    for (auto it = digitos.rbegin(); it != digitos.rend(); ++it, ++contador) {
        if (contador > 0 && contador % 3 == 0) {
            resultado.insert(resultado.begin(), '.');
        }
        resultado.insert(resultado.begin(), *it);
    }
    return (entero < 0 ? "-$" : "$") + resultado;
}

}  // namespace electroagenda
