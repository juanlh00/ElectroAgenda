/**
 * @file BitacoraErrores.cpp
 * @brief Implementación de BitacoraErrores.
 */
#include "electroagenda/repository/BitacoraErrores.h"

#include <array>
#include <ctime>
#include <fstream>
#include <system_error>
#include <utility>

namespace electroagenda {

namespace {

std::string marcaDeTiempo() {
    const std::time_t ahora = std::time(nullptr);
    std::tm local{};
#ifdef _MSC_VER
    localtime_s(&local, &ahora);
#else
    local = *std::localtime(&ahora);  // Portable en g++ (Linux) y MinGW (Windows).
#endif
    std::array<char, 20> texto{};
    const std::size_t escritos = std::strftime(texto.data(), texto.size(), "%Y-%m-%d %H:%M:%S", &local);
    return {texto.data(), escritos};
}

std::string enUnaLinea(std::string texto) {
    for (char& caracter : texto) {
        if (caracter == '\n' || caracter == '\r') {
            caracter = ' ';
        }
    }
    return texto;
}

}  // namespace

BitacoraErrores::BitacoraErrores(std::filesystem::path ruta) : ruta(std::move(ruta)) {}

void BitacoraErrores::registrar(const std::string& origen, const std::string& detalle) noexcept {
    try {
        std::error_code error;
        if (ruta.has_parent_path()) {
            std::filesystem::create_directories(ruta.parent_path(), error);
        }
        std::ofstream archivo(ruta, std::ios::app);
        archivo << marcaDeTiempo() << " | " << enUnaLinea(origen) << " | " << enUnaLinea(detalle) << '\n';
    } catch (...) {  // NOLINT(bugprone-empty-catch): la bitácora nunca debe ocultar el error original.
    }
}

}  // namespace electroagenda
