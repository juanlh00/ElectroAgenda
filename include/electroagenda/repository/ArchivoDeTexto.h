/**
 * @file ArchivoDeTexto.h
 * @brief Acceso a un archivo de texto con registros delimitados por '|' y escritura atómica.
 */
#ifndef ELECTROAGENDA_REPOSITORY_ARCHIVO_DE_TEXTO_H
#define ELECTROAGENDA_REPOSITORY_ARCHIVO_DE_TEXTO_H

#include <filesystem>
#include <string>
#include <vector>

namespace electroagenda {

/**
 * @brief <<repository>> Archivo de datos usado por los repositorios (composición).
 *
 * La escritura es atómica: primero se escribe un archivo temporal (.tmp) y luego se
 * renombra sobre el original, de modo que un cierre inesperado nunca deja el archivo
 * a medias (RNF-03).
 */
class ArchivoDeTexto final {
public:
    static constexpr char SEPARADOR = '|';

    /**
     * @brief Prepara el archivo y crea su carpeta si no existe.
     * @throws ErrorDePersistencia si la carpeta no se puede crear.
     */
    explicit ArchivoDeTexto(std::filesystem::path ruta);

    /** @brief Lee las líneas no vacías. Si el archivo aún no existe, devuelve una lista vacía. */
    [[nodiscard]] std::vector<std::string> leerLineas() const;

    /**
     * @brief Reemplaza el contenido del archivo de forma atómica.
     * @throws ErrorDePersistencia si no se puede escribir o reemplazar el archivo.
     */
    void escribirAtomico(const std::vector<std::string>& lineas) const;

    /** @brief Divide una línea en campos usando SEPARADOR (conserva campos vacíos). */
    [[nodiscard]] static std::vector<std::string> separarCampos(const std::string& linea);

    /** @brief Une campos con SEPARADOR. */
    [[nodiscard]] static std::string unirCampos(const std::vector<std::string>& campos);

    /** @brief Reemplaza SEPARADOR y saltos de línea por '/' para no corromper el formato. */
    [[nodiscard]] static std::string limpiarCampo(const std::string& texto);

    [[nodiscard]] const std::filesystem::path& getRuta() const { return ruta; }

private:
    std::filesystem::path ruta;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_REPOSITORY_ARCHIVO_DE_TEXTO_H
