/**
 * @file ReporteController.cpp
 * @brief Implementación de ReporteController.
 */
#include "electroagenda/control/ReporteController.h"

namespace electroagenda {

ReporteController::ReporteController(const IRepositorioElectrodomesticos& repositorioEquipos)
    : repositorioEquipos(repositorioEquipos) {}

ReporteCostos ReporteController::generarReporteCostos(const Fecha& desde, const Fecha& hasta) const {
    ReporteCostos reporte(desde, hasta);
    for (const auto& equipo : repositorioEquipos.listarTodos()) {
        reporte.incluirEquipo(equipo);
    }
    return reporte;
}

}  // namespace electroagenda
