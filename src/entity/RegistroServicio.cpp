/**
 * @file RegistroServicio.cpp
 * @brief Implementación de la entidad RegistroServicio.
 */
#include "electroagenda/entity/RegistroServicio.h"

#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

RegistroServicio::RegistroServicio(int id, const Fecha& fecha, TipoServicio tipo, std::string descripcion, double costo,
                                   int idTarea, std::shared_ptr<Tecnico> tecnico)
    : id(id),
      fecha(fecha),
      tipo(tipo),
      descripcion(std::move(descripcion)),
      costo(costo),
      idTarea(idTarea),
      tecnico(std::move(tecnico)) {
    if (this->descripcion.empty()) {
        throw ErrorDeNegocio("La descripcion del servicio es obligatoria.");
    }
    if (costo < 0) {
        throw ErrorDeNegocio("El costo del servicio no puede ser negativo.");
    }
    if (tipo == TipoServicio::CORRECTIVO && idTarea != SIN_TAREA) {
        throw ErrorDeNegocio("Un servicio correctivo no puede cumplir una tarea del plan preventivo.");
    }
}

}  // namespace electroagenda
