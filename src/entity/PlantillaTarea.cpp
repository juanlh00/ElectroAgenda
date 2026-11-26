/**
 * @file PlantillaTarea.cpp
 * @brief Implementación de la entidad PlantillaTarea.
 */
#include "electroagenda/entity/PlantillaTarea.h"

#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

PlantillaTarea::PlantillaTarea(std::string tipoEquipo, std::string nombre, int frecuenciaDias)
    : tipoEquipo(std::move(tipoEquipo)), nombre(std::move(nombre)), frecuenciaDias(frecuenciaDias) {
    if (this->nombre.empty() || frecuenciaDias <= 0) {
        throw ErrorDeNegocio("La plantilla de tarea requiere nombre y frecuencia positiva.");
    }
}

}  // namespace electroagenda
