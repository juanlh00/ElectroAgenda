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
    /** @brief Crea la excepción con un mensaje fijo. */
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
    /**
     * @param entrada Flujo del que se leen los datos (por defecto, el teclado).
     * @param salida  Flujo donde se muestran las preguntas y los avisos.
     */
    explicit LectorEntrada(std::istream& entrada = std::cin, std::ostream& salida = std::cout);

    /**
     * @brief Lee una línea de texto sin espacios sobrantes en los extremos.
     * @param obligatorio Si es verdadero, vuelve a preguntar mientras el texto esté vacío.
     * @throws FinDeEntrada si la entrada estándar se cerró (aplica a todos los métodos de lectura).
     */
    [[nodiscard]] std::string leerTexto(const std::string& etiqueta, bool obligatorio);

    /** @brief Lee un entero en [@p minimo, @p maximo]; ante letras o valores fuera de rango vuelve a preguntar. */
    [[nodiscard]] int leerEntero(const std::string& etiqueta, int minimo, int maximo);
    /**
     * @brief Lee un número decimal en el rango [@p minimo, @p maximo]; acepta coma o punto decimal.
     *
     * Rechaza textos no numéricos, valores no finitos (inf, nan) y valores fuera del rango, y
     * vuelve a preguntar sin cerrar el programa (RNF-04).
     */
    [[nodiscard]] double leerDecimal(const std::string& etiqueta, double minimo, double maximo);
    /** @brief Lee una fecha AAAA-MM-DD que exista en el calendario. */
    [[nodiscard]] Fecha leerFecha(const std::string& etiqueta);

    /** @brief Lee una fecha; si el usuario solo presiona Enter devuelve @p porDefecto. */
    [[nodiscard]] Fecha leerFechaConValorPorDefecto(const std::string& etiqueta, const Fecha& porDefecto);

    /** @brief Lee una fecha opcional; si el usuario solo presiona Enter devuelve std::nullopt. */
    [[nodiscard]] std::optional<Fecha> leerFechaOpcional(const std::string& etiqueta);

    /** @brief Pregunta sí o no; solo acepta s/S o n/N. */
    [[nodiscard]] bool confirmar(const std::string& pregunta);

private:
    std::istream& entrada;
    std::ostream& salida;

    [[nodiscard]] std::string leerLinea(const std::string& etiqueta);
    void avisarError(const std::string& mensaje);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_BOUNDARY_LECTOR_ENTRADA_H
