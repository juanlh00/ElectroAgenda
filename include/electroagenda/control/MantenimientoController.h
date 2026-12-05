/**
 * @file MantenimientoController.h
 * @brief Casos de uso CU-03 (programar tarea), CU-05 (registrar servicio) y CU-06 (historial).
 */
#ifndef ELECTROAGENDA_CONTROL_MANTENIMIENTO_CONTROLLER_H
#define ELECTROAGENDA_CONTROL_MANTENIMIENTO_CONTROLLER_H

#include <memory>
#include <string>
#include <vector>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/PlantillaTarea.h"
#include "electroagenda/repository/CatalogoPlantillas.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"
#include "electroagenda/repository/IRepositorioTecnicos.h"

namespace electroagenda {

/**
 * @brief <<control>> Plan de mantenimiento: programa tareas, registra servicios (que
 *        actualizan el plan) y consulta el historial de un equipo.
 */
class MantenimientoController final {
public:
    /**
     * @param repositorioEquipos  Persistencia de los equipos y sus planes.
     * @param repositorioTecnicos Persistencia de los técnicos compartidos.
     * @param catalogo            Plantillas de tareas sugeridas.
     */
    MantenimientoController(IRepositorioElectrodomesticos& repositorioEquipos,
                            IRepositorioTecnicos& repositorioTecnicos, const CatalogoPlantillas& catalogo);

    MantenimientoController(const MantenimientoController&) = delete;
    MantenimientoController& operator=(const MantenimientoController&) = delete;
    MantenimientoController(MantenimientoController&&) = delete;
    MantenimientoController& operator=(MantenimientoController&&) = delete;
    ~MantenimientoController() = default;

    /** @brief Tareas sugeridas para el tipo del equipo (RF-07). */
    [[nodiscard]] std::vector<PlantillaTarea> sugerirTareas(int idEquipo) const;

    /**
     * @brief Programa una tarea periódica (RF-06, RF-08).
     * @return Copia de la tarea creada, con su próxima fecha calculable.
     * @throws ErrorDeNegocio si el último mantenimiento es posterior a hoy o el equipo no la admite.
     */
    TareaMantenimiento programarTarea(int idEquipo, const std::string& nombre, int frecuenciaDias,
                                      const Fecha& fechaUltimo);

    /**
     * @brief Registra un servicio y, si cumple una tarea, actualiza el plan (RF-10, RF-11).
     * @param idTarea   Tarea cumplida o RegistroServicio::SIN_TAREA.
     * @param idTecnico Técnico responsable o 0 si no se registra.
     * @return Copia del servicio registrado.
     * @throws ErrorDeNegocio si la fecha es posterior a hoy, el técnico no existe o se viola
     *         alguna regla de Electrodomestico::registrarServicio.
     */
    RegistroServicio registrarServicio(int idEquipo, const Fecha& fecha, TipoServicio tipo,
                                       const std::string& descripcion, double costo, int idTarea, int idTecnico);

    /** @brief Registra un técnico reutilizable en servicios futuros. */
    std::shared_ptr<Tecnico> registrarTecnico(const std::string& nombre, const std::string& telefono);

    /** @brief Técnicos registrados, en orden de código. */
    [[nodiscard]] std::vector<std::shared_ptr<Tecnico>> listarTecnicos() const;

    /**
     * @brief Pospone @p dias días la alerta de una tarea vencida o próxima (RF-13, CU-08).
     * @return La tarea actualizada, con su fecha de fin de posposición.
     * @throws ErrorDeNegocio si el equipo no existe o está dado de baja, si la tarea no existe,
     *         si la tarea está al día o si @p dias está fuera de 1..30.
     */
    TareaMantenimiento posponerTarea(int idEquipo, int idTarea, int dias, const Fecha& hoy);

    /** @brief Equipo con su garantía, plan y servicios (RF-12); incluye equipos dados de baja. */
    [[nodiscard]] Electrodomestico consultarHistorial(int idEquipo) const;

private:
    IRepositorioElectrodomesticos& repositorioEquipos;
    IRepositorioTecnicos& repositorioTecnicos;
    const CatalogoPlantillas& catalogo;

    [[nodiscard]] Electrodomestico obtenerEquipo(int idEquipo) const;
    [[nodiscard]] Electrodomestico obtenerEquipoActivo(int idEquipo) const;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_MANTENIMIENTO_CONTROLLER_H
