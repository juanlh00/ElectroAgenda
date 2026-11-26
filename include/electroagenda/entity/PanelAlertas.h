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
    explicit PanelAlertas(const Fecha& fechaConsulta);

    void agregar(std::unique_ptr<Alerta> alerta);
    void registrarTareaAlDia();

    /** @brief Ordena de la más urgente (menos días restantes) a la menos urgente. */
    void ordenarPorUrgencia();

    [[nodiscard]] int contar(EstadoTarea nivel) const;
    [[nodiscard]] bool estaVacio() const { return alertas.empty(); }
    [[nodiscard]] int getTareasAlDia() const { return tareasAlDia; }
    [[nodiscard]] const Fecha& getFechaConsulta() const { return fechaConsulta; }
    [[nodiscard]] const std::vector<std::unique_ptr<Alerta>>& getAlertas() const { return alertas; }

private:
    Fecha fechaConsulta;
    std::vector<std::unique_ptr<Alerta>> alertas;
    int tareasAlDia = 0;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_PANEL_ALERTAS_H
