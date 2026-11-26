/**
 * @file AutenticacionController.cpp
 * @brief Implementación de AutenticacionController.
 */
#include "electroagenda/control/AutenticacionController.h"

#include "electroagenda/entity/ErrorDeNegocio.h"

namespace electroagenda {

AutenticacionController::AutenticacionController(IRepositorioPropietarios& repositorio,
                                                 std::chrono::milliseconds limiteInactividad,
                                                 std::chrono::milliseconds duracionBloqueo)
    : repositorio(repositorio),
      ultimaActividad(Reloj::now()),
      bloqueadoHasta(Reloj::now()),
      limiteInactividad(limiteInactividad),
      duracionBloqueo(duracionBloqueo) {}

bool AutenticacionController::existeCuenta() const {
    return repositorio.existeAlguno();
}

void AutenticacionController::crearCuenta(const std::string& nombre, const std::string& usuario,
                                          const std::string& contrasena) {
    if (repositorio.buscarPorUsuario(usuario).has_value()) {
        throw ErrorDeNegocio("El usuario \"" + usuario + "\" ya existe.");
    }
    repositorio.guardar(Propietario::crear(repositorio.siguienteId(), nombre, usuario, contrasena));
}

ResultadoAcceso AutenticacionController::iniciarSesion(const std::string& usuario, const std::string& contrasena) {
    if (Reloj::now() < bloqueadoHasta) {
        return ResultadoAcceso::ACCESO_BLOQUEADO;
    }
    const auto propietario = repositorio.buscarPorUsuario(usuario);
    if (propietario.has_value() && propietario->verificarContrasena(contrasena)) {
        propietarioActivo = propietario;
        intentosFallidos = 0;
        registrarActividad();
        return ResultadoAcceso::EXITOSO;
    }
    ++intentosFallidos;
    if (intentosFallidos >= MAX_INTENTOS) {
        intentosFallidos = 0;
        bloqueadoHasta = Reloj::now() + duracionBloqueo;
        return ResultadoAcceso::ACCESO_BLOQUEADO;
    }
    return ResultadoAcceso::CREDENCIALES_INVALIDAS;
}

bool AutenticacionController::sesionVigente() {
    if (!propietarioActivo.has_value()) {
        return false;
    }
    if (Reloj::now() - ultimaActividad > limiteInactividad) {
        cerrarSesion();
        return false;
    }
    return true;
}

void AutenticacionController::registrarActividad() {
    ultimaActividad = Reloj::now();
}

void AutenticacionController::cerrarSesion() {
    propietarioActivo.reset();
}

int AutenticacionController::segundosDeBloqueoRestantes() const {
    const auto restante = std::chrono::duration_cast<std::chrono::seconds>(bloqueadoHasta - Reloj::now());
    return restante.count() > 0 ? static_cast<int>(restante.count()) : 0;
}

const Propietario& AutenticacionController::getPropietarioActivo() const {
    if (!propietarioActivo.has_value()) {
        throw ErrorDeNegocio("No hay una sesion activa.");
    }
    return *propietarioActivo;
}

}  // namespace electroagenda
