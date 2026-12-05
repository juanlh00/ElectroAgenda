/**
 * @file MarcoPruebas.h
 * @brief Marco mínimo de pruebas automatizadas (sin dependencias externas).
 */
#ifndef ELECTROAGENDA_TESTS_MARCO_PRUEBAS_H
#define ELECTROAGENDA_TESTS_MARCO_PRUEBAS_H

#include <filesystem>
#include <iostream>
#include <string>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace pruebas {

/** @brief Totales de la ejecución. */
struct Resultados {
    int exitosas = 0;
    int fallidas = 0;
};

/** @brief Acumulador único de resultados (evita variables globales mutables). */
inline Resultados& resultados() {
    static Resultados acumulado;
    return acumulado;
}

/** @brief Imprime el nombre de un grupo de pruebas. */
inline void seccion(const std::string& nombre) {
    std::cout << "\n" << nombre << "\n";
}

/** @brief Registra el resultado de una verificación. */
inline void verificar(bool condicion, const std::string& descripcion) {
    if (condicion) {
        ++resultados().exitosas;
        std::cout << "  [OK]    " << descripcion << "\n";
    } else {
        ++resultados().fallidas;
        std::cout << "  [FALLA] " << descripcion << "\n";
    }
}

/** @brief Indica si ejecutar @p accion lanza electroagenda::ErrorDeNegocio. */
template <typename Accion>
bool lanzaErrorDeNegocio(Accion accion) {
    try {
        accion();
    } catch (const electroagenda::ErrorDeNegocio&) {
        return true;
    }
    return false;
}

/** @brief Crea (vacía) una carpeta temporal exclusiva para una prueba. */
inline std::filesystem::path carpetaTemporal(const std::string& nombre) {
    const auto ruta = std::filesystem::temp_directory_path() / ("electroagenda_pruebas_" + nombre);
    std::filesystem::remove_all(ruta);
    std::filesystem::create_directories(ruta);
    return ruta;
}

// Grupos de pruebas (uno por archivo).
void ejecutarPruebasEntidades();
void ejecutarPruebasRepositorios();
void ejecutarPruebasControladores();
void ejecutarPruebasEntrada();
void ejecutarPruebasDocumentos();
void ejecutarPruebasRendimiento();

}  // namespace pruebas

#endif  // ELECTROAGENDA_TESTS_MARCO_PRUEBAS_H
