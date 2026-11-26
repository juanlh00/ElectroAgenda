/**
 * @file AutenticacionController.h
 * @brief Caso de uso CU-01: crear la cuenta e iniciar sesión.
 */
#ifndef ELECTROAGENDA_CONTROL_AUTENTICACION_CONTROLLER_H
#define ELECTROAGENDA_CONTROL_AUTENTICACION_CONTROLLER_H

#include <chrono>
#include <optional>
#include <string>

#include "electroagenda/control/ResultadoAcceso.h"
#include "electroagenda/entity/Propietario.h"
#include "electroagenda/repository/IRepositorioPropietarios.h"

namespace electroagenda {

/**
 * @brief <<control>> Gestiona la cuenta del propietario, el inicio de sesión, el bloqueo
 *        por intentos fallidos y la expiración de la sesión por inactividad (RNF-01).
 */
class AutenticacionController final {
public:
    static constexpr int MAX_INTENTOS = 3;
    static constexpr int MINUTOS_INACTIVIDAD = 15;
    static constexpr int SEGUNDOS_BLOQUEO = 60;

    /**
     * @param limiteInactividad Tiempo sin actividad tras el cual expira la sesión.
     * @param duracionBloqueo   Tiempo de bloqueo tras MAX_INTENTOS fallidos.
     *        Ambos son configurables para poder probarlos sin esperar minutos.
     */
    explicit AutenticacionController(
        IRepositorioPropietarios& repositorio,
        std::chrono::milliseconds limiteInactividad = std::chrono::minutes(MINUTOS_INACTIVIDAD),
        std::chrono::milliseconds duracionBloqueo = std::chrono::seconds(SEGUNDOS_BLOQUEO));

    AutenticacionController(const AutenticacionController&) = delete;
    AutenticacionController& operator=(const AutenticacionController&) = delete;
    AutenticacionController(AutenticacionController&&) = delete;
    AutenticacionController& operator=(AutenticacionController&&) = delete;
    ~AutenticacionController() = default;

    [[nodiscard]] bool existeCuenta() const;

    /** @throws ErrorDeNegocio si el usuario ya existe o los datos no cumplen las reglas. */
    void crearCuenta(const std::string& nombre, const std::string& usuario, const std::string& contrasena);

    /** @brief Valida las credenciales y aplica el bloqueo tras MAX_INTENTOS fallidos. */
    [[nodiscard]] ResultadoAcceso iniciarSesion(const std::string& usuario, const std::string& contrasena);

    /** @brief Indica si hay sesión activa; si expiró por inactividad, la cierra. */
    [[nodiscard]] bool sesionVigente();

    void registrarActividad();
    void cerrarSesion();

    [[nodiscard]] int intentosRestantes() const { return MAX_INTENTOS - intentosFallidos; }
    [[nodiscard]] int segundosDeBloqueoRestantes() const;

    /** @throws ErrorDeNegocio si no hay sesión activa. */
    [[nodiscard]] const Propietario& getPropietarioActivo() const;

private:
    using Reloj = std::chrono::steady_clock;

    IRepositorioPropietarios& repositorio;
    std::optional<Propietario> propietarioActivo;
    Reloj::time_point ultimaActividad;
    Reloj::time_point bloqueadoHasta;
    int intentosFallidos = 0;
    std::chrono::milliseconds limiteInactividad;
    std::chrono::milliseconds duracionBloqueo;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_CONTROL_AUTENTICACION_CONTROLLER_H
