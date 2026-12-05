/**
 * @file PruebasEntrada.cpp
 * @brief Pruebas de LectorEntrada (capa boundary): ante datos inválidos vuelve a preguntar
 *        sin cerrar el programa (RNF-04).
 */
#include <sstream>
#include <string>

#include "MarcoPruebas.h"
#include "electroagenda/boundary/LectorEntrada.h"

namespace pruebas {

using electroagenda::Fecha;
using electroagenda::FinDeEntrada;
using electroagenda::LectorEntrada;

namespace {

constexpr double kCostoMaximo = 100000000.0;

/** @brief Simula lo que el usuario escribe en la consola y descarta lo que se muestra. */
struct ConsolaSimulada {
    std::istringstream entrada;
    std::ostringstream salida;
    LectorEntrada lector;

    explicit ConsolaSimulada(const std::string& tecleado) : entrada(tecleado), lector(entrada, salida) {}
};

}  // namespace

void ejecutarPruebasEntrada() {
    seccion("LectorEntrada (RNF-04)");

    ConsolaSimulada menu("abc\n9\n4\n");
    verificar(menu.lector.leerEntero("Opcion", 0, 7) == 4,
              "Letras y opciones fuera de rango se rechazan y se vuelve a preguntar");

    ConsolaSimulada fecha("2026-02-30\n30/11/2026\n2026-11-25\n");
    verificar(fecha.lector.leerFecha("Fecha") == Fecha(2026, 11, 25),
              "Una fecha inexistente o con otro formato se vuelve a pedir");

    ConsolaSimulada costo("-5\ninf\nnan\n999999999999\n60000\n");
    verificar(costo.lector.leerDecimal("Costo", 0.0, kCostoMaximo) == 60000.0,
              "Costos negativos, infinitos, no numericos o mayores al maximo se vuelven a pedir (HU-08)");

    ConsolaSimulada coma("60000,50\n");
    verificar(coma.lector.leerDecimal("Costo", 0.0, kCostoMaximo) == 60000.5, "Acepta la coma como separador decimal");

    ConsolaSimulada cerrada("");
    bool salidaControlada = false;
    try {
        (void)cerrada.lector.leerTexto("Usuario", true);
    } catch (const FinDeEntrada&) {
        salidaControlada = true;
    }
    verificar(salidaControlada, "Si la entrada se cierra, se informa con FinDeEntrada (cierre controlado)");
}

}  // namespace pruebas
