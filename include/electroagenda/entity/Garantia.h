/**
 * @file Garantia.h
 * @brief Entidad Garantia: cobertura del fabricante de un electrodoméstico.
 */
#ifndef ELECTROAGENDA_ENTITY_GARANTIA_H
#define ELECTROAGENDA_ENTITY_GARANTIA_H

#include "electroagenda/entity/Fecha.h"

namespace electroagenda {

/** @brief <<entity>> Garantía de un electrodoméstico (parte de su composición). */
class Garantia final {
public:
    /** @brief Días de anticipación con los que se avisa el vencimiento. */
    static constexpr int DIAS_AVISO = 30;

    /** @param fechaVencimiento Último día cubierto por la garantía. */
    explicit Garantia(const Fecha& fechaVencimiento);

    /** @brief La garantía cubre el equipo en la fecha @p hoy. */
    [[nodiscard]] bool estaVigente(const Fecha& hoy) const;

    /** @brief Días que faltan para el vencimiento (negativo si ya venció). */
    [[nodiscard]] int diasRestantes(const Fecha& hoy) const;

    /** @brief La garantía vence dentro de los próximos DIAS_AVISO días. */
    [[nodiscard]] bool requiereAviso(const Fecha& hoy) const;

    [[nodiscard]] const Fecha& getFechaVencimiento() const { return fechaVencimiento; }

private:
    Fecha fechaVencimiento;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_GARANTIA_H
