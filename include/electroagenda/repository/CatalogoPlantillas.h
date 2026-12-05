/**
 * @file CatalogoPlantillas.h
 * @brief Catálogo de solo lectura con las tareas sugeridas por tipo de equipo.
 */
#ifndef ELECTROAGENDA_REPOSITORY_CATALOGO_PLANTILLAS_H
#define ELECTROAGENDA_REPOSITORY_CATALOGO_PLANTILLAS_H

#include <string>
#include <vector>

#include "electroagenda/entity/PlantillaTarea.h"

namespace electroagenda {

/** @brief <<repository>> Catálogo en memoria de plantillas de tareas (compone sus plantillas). */
class CatalogoPlantillas final {
public:
    /** @brief Carga las plantillas con las frecuencias recomendadas por los fabricantes. */
    CatalogoPlantillas();

    /** @brief Tipos de electrodoméstico que tienen sugerencias, sin repetir y en orden de aparición. */
    [[nodiscard]] std::vector<std::string> listarTipos() const;

    /** @brief Plantillas del tipo indicado (comparación sin distinguir mayúsculas). */
    [[nodiscard]] std::vector<PlantillaTarea> buscarPorTipo(const std::string& tipoEquipo) const;

private:
    std::vector<PlantillaTarea> plantillas;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_CATALOGO_PLANTILLAS_H
