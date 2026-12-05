/**
 * @file Alerta.h
 * @brief Clase abstracta Alerta: aviso que el panel muestra al propietario.
 */
#ifndef ELECTROAGENDA_ENTITY_ALERTA_H
#define ELECTROAGENDA_ENTITY_ALERTA_H

#include <string>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/EstadoTarea.h"
#include "electroagenda/entity/Fecha.h"

namespace electroagenda {

/**
 * @brief <<abstract>> <<entity>> Aviso de vencimiento asociado a un electrodoméstico.
 *
 * Se asocia (sin poseerlo) al equipo que la origina. Las subclases definen el mensaje
 * y el nivel de urgencia (polimorfismo). Es una clase base polimórfica, por lo que
 * no se puede copiar (C++ Core Guidelines C.67).
 */
class Alerta {
public:
    virtual ~Alerta() = default;
    Alerta(const Alerta&) = delete;
    Alerta& operator=(const Alerta&) = delete;
    Alerta(Alerta&&) = delete;
    Alerta& operator=(Alerta&&) = delete;

    /** @brief Mensaje legible para el propietario. */
    [[nodiscard]] virtual std::string getMensaje() const = 0;

    /** @brief Nivel de urgencia de la alerta (VENCIDA o PROXIMA). */
    [[nodiscard]] virtual EstadoTarea getNivel() const = 0;

    [[nodiscard]] const Electrodomestico& getEquipo() const { return *equipo; }
    [[nodiscard]] const Fecha& getFechaObjetivo() const { return fechaObjetivo; }
    [[nodiscard]] int getDiasRestantes() const { return diasRestantes; }

protected:
    /** @brief Solo las subclases crean alertas; calcula los días restantes hasta @p fechaObjetivo. */
    Alerta(const Electrodomestico& equipo, const Fecha& fechaObjetivo, const Fecha& hoy);

    const Electrodomestico* equipo;
    Fecha fechaObjetivo;
    int diasRestantes;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ALERTA_H
