/**
 * @file ResultadoAcceso.h
 * @brief Resultado de un intento de inicio de sesión.
 */
#ifndef ELECTROAGENDA_CONTROL_RESULTADO_ACCESO_H
#define ELECTROAGENDA_CONTROL_RESULTADO_ACCESO_H

#include <cstdint>

namespace electroagenda {

/** @brief <<enumeration>> Resultado de AutenticacionController::iniciarSesion. */
enum class ResultadoAcceso : std::uint8_t { EXITOSO, CREDENCIALES_INVALIDAS, ACCESO_BLOQUEADO };

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_RESULTADO_ACCESO_H
