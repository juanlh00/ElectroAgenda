/**
 * @file main_pruebas.cpp
 * @brief Ejecuta todas las pruebas automatizadas y devuelve 0 solo si todas pasan.
 */
#include <cstdlib>
#include <iostream>

#include "MarcoPruebas.h"

int main() {
    std::cout << "PRUEBAS AUTOMATIZADAS - ELECTROAGENDA SPRINT 1\n";
    pruebas::ejecutarPruebasEntidades();
    pruebas::ejecutarPruebasRepositorios();
    pruebas::ejecutarPruebasControladores();
    pruebas::ejecutarPruebasEntrada();
    pruebas::ejecutarPruebasDocumentos();
    pruebas::ejecutarPruebasRendimiento();
    std::cout << "\nResultado: " << pruebas::resultados().exitosas << " pruebas exitosas, "
              << pruebas::resultados().fallidas << " fallidas.\n";
    return pruebas::resultados().fallidas == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
