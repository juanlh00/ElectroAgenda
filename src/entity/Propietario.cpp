/**
 * @file Propietario.cpp
 * @brief Implementación de la entidad Propietario.
 */
#include "electroagenda/entity/Propietario.h"

#include <cctype>
#include <utility>

#include "electroagenda/entity/ErrorDeNegocio.h"
#include "electroagenda/util/Sha256.h"

namespace electroagenda {

namespace {

constexpr std::size_t kLongitudMinimaUsuario = 4;
constexpr std::size_t kLongitudMaximaUsuario = 20;

bool esLetra(char caracter) {
    return std::isalpha(static_cast<unsigned char>(caracter)) != 0;
}

bool esDigito(char caracter) {
    return std::isdigit(static_cast<unsigned char>(caracter)) != 0;
}

void validarUsuario(const std::string& usuario) {
    if (usuario.size() < kLongitudMinimaUsuario || usuario.size() > kLongitudMaximaUsuario) {
        throw ErrorDeNegocio("El usuario debe tener entre 4 y 20 caracteres.");
    }
    for (char caracter : usuario) {
        if (!esLetra(caracter) && !esDigito(caracter)) {
            throw ErrorDeNegocio("El usuario solo puede tener letras y numeros, sin espacios.");
        }
    }
}

}  // namespace

Propietario::Propietario(int id, std::string nombre, std::string usuario, std::string sal, std::string hashContrasena)
    : id(id),
      nombre(std::move(nombre)),
      usuario(std::move(usuario)),
      sal(std::move(sal)),
      hashContrasena(std::move(hashContrasena)) {}

void Propietario::validarContrasena(const std::string& contrasena) {
    bool tieneLetra = false;
    bool tieneDigito = false;
    for (char caracter : contrasena) {
        tieneLetra = tieneLetra || esLetra(caracter);
        tieneDigito = tieneDigito || esDigito(caracter);
    }
    const bool longitudSuficiente = static_cast<int>(contrasena.size()) >= LONGITUD_MINIMA_CONTRASENA;
    if (!longitudSuficiente || !tieneLetra || !tieneDigito) {
        throw ErrorDeNegocio("La contrasena debe tener al menos 8 caracteres, con letras y numeros.");
    }
}

Propietario Propietario::crear(int id, const std::string& nombre, const std::string& usuario,
                               const std::string& contrasena) {
    if (nombre.empty()) {
        throw ErrorDeNegocio("El nombre del propietario es obligatorio.");
    }
    validarUsuario(usuario);
    validarContrasena(contrasena);
    std::string sal = Sha256::generarSalHex(BYTES_SAL);
    std::string hash = Sha256::calcularHex(sal + contrasena);
    return Propietario(id, nombre, usuario, std::move(sal), std::move(hash));
}

bool Propietario::verificarContrasena(const std::string& contrasena) const {
    return Sha256::calcularHex(sal + contrasena) == hashContrasena;
}

}  // namespace electroagenda
