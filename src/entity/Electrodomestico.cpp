/**
 * @file Electrodomestico.cpp
 * @brief Implementación de la entidad Electrodomestico.
 */
#include "electroagenda/entity/Electrodomestico.h"

#include <algorithm>
#include <numeric>
#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

Electrodomestico::Electrodomestico(int id, std::string tipo, std::string marca, std::string modelo,
                                   std::string numeroSerie, std::string ubicacion, const Fecha& fechaCompra,
                                   const std::optional<Fecha>& vencimientoGarantia)
    : id(id),
      tipo(std::move(tipo)),
      marca(std::move(marca)),
      modelo(std::move(modelo)),
      numeroSerie(std::move(numeroSerie)),
      ubicacion(std::move(ubicacion)),
      fechaCompra(fechaCompra) {
    if (this->tipo.empty() || this->marca.empty()) {
        throw ErrorDeNegocio("El tipo y la marca del electrodomestico son obligatorios.");
    }
    if (vencimientoGarantia.has_value()) {
        if (*vencimientoGarantia < fechaCompra) {
            throw ErrorDeNegocio("La garantia no puede vencer antes de la fecha de compra.");
        }
        garantia.emplace(*vencimientoGarantia);
    }
}

const TareaMantenimiento& Electrodomestico::agregarTarea(const std::string& nombre, int frecuenciaDias,
                                                         const Fecha& fechaUltimo) {
    verificarActivo();
    if (fechaUltimo < fechaCompra) {
        throw ErrorDeNegocio("El ultimo mantenimiento no puede ser anterior a la fecha de compra (" +
                             fechaCompra.aTexto() + ").");
    }
    const bool nombreRepetido = std::any_of(tareas.begin(), tareas.end(), [&nombre](const TareaMantenimiento& tarea) {
        return tarea.getNombre() == nombre;
    });
    if (nombreRepetido) {
        throw ErrorDeNegocio("El equipo ya tiene una tarea llamada \"" + nombre + "\".");
    }
    tareas.emplace_back(siguienteIdTarea(), nombre, frecuenciaDias, fechaUltimo);
    return tareas.back();
}

const RegistroServicio& Electrodomestico::registrarServicio(const Fecha& fecha, TipoServicio tipo,
                                                            const std::string& descripcion, double costo, int idTarea,
                                                            const std::shared_ptr<Tecnico>& tecnico) {
    verificarActivo();
    if (fecha < fechaCompra) {
        throw ErrorDeNegocio("El servicio no puede ser anterior a la fecha de compra (" + fechaCompra.aTexto() + ").");
    }
    TareaMantenimiento* tarea = nullptr;
    if (idTarea != RegistroServicio::SIN_TAREA) {
        tarea = buscarTarea(idTarea);
        if (tarea == nullptr) {
            throw ErrorDeNegocio("La tarea " + std::to_string(idTarea) + " no pertenece a este equipo.");
        }
    }
    // Se construye y valida el servicio antes de modificar el plan (todo o nada).
    RegistroServicio nuevoServicio(siguienteIdServicio(), fecha, tipo, descripcion, costo, idTarea, tecnico);
    if (tarea != nullptr) {
        tarea->registrarCumplimiento(fecha);
    }
    servicios.push_back(std::move(nuevoServicio));
    return servicios.back();
}

void Electrodomestico::darDeBaja() {
    verificarActivo();
    estado = EstadoEquipo::DADO_DE_BAJA;
}

void Electrodomestico::restaurarTarea(const TareaMantenimiento& tarea) {
    tareas.push_back(tarea);
}

void Electrodomestico::restaurarServicio(const RegistroServicio& servicio) {
    servicios.push_back(servicio);
}

void Electrodomestico::restaurarEstado(EstadoEquipo nuevoEstado) {
    estado = nuevoEstado;
}

TareaMantenimiento* Electrodomestico::buscarTarea(int idTarea) {
    const auto encontrada = std::find_if(
        tareas.begin(), tareas.end(), [idTarea](const TareaMantenimiento& tarea) { return tarea.getId() == idTarea; });
    return encontrada == tareas.end() ? nullptr : &*encontrada;
}

const TareaMantenimiento* Electrodomestico::buscarTarea(int idTarea) const {
    const auto encontrada = std::find_if(
        tareas.begin(), tareas.end(), [idTarea](const TareaMantenimiento& tarea) { return tarea.getId() == idTarea; });
    return encontrada == tareas.end() ? nullptr : &*encontrada;
}

double Electrodomestico::calcularCostoTotal() const {
    return std::accumulate(servicios.begin(), servicios.end(), 0.0,
                           [](double total, const RegistroServicio& servicio) { return total + servicio.getCosto(); });
}

std::vector<RegistroServicio> Electrodomestico::serviciosEnOrdenCronologico() const {
    std::vector<RegistroServicio> ordenados = servicios;
    std::stable_sort(ordenados.begin(), ordenados.end(),
                     [](const RegistroServicio& a, const RegistroServicio& b) { return a.getFecha() < b.getFecha(); });
    return ordenados;
}

std::string Electrodomestico::descripcionCorta() const {
    std::string texto = "#" + std::to_string(id) + " " + tipo + " " + marca;
    if (!modelo.empty()) {
        texto += " " + modelo;
    }
    if (!ubicacion.empty()) {
        texto += " (" + ubicacion + ")";
    }
    return texto;
}

void Electrodomestico::verificarActivo() const {
    if (!estaActivo()) {
        throw ErrorDeNegocio("El electrodomestico esta dado de baja y no admite cambios.");
    }
}

int Electrodomestico::siguienteIdTarea() const {
    int maximo = 0;
    for (const auto& tarea : tareas) {
        maximo = std::max(maximo, tarea.getId());
    }
    return maximo + 1;
}

int Electrodomestico::siguienteIdServicio() const {
    int maximo = 0;
    for (const auto& servicio : servicios) {
        maximo = std::max(maximo, servicio.getId());
    }
    return maximo + 1;
}

}  // namespace electroagenda
