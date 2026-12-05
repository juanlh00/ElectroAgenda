/**
 * @file ReporteCostos.h
 * @brief Reporte de costos de mantenimiento por equipo y período (RF-15).
 */
#ifndef ELECTROAGENDA_ENTITY_REPORTE_COSTOS_H
#define ELECTROAGENDA_ENTITY_REPORTE_COSTOS_H

#include <string>
#include <vector>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/Fecha.h"

namespace electroagenda {

/** @brief <<dataType>> Costos de un equipo dentro del período del reporte. */
struct LineaReporteCostos {
    int idEquipo = 0;
    std::string descripcion;
    bool equipoActivo = true;
    int cantidadServicios = 0;
    double costoPreventivo = 0.0;
    double costoCorrectivo = 0.0;

    /** @brief Suma de los costos preventivo y correctivo. */
    [[nodiscard]] double costoTotal() const { return costoPreventivo + costoCorrectivo; }
};

/**
 * @brief <<entity>> Reporte de costos de mantenimiento en un período [desde, hasta].
 *
 * Los límites son inclusivos. Solo se agrega una línea por cada equipo que tenga al menos un
 * servicio dentro del período; los equipos dados de baja también cuentan, porque ese dinero sí
 * se gastó.
 */
class ReporteCostos final {
public:
    /** @throws ErrorDeNegocio si @p hasta es anterior a @p desde. */
    ReporteCostos(const Fecha& desde, const Fecha& hasta);

    /** @brief Suma los servicios de @p equipo que caen dentro del período. */
    void incluirEquipo(const Electrodomestico& equipo);

    /** @brief Indica si @p fecha está dentro del período (límites inclusivos). */
    [[nodiscard]] bool contiene(const Fecha& fecha) const;

    /** @brief Suma de los costos preventivos de todas las líneas. */
    [[nodiscard]] double getTotalPreventivo() const;
    /** @brief Suma de los costos correctivos de todas las líneas. */
    [[nodiscard]] double getTotalCorrectivo() const;
    /** @brief Total general del período. */
    [[nodiscard]] double getTotalGeneral() const { return getTotalPreventivo() + getTotalCorrectivo(); }

    [[nodiscard]] bool estaVacio() const { return lineas.empty(); }
    [[nodiscard]] const Fecha& getDesde() const { return desde; }
    [[nodiscard]] const Fecha& getHasta() const { return hasta; }
    [[nodiscard]] const std::vector<LineaReporteCostos>& getLineas() const { return lineas; }

private:
    Fecha desde;
    Fecha hasta;
    std::vector<LineaReporteCostos> lineas;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_REPORTE_COSTOS_H
