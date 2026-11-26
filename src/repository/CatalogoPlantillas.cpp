/**
 * @file CatalogoPlantillas.cpp
 * @brief Implementación de CatalogoPlantillas con las frecuencias recomendadas.
 */
#include "electroagenda/repository/CatalogoPlantillas.h"

#include <algorithm>
#include <cctype>

namespace electroagenda {

namespace {

std::string normalizar(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size());
    for (char caracter : texto) {
        resultado += static_cast<char>(std::tolower(static_cast<unsigned char>(caracter)));
    }
    return resultado;
}
}  // namespace

CatalogoPlantillas::CatalogoPlantillas()
    : plantillas{
          {"Refrigerador", "Limpiar serpentines del condensador", 180},
          {"Refrigerador", "Revisar y limpiar empaques de la puerta", 90},
          {"Refrigerador", "Cambiar filtro de agua", 180},
          {"Lavadora", "Descalcificar y limpiar el tambor", 30},
          {"Lavadora", "Limpiar filtro de la bomba de desague", 60},
          {"Lavadora", "Revisar mangueras de entrada", 180},
          {"Aire acondicionado", "Limpiar filtros de aire", 30},
          {"Aire acondicionado", "Mantenimiento general por tecnico", 180},
          {"Horno microondas", "Limpiar cavidad y guia de ondas", 30},
          {"Calentador de agua", "Purgar sedimentos del tanque", 180},
          {"Calentador de agua", "Revisar valvula de alivio de presion", 365},
          {"Estufa", "Limpiar quemadores e inyectores", 60},
          {"Lavavajillas", "Limpiar filtro y brazos aspersores", 30},
      } {}

std::vector<std::string> CatalogoPlantillas::listarTipos() const {
    std::vector<std::string> tipos;
    for (const auto& plantilla : plantillas) {
        if (std::find(tipos.begin(), tipos.end(), plantilla.getTipoEquipo()) == tipos.end()) {
            tipos.push_back(plantilla.getTipoEquipo());
        }
    }
    return tipos;
}

std::vector<PlantillaTarea> CatalogoPlantillas::buscarPorTipo(const std::string& tipoEquipo) const {
    std::vector<PlantillaTarea> resultado;
    const std::string buscado = normalizar(tipoEquipo);
    for (const auto& plantilla : plantillas) {
        if (normalizar(plantilla.getTipoEquipo()) == buscado) {
            resultado.push_back(plantilla);
        }
    }
    return resultado;
}

}  // namespace electroagenda
