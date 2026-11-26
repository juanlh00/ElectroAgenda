/**
 * @file ArchivoDeTexto.cpp
 * @brief Implementación de ArchivoDeTexto.
 */
#include "electroagenda/repository/ArchivoDeTexto.h"

#include <fstream>
#include <sstream>
#include <system_error>
#include <utility>

#include "electroagenda/repository/ErrorDePersistencia.h"

namespace electroagenda {

ArchivoDeTexto::ArchivoDeTexto(std::filesystem::path ruta) : ruta(std::move(ruta)) {
    if (this->ruta.has_parent_path()) {
        std::error_code error;
        std::filesystem::create_directories(this->ruta.parent_path(), error);
        if (error) {
            throw ErrorDePersistencia("No se pudo crear la carpeta " + this->ruta.parent_path().string());
        }
    }
}

std::vector<std::string> ArchivoDeTexto::leerLineas() const {
    std::vector<std::string> lineas;
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return lineas;  // Primer uso: el archivo todavía no existe.
    }
    std::string linea;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();  // Archivos editados en Windows (CRLF).
        }
        if (!linea.empty()) {
            lineas.push_back(linea);
        }
    }
    return lineas;
}

void ArchivoDeTexto::escribirAtomico(const std::vector<std::string>& lineas) const {
    std::filesystem::path temporal = ruta;
    temporal += ".tmp";
    {
        std::ofstream archivo(temporal, std::ios::trunc);
        if (!archivo.is_open()) {
            throw ErrorDePersistencia("No se pudo escribir el archivo " + temporal.string());
        }
        for (const auto& linea : lineas) {
            archivo << linea << '\n';
        }
        archivo.flush();
        if (!archivo) {
            throw ErrorDePersistencia("Error al guardar los datos en " + temporal.string());
        }
    }
    std::error_code error;
    std::filesystem::rename(temporal, ruta, error);
    if (error) {
        throw ErrorDePersistencia("No se pudo reemplazar el archivo " + ruta.string());
    }
}

std::vector<std::string> ArchivoDeTexto::separarCampos(const std::string& linea) {
    std::vector<std::string> campos;
    std::stringstream flujo(linea);
    std::string campo;
    while (std::getline(flujo, campo, SEPARADOR)) {
        campos.push_back(campo);
    }
    if (!linea.empty() && linea.back() == SEPARADOR) {
        campos.emplace_back();  // getline omite el último campo vacío.
    }
    return campos;
}

std::string ArchivoDeTexto::unirCampos(const std::vector<std::string>& campos) {
    std::string linea;
    for (std::size_t i = 0; i < campos.size(); ++i) {
        if (i > 0) {
            linea += SEPARADOR;
        }
        linea += campos[i];
    }
    return linea;
}

std::string ArchivoDeTexto::limpiarCampo(const std::string& texto) {
    std::string resultado = texto;
    for (char& caracter : resultado) {
        if (caracter == SEPARADOR || caracter == '\n' || caracter == '\r') {
            caracter = '/';
        }
    }
    return resultado;
}

}  // namespace electroagenda
