/**
 * @file AlertaGarantia.h
 * @brief Alerta originada por una garantía que vence en 30 días o menos.
 */
#ifndef ELECTROAGENDA_ENTITY_ALERTA_GARANTIA_H
#define ELECTROAGENDA_ENTITY_ALERTA_GARANTIA_H

#include <string>

#include "electroagenda/entity/Alerta.h"
#include "electroagenda/entity/Garantia.h"

namespace electroagenda {

/** @brief <<entity>> Aviso de garantía próxima a vencer. */
class AlertaGarantia final : public Alerta {
public:
    /** @brief Crea el aviso con los días que faltan para que venza @p garantia. */
    AlertaGarantia(const Electrodomestico& equipo, const Garantia& garantia, const Fecha& hoy);

    /** @brief "La garantia vence en N dia(s)". */
    [[nodiscard]] std::string getMensaje() const override;
    [[nodiscard]] EstadoTarea getNivel() const override { return EstadoTarea::PROXIMA; }
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ALERTA_GARANTIA_H
