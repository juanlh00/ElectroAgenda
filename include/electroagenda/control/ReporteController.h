/**
 * @file ReporteController.h
 * @brief Controlador de los reportes y documentos de ElectroAgenda.
 */
#ifndef ELECTROAGENDA_CONTROL_REPORTE_CONTROLLER_H
#define ELECTROAGENDA_CONTROL_REPORTE_CONTROLLER_H

#include <filesystem>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/Fecha.h"
#include "electroagenda/entity/ReporteCostos.h"
#include "electroagenda/repository/IRepositorioDocumentos.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"
#include "electroagenda/util/DocumentoPdf.h"

namespace electroagenda {

/**
 * @brief <<control>> Genera los reportes del sistema: costos por período (RF-15) y hoja de
 * vida del equipo en PDF (RF-14).
 */
class ReporteController final {
public:
    /**
     * @param repositorioEquipos Fuente de los equipos y sus servicios.
     * @param repositorioDocumentos Destino de los documentos generados.
     */
    ReporteController(const IRepositorioElectrodomesticos& repositorioEquipos,
                      IRepositorioDocumentos& repositorioDocumentos);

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

    /**
     * @brief Genera la hoja de vida del equipo en PDF y la guarda como equipo_<código>.pdf (CU-09).
     * @param hoy Fecha con la que se calculan el estado de las tareas y de la garantía.
     * @return Ruta del archivo generado; si ya existía, se reemplaza.
     * @throws ErrorDeNegocio si el equipo no existe.
     * @throws ErrorDePersistencia si el archivo no se puede escribir.
     */
    std::filesystem::path generarHojaDeVida(int idEquipo, const Fecha& hoy);

    /** @brief Arma el contenido de la hoja de vida sin guardarlo (lo usan generarHojaDeVida y las pruebas). */
    [[nodiscard]] static DocumentoPdf construirHojaDeVida(const Electrodomestico& equipo, const Fecha& hoy);

private:
    const IRepositorioElectrodomesticos& repositorioEquipos;
    IRepositorioDocumentos& repositorioDocumentos;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_REPORTE_CONTROLLER_H
