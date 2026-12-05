/**
 * @file RepositorioDocumentos.cpp
 * @brief Implementación de RepositorioDocumentos.
 */
#include "electroagenda/repository/RepositorioDocumentos.h"

#include <fstream>
#include <system_error>
#include <utility>

#include "electroagenda/repository/ErrorDePersistencia.h"

namespace electroagenda {

RepositorioDocumentos::RepositorioDocumentos(std::filesystem::path carpeta) : carpeta(std::move(carpeta)) {}

std::filesystem::path RepositorioDocumentos::guardar(const std::string& nombreArchivo, const std::string& contenido) {
    const std::filesystem::path nombre(nombreArchivo);
    if (nombreArchivo.empty() || nombre.has_parent_path() || nombre.filename() != nombre) {
        throw ErrorDePersistencia("Nombre de documento no valido: " + nombreArchivo);
    }
    std::error_code error;
    std::filesystem::create_directories(carpeta, error);
    if (error) {
        throw ErrorDePersistencia("No se pudo crear la carpeta " + carpeta.string());
    }
    const std::filesystem::path destino = carpeta / nombre;
    std::filesystem::path temporal = destino;
    temporal += ".tmp";
    {
        std::ofstream archivo(temporal, std::ios::binary | std::ios::trunc);
        if (!archivo.is_open()) {
            throw ErrorDePersistencia("No se pudo escribir el archivo " + temporal.string());
        }
        archivo.write(contenido.data(), static_cast<std::streamsize>(contenido.size()));
        archivo.flush();
        if (!archivo) {
            archivo.close();
            std::filesystem::remove(temporal, error);
            throw ErrorDePersistencia("Error al guardar el documento " + temporal.string());
        }
    }
    std::filesystem::rename(temporal, destino, error);
    if (error) {
        std::filesystem::remove(temporal, error);  // No deja temporales aunque falle el reemplazo.
        throw ErrorDePersistencia("No se pudo reemplazar " + destino.string() +
                                  " (si esta abierto en otro programa, cierrelo e intente de nuevo)");
    }
    const std::filesystem::path absoluta = std::filesystem::absolute(destino, error);
    return error ? destino : absoluta;
}

}  // namespace electroagenda
