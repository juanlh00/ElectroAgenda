/**
 * @file Tecnico.cpp
 * @brief Implementación de la entidad Tecnico.
 */
#include "electroagenda/entity/Tecnico.h"

#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

Tecnico::Tecnico(int id, std::string nombre, std::string telefono)
    : id(id), nombre(std::move(nombre)), telefono(std::move(telefono)) {
    if (this->nombre.empty()) {
        throw ErrorDeNegocio("El nombre del tecnico es obligatorio.");
    }
}

std::string Tecnico::describir() const {
    return telefono.empty() ? nombre : nombre + " (" + telefono + ")";
}

}  // namespace electroagenda
