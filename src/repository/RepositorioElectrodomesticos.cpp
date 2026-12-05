/**
 * @file RepositorioElectrodomesticos.cpp
 * @brief Implementación de RepositorioElectrodomesticos.
 */
#include "electroagenda/repository/RepositorioElectrodomesticos.h"

#include <cstdio>
#include <exception>
#include <optional>
#include <stdexcept>

#include "electroagenda/repository/ErrorDePersistencia.h"

namespace electroagenda {

namespace {

constexpr char kRegistroEquipo[] = "E";
constexpr char kRegistroTarea[] = "T";
constexpr char kRegistroServicio[] = "S";
constexpr char kSinGarantia[] = "-";
constexpr std::size_t kCamposEquipo = 10;
constexpr std::size_t kCamposTareaSprint1 = 6;  // Formato anterior, sin posposición.
constexpr std::size_t kCamposTarea = 7;
constexpr char kSinPosposicion[] = "-";
constexpr std::size_t kCamposServicio = 9;

std::string formatearCosto(double costo) {
    char buffer[32];
    std::snprintf(buffer, sizeof(buffer), "%.2f", costo);
    return std::string(buffer);
}

TipoServicio tipoServicioDesdeTexto(const std::string& texto) {
    if (texto == aTexto(TipoServicio::PREVENTIVO)) {
        return TipoServicio::PREVENTIVO;
    }
    if (texto == aTexto(TipoServicio::CORRECTIVO)) {
        return TipoServicio::CORRECTIVO;
    }
    throw std::invalid_argument("tipo de servicio desconocido");
}

void exigirCampos(const std::vector<std::string>& campos, std::size_t cantidad) {
    if (campos.size() != cantidad) {
        throw std::invalid_argument("cantidad de campos");
    }
}

}  // namespace

RepositorioElectrodomesticos::RepositorioElectrodomesticos(const std::filesystem::path& rutaArchivo,
                                                           const IRepositorioTecnicos& repositorioTecnicos)
    : archivo(rutaArchivo), repositorioTecnicos(repositorioTecnicos) {
    cargar();
}

void RepositorioElectrodomesticos::cargar() {
    equipos.clear();
    lineasDescartadas = 0;
    const auto lineas = archivo.leerLineas();

    // Primera pasada: equipos (E). Segunda pasada: sus tareas (T) y servicios (S).
    for (const auto& linea : lineas) {
        const auto campos = ArchivoDeTexto::separarCampos(linea);
        if (campos.empty() || campos[0] != kRegistroEquipo) {
            continue;
        }
        try {
            cargarEquipo(campos);
        } catch (const std::exception&) {
            ++lineasDescartadas;  // Una línea dañada no impide cargar las demás (RNF-03).
        }
    }
    for (const auto& linea : lineas) {
        const auto campos = ArchivoDeTexto::separarCampos(linea);
        if (!campos.empty() && campos[0] == kRegistroEquipo) {
            continue;
        }
        try {
            if (!campos.empty() && campos[0] == kRegistroTarea) {
                cargarTarea(campos);
            } else if (!campos.empty() && campos[0] == kRegistroServicio) {
                cargarServicio(campos);
            } else {
                throw std::invalid_argument("tipo de registro desconocido");
            }
        } catch (const std::exception&) {
            ++lineasDescartadas;
        }
    }
}

void RepositorioElectrodomesticos::cargarEquipo(const std::vector<std::string>& campos) {
    exigirCampos(campos, kCamposEquipo);
    std::optional<Fecha> vencimientoGarantia;
    if (campos[9] != kSinGarantia) {
        vencimientoGarantia = Fecha::desdeTexto(campos[9]);
    }
    Electrodomestico equipo(std::stoi(campos[1]), campos[2], campos[3], campos[4], campos[5], campos[6],
                            Fecha::desdeTexto(campos[7]), vencimientoGarantia);
    if (campos[8] == aTexto(EstadoEquipo::DADO_DE_BAJA)) {
        equipo.restaurarEstado(EstadoEquipo::DADO_DE_BAJA);
    }
    equipos.insert_or_assign(equipo.getId(), equipo);
}

void RepositorioElectrodomesticos::cargarTarea(const std::vector<std::string>& campos) {
    if (campos.size() != kCamposTareaSprint1) {
        exigirCampos(campos, kCamposTarea);
    }
    Electrodomestico& equipo = equipoExistente(campos[1]);
    TareaMantenimiento tarea(std::stoi(campos[2]), campos[3], std::stoi(campos[4]), Fecha::desdeTexto(campos[5]));
    if (campos.size() == kCamposTarea && campos[6] != kSinPosposicion) {
        tarea.restaurarPosposicion(Fecha::desdeTexto(campos[6]));
    }
    equipo.restaurarTarea(tarea);
}

void RepositorioElectrodomesticos::cargarServicio(const std::vector<std::string>& campos) {
    exigirCampos(campos, kCamposServicio);
    Electrodomestico& equipo = equipoExistente(campos[1]);
    equipo.restaurarServicio(RegistroServicio(
        std::stoi(campos[2]), Fecha::desdeTexto(campos[3]), tipoServicioDesdeTexto(campos[4]), campos[5],
        std::stod(campos[6]), std::stoi(campos[7]), repositorioTecnicos.buscarPorId(std::stoi(campos[8]))));
}

Electrodomestico& RepositorioElectrodomesticos::equipoExistente(const std::string& idTexto) {
    const auto encontrado = equipos.find(std::stoi(idTexto));
    if (encontrado == equipos.end()) {
        throw std::invalid_argument("registro de un equipo inexistente");
    }
    return encontrado->second;
}

void RepositorioElectrodomesticos::persistir() const {
    std::vector<std::string> lineas;
    for (const auto& [id, equipo] : equipos) {
        const std::string idEquipo = std::to_string(id);
        const auto& garantia = equipo.getGarantia();
        lineas.push_back(ArchivoDeTexto::unirCampos(
            {kRegistroEquipo, idEquipo, ArchivoDeTexto::limpiarCampo(equipo.getTipo()),
             ArchivoDeTexto::limpiarCampo(equipo.getMarca()), ArchivoDeTexto::limpiarCampo(equipo.getModelo()),
             ArchivoDeTexto::limpiarCampo(equipo.getNumeroSerie()), ArchivoDeTexto::limpiarCampo(equipo.getUbicacion()),
             equipo.getFechaCompra().aTexto(), aTexto(equipo.getEstado()),
             garantia ? garantia->getFechaVencimiento().aTexto() : kSinGarantia}));
        for (const auto& tarea : equipo.getTareas()) {
            lineas.push_back(ArchivoDeTexto::unirCampos(
                {kRegistroTarea, idEquipo, std::to_string(tarea.getId()),
                 ArchivoDeTexto::limpiarCampo(tarea.getNombre()), std::to_string(tarea.getFrecuenciaDias()),
                 tarea.getFechaUltimo().aTexto(),
                 tarea.getPospuestaHasta() ? tarea.getPospuestaHasta()->aTexto() : kSinPosposicion}));
        }
        for (const auto& servicio : equipo.getServicios()) {
            const int idTecnico = servicio.getTecnico() ? servicio.getTecnico()->getId() : 0;
            lineas.push_back(ArchivoDeTexto::unirCampos(
                {kRegistroServicio, idEquipo, std::to_string(servicio.getId()), servicio.getFecha().aTexto(),
                 aTexto(servicio.getTipo()), ArchivoDeTexto::limpiarCampo(servicio.getDescripcion()),
                 formatearCosto(servicio.getCosto()), std::to_string(servicio.getIdTarea()),
                 std::to_string(idTecnico)}));
        }
    }
    archivo.escribirAtomico(lineas);
}

void RepositorioElectrodomesticos::guardar(const Electrodomestico& equipo) {
    const std::optional<Electrodomestico> anterior = buscarPorId(equipo.getId());
    equipos.insert_or_assign(equipo.getId(), equipo);
    try {
        persistir();
    } catch (const ErrorDePersistencia&) {
        // El archivo no cambió (escritura atómica): la memoria vuelve al mismo estado.
        if (anterior.has_value()) {
            equipos.insert_or_assign(equipo.getId(), *anterior);
        } else {
            equipos.erase(equipo.getId());
        }
        throw;
    }
}

std::optional<Electrodomestico> RepositorioElectrodomesticos::buscarPorId(int id) const {
    const auto encontrado = equipos.find(id);
    if (encontrado == equipos.end()) {
        return std::nullopt;
    }
    return encontrado->second;
}

std::vector<Electrodomestico> RepositorioElectrodomesticos::listarTodos() const {
    std::vector<Electrodomestico> lista;
    lista.reserve(equipos.size());
    for (const auto& [id, equipo] : equipos) {
        lista.push_back(equipo);
    }
    return lista;
}

int RepositorioElectrodomesticos::siguienteId() const {
    return equipos.empty() ? 1 : equipos.rbegin()->first + 1;
}

}  // namespace electroagenda
