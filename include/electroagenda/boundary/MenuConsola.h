/**
 * @file MenuConsola.h
 * @brief Interfaz de usuario de consola de ElectroAgenda.
 */
#ifndef ELECTROAGENDA_BOUNDARY_MENU_CONSOLA_H
#define ELECTROAGENDA_BOUNDARY_MENU_CONSOLA_H

#include <string>

#include "electroagenda/boundary/LectorEntrada.h"
#include "electroagenda/control/AlertaController.h"
#include "electroagenda/control/AutenticacionController.h"
#include "electroagenda/control/InventarioController.h"
#include "electroagenda/control/MantenimientoController.h"
#include "electroagenda/control/ReporteController.h"
#include "electroagenda/entity/Fecha.h"
#include "electroagenda/entity/PanelAlertas.h"
#include "electroagenda/repository/BitacoraErrores.h"

namespace electroagenda {

/**
 * @brief <<boundary>> Menú principal y pantallas de la aplicación.
 *
 * Solo conversa con los controladores (capa control); nunca accede a los repositorios.
 * Cada pantalla corresponde a un caso de uso del diagrama de casos de uso.
 */
class MenuConsola final {
public:
    /**
     * @brief Recibe los controladores ya construidos (inyección de dependencias desde main).
     * @param bitacora Destino del detalle técnico de los errores; al usuario solo se le muestra un mensaje claro.
     */
    MenuConsola(AutenticacionController& autenticacion, InventarioController& inventario,
                MantenimientoController& mantenimiento, AlertaController& alertas, ReporteController& reportes,
                BitacoraErrores& bitacora);

    MenuConsola(const MenuConsola&) = delete;
    MenuConsola& operator=(const MenuConsola&) = delete;
    MenuConsola(MenuConsola&&) = delete;
    MenuConsola& operator=(MenuConsola&&) = delete;
    ~MenuConsola() = default;

    /** @brief Ciclo principal: acceso, menú y despacho de opciones hasta que el usuario sale. */
    void ejecutar();

private:
    AutenticacionController& autenticacion;
    InventarioController& inventario;
    MantenimientoController& mantenimiento;
    AlertaController& alertas;
    ReporteController& reportes;
    BitacoraErrores& bitacora;
    LectorEntrada lector;

    // Pantallas (una por caso de uso).
    bool pantallaAcceso();                      // CU-01
    void pantallaCrearCuenta();                 // CU-01 <<extend>>
    void pantallaRegistrarEquipo();             // CU-02
    void pantallaInventario();                  // RF-04
    void pantallaProgramarTarea(int idEquipo);  // CU-03 (kPedirEquipo = el usuario elige el equipo)
    void pantallaPanelAlertas();                // CU-04
    void pantallaPosponerAlerta(const PanelAlertas& panel, const Fecha& hoy);  // CU-08 (extiende CU-04)
    void pantallaRegistrarServicio();                                          // CU-05
    void pantallaHistorial();                                                  // CU-06
    void pantallaDarDeBaja();                                                  // CU-07
    void pantallaReporteCostos();                                              // CU-10
    void pantallaHojaDeVida();                                                 // CU-09

    // Apoyo.
    [[nodiscard]] int mostrarMenuPrincipal();
    void ejecutarOpcion(int opcion);
    void mostrarResumenAlertas();
    [[nodiscard]] std::string seleccionarTipoEquipo();
    [[nodiscard]] int seleccionarEquipo(bool incluirDadosDeBaja = false);
    [[nodiscard]] int seleccionarTecnico();
    [[nodiscard]] int seleccionarTareaCumplida(const Electrodomestico& equipo, TipoServicio tipo);
    void programarUnaTarea(int idEquipo, const Electrodomestico& equipo);
    void mostrarCostos(const Electrodomestico& equipo);
};

}  // namespace electroagenda

#endif  // ELECTROAGENDA_BOUNDARY_MENU_CONSOLA_H
