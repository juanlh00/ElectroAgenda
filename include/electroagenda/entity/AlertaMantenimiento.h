/**
 * @file AlertaMantenimiento.h
 * @brief Alerta originada por una tarea de mantenimiento vencida o próxima.
 */
#ifndef ELECTROAGENDA_ENTITY_ALERTA_MANTENIMIENTO_H
#define ELECTROAGENDA_ENTITY_ALERTA_MANTENIMIENTO_H

#include <string>

#include "electroagenda/entity/Alerta.h"
#include "electroagenda/entity/TareaMantenimiento.h"

namespace electroagenda {

/** @brief <<entity>> Aviso de una tarea VENCIDA o PROXIMA. Se asocia a la tarea sin poseerla. */
class AlertaMantenimiento final : public Alerta {
public:
    /** @brief Crea el aviso con la próxima fecha y el estado de @p tarea en la fecha @p hoy. */
    AlertaMantenimiento(const Electrodomestico& equipo, const TareaMantenimiento& tarea, const Fecha& hoy);

    /** @brief Nombre de la tarea y días de atraso o días que faltan. */
    [[nodiscard]] std::string getMensaje() const override;
    [[nodiscard]] EstadoTarea getNivel() const override { return nivel; }
    [[nodiscard]] const TareaMantenimiento& getTarea() const { return *tarea; }

private:
    const TareaMantenimiento* tarea;
    EstadoTarea nivel;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ALERTA_MANTENIMIENTO_H
