/**
 * @file ReporteCostos.cpp
 * @brief Implementación de ReporteCostos.
 */
#include "electroagenda/entity/ReporteCostos.h"

#include <numeric>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

ReporteCostos::ReporteCostos(const Fecha& desde, const Fecha& hasta) : desde(desde), hasta(hasta) {
    if (hasta < desde) {
        throw ErrorDeNegocio("La fecha final del reporte (" + hasta.aTexto() + ") es anterior a la inicial (" +
                             desde.aTexto() + ").");
    }
}

bool ReporteCostos::contiene(const Fecha& fecha) const {
    return desde <= fecha && fecha <= hasta;
}

void ReporteCostos::incluirEquipo(const Electrodomestico& equipo) {
    LineaReporteCostos linea;
    linea.idEquipo = equipo.getId();
    linea.descripcion = equipo.descripcionCorta();
    linea.equipoActivo = equipo.estaActivo();
    for (const auto& servicio : equipo.getServicios()) {
        if (!contiene(servicio.getFecha())) {
            continue;
        }
        ++linea.cantidadServicios;
        (servicio.esPreventivo() ? linea.costoPreventivo : linea.costoCorrectivo) += servicio.getCosto();
    }
    if (linea.cantidadServicios > 0) {
        lineas.push_back(linea);
    }
}

double ReporteCostos::getTotalPreventivo() const {
    return std::accumulate(lineas.begin(), lineas.end(), 0.0,
                           [](double suma, const LineaReporteCostos& linea) { return suma + linea.costoPreventivo; });
}

double ReporteCostos::getTotalCorrectivo() const {
    return std::accumulate(lineas.begin(), lineas.end(), 0.0,
                           [](double suma, const LineaReporteCostos& linea) { return suma + linea.costoCorrectivo; });
}

}  // namespace electroagenda
