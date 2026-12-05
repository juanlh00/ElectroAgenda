/**
 * @file AlertaController.h
 * @brief Caso de uso CU-04: consultar el panel de alertas.
 */
#ifndef ELECTROAGENDA_CONTROL_ALERTA_CONTROLLER_H
#define ELECTROAGENDA_CONTROL_ALERTA_CONTROLLER_H

#include <vector>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/PanelAlertas.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"

namespace electroagenda {

/**
 * @brief <<control>> Genera el panel de alertas (RF-09).
 *
 * Clasifica cada tarea en VENCIDA, PROXIMA o AL_DIA y avisa las garantías que vencen en
 * Garantia::DIAS_AVISO días o menos.
 */
class AlertaController final {
public:
    /** @param repositorio Fuente de los equipos que se revisan en cada consulta. */
    explicit AlertaController(const IRepositorioElectrodomesticos& repositorio);

    AlertaController(const AlertaController&) = delete;
    AlertaController& operator=(const AlertaController&) = delete;
    AlertaController(AlertaController&&) = delete;
    AlertaController& operator=(AlertaController&&) = delete;
    ~AlertaController() = default;

    /**
     * @brief Construye el panel ordenado por urgencia.
     * @note Las alertas referencian equipos consultados por este controlador; el panel es
     *       válido hasta la siguiente llamada a generarPanel().
     */
    [[nodiscard]] PanelAlertas generarPanel(const Fecha& hoy);

private:
    const IRepositorioElectrodomesticos& repositorio;
    std::vector<Electrodomestico> equiposConsultados;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_ALERTA_CONTROLLER_H
