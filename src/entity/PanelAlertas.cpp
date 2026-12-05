/**
 * @file PanelAlertas.cpp
 * @brief Implementación de PanelAlertas.
 */
#include "electroagenda/entity/PanelAlertas.h"

#include <algorithm>
#include <utility>

namespace electroagenda {

PanelAlertas::PanelAlertas(const Fecha& fechaConsulta) : fechaConsulta(fechaConsulta) {}

void PanelAlertas::agregar(std::unique_ptr<Alerta> alerta) {
    alertas.push_back(std::move(alerta));
}

void PanelAlertas::registrarTareaAlDia() {
    ++tareasAlDia;
}

void PanelAlertas::registrarTareaPospuesta() {
    ++tareasPospuestas;
}

void PanelAlertas::ordenarPorUrgencia() {
    std::stable_sort(alertas.begin(), alertas.end(),
                     [](const std::unique_ptr<Alerta>& primera, const std::unique_ptr<Alerta>& segunda) {
                         return primera->getDiasRestantes() < segunda->getDiasRestantes();
                     });
}

int PanelAlertas::contar(EstadoTarea nivel) const {
    return static_cast<int>(
        std::count_if(alertas.begin(), alertas.end(),
                      [nivel](const std::unique_ptr<Alerta>& alerta) { return alerta->getNivel() == nivel; }));
}

}  // namespace electroagenda
