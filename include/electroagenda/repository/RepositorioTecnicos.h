/**
 * @file RepositorioTecnicos.h
 * @brief Implementación en archivo de texto de IRepositorioTecnicos.
 */
#ifndef ELECTROAGENDA_REPOSITORY_REPOSITORIO_TECNICOS_H
#define ELECTROAGENDA_REPOSITORY_REPOSITORIO_TECNICOS_H

#include <filesystem>
#include <map>
#include <memory>
#include <vector>

#include "electroagenda/repository/ArchivoDeTexto.h"
#include "electroagenda/repository/IRepositorioTecnicos.h"

namespace electroagenda {

/**
 * @brief <<repository>> Guarda los técnicos en tecnicos.txt.
 *
 * Formato de cada línea: id|nombre|telefono
 */
class RepositorioTecnicos final : public IRepositorioTecnicos {
public:
    /** @brief Abre el archivo y carga los técnicos existentes. */
    explicit RepositorioTecnicos(const std::filesystem::path& rutaArchivo);

    void guardar(const std::shared_ptr<Tecnico>& tecnico) override;
    [[nodiscard]] std::shared_ptr<Tecnico> buscarPorId(int id) const override;
    [[nodiscard]] std::vector<std::shared_ptr<Tecnico>> listarTodos() const override;
    [[nodiscard]] int siguienteId() const override;

    /** @brief Líneas dañadas ignoradas durante la última carga. */
    [[nodiscard]] int getLineasDescartadas() const { return lineasDescartadas; }

private:
    ArchivoDeTexto archivo;
    std::map<int, std::shared_ptr<Tecnico>> tecnicos;
    int lineasDescartadas = 0;

    void cargar();
    void persistir() const;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_REPOSITORIO_TECNICOS_H
