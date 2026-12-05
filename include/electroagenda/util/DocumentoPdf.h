/**
 * @file DocumentoPdf.h
 * @brief Generador mínimo de documentos PDF de texto, sin librerías externas (RF-14, RNF-06).
 */
#ifndef ELECTROAGENDA_UTIL_DOCUMENTO_PDF_H
#define ELECTROAGENDA_UTIL_DOCUMENTO_PDF_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace electroagenda {

/** @brief <<enumeration>> Estilo tipográfico de una línea del documento. */
enum class EstiloLinea : std::uint8_t {
    TITULO,            ///< Helvetica negrita 16 pt.
    SUBTITULO,         ///< Helvetica negrita 12 pt.
    NORMAL,            ///< Helvetica 10 pt.
    TABLA,             ///< Courier 9 pt (columnas alineadas).
    ENCABEZADO_TABLA,  ///< Courier negrita 9 pt (títulos de las columnas).
};

/**
 * @brief <<utility>> Construye un PDF 1.4 de texto con paginación automática.
 *
 * Escribe la estructura estándar (ISO 32000-1, sección 7): encabezado, catálogo, árbol de
 * páginas, fuentes estándar Helvetica y Courier con codificación WinAnsi, un flujo de contenido
 * por página, tabla xref con la posición en bytes de cada objeto y trailer. No escribe
 * archivos: generar() devuelve los bytes y la capa repository los guarda.
 */
class DocumentoPdf final {
public:
    /** @param tituloDocumento Título de los metadatos y del pie de página. */
    explicit DocumentoPdf(std::string tituloDocumento);

    /** @brief Agrega una línea de texto (UTF-8; ver aWinAnsi) con el estilo indicado. */
    void agregarLinea(const std::string& texto, EstiloLinea estilo = EstiloLinea::NORMAL);

    /**
     * @brief Agrega una fila de tabla con columnas de ancho fijo (en caracteres).
     *
     * Cada celda se recorta (terminando en '~') o se completa con espacios hasta su ancho,
     * contando caracteres y no bytes, para que las tildes no desalineen las columnas.
     */
    void agregarFilaTabla(const std::vector<std::string>& celdas, const std::vector<std::size_t>& anchos,
                          bool esEncabezado = false);

    /** @brief Agrega un espacio vertical. */
    void agregarEspacio();

    /** @brief Genera los bytes del PDF; pagina cuando el texto llega al margen inferior. */
    [[nodiscard]] std::string generar() const;

    /**
     * @brief Convierte texto a la codificación WinAnsi de las fuentes estándar del PDF.
     *
     * Interpreta el texto como UTF-8; si un byte no forma UTF-8 válido, lo interpreta como
     * CP850 (código de página de la consola de Windows en español). Los caracteres que WinAnsi
     * no puede representar se reemplazan por '?'.
     */
    [[nodiscard]] static std::string aWinAnsi(const std::string& texto);

    /** @brief Escapa '(', ')' y '\\' para usar el texto dentro de una cadena literal del PDF. */
    [[nodiscard]] static std::string escaparCadena(const std::string& textoWinAnsi);

private:
    struct Linea {
        std::string textoWinAnsi;  ///< Vacío = espacio vertical.
        EstiloLinea estilo;
    };

    std::string tituloDocumento;
    std::vector<Linea> lineas;

    [[nodiscard]] std::vector<std::string> construirPaginas() const;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_UTIL_DOCUMENTO_PDF_H
