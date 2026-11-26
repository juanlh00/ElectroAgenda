/**
 * @file FormatoConsola.cpp
 * @brief Implementación de las funciones de presentación de la consola.
 */
#include "electroagenda/boundary/FormatoConsola.h"

#include <cmath>
#include <iomanip>

namespace electroagenda::formato {

namespace {

constexpr int kAnchoCodigo = 5;
constexpr int kAnchoTarea = 40;
constexpr int kAnchoFrecuencia = 12;
constexpr int kAnchoFecha = 13;

}  // namespace

std::string moneda(double valor) {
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

std::string recortar(const std::string& texto, std::size_t ancho) {
    return texto.size() <= ancho ? texto : texto.substr(0, ancho - 1) + "~";
}

void titulo(std::ostream& salida, const std::string& texto) {
    salida << "\n----------------------------------------------------------------\n"
           << "  " << texto << "\n"
           << "----------------------------------------------------------------\n";
}

void tablaTareas(std::ostream& salida, const Electrodomestico& equipo, const Fecha& hoy) {
    if (equipo.getTareas().empty()) {
        salida << "  (El equipo no tiene tareas programadas)\n";
        return;
    }
    salida << "  " << std::left << std::setw(kAnchoCodigo) << "Cod" << std::setw(kAnchoTarea) << "Tarea"
           << std::setw(kAnchoFrecuencia) << "Cada" << std::setw(kAnchoFecha) << "Proxima" << "Estado\n";
    for (const auto& tarea : equipo.getTareas()) {
        salida << "  " << std::left << std::setw(kAnchoCodigo) << tarea.getId() << std::setw(kAnchoTarea)
               << recortar(tarea.getNombre(), kAnchoTarea - 2) << std::setw(kAnchoFrecuencia)
               << (std::to_string(tarea.getFrecuenciaDias()) + " dias") << std::setw(kAnchoFecha)
               << tarea.calcularProximaFecha().aTexto() << aTexto(tarea.obtenerEstado(hoy)) << "\n";
    }
}

}  // namespace electroagenda::formato
