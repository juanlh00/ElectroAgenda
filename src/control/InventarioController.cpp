/**
 * @file InventarioController.cpp
 * @brief Implementación de InventarioController.
 */
#include "electroagenda/control/InventarioController.h"

#include <algorithm>
#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

InventarioController::InventarioController(IRepositorioElectrodomesticos& repositorio,
                                           const CatalogoPlantillas& catalogo)
    : repositorio(repositorio), catalogo(catalogo) {}

std::vector<std::string> InventarioController::listarTiposSugeridos() const {
    return catalogo.listarTipos();
}

int InventarioController::registrarElectrodomestico(const std::string& tipo, const std::string& marca,
                                                    const std::string& modelo, const std::string& numeroSerie,
                                                    const std::string& ubicacion, const Fecha& fechaCompra,
                                                    const std::optional<Fecha>& vencimientoGarantia) {
    if (fechaCompra > Fecha::hoy()) {
        throw ErrorDeNegocio("La fecha de compra no puede ser posterior a hoy.");
    }
    if (!numeroSerie.empty()) {
        const auto equipos = repositorio.listarTodos();
        const bool serieRepetida = std::any_of(equipos.begin(), equipos.end(), [&numeroSerie](const auto& equipo) {
            return equipo.estaActivo() && equipo.getNumeroSerie() == numeroSerie;
        });
        if (serieRepetida) {
            throw ErrorDeNegocio("Ya existe un equipo activo con el numero de serie " + numeroSerie + ".");
        }
    }
    const Electrodomestico equipo(repositorio.siguienteId(), tipo, marca, modelo, numeroSerie, ubicacion, fechaCompra,
                                  vencimientoGarantia);
    repositorio.guardar(equipo);
    return equipo.getId();
}

std::vector<Electrodomestico> InventarioController::listarActivos() const {
    std::vector<Electrodomestico> activos;
    for (const auto& equipo : repositorio.listarTodos()) {
        if (equipo.estaActivo()) {
            activos.push_back(equipo);
        }
    }
    return activos;
}

std::vector<Electrodomestico> InventarioController::listarTodos() const {
    return repositorio.listarTodos();
}

Electrodomestico InventarioController::obtenerEquipo(int idEquipo) const {
    auto equipo = repositorio.buscarPorId(idEquipo);
    if (!equipo.has_value()) {
        throw ErrorDeNegocio("No existe un electrodomestico con el codigo " + std::to_string(idEquipo) + ".");
    }
    return std::move(*equipo);
}

void InventarioController::darDeBaja(int idEquipo) {
    Electrodomestico equipo = obtenerEquipo(idEquipo);
    equipo.darDeBaja();
    repositorio.guardar(equipo);
}

}  // namespace electroagenda
