/**
 * @file AlertaController.cpp
 * @brief Implementación de AlertaController.
 */
#include "electroagenda/control/AlertaController.h"

#include <memory>

#include "electroagenda/entity/AlertaGarantia.h"
#include "electroagenda/entity/AlertaMantenimiento.h"

namespace electroagenda {

AlertaController::AlertaController(const IRepositorioElectrodomesticos& repositorio) : repositorio(repositorio) {}

PanelAlertas AlertaController::generarPanel(const Fecha& hoy) {
    equiposConsultados = repositorio.listarTodos();
    PanelAlertas panel(hoy);
    for (const auto& equipo : equiposConsultados) {
        if (!equipo.estaActivo()) {
            continue;
        }
        for (const auto& tarea : equipo.getTareas()) {
            if (tarea.obtenerEstado(hoy) == EstadoTarea::AL_DIA) {
                panel.registrarTareaAlDia();
            } else if (tarea.estaPospuesta(hoy)) {
                panel.registrarTareaPospuesta();  // RF-13: no se muestra hasta que termine la posposición.
            } else {
                panel.agregar(std::make_unique<AlertaMantenimiento>(equipo, tarea, hoy));
            }
        }
        const auto& garantia = equipo.getGarantia();
        if (garantia.has_value() && garantia->requiereAviso(hoy)) {
            panel.agregar(std::make_unique<AlertaGarantia>(equipo, *garantia, hoy));
        }
    }
    panel.ordenarPorUrgencia();
    return panel;
}

}  // namespace electroagenda
