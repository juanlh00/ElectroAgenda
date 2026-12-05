/**
 * @file LectorEntrada.cpp
 * @brief Implementación de LectorEntrada.
 */
#include "electroagenda/boundary/LectorEntrada.h"

#include <cmath>
#include <cstdlib>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

namespace {

/** @brief Escribe un entero con punto como separador de miles (100000000 -> 100.000.000). */
std::string conSeparadorDeMiles(long long valor) {
    std::string digitos = std::to_string(valor < 0 ? -valor : valor);
    for (auto posicion = static_cast<long long>(digitos.size()) - 3; posicion > 0; posicion -= 3) {
        digitos.insert(static_cast<std::size_t>(posicion), ".");
    }
    return (valor < 0 ? "-" : "") + digitos;
}

std::string recortarEspacios(const std::string& texto) {
    const auto inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) {
        return "";
    }
    const auto fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

}  // namespace

LectorEntrada::LectorEntrada(std::istream& entrada, std::ostream& salida) : entrada(entrada), salida(salida) {}

std::string LectorEntrada::leerLinea(const std::string& etiqueta) {
    salida << etiqueta << ": " << std::flush;
    std::string linea;
    if (!std::getline(entrada, linea)) {
        throw FinDeEntrada();
    }
    return recortarEspacios(linea);
}

void LectorEntrada::avisarError(const std::string& mensaje) {
    salida << "  [!] " << mensaje << "\n";
}

std::string LectorEntrada::leerTexto(const std::string& etiqueta, bool obligatorio) {
    while (true) {
        std::string texto = leerLinea(etiqueta);
        if (!texto.empty() || !obligatorio) {
            return texto;
        }
        avisarError("Este dato es obligatorio.");
    }
}

int LectorEntrada::leerEntero(const std::string& etiqueta, int minimo, int maximo) {
    while (true) {
        const std::string texto = leerLinea(etiqueta);
        char* fin = nullptr;
        const long valor = std::strtol(texto.c_str(), &fin, 10);
        if (!texto.empty() && *fin == '\0' && valor >= minimo && valor <= maximo) {
            return static_cast<int>(valor);
        }
        avisarError("Ingrese un numero entero entre " + std::to_string(minimo) + " y " + std::to_string(maximo) + ".");
    }
}

double LectorEntrada::leerDecimal(const std::string& etiqueta, double minimo, double maximo) {
    while (true) {
        std::string texto = leerLinea(etiqueta);
        for (char& caracter : texto) {
            if (caracter == ',') {
                caracter = '.';  // Acepta coma decimal.
            }
        }
        char* fin = nullptr;
        const double valor = std::strtod(texto.c_str(), &fin);
        if (!texto.empty() && *fin == '\0' && std::isfinite(valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        avisarError("Ingrese un valor numerico entre " + conSeparadorDeMiles(static_cast<long long>(minimo)) + " y " +
                    conSeparadorDeMiles(static_cast<long long>(maximo)) + ".");
    }
}

Fecha LectorEntrada::leerFecha(const std::string& etiqueta) {
    while (true) {
        try {
            return Fecha::desdeTexto(leerLinea(etiqueta + " (AAAA-MM-DD)"));
        } catch (const ErrorDeNegocio& error) {
            avisarError(error.what());
        }
    }
}

Fecha LectorEntrada::leerFechaConValorPorDefecto(const std::string& etiqueta, const Fecha& porDefecto) {
    while (true) {
        const std::string texto = leerLinea(etiqueta + " (AAAA-MM-DD, Enter = " + porDefecto.aTexto() + ")");
        if (texto.empty()) {
            return porDefecto;
        }
        try {
            return Fecha::desdeTexto(texto);
        } catch (const ErrorDeNegocio& error) {
            avisarError(error.what());
        }
    }
}

std::optional<Fecha> LectorEntrada::leerFechaOpcional(const std::string& etiqueta) {
    while (true) {
        const std::string texto = leerLinea(etiqueta + " (AAAA-MM-DD, Enter si no aplica)");
        if (texto.empty()) {
            return std::nullopt;
        }
        try {
            return Fecha::desdeTexto(texto);
        } catch (const ErrorDeNegocio& error) {
            avisarError(error.what());
        }
    }
}

bool LectorEntrada::confirmar(const std::string& pregunta) {
    while (true) {
        const std::string respuesta = leerLinea(pregunta + " (s/n)");
        if (respuesta == "s" || respuesta == "S") {
            return true;
        }
        if (respuesta == "n" || respuesta == "N") {
            return false;
        }
        avisarError("Responda s o n.");
    }
}

}  // namespace electroagenda
