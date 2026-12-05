/**
 * @file IRepositorioElectrodomesticos.h
 * @brief Interfaz de persistencia del agregado Electrodomestico.
 */
#ifndef ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_ELECTRODOMESTICOS_H
#define ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_ELECTRODOMESTICOS_H

#include <optional>
#include <vector>

#include "electroagenda/entity/Electrodomestico.h"

namespace electroagenda {

/**
 * @brief <<interface>> Contrato de persistencia de electrodomésticos.
 *
 * Cada equipo se guarda junto con su garantía, sus tareas y sus servicios.
 */
class IRepositorioElectrodomesticos {
public:
    virtual ~IRepositorioElectrodomesticos() = default;
    IRepositorioElectrodomesticos(const IRepositorioElectrodomesticos&) = delete;
    IRepositorioElectrodomesticos& operator=(const IRepositorioElectrodomesticos&) = delete;
    IRepositorioElectrodomesticos(IRepositorioElectrodomesticos&&) = delete;
    IRepositorioElectrodomesticos& operator=(IRepositorioElectrodomesticos&&) = delete;

    /** @brief Inserta o reemplaza el equipo completo y lo persiste de inmediato. */
    virtual void guardar(const Electrodomestico& equipo) = 0;
    /** @return Una copia del equipo o std::nullopt si no existe. */
    [[nodiscard]] virtual std::optional<Electrodomestico> buscarPorId(int id) const = 0;
    /** @return Copias de todos los equipos, incluidos los dados de baja, en orden de código. */
    [[nodiscard]] virtual std::vector<Electrodomestico> listarTodos() const = 0;
    /** @return Código disponible para un equipo nuevo. */
    [[nodiscard]] virtual int siguienteId() const = 0;

protected:
    IRepositorioElectrodomesticos() = default;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_ELECTRODOMESTICOS_H
