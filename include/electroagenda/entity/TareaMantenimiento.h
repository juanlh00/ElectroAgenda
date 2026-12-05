/**
 * @file TareaMantenimiento.h
 * @brief Entidad TareaMantenimiento: tarea periódica del plan preventivo de un equipo.
 */
#ifndef ELECTROAGENDA_ENTITY_TAREA_MANTENIMIENTO_H
#define ELECTROAGENDA_ENTITY_TAREA_MANTENIMIENTO_H

#include <string>

#include "electroagenda/entity/EstadoTarea.h"
#include "electroagenda/entity/Fecha.h"

namespace electroagenda {

/**
 * @brief <<entity>> Tarea periódica de mantenimiento preventivo.
 *
 * La próxima fecha es un atributo derivado: fechaUltimo + frecuenciaDias.
 */
class TareaMantenimiento final {
public:
    /** @brief Días antes del vencimiento en que la tarea pasa a estado PROXIMA. */
    static constexpr int DIAS_ANTICIPACION = 7;
    /** @brief Frecuencia máxima permitida, en días (10 años). */
    static constexpr int FRECUENCIA_MAXIMA = 3650;

    /** @throws ErrorDeNegocio si el nombre está vacío o la frecuencia está fuera de 1..3650 días. */
    TareaMantenimiento(int id, std::string nombre, int frecuenciaDias, const Fecha& fechaUltimo);

    /** @brief Fecha del próximo mantenimiento (atributo derivado /proximaFecha). */
    [[nodiscard]] Fecha calcularProximaFecha() const;

    /** @brief Días que faltan para la próxima fecha (negativo si está vencida). */
    [[nodiscard]] int diasParaVencer(const Fecha& hoy) const;

    /** @brief VENCIDA si ya pasó, PROXIMA si faltan DIAS_ANTICIPACION días o menos, AL_DIA en otro caso. */
    [[nodiscard]] EstadoTarea obtenerEstado(const Fecha& hoy) const;

    /**
     * @brief Registra que la tarea se cumplió en @p fecha (actualiza el plan).
     * @throws ErrorDeNegocio si @p fecha es anterior al último mantenimiento.
     */
    void registrarCumplimiento(const Fecha& fecha);

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] const std::string& getNombre() const { return nombre; }
    [[nodiscard]] int getFrecuenciaDias() const { return frecuenciaDias; }
    [[nodiscard]] const Fecha& getFechaUltimo() const { return fechaUltimo; }

private:
    int id;
    std::string nombre;
    int frecuenciaDias;
    Fecha fechaUltimo;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_TAREA_MANTENIMIENTO_H
