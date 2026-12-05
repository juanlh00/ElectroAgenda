/**
 * @file ReporteController.h
 * @brief Controlador de los reportes de ElectroAgenda.
 */
#ifndef ELECTROAGENDA_CONTROL_REPORTE_CONTROLLER_H
#define ELECTROAGENDA_CONTROL_REPORTE_CONTROLLER_H

#include "electroagenda/entity/Fecha.h"
#include "electroagenda/entity/ReporteCostos.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"

namespace electroagenda {

/** @brief <<control>> Genera los reportes del sistema: costos por período (RF-15). */
class ReporteController final {
public:
    /** @param repositorioEquipos Fuente de los equipos y sus servicios. */
    explicit ReporteController(const IRepositorioElectrodomesticos& repositorioEquipos);

    ReporteController(const ReporteController&) = delete;
    ReporteController& operator=(const ReporteController&) = delete;
    ReporteController(ReporteController&&) = delete;
    ReporteController& operator=(ReporteController&&) = delete;
    ~ReporteController() = default;

    /**
     * @brief Reporte de costos preventivos y correctivos por equipo en [desde, hasta] (CU-10).
     * @throws ErrorDeNegocio si el período está invertido.
     */
    [[nodiscard]] ReporteCostos generarReporteCostos(const Fecha& desde, const Fecha& hasta) const;

private:
    const IRepositorioElectrodomesticos& repositorioEquipos;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_REPORTE_CONTROLLER_H
