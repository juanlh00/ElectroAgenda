/**
 * @file PanelAlertas.h
 * @brief Entidad PanelAlertas: resultado de una consulta de alertas.
 */
#ifndef ELECTROAGENDA_ENTITY_PANEL_ALERTAS_H
#define ELECTROAGENDA_ENTITY_PANEL_ALERTAS_H

#include <memory>
#include <vector>

#include "electroagenda/entity/Alerta.h"
#include "electroagenda/entity/EstadoTarea.h"
#include "electroagenda/entity/Fecha.h"

namespace electroagenda {

/**
 * @brief <<entity>> Conjunto de alertas de una consulta.
 *
 * Compone sus alertas mediante std::unique_ptr: al destruirse el panel se destruyen las
 * alertas. Solo se puede mover, no copiar.
 */
class PanelAlertas final {
public:
    /** @param fechaConsulta Fecha con la que se evaluaron las alertas. */
    explicit PanelAlertas(const Fecha& fechaConsulta);

    /** @brief Toma posesión de @p alerta (composición). */
    void agregar(std::unique_ptr<Alerta> alerta);

    /** @brief Cuenta una tarea que no genera alerta porque está al día. */
    void registrarTareaAlDia();

    /** @brief Cuenta una tarea vencida o próxima cuya alerta está pospuesta (RF-13). */
    void registrarTareaPospuesta();

    /** @brief Ordena de la más urgente (menos días restantes) a la menos urgente. */
    void ordenarPorUrgencia();

    /** @brief Cantidad de alertas con el nivel indicado. */
    [[nodiscard]] int contar(EstadoTarea nivel) const;
    [[nodiscard]] bool estaVacio() const { return alertas.empty(); }
    [[nodiscard]] int getTareasAlDia() const { return tareasAlDia; }
    [[nodiscard]] int getTareasPospuestas() const { return tareasPospuestas; }
    [[nodiscard]] const Fecha& getFechaConsulta() const { return fechaConsulta; }
    [[nodiscard]] const std::vector<std::unique_ptr<Alerta>>& getAlertas() const { return alertas; }

private:
    Fecha fechaConsulta;
    std::vector<std::unique_ptr<Alerta>> alertas;
    int tareasAlDia = 0;
    int tareasPospuestas = 0;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_PANEL_ALERTAS_H
