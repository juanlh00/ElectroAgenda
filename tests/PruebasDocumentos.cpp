/**
 * @file PruebasDocumentos.cpp
 * @brief Pruebas de la hoja de vida en PDF (RF-14, HU-13): generador, repositorio y controlador.
 */
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "MarcoPruebas.h"
#include "dobles/RepositoriosEnMemoria.h"
#include "electroagenda/control/ReporteController.h"
#include "electroagenda/entity/Tecnico.h"
#include "electroagenda/repository/ErrorDePersistencia.h"
#include "electroagenda/repository/RepositorioDocumentos.h"
#include "electroagenda/util/DocumentoPdf.h"

namespace pruebas {

namespace {

using electroagenda::DocumentoPdf;
using electroagenda::Electrodomestico;
using electroagenda::ErrorDePersistencia;
using electroagenda::EstiloLinea;
using electroagenda::Fecha;
using electroagenda::RegistroServicio;
using electroagenda::ReporteController;
using electroagenda::RepositorioDocumentos;
using electroagenda::TipoServicio;

bool contiene(const std::string& texto, const std::string& buscado) {
    return texto.find(buscado) != std::string::npos;
}

std::size_t contarApariciones(const std::string& texto, const std::string& buscado) {
    std::size_t total = 0;
    for (std::size_t posicion = texto.find(buscado); posicion != std::string::npos;
         posicion = texto.find(buscado, posicion + 1)) {
        ++total;
    }
    return total;
}

/** @brief Verifica que cada entrada de la tabla xref apunte al inicio de "N 0 obj". */
bool xrefEsConsistente(const std::string& pdf) {
    const std::size_t marca = pdf.rfind("startxref\n");
    if (marca == std::string::npos) {
        return false;
    }
    const std::size_t inicioXref = std::stoul(pdf.substr(marca + 10));
    if (pdf.compare(inicioXref, 5, "xref\n") != 0) {
        return false;
    }
    std::size_t posicion = pdf.find('\n', inicioXref + 5) + 1;  // Salta la línea "0 N".
    const std::size_t totalObjetos = std::stoul(pdf.substr(pdf.find(' ', inicioXref + 5) + 1));
    posicion += 20;  // Entrada del objeto 0 (libre).
    for (std::size_t numero = 1; numero < totalObjetos; ++numero, posicion += 20) {
        const std::size_t desplazamiento = std::stoul(pdf.substr(posicion, 10));
        const std::string esperado = std::to_string(numero) + " 0 obj\n";
        if (pdf.compare(desplazamiento, esperado.size(), esperado) != 0) {
            return false;
        }
    }
    return true;
}

std::string leerBinario(const std::filesystem::path& ruta) {
    std::ifstream archivo(ruta, std::ios::binary);
    return {std::istreambuf_iterator<char>(archivo), std::istreambuf_iterator<char>()};
}

Electrodomestico lavadoraDePrueba() {
    Electrodomestico lavadora(1, "Lavadora", "Samsung", "WW90", "SN-123", "Baño", Fecha(2025, 6, 15),
                              std::optional<Fecha>(Fecha(2026, 12, 15)));
    (void)lavadora.agregarTarea("Limpiar filtro de la bomba", 30, Fecha(2026, 10, 31));
    (void)lavadora.registrarServicio(Fecha(2026, 10, 10), TipoServicio::CORRECTIVO, "Cambio de bomba (repuesto)",
                                     150000.0, RegistroServicio::SIN_TAREA,
                                     std::make_shared<electroagenda::Tecnico>(1, "TecniHogar", "3001234567"));
    return lavadora;
}

void pruebasDocumentoPdf() {
    seccion("DocumentoPdf (RF-14, RNF-06)");
    verificar(DocumentoPdf::aWinAnsi("Baño") == "Ba\xF1o", "\"Baño\" en UTF-8 se codifica como 42 61 F1 6F");
    verificar(DocumentoPdf::aWinAnsi("Ba\xA4o") == "Ba\xF1o",
              "Un texto escrito en la consola de Windows (CP850) tambien se convierte");
    verificar(DocumentoPdf::aWinAnsi("Garantía 30 días – €") ==
                  "Garant\xED"
                  "a 30 d\xED"
                  "as \x96 \x80",
              "Tildes, guion largo y simbolo del euro usan sus codigos WinAnsi");
    verificar(DocumentoPdf::escaparCadena(R"(a (b) \c)") == R"(a \(b\) \\c)", "Escapa parentesis y barra invertida");

    DocumentoPdf documento("Prueba");
    documento.agregarLinea("Titulo", EstiloLinea::TITULO);
    documento.agregarFilaTabla({"Próxima", "X"}, {10, 5});
    documento.agregarFilaTabla({"Descalcificacion", "X"}, {8, 5});
    const std::string pdf = documento.generar();
    verificar(pdf.rfind("%PDF-1.4\n", 0) == 0, "El archivo empieza con %PDF-1.4");
    verificar(pdf.size() >= 6 && pdf.compare(pdf.size() - 6, 6, "%%EOF\n") == 0, "El archivo termina con %%EOF");
    verificar(xrefEsConsistente(pdf), "Cada posicion de la tabla xref apunta a su objeto");
    verificar(contiene(pdf, "(Pr\xF3xima   X) Tj"), "Las columnas cuentan caracteres, no bytes");
    verificar(contiene(pdf, "(Descal~ X) Tj"), "Una celda larga se recorta con ~");

    DocumentoPdf largo("Prueba larga");
    for (int i = 1; i <= 120; ++i) {
        largo.agregarLinea("Linea numero " + std::to_string(i));
    }
    const std::string pdfLargo = largo.generar();
    verificar(contiene(pdfLargo, "/Count 3") && contarApariciones(pdfLargo, "/Type /Page ") == 3,
              "Si el texto no cabe, continua en paginas nuevas (120 lineas: 3 paginas)");
    verificar(contiene(pdfLargo, "P\xE1gina 3 de 3") && xrefEsConsistente(pdfLargo),
              "Cada pagina lleva su pie numerado y la xref sigue siendo valida");
}

void pruebasRepositorioDocumentos() {
    seccion("RepositorioDocumentos (RNF-03)");
    const auto carpeta = carpetaTemporal("documentos");
    RepositorioDocumentos repositorio(carpeta / "hojas_de_vida");
    const std::string binario("A\nB\r\nC\0D", 8);
    const auto ruta = repositorio.guardar("equipo_1.pdf", binario);
    verificar(leerBinario(ruta) == binario, "Escribe los bytes exactos en modo binario (sin convertir saltos)");
    (void)repositorio.guardar("equipo_1.pdf", "nuevo");
    verificar(leerBinario(ruta) == "nuevo", "Generar de nuevo reemplaza el archivo");
    verificar(!std::filesystem::exists(carpeta / "hojas_de_vida" / "equipo_1.pdf.tmp"), "No deja archivos temporales");
    bool rechazado = false;
    try {
        (void)repositorio.guardar("../fuera.pdf", "x");
    } catch (const ErrorDePersistencia&) {
        rechazado = true;
    }
    verificar(rechazado, "Rechaza nombres que salen de la carpeta de documentos");
}

void pruebasHojaDeVida() {
    seccion("ReporteController: hoja de vida en PDF (CU-09, HU-13)");
    RepositorioElectrodomesticosEnMemoria equipos;
    equipos.guardar(lavadoraDePrueba());
    const auto carpeta = carpetaTemporal("hoja_de_vida");
    RepositorioDocumentos documentos(carpeta / "hojas_de_vida");
    ReporteController reportes(equipos, documentos);

    const auto ruta = reportes.generarHojaDeVida(1, Fecha(2026, 11, 25));
    verificar(ruta.filename() == "equipo_1.pdf" && std::filesystem::exists(ruta),
              "Genera hojas_de_vida/equipo_1.pdf y devuelve su ruta");
    const std::string pdf = leerBinario(ruta);
    verificar(xrefEsConsistente(pdf), "El PDF generado tiene una tabla xref valida");
    verificar(contiene(pdf, "Ba\xF1o") && contiene(pdf, "electrodom\xE9stico"),
              "Las tildes y la n con virgulilla se conservan");
    verificar(contiene(pdf, "Limpiar filtro de la bomba") && contiene(pdf, "2026-11-30") && contiene(pdf, "PROXIMA"),
              "Incluye el plan con la proxima fecha y el estado");
    verificar(
        contiene(pdf, "Cambio de bomba \\(repuesto\\)") && contiene(pdf, "TecniHogar") && contiene(pdf, "$150.000"),
        "Incluye los servicios con tecnico y costo (parentesis escapados)");
    verificar(contiene(pdf,
                       "vigente, 20 d\xED"
                       "as restantes"),
              "Incluye la garantia y su vigencia");
    verificar(lanzaErrorDeNegocio([&reportes] { (void)reportes.generarHojaDeVida(99, Fecha(2026, 11, 25)); }),
              "Rechaza un codigo de equipo inexistente");

    Electrodomestico conMuchosServicios = lavadoraDePrueba();
    for (int i = 1; i <= 60; ++i) {
        (void)conMuchosServicios.registrarServicio(Fecha(2026, 1, 1), TipoServicio::PREVENTIVO,
                                                   "Revision " + std::to_string(i), 10000.0,
                                                   RegistroServicio::SIN_TAREA, nullptr);
    }
    const std::string pdfLargo =
        ReporteController::construirHojaDeVida(conMuchosServicios, Fecha(2026, 11, 25)).generar();
    verificar(contiene(pdfLargo, "/Count 2"), "Un historial largo continua en una segunda pagina");
}

}  // namespace

void ejecutarPruebasDocumentos() {
    pruebasDocumentoPdf();
    pruebasRepositorioDocumentos();
    pruebasHojaDeVida();
}

}  // namespace pruebas
