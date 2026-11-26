/**
 * @file Tecnico.h
 * @brief Entidad Tecnico: persona o empresa que presta servicios técnicos.
 */
#ifndef ELECTROAGENDA_ENTITY_TECNICO_H
#define ELECTROAGENDA_ENTITY_TECNICO_H

#include <string>

namespace electroagenda {

/**
 * @brief <<entity>> Técnico o empresa de servicio.
 *
 * Tiene ciclo de vida propio: los servicios lo agregan (std::shared_ptr) sin poseerlo.
 */
class Tecnico final {
public:
    /** @throws ErrorDeNegocio si el nombre está vacío. */
    Tecnico(int id, std::string nombre, std::string telefono);

    /** @brief Nombre y, si existe, teléfono entre paréntesis. */
    [[nodiscard]] std::string describir() const;

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] const std::string& getNombre() const { return nombre; }
    [[nodiscard]] const std::string& getTelefono() const { return telefono; }

private:
    int id;
    std::string nombre;
    std::string telefono;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_TECNICO_H
