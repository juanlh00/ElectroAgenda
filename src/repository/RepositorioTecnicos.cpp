/**
 * @file RepositorioTecnicos.cpp
 * @brief Implementación de RepositorioTecnicos.
 */
#include "electroagenda/repository/RepositorioTecnicos.h"

#include <exception>
#include <stdexcept>
#include <string>

#include "electroagenda/repository/ErrorDePersistencia.h"

namespace electroagenda {

namespace {

constexpr std::size_t kCamposPorLinea = 3;

}  // namespace

RepositorioTecnicos::RepositorioTecnicos(const std::filesystem::path& rutaArchivo) : archivo(rutaArchivo) {
    cargar();
}

void RepositorioTecnicos::cargar() {
    tecnicos.clear();
    lineasDescartadas = 0;
    for (const auto& linea : archivo.leerLineas()) {
        const auto campos = ArchivoDeTexto::separarCampos(linea);
        try {
            if (campos.size() != kCamposPorLinea) {
                throw std::invalid_argument("cantidad de campos");
            }
            auto tecnico = std::make_shared<Tecnico>(std::stoi(campos[0]), campos[1], campos[2]);
            tecnicos.insert_or_assign(tecnico->getId(), tecnico);
        } catch (const std::exception&) {
            ++lineasDescartadas;
        }
    }
}

void RepositorioTecnicos::persistir() const {
    std::vector<std::string> lineas;
    lineas.reserve(tecnicos.size());
    for (const auto& [id, tecnico] : tecnicos) {
        lineas.push_back(
            ArchivoDeTexto::unirCampos({std::to_string(id), ArchivoDeTexto::limpiarCampo(tecnico->getNombre()),
                                        ArchivoDeTexto::limpiarCampo(tecnico->getTelefono())}));
    }
    archivo.escribirAtomico(lineas);
}

void RepositorioTecnicos::guardar(const std::shared_ptr<Tecnico>& tecnico) {
    const std::shared_ptr<Tecnico> anterior = buscarPorId(tecnico->getId());
    tecnicos.insert_or_assign(tecnico->getId(), tecnico);
    try {
        persistir();
    } catch (const ErrorDePersistencia&) {
        if (anterior) {
            tecnicos.insert_or_assign(tecnico->getId(), anterior);
        } else {
            tecnicos.erase(tecnico->getId());
        }
        throw;
    }
}

std::shared_ptr<Tecnico> RepositorioTecnicos::buscarPorId(int id) const {
    const auto encontrado = tecnicos.find(id);
    return encontrado == tecnicos.end() ? nullptr : encontrado->second;
}

std::vector<std::shared_ptr<Tecnico>> RepositorioTecnicos::listarTodos() const {
    std::vector<std::shared_ptr<Tecnico>> lista;
    lista.reserve(tecnicos.size());
    for (const auto& [id, tecnico] : tecnicos) {
        lista.push_back(tecnico);
    }
    return lista;
}

int RepositorioTecnicos::siguienteId() const {
    return tecnicos.empty() ? 1 : tecnicos.rbegin()->first + 1;
}

}  // namespace electroagenda
