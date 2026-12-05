/**
 * @file IRepositorioTecnicos.h
 * @brief Interfaz de persistencia de los técnicos de servicio.
 */
#ifndef ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_TECNICOS_H
#define ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_TECNICOS_H

#include <memory>
#include <vector>

#include "electroagenda/entity/Tecnico.h"

namespace electroagenda {

/**
 * @brief <<interface>> Contrato de persistencia de técnicos.
 *
 * Cada técnico existe una sola vez en memoria y se comparte (std::shared_ptr) entre
 * los servicios que lo agregan.
 */
class IRepositorioTecnicos {
public:
    virtual ~IRepositorioTecnicos() = default;
    IRepositorioTecnicos(const IRepositorioTecnicos&) = delete;
    IRepositorioTecnicos& operator=(const IRepositorioTecnicos&) = delete;
    IRepositorioTecnicos(IRepositorioTecnicos&&) = delete;
    IRepositorioTecnicos& operator=(IRepositorioTecnicos&&) = delete;

    /** @brief Inserta o reemplaza el técnico y lo persiste de inmediato. */
    virtual void guardar(const std::shared_ptr<Tecnico>& tecnico) = 0;
    /** @return El técnico o nullptr si no existe. */
    [[nodiscard]] virtual std::shared_ptr<Tecnico> buscarPorId(int id) const = 0;
    /** @return Todos los técnicos, en orden de código. */
    [[nodiscard]] virtual std::vector<std::shared_ptr<Tecnico>> listarTodos() const = 0;
    /** @return Código disponible para un técnico nuevo. */
    [[nodiscard]] virtual int siguienteId() const = 0;

protected:
    IRepositorioTecnicos() = default;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_TECNICOS_H
