/**
 * @file PlantillaTarea.h
 * @brief Entidad PlantillaTarea: tarea sugerida para un tipo de electrodoméstico.
 */
#ifndef ELECTROAGENDA_ENTITY_PLANTILLA_TAREA_H
#define ELECTROAGENDA_ENTITY_PLANTILLA_TAREA_H

#include <string>

namespace electroagenda {

/** @brief <<entity>> Tarea de mantenimiento sugerida con su frecuencia recomendada. */
class PlantillaTarea final {
public:
    /** @throws ErrorDeNegocio si el nombre está vacío o la frecuencia no es positiva. */
    PlantillaTarea(std::string tipoEquipo, std::string nombre, int frecuenciaDias);

    [[nodiscard]] const std::string& getTipoEquipo() const { return tipoEquipo; }
    [[nodiscard]] const std::string& getNombre() const { return nombre; }
    [[nodiscard]] int getFrecuenciaDias() const { return frecuenciaDias; }

private:
    std::string tipoEquipo;
    std::string nombre;
    int frecuenciaDias;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_PLANTILLA_TAREA_H
