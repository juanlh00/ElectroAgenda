/**
 * @file TareaMantenimiento.h
 * @brief Entidad TareaMantenimiento: tarea periódica del plan preventivo de un equipo.
 */
#ifndef ELECTROAGENDA_ENTITY_TAREA_MANTENIMIENTO_H
#define ELECTROAGENDA_ENTITY_TAREA_MANTENIMIENTO_H

#include <optional>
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
    /** @brief Máximo de días que se puede posponer la alerta de una tarea (RF-13). */
    static constexpr int DIAS_MAXIMOS_POSPOSICION = 30;

    /** @throws ErrorDeNegocio si el nombre está vacío o la frecuencia está fuera de 1..3650 días. */
    TareaMantenimiento(int id, std::string nombre, int frecuenciaDias, const Fecha& fechaUltimo);

    /** @brief Fecha del próximo mantenimiento (atributo derivado /proximaFecha). */
    [[nodiscard]] Fecha calcularProximaFecha() const;

    /** @brief Días que faltan para la próxima fecha (negativo si está vencida). */
    [[nodiscard]] int diasParaVencer(const Fecha& hoy) const;

    /** @brief VENCIDA si ya pasó, PROXIMA si faltan DIAS_ANTICIPACION días o menos, AL_DIA en otro caso. */
    [[nodiscard]] EstadoTarea obtenerEstado(const Fecha& hoy) const;

    /**
     * @brief Registra que la tarea se cumplió en @p fecha (actualiza el plan y elimina la posposición).
     * @throws ErrorDeNegocio si @p fecha es anterior al último mantenimiento.
     */
    void registrarCumplimiento(const Fecha& fecha);

    /**
     * @brief Oculta la alerta de la tarea durante @p dias días contados desde @p hoy (RF-13).
     *
     * La próxima fecha no cambia: al terminar la posposición la tarea vuelve al panel con su
     * estado real.
     * @throws ErrorDeNegocio si @p dias está fuera de 1..DIAS_MAXIMOS_POSPOSICION o la tarea está AL_DIA.
     */
    void posponer(int dias, const Fecha& hoy);

    /** @brief true si la alerta sigue pospuesta en @p hoy (hoy es anterior a la fecha límite). */
    [[nodiscard]] bool estaPospuesta(const Fecha& hoy) const;

    /** @brief Restaura una posposición guardada; solo lo usa la capa repository al cargar. */
    void restaurarPosposicion(const Fecha& hasta) { pospuestaHasta = hasta; }

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] const std::string& getNombre() const { return nombre; }
    [[nodiscard]] int getFrecuenciaDias() const { return frecuenciaDias; }
    [[nodiscard]] const Fecha& getFechaUltimo() const { return fechaUltimo; }
    [[nodiscard]] const std::optional<Fecha>& getPospuestaHasta() const { return pospuestaHasta; }

private:
    int id;
    std::string nombre;
    int frecuenciaDias;
    Fecha fechaUltimo;
    std::optional<Fecha> pospuestaHasta;  ///< Día en que la alerta vuelve a mostrarse.
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_TAREA_MANTENIMIENTO_H
