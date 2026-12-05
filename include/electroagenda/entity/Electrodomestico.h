/**
 * @file Electrodomestico.h
 * @brief Entidad Electrodomestico: raíz del agregado del dominio.
 */
#ifndef ELECTROAGENDA_ENTITY_ELECTRODOMESTICO_H
#define ELECTROAGENDA_ENTITY_ELECTRODOMESTICO_H

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "electroagenda/entity/EstadoEquipo.h"
#include "electroagenda/entity/Fecha.h"
#include "electroagenda/entity/Garantia.h"
#include "electroagenda/entity/RegistroServicio.h"
#include "electroagenda/entity/TareaMantenimiento.h"
#include "electroagenda/entity/Tecnico.h"

namespace electroagenda {

/**
 * @brief <<entity>> Electrodoméstico del hogar.
 *
 * Es la raíz del agregado: compone (posee y destruye) su garantía, sus tareas de
 * mantenimiento y sus servicios. Toda modificación de esas partes pasa por esta clase,
 * que garantiza las reglas de negocio.
 */
class Electrodomestico final {
public:
    /** @throws ErrorDeNegocio si faltan tipo o marca, o si la garantía vence antes de la compra. */
    Electrodomestico(int id, std::string tipo, std::string marca, std::string modelo, std::string numeroSerie,
                     std::string ubicacion, const Fecha& fechaCompra, const std::optional<Fecha>& vencimientoGarantia);

    /**
     * @brief Agrega una tarea al plan de mantenimiento.
     * @return La tarea creada, con su próxima fecha calculable.
     * @throws ErrorDeNegocio si el equipo está dado de baja, la fecha es anterior a la compra
     *         o ya existe una tarea con el mismo nombre.
     */
    const TareaMantenimiento& agregarTarea(const std::string& nombre, int frecuenciaDias, const Fecha& fechaUltimo);

    /**
     * @brief Registra un servicio y, si cumple una tarea, actualiza el plan (<<include>> Actualizar plan).
     *
     * La operación es atómica: si alguna regla falla no se modifica el equipo.
     * @param idTarea Tarea que cumple el servicio o RegistroServicio::SIN_TAREA.
     * @return El servicio registrado.
     * @throws ErrorDeNegocio si el equipo está dado de baja, la fecha es anterior a la compra o al
     *         último mantenimiento de la tarea, o la tarea no pertenece al equipo.
     */
    const RegistroServicio& registrarServicio(const Fecha& fecha, TipoServicio tipo, const std::string& descripcion,
                                              double costo, int idTarea, const std::shared_ptr<Tecnico>& tecnico);

    /** @brief Cambia el estado a DADO_DE_BAJA conservando el historial. */
    void darDeBaja();

    /// @name Reconstrucción desde la capa repository (no aplica reglas de actualización)
    /// @{
    /** @brief Agrega una tarea leída del archivo de datos. */
    void restaurarTarea(const TareaMantenimiento& tarea);
    /** @brief Agrega un servicio leído del archivo de datos. */
    void restaurarServicio(const RegistroServicio& servicio);
    /** @brief Asigna el estado leído del archivo de datos. */
    void restaurarEstado(EstadoEquipo nuevoEstado);
    /// @}

    /** @brief Tarea con el código @p idTarea, o nullptr si no pertenece al equipo. */
    [[nodiscard]] TareaMantenimiento* buscarTarea(int idTarea);
    /** @copydoc buscarTarea(int) */
    [[nodiscard]] const TareaMantenimiento* buscarTarea(int idTarea) const;

    /** @brief Suma de los costos de todos los servicios (atributo derivado /costoTotal). */
    [[nodiscard]] double calcularCostoTotal() const;

    /** @brief Copia de los servicios ordenada por fecha; los del mismo día conservan su orden de registro. */
    [[nodiscard]] std::vector<RegistroServicio> serviciosEnOrdenCronologico() const;
    [[nodiscard]] bool estaActivo() const { return estado == EstadoEquipo::ACTIVO; }

    /** @brief Texto corto para listas: "#id tipo marca modelo (ubicación)". */
    [[nodiscard]] std::string descripcionCorta() const;

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] const std::string& getTipo() const { return tipo; }
    [[nodiscard]] const std::string& getMarca() const { return marca; }
    [[nodiscard]] const std::string& getModelo() const { return modelo; }
    [[nodiscard]] const std::string& getNumeroSerie() const { return numeroSerie; }
    [[nodiscard]] const std::string& getUbicacion() const { return ubicacion; }
    [[nodiscard]] const Fecha& getFechaCompra() const { return fechaCompra; }
    [[nodiscard]] EstadoEquipo getEstado() const { return estado; }
    [[nodiscard]] const std::optional<Garantia>& getGarantia() const { return garantia; }
    [[nodiscard]] const std::vector<TareaMantenimiento>& getTareas() const { return tareas; }
    [[nodiscard]] const std::vector<RegistroServicio>& getServicios() const { return servicios; }

private:
    int id;
    std::string tipo;
    std::string marca;
    std::string modelo;
    std::string numeroSerie;
    std::string ubicacion;
    Fecha fechaCompra;
    EstadoEquipo estado = EstadoEquipo::ACTIVO;
    std::optional<Garantia> garantia;
    std::vector<TareaMantenimiento> tareas;
    std::vector<RegistroServicio> servicios;

    void verificarActivo() const;
    [[nodiscard]] int siguienteIdTarea() const;
    [[nodiscard]] int siguienteIdServicio() const;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_ELECTRODOMESTICO_H
