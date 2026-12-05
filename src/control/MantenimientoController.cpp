/**
 * @file MantenimientoController.cpp
 * @brief Implementación de MantenimientoController.
 */
#include "electroagenda/control/MantenimientoController.h"

#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

namespace {

constexpr int kSinTecnico = 0;

}  // namespace

MantenimientoController::MantenimientoController(IRepositorioElectrodomesticos& repositorioEquipos,
                                                 IRepositorioTecnicos& repositorioTecnicos,
                                                 const CatalogoPlantillas& catalogo)
    : repositorioEquipos(repositorioEquipos), repositorioTecnicos(repositorioTecnicos), catalogo(catalogo) {}

std::vector<PlantillaTarea> MantenimientoController::sugerirTareas(int idEquipo) const {
    return catalogo.buscarPorTipo(obtenerEquipoActivo(idEquipo).getTipo());
}

TareaMantenimiento MantenimientoController::programarTarea(int idEquipo, const std::string& nombre, int frecuenciaDias,
                                                           const Fecha& fechaUltimo) {
    if (fechaUltimo > Fecha::hoy()) {
        throw ErrorDeNegocio("La fecha del ultimo mantenimiento no puede ser posterior a hoy.");
    }
    Electrodomestico equipo = obtenerEquipoActivo(idEquipo);
    TareaMantenimiento tarea = equipo.agregarTarea(nombre, frecuenciaDias, fechaUltimo);
    repositorioEquipos.guardar(equipo);
    return tarea;
}

RegistroServicio MantenimientoController::registrarServicio(int idEquipo, const Fecha& fecha, TipoServicio tipo,
                                                            const std::string& descripcion, double costo, int idTarea,
                                                            int idTecnico) {
    if (fecha > Fecha::hoy()) {
        throw ErrorDeNegocio("La fecha del servicio no puede ser posterior a hoy.");
    }
    std::shared_ptr<Tecnico> tecnico;
    if (idTecnico != kSinTecnico) {
        tecnico = repositorioTecnicos.buscarPorId(idTecnico);
        if (!tecnico) {
            throw ErrorDeNegocio("No existe un tecnico con el codigo " + std::to_string(idTecnico) + ".");
        }
    }
    Electrodomestico equipo = obtenerEquipoActivo(idEquipo);
    RegistroServicio servicio = equipo.registrarServicio(fecha, tipo, descripcion, costo, idTarea, tecnico);
    repositorioEquipos.guardar(equipo);
    return servicio;
}

std::shared_ptr<Tecnico> MantenimientoController::registrarTecnico(const std::string& nombre,
                                                                   const std::string& telefono) {
    auto tecnico = std::make_shared<Tecnico>(repositorioTecnicos.siguienteId(), nombre, telefono);
    repositorioTecnicos.guardar(tecnico);
    return tecnico;
}

std::vector<std::shared_ptr<Tecnico>> MantenimientoController::listarTecnicos() const {
    return repositorioTecnicos.listarTodos();
}

TareaMantenimiento MantenimientoController::posponerTarea(int idEquipo, int idTarea, int dias, const Fecha& hoy) {
    Electrodomestico equipo = obtenerEquipoActivo(idEquipo);
    TareaMantenimiento* tarea = equipo.buscarTarea(idTarea);
    if (tarea == nullptr) {
        throw ErrorDeNegocio("El equipo no tiene una tarea con el codigo " + std::to_string(idTarea) + ".");
    }
    tarea->posponer(dias, hoy);
    const TareaMantenimiento actualizada = *tarea;
    repositorioEquipos.guardar(equipo);
    return actualizada;
}

Electrodomestico MantenimientoController::consultarHistorial(int idEquipo) const {
    return obtenerEquipo(idEquipo);
}

Electrodomestico MantenimientoController::obtenerEquipo(int idEquipo) const {
    auto equipo = repositorioEquipos.buscarPorId(idEquipo);
    if (!equipo.has_value()) {
        throw ErrorDeNegocio("No existe un electrodomestico con el codigo " + std::to_string(idEquipo) + ".");
    }
    return std::move(*equipo);
}

Electrodomestico MantenimientoController::obtenerEquipoActivo(int idEquipo) const {
    Electrodomestico equipo = obtenerEquipo(idEquipo);
    if (!equipo.estaActivo()) {
        throw ErrorDeNegocio("El electrodomestico " + std::to_string(idEquipo) + " esta dado de baja.");
    }
    return equipo;
}

}  // namespace electroagenda
