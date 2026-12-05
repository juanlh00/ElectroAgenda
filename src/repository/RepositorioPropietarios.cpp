/**
 * @file RepositorioPropietarios.cpp
 * @brief Implementación de RepositorioPropietarios.
 */
#include "electroagenda/repository/RepositorioPropietarios.h"

#include <algorithm>
#include <exception>
#include <optional>
#include <stdexcept>
#include <vector>

#include "electroagenda/repository/ErrorDePersistencia.h"

namespace electroagenda {

namespace {

constexpr std::size_t kCamposPorLinea = 5;

}  // namespace

RepositorioPropietarios::RepositorioPropietarios(const std::filesystem::path& rutaArchivo) : archivo(rutaArchivo) {
    cargar();
}

void RepositorioPropietarios::cargar() {
    propietarios.clear();
    lineasDescartadas = 0;
    for (const auto& linea : archivo.leerLineas()) {
        const auto campos = ArchivoDeTexto::separarCampos(linea);
        try {
            if (campos.size() != kCamposPorLinea) {
                throw std::invalid_argument("cantidad de campos");
            }
            Propietario propietario(std::stoi(campos[0]), campos[1], campos[2], campos[3], campos[4]);
            propietarios.emplace(propietario.getUsuario(), propietario);
        } catch (const std::exception&) {
            ++lineasDescartadas;  // Una línea dañada no impide cargar las demás (RNF-03).
        }
    }
}

void RepositorioPropietarios::persistir() const {
    std::vector<std::string> lineas;
    lineas.reserve(propietarios.size());
    for (const auto& [usuario, propietario] : propietarios) {
        lineas.push_back(ArchivoDeTexto::unirCampos({std::to_string(propietario.getId()),
                                                     ArchivoDeTexto::limpiarCampo(propietario.getNombre()), usuario,
                                                     propietario.getSal(), propietario.getHashContrasena()}));
    }
    archivo.escribirAtomico(lineas);
}

void RepositorioPropietarios::guardar(const Propietario& propietario) {
    const std::optional<Propietario> anterior = buscarPorUsuario(propietario.getUsuario());
    propietarios.insert_or_assign(propietario.getUsuario(), propietario);
    try {
        persistir();
    } catch (const ErrorDePersistencia&) {
        if (anterior.has_value()) {
            propietarios.insert_or_assign(propietario.getUsuario(), *anterior);
        } else {
            propietarios.erase(propietario.getUsuario());
        }
        throw;
    }
}

std::optional<Propietario> RepositorioPropietarios::buscarPorUsuario(const std::string& usuario) const {
    const auto encontrado = propietarios.find(usuario);
    if (encontrado == propietarios.end()) {
        return std::nullopt;
    }
    return encontrado->second;
}

bool RepositorioPropietarios::existeAlguno() const {
    return !propietarios.empty();
}

int RepositorioPropietarios::siguienteId() const {
    int maximo = 0;
    for (const auto& [usuario, propietario] : propietarios) {
        maximo = std::max(maximo, propietario.getId());
    }
    return maximo + 1;
}

}  // namespace electroagenda
