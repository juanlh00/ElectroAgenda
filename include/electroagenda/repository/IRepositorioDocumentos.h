/**
 * @file IRepositorioDocumentos.h
 * @brief Interfaz de persistencia de los documentos generados (hojas de vida en PDF).
 */
#ifndef ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_DOCUMENTOS_H
#define ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_DOCUMENTOS_H

#include <filesystem>
#include <string>

namespace electroagenda {

/** @brief <<interface>> Contrato para guardar documentos binarios generados por el sistema. */
class IRepositorioDocumentos {
public:
    virtual ~IRepositorioDocumentos() = default;
    IRepositorioDocumentos(const IRepositorioDocumentos&) = delete;
    IRepositorioDocumentos& operator=(const IRepositorioDocumentos&) = delete;
    IRepositorioDocumentos(IRepositorioDocumentos&&) = delete;
    IRepositorioDocumentos& operator=(IRepositorioDocumentos&&) = delete;

    /**
     * @brief Guarda o reemplaza el documento @p nombreArchivo con los bytes de @p contenido.
     * @return La ruta absoluta del archivo guardado.
     * @throws ErrorDePersistencia si el archivo no se puede escribir.
     */
    virtual std::filesystem::path guardar(const std::string& nombreArchivo, const std::string& contenido) = 0;

protected:
    IRepositorioDocumentos() = default;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_I_REPOSITORIO_DOCUMENTOS_H
