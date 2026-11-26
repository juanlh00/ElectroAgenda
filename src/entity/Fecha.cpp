/**
 * @file Fecha.cpp
 * @brief Implementación de Fecha. Usa los algoritmos days_from_civil y civil_from_days
 *        (H. Hinnant) para convertir entre fecha civil y número de día.
 */
#include "electroagenda/entity/Fecha.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <optional>
#include <string>

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

namespace {

constexpr long long kDiasHastaEpoca = 719468;  // Días entre 0000-03-01 y 1970-01-01.
constexpr long long kDiasPorEra = 146097;      // Días en un ciclo gregoriano de 400 años.
constexpr char kFormatoInvalido[] = "Formato de fecha invalido. Use AAAA-MM-DD.";

bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

int diasDelMes(int anio, int mes) {
    static constexpr int kDias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && esBisiesto(anio)) {
        return 29;
    }
    return kDias[mes - 1];
}

bool esDigito(char caracter) {
    return caracter >= '0' && caracter <= '9';
}

}  // namespace

/**
 * @brief Fecha fijada en la variable de entorno ELECTROAGENDA_HOY (modo demostración).
 * @return std::nullopt si la variable no existe o no contiene una fecha válida.
 */
std::optional<Fecha> Fecha::leerFechaDeDemostracion() {
    const char* valor = std::getenv("ELECTROAGENDA_HOY");  // NOLINT(concurrency-mt-unsafe)
    if (valor == nullptr) {
        return std::nullopt;
    }
    try {
        return desdeTexto(valor);
    } catch (const ErrorDeNegocio&) {
        return std::nullopt;  // Valor inválido: se usa el reloj del sistema.
    }
}

Fecha::Fecha(int anio, int mes, int dia) : anio(anio), mes(mes), dia(dia) {
    if (!esValida(anio, mes, dia)) {
        throw ErrorDeNegocio("La fecha no existe en el calendario.");
    }
}

bool Fecha::esValida(int anio, int mes, int dia) {
    if (anio < ANIO_MINIMO || anio > ANIO_MAXIMO) {
        return false;
    }
    if (mes < 1 || mes > 12) {
        return false;
    }
    return dia >= 1 && dia <= diasDelMes(anio, mes);
}

Fecha Fecha::desdeTexto(const std::string& texto) {
    constexpr std::size_t kLongitud = 10;
    if (texto.size() != kLongitud || texto[4] != '-' || texto[7] != '-') {
        throw ErrorDeNegocio(kFormatoInvalido);
    }
    for (std::size_t i = 0; i < texto.size(); ++i) {
        if (i != 4 && i != 7 && !esDigito(texto[i])) {
            throw ErrorDeNegocio(kFormatoInvalido);
        }
    }
    // Los dígitos ya se validaron, por lo que std::stoi no puede fallar.
    const int anio = std::stoi(texto.substr(0, 4));
    const int mes = std::stoi(texto.substr(5, 2));
    const int dia = std::stoi(texto.substr(8, 2));
    if (!esValida(anio, mes, dia)) {
        throw ErrorDeNegocio("La fecha " + texto + " no existe en el calendario.");
    }
    return Fecha(anio, mes, dia);
}

Fecha Fecha::hoy() {
    if (const auto fechaFijada = leerFechaDeDemostracion(); fechaFijada.has_value()) {
        return *fechaFijada;
    }
    const std::time_t ahora = std::time(nullptr);
    std::tm local{};
#ifdef _MSC_VER
    localtime_s(&local, &ahora);
#else
    local = *std::localtime(&ahora);  // Portable en g++ (Linux) y MinGW (Windows).
#endif
    return Fecha(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

long long Fecha::aDiasSerial() const {
    const int y = anio - (mes <= 2 ? 1 : 0);
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const long long anioDeEra = y - era * 400;
    const int mesDesdeMarzo = mes > 2 ? mes - 3 : mes + 9;
    const long long diaDelAnio = (153 * mesDesdeMarzo + 2) / 5 + dia - 1;
    const long long diaDeEra = anioDeEra * 365 + anioDeEra / 4 - anioDeEra / 100 + diaDelAnio;
    return era * kDiasPorEra + diaDeEra - kDiasHastaEpoca;
}

Fecha Fecha::desdeDiasSerial(long long dias) {
    dias += kDiasHastaEpoca;
    const long long era = (dias >= 0 ? dias : dias - (kDiasPorEra - 1)) / kDiasPorEra;
    const long long diaDeEra = dias - era * kDiasPorEra;
    const long long anioDeEra = (diaDeEra - diaDeEra / 1460 + diaDeEra / 36524 - diaDeEra / 146096) / 365;
    const long long diaDelAnio = diaDeEra - (365 * anioDeEra + anioDeEra / 4 - anioDeEra / 100);
    const long long mesDesdeMarzo = (5 * diaDelAnio + 2) / 153;
    const int diaResultado = static_cast<int>(diaDelAnio - (153 * mesDesdeMarzo + 2) / 5 + 1);
    const int mesResultado = static_cast<int>(mesDesdeMarzo < 10 ? mesDesdeMarzo + 3 : mesDesdeMarzo - 9);
    const int anioResultado = static_cast<int>(anioDeEra + era * 400 + (mesResultado <= 2 ? 1 : 0));
    return Fecha(anioResultado, mesResultado, diaResultado);
}

Fecha Fecha::sumarDias(int dias) const {
    return desdeDiasSerial(aDiasSerial() + dias);
}

int Fecha::diasHasta(const Fecha& otra) const {
    return static_cast<int>(otra.aDiasSerial() - aDiasSerial());
}

std::string Fecha::aTexto() const {
    char buffer[11];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", anio, mes, dia);
    return std::string(buffer);
}

bool Fecha::operator==(const Fecha& otra) const {
    return anio == otra.anio && mes == otra.mes && dia == otra.dia;
}

bool Fecha::operator<(const Fecha& otra) const {
    if (anio != otra.anio) {
        return anio < otra.anio;
    }
    if (mes != otra.mes) {
        return mes < otra.mes;
    }
    return dia < otra.dia;
}

}  // namespace electroagenda
