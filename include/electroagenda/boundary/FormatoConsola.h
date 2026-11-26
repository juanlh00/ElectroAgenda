/**
 * @file FormatoConsola.h
 * @brief Funciones de presentación reutilizadas por las pantallas de la consola.
 */
#ifndef ELECTROAGENDA_BOUNDARY_FORMATO_CONSOLA_H
#define ELECTROAGENDA_BOUNDARY_FORMATO_CONSOLA_H

#include <cstddef>
#include <ostream>
#include <string>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/Fecha.h"

namespace electroagenda::formato {

/** @brief Valor en pesos con separador de miles: 60000 -> "$60.000". */
[[nodiscard]] std::string moneda(double valor);

/** @brief Recorta @p texto a @p ancho caracteres, marcando el corte con '~'. */
[[nodiscard]] std::string recortar(const std::string& texto, std::size_t ancho);

/** @brief Encabezado de una pantalla. */
void titulo(std::ostream& salida, const std::string& texto);

/** @brief Tabla con las tareas del equipo, su próxima fecha y su estado frente a @p hoy. */
void tablaTareas(std::ostream& salida, const Electrodomestico& equipo, const Fecha& hoy);

}  // namespace electroagenda::formato

#endif  // ELECTROAGENDA_BOUNDARY_FORMATO_CONSOLA_H
