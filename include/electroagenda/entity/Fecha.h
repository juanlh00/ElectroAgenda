/**
 * @file Fecha.h
 * @brief Tipo de dato Fecha (AAAA-MM-DD) con aritmética de días.
 */
#ifndef ELECTROAGENDA_ENTITY_FECHA_H
#define ELECTROAGENDA_ENTITY_FECHA_H

#include <optional>
#include <string>

namespace electroagenda {

/**
 * @brief <<dataType>> Fecha del calendario gregoriano, inmutable y siempre válida.
 *
 * Solo se puede construir una fecha que exista en el calendario; cualquier otro
 * valor lanza ErrorDeNegocio.
 */
class Fecha final {
public:
    static constexpr int ANIO_MINIMO = 1950;
    static constexpr int ANIO_MAXIMO = 2100;

    /**
     * @brief Construye una fecha validada.
     * @throws ErrorDeNegocio si la fecha no existe en el calendario.
     */
    Fecha(int anio, int mes, int dia);

    /** @brief Indica si la combinación año-mes-día existe en el calendario. */
    [[nodiscard]] static bool esValida(int anio, int mes, int dia);

    /**
     * @brief Convierte un texto con formato estricto AAAA-MM-DD.
     * @throws ErrorDeNegocio si el formato es incorrecto o la fecha no existe.
     */
    [[nodiscard]] static Fecha desdeTexto(const std::string& texto);

    /**
     * @brief Fecha actual del sistema.
     *
     * Si la variable de entorno ELECTROAGENDA_HOY contiene una fecha válida, se usa
     * esa fecha (modo demostración para pruebas repetibles).
     */
    [[nodiscard]] static Fecha hoy();

    /** @brief Devuelve una nueva fecha desplazada la cantidad de días indicada. */
    [[nodiscard]] Fecha sumarDias(int dias) const;

    /** @brief Días transcurridos desde esta fecha hasta @p otra (negativo si @p otra es anterior). */
    [[nodiscard]] int diasHasta(const Fecha& otra) const;

    /** @brief Representación AAAA-MM-DD. */
    [[nodiscard]] std::string aTexto() const;

    [[nodiscard]] int getAnio() const { return anio; }
    [[nodiscard]] int getMes() const { return mes; }
    [[nodiscard]] int getDia() const { return dia; }

    bool operator==(const Fecha& otra) const;
    bool operator!=(const Fecha& otra) const { return !(*this == otra); }
    bool operator<(const Fecha& otra) const;
    bool operator<=(const Fecha& otra) const { return !(otra < *this); }
    bool operator>(const Fecha& otra) const { return otra < *this; }
    bool operator>=(const Fecha& otra) const { return !(*this < otra); }

private:
    int anio;
    int mes;
    int dia;

    [[nodiscard]] static std::optional<Fecha> leerFechaDeDemostracion();
    [[nodiscard]] long long aDiasSerial() const;
    [[nodiscard]] static Fecha desdeDiasSerial(long long dias);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_ENTITY_FECHA_H
