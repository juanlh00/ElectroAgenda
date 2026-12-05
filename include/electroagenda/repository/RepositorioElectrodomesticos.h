/**
 * @file RepositorioElectrodomesticos.h
 * @brief Implementación en archivo de texto de IRepositorioElectrodomesticos.
 */
#ifndef ELECTROAGENDA_REPOSITORY_REPOSITORIO_ELECTRODOMESTICOS_H
#define ELECTROAGENDA_REPOSITORY_REPOSITORIO_ELECTRODOMESTICOS_H

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "electroagenda/repository/ArchivoDeTexto.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"
#include "electroagenda/repository/IRepositorioTecnicos.h"

namespace electroagenda {

/**
 * @brief <<repository>> Guarda cada agregado Electrodomestico en electrodomesticos.txt.
 *
 * Tipos de registro:
 * - E|id|tipo|marca|modelo|serie|ubicacion|fechaCompra|estado|vencimientoGarantia
 * - T|idEquipo|idTarea|nombre|frecuenciaDias|fechaUltimo
 * - S|idEquipo|idServicio|fecha|tipo|descripcion|costo|idTarea|idTecnico
 */
class RepositorioElectrodomesticos final : public IRepositorioElectrodomesticos {
public:
    /**
     * @brief Abre el archivo y carga los equipos con sus tareas y servicios.
     * @param rutaArchivo         Ruta de electrodomesticos.txt.
     * @param repositorioTecnicos Se usa para enlazar cada servicio con su técnico compartido.
     */
    RepositorioElectrodomesticos(const std::filesystem::path& rutaArchivo,
                                 const IRepositorioTecnicos& repositorioTecnicos);

    void guardar(const Electrodomestico& equipo) override;
    [[nodiscard]] std::optional<Electrodomestico> buscarPorId(int id) const override;
    [[nodiscard]] std::vector<Electrodomestico> listarTodos() const override;
    [[nodiscard]] int siguienteId() const override;

    /** @brief Líneas dañadas ignoradas durante la última carga. */
    [[nodiscard]] int getLineasDescartadas() const { return lineasDescartadas; }

private:
    ArchivoDeTexto archivo;
    const IRepositorioTecnicos& repositorioTecnicos;
    std::map<int, Electrodomestico> equipos;
    int lineasDescartadas = 0;

    void cargar();
    void cargarEquipo(const std::vector<std::string>& campos);
    void cargarTarea(const std::vector<std::string>& campos);
    void cargarServicio(const std::vector<std::string>& campos);
    void persistir() const;
    [[nodiscard]] Electrodomestico& equipoExistente(const std::string& idTexto);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_REPOSITORIO_ELECTRODOMESTICOS_H
