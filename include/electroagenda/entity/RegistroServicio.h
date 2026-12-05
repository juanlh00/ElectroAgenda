/**
 * @file RegistroServicio.h
 * @brief Entidad RegistroServicio: servicio técnico realizado a un electrodoméstico.
 */
#ifndef ELECTROAGENDA_ENTITY_REGISTRO_SERVICIO_H
#define ELECTROAGENDA_ENTITY_REGISTRO_SERVICIO_H

#include <memory>
#include <string>

#include "electroagenda/entity/Fecha.h"
#include "electroagenda/entity/Tecnico.h"
#include "electroagenda/entity/TipoServicio.h"

namespace electroagenda {

/**
 * @brief <<entity>> Servicio preventivo o correctivo realizado a un equipo.
 *
 * Agrega al Tecnico mediante std::shared_ptr: el técnico se comparte entre servicios.
 */
class RegistroServicio final {
public:
    /** @brief Valor de idTarea cuando el servicio no cumple ninguna tarea del plan. */
    static constexpr int SIN_TAREA = 0;

    /** @brief Costo máximo aceptado para un servicio, en pesos (HU-08). */
    static constexpr double COSTO_MAXIMO = 100000000.0;

    /**
     * @throws ErrorDeNegocio si la descripción está vacía, el costo no es un número finito, es
     *         negativo o supera COSTO_MAXIMO, o un servicio correctivo intenta cumplir una tarea
     *         del plan preventivo.
     */
    RegistroServicio(int id, const Fecha& fecha, TipoServicio tipo, std::string descripcion, double costo, int idTarea,
                     std::shared_ptr<Tecnico> tecnico);

    [[nodiscard]] bool esPreventivo() const { return tipo == TipoServicio::PREVENTIVO; }
    [[nodiscard]] bool cumpleTarea() const { return idTarea != SIN_TAREA; }

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] const Fecha& getFecha() const { return fecha; }
    [[nodiscard]] TipoServicio getTipo() const { return tipo; }
    [[nodiscard]] const std::string& getDescripcion() const { return descripcion; }
    [[nodiscard]] double getCosto() const { return costo; }
    [[nodiscard]] int getIdTarea() const { return idTarea; }
    [[nodiscard]] const std::shared_ptr<Tecnico>& getTecnico() const { return tecnico; }

private:
    int id;
    Fecha fecha;
    TipoServicio tipo;
    std::string descripcion;
    double costo;
    int idTarea;
    std::shared_ptr<Tecnico> tecnico;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_REGISTRO_SERVICIO_H
