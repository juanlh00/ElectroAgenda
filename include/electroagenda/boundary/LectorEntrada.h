/**
 * @file LectorEntrada.h
 * @brief Lectura validada de datos digitados por el usuario en la consola.
 */
#ifndef ELECTROAGENDA_BOUNDARY_LECTOR_ENTRADA_H
#define ELECTROAGENDA_BOUNDARY_LECTOR_ENTRADA_H

#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

#include "electroagenda/entity/Fecha.h"

namespace electroagenda {

/** @brief Se lanza cuando la entrada estándar se cierra (Ctrl+Z / Ctrl+D), para salir de forma controlada. */
class FinDeEntrada : public std::runtime_error {
public:
    FinDeEntrada() : std::runtime_error("Fin de la entrada estandar") {}
};

/**
 * @brief <<boundary>> Lee y valida datos de la consola.
 *
 * Ante un dato inválido muestra el motivo y vuelve a preguntar, de modo que el programa
 * nunca se cierra por un error de digitación (RNF-04).
 */
class LectorEntrada final {
public:
    explicit LectorEntrada(std::istream& entrada = std::cin, std::ostream& salida = std::cout);

    /** @throws FinDeEntrada si la entrada estándar se cerró. */
    [[nodiscard]] std::string leerTexto(const std::string& etiqueta, bool obligatorio);
    [[nodiscard]] int leerEntero(const std::string& etiqueta, int minimo, int maximo);
    /**
     * @brief Lee un número decimal en el rango [@p minimo, @p maximo]; acepta coma o punto decimal.
     *
     * Rechaza textos no numéricos, valores no finitos (inf, nan) y valores fuera del rango, y
     * vuelve a preguntar sin cerrar el programa (RNF-04).
     */
    [[nodiscard]] double leerDecimal(const std::string& etiqueta, double minimo, double maximo);
    [[nodiscard]] Fecha leerFecha(const std::string& etiqueta);
    [[nodiscard]] Fecha leerFechaConValorPorDefecto(const std::string& etiqueta, const Fecha& porDefecto);
    [[nodiscard]] std::optional<Fecha> leerFechaOpcional(const std::string& etiqueta);
    [[nodiscard]] bool confirmar(const std::string& pregunta);

private:
    std::istream& entrada;
    std::ostream& salida;

    [[nodiscard]] std::string leerLinea(const std::string& etiqueta);
    void avisarError(const std::string& mensaje);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_BOUNDARY_LECTOR_ENTRADA_H
