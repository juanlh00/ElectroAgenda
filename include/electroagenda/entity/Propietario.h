/**
 * @file Propietario.h
 * @brief Entidad Propietario: usuario del sistema y dueño del hogar.
 */
#ifndef ELECTROAGENDA_ENTITY_PROPIETARIO_H
#define ELECTROAGENDA_ENTITY_PROPIETARIO_H

#include <string>

namespace electroagenda {

/**
 * @brief <<entity>> Cuenta del propietario del hogar.
 *
 * La contraseña nunca se guarda en texto plano: se conserva una sal aleatoria y el
 * resumen SHA-256 de (sal + contraseña).
 */
class Propietario final {
public:
    static constexpr int LONGITUD_MINIMA_CONTRASENA = 8;
    static constexpr int BYTES_SAL = 16;

    /** @brief Reconstruye una cuenta existente (uso de la capa repository). */
    Propietario(int id, std::string nombre, std::string usuario, std::string sal, std::string hashContrasena);

    /**
     * @brief Crea una cuenta nueva generando la sal y el hash de la contraseña.
     * @throws ErrorDeNegocio si el nombre, el usuario o la contraseña no cumplen las reglas.
     */
    [[nodiscard]] static Propietario crear(int id, const std::string& nombre, const std::string& usuario,
                                           const std::string& contrasena);

    /**
     * @brief Valida la política de contraseñas (mínimo 8 caracteres, con letras y números).
     * @throws ErrorDeNegocio si la contraseña no cumple la política.
     */
    static void validarContrasena(const std::string& contrasena);

    /** @brief Indica si @p contrasena corresponde al hash almacenado. */
    [[nodiscard]] bool verificarContrasena(const std::string& contrasena) const;

    [[nodiscard]] int getId() const { return id; }
    [[nodiscard]] const std::string& getNombre() const { return nombre; }
    [[nodiscard]] const std::string& getUsuario() const { return usuario; }
    [[nodiscard]] const std::string& getSal() const { return sal; }
    [[nodiscard]] const std::string& getHashContrasena() const { return hashContrasena; }

private:
    int id;
    std::string nombre;
    std::string usuario;
    std::string sal;
    std::string hashContrasena;
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_PROPIETARIO_H
