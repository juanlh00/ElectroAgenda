/**
 * @file IRepositorioPropietarios.h
 * @brief Interfaz de persistencia de las cuentas de propietario.
 */
#ifndef ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_PROPIETARIOS_H
#define ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_PROPIETARIOS_H

#include <optional>
#include <string>

#include "electroagenda/entity/Propietario.h"

namespace electroagenda {

/**
 * @brief <<interface>> Contrato de persistencia de propietarios.
 *
 * La capa control depende de esta abstracción y no de un archivo concreto
 * (principio de inversión de dependencias, SOLID).
 */
class IRepositorioPropietarios {
public:
    virtual ~IRepositorioPropietarios() = default;
    IRepositorioPropietarios(const IRepositorioPropietarios&) = delete;
    IRepositorioPropietarios& operator=(const IRepositorioPropietarios&) = delete;
    IRepositorioPropietarios(IRepositorioPropietarios&&) = delete;
    IRepositorioPropietarios& operator=(IRepositorioPropietarios&&) = delete;

    /** @brief Inserta o reemplaza la cuenta y la persiste de inmediato. */
    virtual void guardar(const Propietario& propietario) = 0;
    [[nodiscard]] virtual std::optional<Propietario> buscarPorUsuario(const std::string& usuario) const = 0;
    [[nodiscard]] virtual bool existeAlguno() const = 0;
    [[nodiscard]] virtual int siguienteId() const = 0;

protected:
    IRepositorioPropietarios() = default;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_PROPIETARIOS_H
