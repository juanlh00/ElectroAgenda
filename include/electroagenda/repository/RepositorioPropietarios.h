/**
 * @file RepositorioPropietarios.h
 * @brief Implementación en archivo de texto de IRepositorioPropietarios.
 */
#ifndef ELECTROAGENDA_REPOSITORY_REPOSITORIO_PROPIETARIOS_H
#define ELECTROAGENDA_REPOSITORY_REPOSITORIO_PROPIETARIOS_H

#include <filesystem>
#include <map>
#include <optional>
#include <string>

#include "electroagenda/repository/ArchivoDeTexto.h"
#include "electroagenda/repository/IRepositorioPropietarios.h"

namespace electroagenda {

/**
 * @brief <<repository>> Guarda las cuentas en propietarios.txt.
 *
 * Formato de cada línea: id|nombre|usuario|sal|hashContrasena
 */
class RepositorioPropietarios final : public IRepositorioPropietarios {
public:
    /** @brief Abre el archivo y carga las cuentas existentes. */
    explicit RepositorioPropietarios(const std::filesystem::path& rutaArchivo);

    void guardar(const Propietario& propietario) override;
    [[nodiscard]] std::optional<Propietario> buscarPorUsuario(const std::string& usuario) const override;
    [[nodiscard]] bool existeAlguno() const override;
    [[nodiscard]] int siguienteId() const override;

    /** @brief Líneas dañadas ignoradas durante la última carga. */
    [[nodiscard]] int getLineasDescartadas() const { return lineasDescartadas; }

private:
    ArchivoDeTexto archivo;
    std::map<std::string, Propietario> propietarios;  // Clave: usuario.
    int lineasDescartadas = 0;

    void cargar();
    void persistir() const;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_REPOSITORIO_PROPIETARIOS_H
