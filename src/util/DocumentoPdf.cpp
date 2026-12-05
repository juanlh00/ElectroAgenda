/**
 * @file DocumentoPdf.cpp
 * @brief Implementación de DocumentoPdf: escritura de PDF 1.4 con fuentes estándar.
 */
#include "electroagenda/util/DocumentoPdf.h"

#include <array>
#include <cstdio>
#include <utility>

namespace electroagenda {

namespace {

// Página carta (612 x 792 puntos) con márgenes de 54 pt (1,9 cm).
constexpr int kAnchoPagina = 612;
constexpr int kAltoPagina = 792;
constexpr int kMargen = 54;
constexpr int kLimiteInferior = 80;  // Debajo queda el pie de página.
constexpr int kAltoEspacio = 8;
constexpr char kCaracterRecorte = '~';
constexpr char kCaracterDesconocido = '?';

// Primeros objetos fijos; cada página usa dos objetos más (página y contenido).
constexpr int kObjetoCatalogo = 1;
constexpr int kObjetoPaginas = 2;
constexpr int kObjetoInfo = 3;
constexpr int kPrimerObjetoFuente = 4;  // F1 Helvetica, F2 Helvetica-Bold, F3 Courier, F4 Courier-Bold.
constexpr std::array<const char*, 4> kFuentes = {"Helvetica", "Helvetica-Bold", "Courier", "Courier-Bold"};
constexpr int kPrimerObjetoPagina = kPrimerObjetoFuente + static_cast<int>(kFuentes.size());

struct Metrica {
    const char* fuente;  // Nombre del recurso en la página.
    int tamano;          // Puntos.
    int interlineado;    // Puntos que avanza la línea.
    std::size_t maximoCaracteres;
};

// El máximo de caracteres por línea es conservador para el ancho útil de 504 pt: Courier mide
// exactamente 0,6 em por carácter y Helvetica en promedio unos 0,5 em.
Metrica metrica(EstiloLinea estilo) {
    switch (estilo) {
        case EstiloLinea::TITULO:
            return {"F2", 16, 26, 52};
        case EstiloLinea::SUBTITULO:
            return {"F2", 12, 20, 72};
        case EstiloLinea::NORMAL:
            return {"F1", 10, 14, 90};
        case EstiloLinea::TABLA:
            return {"F3", 9, 12, 93};
        case EstiloLinea::ENCABEZADO_TABLA:
            return {"F4", 9, 13, 93};
    }
    return {"F1", 10, 14, 90};
}

// Código de página 850 (consola de Windows en español), bytes 0x80 a 0xFF, en Unicode.
constexpr std::array<char16_t, 128> kCp850 = {
    0x00C7, 0x00FC, 0x00E9, 0x00E2, 0x00E4, 0x00E0, 0x00E5, 0x00E7, 0x00EA, 0x00EB, 0x00E8, 0x00EF, 0x00EE,
    0x00EC, 0x00C4, 0x00C5, 0x00C9, 0x00E6, 0x00C6, 0x00F4, 0x00F6, 0x00F2, 0x00FB, 0x00F9, 0x00FF, 0x00D6,
    0x00DC, 0x00F8, 0x00A3, 0x00D8, 0x00D7, 0x0192, 0x00E1, 0x00ED, 0x00F3, 0x00FA, 0x00F1, 0x00D1, 0x00AA,
    0x00BA, 0x00BF, 0x00AE, 0x00AC, 0x00BD, 0x00BC, 0x00A1, 0x00AB, 0x00BB, 0x2591, 0x2592, 0x2593, 0x2502,
    0x2524, 0x00C1, 0x00C2, 0x00C0, 0x00A9, 0x2563, 0x2551, 0x2557, 0x255D, 0x00A2, 0x00A5, 0x2510, 0x2514,
    0x2534, 0x252C, 0x251C, 0x2500, 0x253C, 0x00E3, 0x00C3, 0x255A, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550,
    0x256C, 0x00A4, 0x00F0, 0x00D0, 0x00CA, 0x00CB, 0x00C8, 0x0131, 0x00CD, 0x00CE, 0x00CF, 0x2518, 0x250C,
    0x2588, 0x2584, 0x00A6, 0x00CC, 0x2580, 0x00D3, 0x00DF, 0x00D4, 0x00D2, 0x00F5, 0x00D5, 0x00B5, 0x00FE,
    0x00DE, 0x00DA, 0x00DB, 0x00D9, 0x00FD, 0x00DD, 0x00AF, 0x00B4, 0x00AD, 0x00B1, 0x2017, 0x00BE, 0x00B6,
    0x00A7, 0x00F7, 0x00B8, 0x00B0, 0x00A8, 0x00B7, 0x00B9, 0x00B3, 0x00B2, 0x25A0, 0x00A0};

// Caracteres de WinAnsi en 0x80-0x9F que no coinciden con Latin-1 (ISO 32000-1, anexo D).
constexpr std::array<std::pair<char32_t, unsigned char>, 27> kWinAnsiEspeciales = {{
    {0x20AC, 0x80}, {0x201A, 0x82}, {0x0192, 0x83}, {0x201E, 0x84}, {0x2026, 0x85}, {0x2020, 0x86}, {0x2021, 0x87},
    {0x02C6, 0x88}, {0x2030, 0x89}, {0x0160, 0x8A}, {0x2039, 0x8B}, {0x0152, 0x8C}, {0x017D, 0x8E}, {0x2018, 0x91},
    {0x2019, 0x92}, {0x201C, 0x93}, {0x201D, 0x94}, {0x2022, 0x95}, {0x2013, 0x96}, {0x2014, 0x97}, {0x02DC, 0x98},
    {0x2122, 0x99}, {0x0161, 0x9A}, {0x203A, 0x9B}, {0x0153, 0x9C}, {0x017E, 0x9E}, {0x0178, 0x9F},
}};

char aByteWinAnsi(char32_t codigo) {
    if (codigo < 0x20) {
        return ' ';  // Tabuladores y otros controles.
    }
    if (codigo < 0x7F || (codigo >= 0xA0 && codigo <= 0xFF)) {
        return static_cast<char>(codigo);
    }
    for (const auto& [unicode, byte] : kWinAnsiEspeciales) {
        if (unicode == codigo) {
            return static_cast<char>(byte);
        }
    }
    return kCaracterDesconocido;
}

// Intenta decodificar una secuencia UTF-8 que empieza en texto[i]; devuelve su longitud o 0.
std::size_t decodificarUtf8(const std::string& texto, std::size_t i, char32_t& codigo) {
    const auto byte = [&texto](std::size_t posicion) { return static_cast<unsigned char>(texto[posicion]); };
    const unsigned char inicial = byte(i);
    std::size_t longitud = 0;
    char32_t minimo = 0;
    if (inicial >= 0xC2 && inicial <= 0xDF) {
        longitud = 2;
        codigo = inicial & 0x1FU;
        minimo = 0x80;
    } else if (inicial >= 0xE0 && inicial <= 0xEF) {
        longitud = 3;
        codigo = inicial & 0x0FU;
        minimo = 0x800;
    } else if (inicial >= 0xF0 && inicial <= 0xF4) {
        longitud = 4;
        codigo = inicial & 0x07U;
        minimo = 0x10000;
    } else {
        return 0;
    }
    if (i + longitud > texto.size()) {
        return 0;
    }
    for (std::size_t k = 1; k < longitud; ++k) {
        const unsigned char continuacion = byte(i + k);
        if ((continuacion & 0xC0U) != 0x80U) {
            return 0;
        }
        codigo = (codigo << 6U) | (continuacion & 0x3FU);
    }
    return codigo >= minimo && codigo <= 0x10FFFF ? longitud : 0;
}

// Divide un texto WinAnsi en líneas de como máximo @p maximo caracteres, cortando entre palabras.
std::vector<std::string> partirEnLineas(const std::string& texto, std::size_t maximo) {
    std::vector<std::string> resultado;
    std::string restante = texto;
    while (restante.size() > maximo) {
        std::size_t corte = restante.rfind(' ', maximo);
        if (corte == std::string::npos || corte == 0) {
            corte = maximo;  // Palabra más larga que la línea: se corta a la fuerza.
        }
        resultado.push_back(restante.substr(0, corte));
        const std::size_t siguiente = restante.find_first_not_of(' ', corte);
        restante = siguiente == std::string::npos ? std::string() : restante.substr(siguiente);
    }
    resultado.push_back(restante);
    return resultado;
}

std::string numeroConCeros(std::size_t valor) {
    std::array<char, 11> buffer{};
    std::snprintf(buffer.data(), buffer.size(), "%010zu", valor);
    return {buffer.data()};
}

}  // namespace

DocumentoPdf::DocumentoPdf(std::string tituloDocumento) : tituloDocumento(std::move(tituloDocumento)) {}

void DocumentoPdf::agregarLinea(const std::string& texto, EstiloLinea estilo) {
    std::string convertido = aWinAnsi(texto);
    if (convertido.empty()) {
        convertido = " ";  // Una línea vacía explícita ocupa su renglón.
    }
    for (auto& parte : partirEnLineas(convertido, metrica(estilo).maximoCaracteres)) {
        lineas.push_back({std::move(parte), estilo});
    }
}

void DocumentoPdf::agregarFilaTabla(const std::vector<std::string>& celdas, const std::vector<std::size_t>& anchos,
                                    bool esEncabezado) {
    std::string fila;
    for (std::size_t i = 0; i < celdas.size() && i < anchos.size(); ++i) {
        std::string celda = aWinAnsi(celdas[i]);
        const std::size_t ancho = anchos[i];
        const bool esUltima = i + 1 == celdas.size() || i + 1 == anchos.size();
        if (celda.size() >= ancho && !esUltima) {
            celda = celda.substr(0, ancho - 2) + kCaracterRecorte;  // Deja un espacio entre columnas.
        }
        if (!esUltima) {
            celda.resize(ancho, ' ');
        }
        fila += celda;
    }
    lineas.push_back({fila, esEncabezado ? EstiloLinea::ENCABEZADO_TABLA : EstiloLinea::TABLA});
}

void DocumentoPdf::agregarEspacio() {
    lineas.push_back({"", EstiloLinea::NORMAL});
}

std::string DocumentoPdf::aWinAnsi(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size());
    std::size_t i = 0;
    while (i < texto.size()) {
        const auto byte = static_cast<unsigned char>(texto[i]);
        if (byte < 0x80) {
            resultado += aByteWinAnsi(byte);
            ++i;
            continue;
        }
        char32_t codigo = 0;
        const std::size_t longitud = decodificarUtf8(texto, i, codigo);
        if (longitud > 0) {
            resultado += aByteWinAnsi(codigo);
            i += longitud;
        } else {
            resultado += aByteWinAnsi(kCp850[byte - 0x80U]);  // Texto escrito en la consola de Windows.
            ++i;
        }
    }
    return resultado;
}

std::string DocumentoPdf::escaparCadena(const std::string& textoWinAnsi) {
    std::string resultado;
    resultado.reserve(textoWinAnsi.size());
    for (const char caracter : textoWinAnsi) {
        if (caracter == '(' || caracter == ')' || caracter == '\\') {
            resultado += '\\';
        }
        resultado += caracter;
    }
    return resultado;
}

std::vector<std::string> DocumentoPdf::construirPaginas() const {
    std::vector<std::string> paginas;
    std::string contenido;
    int y = kAltoPagina - kMargen;
    for (const auto& linea : lineas) {
        const Metrica medida = metrica(linea.estilo);
        const int avance = linea.textoWinAnsi.empty() ? kAltoEspacio : medida.interlineado;
        if (y - avance < kLimiteInferior && !contenido.empty()) {
            paginas.push_back(contenido);  // No cabe: continúa en una página nueva.
            contenido.clear();
            y = kAltoPagina - kMargen;
        }
        y -= avance;
        if (linea.textoWinAnsi.empty()) {
            continue;
        }
        contenido += "BT /" + std::string(medida.fuente) + " " + std::to_string(medida.tamano) + " Tf " +
                     std::to_string(kMargen) + " " + std::to_string(y) + " Td (" + escaparCadena(linea.textoWinAnsi) +
                     ") Tj ET\n";
        if (linea.estilo == EstiloLinea::TITULO) {  // Línea horizontal bajo el título.
            const std::string altura = std::to_string(y - 6);
            contenido += "0.8 w ";
            contenido += std::to_string(kMargen) + " " + altura + " m ";
            contenido += std::to_string(kAnchoPagina - kMargen) + " " + altura + " l S\n";
            y -= 6;
        }
    }
    paginas.push_back(contenido);  // Un documento sin líneas produce una página en blanco.
    return paginas;
}

std::string DocumentoPdf::generar() const {
    const std::vector<std::string> paginas = construirPaginas();
    const std::size_t totalPaginas = paginas.size();
    const std::size_t totalObjetos = static_cast<std::size_t>(kPrimerObjetoPagina) - 1 + 2 * totalPaginas;
    std::vector<std::size_t> posiciones(totalObjetos + 1, 0);
    std::string pdf = "%PDF-1.4\n%\xE2\xE3\xCF\xD3\n";  // El comentario binario marca el archivo como binario.

    const auto abrirObjeto = [&pdf, &posiciones](std::size_t numero) {
        posiciones[numero] = pdf.size();
        pdf += std::to_string(numero) + " 0 obj\n";
    };
    const auto objetoPagina = [](std::size_t indice) { return kPrimerObjetoPagina + 2 * indice; };

    abrirObjeto(kObjetoCatalogo);
    pdf += "<< /Type /Catalog /Pages " + std::to_string(kObjetoPaginas) + " 0 R >>\nendobj\n";

    abrirObjeto(kObjetoPaginas);
    pdf += "<< /Type /Pages /Kids [";
    for (std::size_t i = 0; i < totalPaginas; ++i) {
        pdf += (i == 0 ? "" : " ") + std::to_string(objetoPagina(i)) + " 0 R";
    }
    pdf += "] /Count " + std::to_string(totalPaginas) + " >>\nendobj\n";

    abrirObjeto(kObjetoInfo);
    pdf += "<< /Title (" + escaparCadena(aWinAnsi(tituloDocumento)) + ") /Producer (ElectroAgenda) >>\nendobj\n";

    for (std::size_t f = 0; f < kFuentes.size(); ++f) {
        abrirObjeto(kPrimerObjetoFuente + f);
        pdf += "<< /Type /Font /Subtype /Type1 /BaseFont /" + std::string(kFuentes.at(f)) +
               " /Encoding /WinAnsiEncoding >>\nendobj\n";
    }

    std::string recursos = "<< /Font <<";
    for (std::size_t f = 0; f < kFuentes.size(); ++f) {
        recursos += " /F" + std::to_string(f + 1) + " " + std::to_string(kPrimerObjetoFuente + f) + " 0 R";
    }
    recursos += " >> >>";

    for (std::size_t i = 0; i < totalPaginas; ++i) {
        const std::size_t numeroPagina = objetoPagina(i);
        abrirObjeto(numeroPagina);
        pdf += "<< /Type /Page /Parent " + std::to_string(kObjetoPaginas) + " 0 R /MediaBox [0 0 " +
               std::to_string(kAnchoPagina) + " " + std::to_string(kAltoPagina) + "] /Resources " + recursos +
               " /Contents " + std::to_string(numeroPagina + 1) + " 0 R >>\nendobj\n";

        const std::string pie = "ElectroAgenda - " + tituloDocumento + " - Página " + std::to_string(i + 1) + " de " +
                                std::to_string(totalPaginas);
        const std::string contenido = paginas[i] + "BT /F1 8 Tf " + std::to_string(kMargen) + " " +
                                      std::to_string(kMargen - 18) + " Td (" + escaparCadena(aWinAnsi(pie)) +
                                      ") Tj ET\n";
        abrirObjeto(numeroPagina + 1);
        pdf += "<< /Length " + std::to_string(contenido.size()) + " >>\nstream\n" + contenido + "\nendstream\nendobj\n";
    }

    const std::size_t inicioXref = pdf.size();
    pdf += "xref\n0 " + std::to_string(totalObjetos + 1) + "\n0000000000 65535 f \n";
    for (std::size_t numero = 1; numero <= totalObjetos; ++numero) {
        pdf += numeroConCeros(posiciones[numero]) + " 00000 n \n";  // Cada entrada mide 20 bytes.
    }
    pdf += "trailer\n<< /Size " + std::to_string(totalObjetos + 1) + " /Root " + std::to_string(kObjetoCatalogo) +
           " 0 R /Info " + std::to_string(kObjetoInfo) + " 0 R >>\nstartxref\n" + std::to_string(inicioXref) +
           "\n%%EOF\n";
    return pdf;
}

}  // namespace electroagenda
