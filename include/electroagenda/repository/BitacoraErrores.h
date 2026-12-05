/**
 * @file BitacoraErrores.h
 * @brief Registro técnico de errores en datos/errores.log (RNF-04).
 */
#ifndef ELECTROAGENDA_REPOSITORY_BITACORA_ERRORES_H
#define ELECTROAGENDA_REPOSITORY_BITACORA_ERRORES_H

#include <filesystem>
#include <string>

namespace electroagenda {

/**
 * @brief <<repository>> Guarda el detalle técnico de los errores para el soporte.
 *
 * La interfaz muestra al usuario un mensaje comprensible y deja aquí la causa técnica, de modo
 * que el usuario nunca ve trazas ni rutas internas. Cada línea tiene el formato
 * "AAAA-MM-DD HH:MM:SS | origen | detalle".
 */
class BitacoraErrores final {
public:
    /** @param ruta Archivo de la bitácora; su carpeta se crea al registrar el primer error. */
    explicit BitacoraErrores(std::filesystem::path ruta);

    /**
     * @brief Agrega una línea a la bitácora.
     *
     * Nunca lanza excepciones: si el archivo no se puede escribir, el error se descarta para no
     * ocultar el error original que se estaba atendiendo.
     */
    void registrar(const std::string& origen, const std::string& detalle) noexcept;

    [[nodiscard]] const std::filesystem::path& getRuta() const { return ruta; }

private:
    std::filesystem::path ruta;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_BITACORA_ERRORES_H
