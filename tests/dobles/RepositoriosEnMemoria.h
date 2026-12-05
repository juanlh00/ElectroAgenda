/**
 * @file RepositoriosEnMemoria.h
 * @brief Dobles de prueba: repositorios en memoria que implementan las interfaces.
 *
 * Gracias a la inversión de dependencias, los controladores se prueban sin tocar el
 * disco reemplazando los repositorios de archivo por estas implementaciones.
 */
#ifndef ELECTROAGENDA_TESTS_DOBLES_REPOSITORIOS_EN_MEMORIA_H
#define ELECTROAGENDA_TESTS_DOBLES_REPOSITORIOS_EN_MEMORIA_H

#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "electroagenda/repository/IRepositorioDocumentos.h"
#include "electroagenda/repository/IRepositorioElectrodomesticos.h"
#include "electroagenda/repository/IRepositorioPropietarios.h"
#include "electroagenda/repository/IRepositorioTecnicos.h"

namespace pruebas {

class RepositorioPropietariosEnMemoria final : public electroagenda::IRepositorioPropietarios {
public:
    void guardar(const electroagenda::Propietario& propietario) override {
        datos.insert_or_assign(propietario.getUsuario(), propietario);
    }
    [[nodiscard]] std::optional<electroagenda::Propietario> buscarPorUsuario(
        const std::string& usuario) const override {
        const auto encontrado = datos.find(usuario);
        return encontrado == datos.end() ? std::nullopt : std::optional(encontrado->second);
    }
    [[nodiscard]] bool existeAlguno() const override { return !datos.empty(); }
    [[nodiscard]] int siguienteId() const override { return static_cast<int>(datos.size()) + 1; }

private:
    std::map<std::string, electroagenda::Propietario> datos;
};

class RepositorioTecnicosEnMemoria final : public electroagenda::IRepositorioTecnicos {
public:
    void guardar(const std::shared_ptr<electroagenda::Tecnico>& tecnico) override {
        datos.insert_or_assign(tecnico->getId(), tecnico);
    }
    [[nodiscard]] std::shared_ptr<electroagenda::Tecnico> buscarPorId(int id) const override {
        const auto encontrado = datos.find(id);
        return encontrado == datos.end() ? nullptr : encontrado->second;
    }
    [[nodiscard]] std::vector<std::shared_ptr<electroagenda::Tecnico>> listarTodos() const override {
        std::vector<std::shared_ptr<electroagenda::Tecnico>> lista;
        lista.reserve(datos.size());
        for (const auto& [id, tecnico] : datos) {
            lista.push_back(tecnico);
        }
        return lista;
    }
    [[nodiscard]] int siguienteId() const override { return static_cast<int>(datos.size()) + 1; }

private:
    std::map<int, std::shared_ptr<electroagenda::Tecnico>> datos;
};

class RepositorioElectrodomesticosEnMemoria final : public electroagenda::IRepositorioElectrodomesticos {
public:
    void guardar(const electroagenda::Electrodomestico& equipo) override {
        datos.insert_or_assign(equipo.getId(), equipo);
        ++guardados;
    }
    [[nodiscard]] std::optional<electroagenda::Electrodomestico> buscarPorId(int id) const override {
        const auto encontrado = datos.find(id);
        return encontrado == datos.end() ? std::nullopt : std::optional(encontrado->second);
    }
    [[nodiscard]] std::vector<electroagenda::Electrodomestico> listarTodos() const override {
        std::vector<electroagenda::Electrodomestico> lista;
        lista.reserve(datos.size());
        for (const auto& [id, equipo] : datos) {
            lista.push_back(equipo);
        }
        return lista;
    }
    [[nodiscard]] int siguienteId() const override { return datos.empty() ? 1 : datos.rbegin()->first + 1; }

    /** @brief Cantidad de veces que se llamó guardar() (para verificar la persistencia). */
    int guardados = 0;

private:
    std::map<int, electroagenda::Electrodomestico> datos;
};

class RepositorioDocumentosEnMemoria final : public electroagenda::IRepositorioDocumentos {
public:
    std::filesystem::path guardar(const std::string& nombreArchivo, const std::string& contenido) override {
        documentos.insert_or_assign(nombreArchivo, contenido);
        return nombreArchivo;
    }

    /** @brief Documentos guardados, por nombre de archivo. */
    std::map<std::string, std::string> documentos;
};

}  // namespace pruebas

#endif  // ELECTROAGENDA_TESTS_DOBLES_REPOSITORIOS_EN_MEMORIA_H
