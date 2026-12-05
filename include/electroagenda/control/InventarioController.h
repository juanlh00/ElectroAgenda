/**
 * @file InventarioController.h
 * @brief Casos de uso CU-02 (registrar) y CU-07 (dar de baja) del inventario.
 */
#ifndef ELECTROAGENDA_CONTROL_INVENTARIO_CONTROLLER_H
#define ELECTROAGENDA_CONTROL_INVENTARIO_CONTROLLER_H

#include <optional>
#include <string>
#include <vector>

#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/repository/CatalogoPlantillas.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"

namespace electroagenda {

/** @brief <<control>> Registra, lista, consulta y da de baja electrodomésticos. */
class InventarioController final {
public:
    /**
     * @param repositorio Persistencia de los equipos.
     * @param catalogo    Fuente de los tipos de electrodoméstico sugeridos.
     */
    InventarioController(IRepositorioElectrodomesticos& repositorio, const CatalogoPlantillas& catalogo);

    InventarioController(const InventarioController&) = delete;
    InventarioController& operator=(const InventarioController&) = delete;
    InventarioController(InventarioController&&) = delete;
    InventarioController& operator=(InventarioController&&) = delete;
    ~InventarioController() = default;

    /** @brief Tipos de electrodoméstico que tienen tareas sugeridas en el catálogo. */
    [[nodiscard]] std::vector<std::string> listarTiposSugeridos() const;

    /**
     * @brief Registra un equipo nuevo (RF-03).
     * @return Código asignado al equipo.
     * @throws ErrorDeNegocio si la compra es posterior a hoy, el número de serie ya existe en un
     *         equipo activo o los datos no cumplen las reglas de Electrodomestico.
     */
    int registrarElectrodomestico(const std::string& tipo, const std::string& marca, const std::string& modelo,
                                  const std::string& numeroSerie, const std::string& ubicacion,
                                  const Fecha& fechaCompra, const std::optional<Fecha>& vencimientoGarantia);

    /** @brief Equipos activos del inventario (RF-04). */
    [[nodiscard]] std::vector<Electrodomestico> listarActivos() const;

    /** @brief Todos los equipos, incluidos los dados de baja, cuyo historial se conserva (RF-05, RF-12). */
    [[nodiscard]] std::vector<Electrodomestico> listarTodos() const;

    /** @throws ErrorDeNegocio si el código no existe. */
    [[nodiscard]] Electrodomestico obtenerEquipo(int idEquipo) const;

    /** @throws ErrorDeNegocio si el código no existe o el equipo ya está dado de baja. */
    void darDeBaja(int idEquipo);

private:
    IRepositorioElectrodomesticos& repositorio;
    const CatalogoPlantillas& catalogo;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_INVENTARIO_CONTROLLER_H
