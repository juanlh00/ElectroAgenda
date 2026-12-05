/**
 * @file RepositorioDocumentos.h
 * @brief Documentos generados guardados como archivos binarios en una carpeta.
 */
#ifndef ELECTROAGENDA_REPOSITORY_REPOSITORIO_DOCUMENTOS_H
#define ELECTROAGENDA_REPOSITORY_REPOSITORIO_DOCUMENTOS_H

#include <filesystem>
#include <string>

#include "electroagenda/repository/IRepositorioDocumentos.h"

namespace electroagenda {

/**
 * @brief <<repository>> Guarda documentos en una carpeta, p. ej. datos/hojas_de_vida.
 *
 * Escribe en modo binario (en Windows el modo texto convertiría '\\n' en "\\r\\n" y dañaría la
 * tabla xref del PDF) y de forma atómica: archivo temporal y luego renombrado (RNF-03).
 */
class RepositorioDocumentos final : public IRepositorioDocumentos {
public:
    /** @param carpeta Carpeta destino; se crea al guardar el primer documento. */
    explicit RepositorioDocumentos(std::filesystem::path carpeta);

    std::filesystem::path guardar(const std::string& nombreArchivo, const std::string& contenido) override;

private:
    std::filesystem::path carpeta;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_REPOSITORIO_DOCUMENTOS_H
