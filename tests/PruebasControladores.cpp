/**
 * @file PruebasControladores.cpp
 * @brief Pruebas de la capa control usando repositorios en memoria (dobles de prueba).
 */
#include <chrono>
#include <thread>

#include "MarcoPruebas.h"
#include "dobles/RepositoriosEnMemoria.h"
#include "electroagenda/control/AlertaController.h"
#include "electroagenda/control/AutenticacionController.h"
#include "electroagenda/control/InventarioController.h"
#include "electroagenda/control/MantenimientoController.h"
#include "electroagenda/control/ReporteController.h"
#include "electroagenda/repository/CatalogoPlantillas.h"

namespace pruebas {

using electroagenda::AlertaController;
using electroagenda::AutenticacionController;
using electroagenda::CatalogoPlantillas;
using electroagenda::Electrodomestico;
using electroagenda::EstadoTarea;
using electroagenda::Fecha;
using electroagenda::InventarioController;
using electroagenda::MantenimientoController;
using electroagenda::PanelAlertas;
using electroagenda::RegistroServicio;
using electroagenda::ReporteController;
using electroagenda::ResultadoAcceso;
using electroagenda::TipoServicio;

namespace {

void pruebasInventario() {
    seccion("InventarioController (CU-02, CU-07)");
    RepositorioElectrodomesticosEnMemoria repositorio;
    const CatalogoPlantillas catalogo;
    InventarioController inventario(repositorio, catalogo);

    const int id = inventario.registrarElectrodomestico("Lavadora", "Samsung", "WF45", "SN-778", "Patio",
                                                        Fecha(2025, 6, 15), Fecha(2026, 12, 15));
    verificar(id == 1 && repositorio.guardados == 1, "Registra el equipo, le asigna el codigo 1 y lo persiste");
    verificar(lanzaErrorDeNegocio([&inventario] {
                  (void)inventario.registrarElectrodomestico("Lavadora", "LG", "", "SN-778", "", Fecha(2025, 1, 1),
                                                             std::nullopt);
              }),
              "Rechaza un numero de serie repetido");
    verificar(lanzaErrorDeNegocio([&inventario] {
                  (void)inventario.registrarElectrodomestico("Estufa", "Haceb", "", "", "", Fecha::hoy().sumarDias(1),
                                                             std::nullopt);
              }),
              "Rechaza una fecha de compra posterior a hoy");
    inventario.darDeBaja(id);
    verificar(inventario.listarActivos().empty() && repositorio.buscarPorId(id).has_value(),
              "Dar de baja lo saca del inventario activo y conserva su registro");
    const auto todos = inventario.listarTodos();
    verificar(todos.size() == 1 && !todos.front().estaActivo(),
              "El equipo dado de baja sigue disponible para consultar su historial (HU-10)");
}

void pruebasMantenimiento() {
    seccion("MantenimientoController (CU-03, CU-05, CU-06)");
    RepositorioElectrodomesticosEnMemoria equipos;
    RepositorioTecnicosEnMemoria tecnicos;
    const CatalogoPlantillas catalogo;
    MantenimientoController mantenimiento(equipos, tecnicos, catalogo);
    equipos.guardar(Electrodomestico(1, "Lavadora", "Samsung", "WF45", "", "Patio", Fecha(2025, 6, 15), std::nullopt));

    verificar(mantenimiento.sugerirTareas(1).size() == 3, "Sugiere 3 tareas para una lavadora");
    const auto tarea = mantenimiento.programarTarea(1, "Descalcificar y limpiar el tambor", 30, Fecha(2026, 10, 1));
    verificar(tarea.calcularProximaFecha() == Fecha(2026, 10, 31), "Programa la tarea con proxima fecha 2026-10-31");

    const auto tecnico = mantenimiento.registrarTecnico("Servitec Medellin", "3001234567");
    const auto servicio = mantenimiento.registrarServicio(1, Fecha(2026, 11, 25), TipoServicio::PREVENTIVO,
                                                          "Descalcificacion", 60000, tarea.getId(), tecnico->getId());
    const auto equipo = mantenimiento.consultarHistorial(1);
    verificar(
        servicio.cumpleTarea() && equipo.buscarTarea(tarea.getId())->calcularProximaFecha() == Fecha(2026, 12, 25),
        "El servicio preventivo actualiza y persiste el plan (proxima 2026-12-25)");
    verificar(lanzaErrorDeNegocio([&mantenimiento] {
                  (void)mantenimiento.registrarServicio(1, Fecha(2026, 11, 1), TipoServicio::CORRECTIVO, "Fuga", 0,
                                                        RegistroServicio::SIN_TAREA, 99);
              }),
              "Rechaza un tecnico inexistente");
    verificar(lanzaErrorDeNegocio([&mantenimiento] {
                  (void)mantenimiento.registrarServicio(1, Fecha::hoy().sumarDias(1), TipoServicio::CORRECTIVO, "Fuga",
                                                        0, RegistroServicio::SIN_TAREA, 0);
              }),
              "Rechaza un servicio con fecha posterior a hoy");
}

void pruebasAlertas() {
    seccion("AlertaController (CU-04)");
    RepositorioElectrodomesticosEnMemoria equipos;
    Electrodomestico nevera(1, "Refrigerador", "Haceb", "", "", "Cocina", Fecha(2025, 12, 1), Fecha(2026, 12, 10));
    (void)nevera.agregarTarea("Limpiar serpentines del condensador", 180, Fecha(2026, 5, 1));     // Vence 2026-10-28.
    (void)nevera.agregarTarea("Revisar y limpiar empaques de la puerta", 90, Fecha(2026, 9, 1));  // Vence 2026-11-30.
    (void)nevera.agregarTarea("Cambiar filtro de agua", 180, Fecha(2026, 11, 1));                 // Vence 2027-04-30.
    equipos.guardar(nevera);
    Electrodomestico deBaja(2, "Estufa", "Mabe", "", "", "", Fecha(2020, 1, 1), std::nullopt);
    (void)deBaja.agregarTarea("Limpiar quemadores e inyectores", 60, Fecha(2020, 1, 1));
    deBaja.darDeBaja();
    equipos.guardar(deBaja);

    AlertaController controlador(equipos);
    const PanelAlertas panel = controlador.generarPanel(Fecha(2026, 11, 25));
    verificar(panel.contar(EstadoTarea::VENCIDA) == 1, "1 tarea vencida (el equipo dado de baja no genera alertas)");
    verificar(panel.contar(EstadoTarea::PROXIMA) == 2, "1 tarea proxima + 1 garantia por vencer");
    verificar(panel.getTareasAlDia() == 1, "1 tarea al dia");
    verificar(panel.getAlertas().front()->getDiasRestantes() < 0, "La alerta mas urgente aparece primero");
}

void pruebasPosponerAlertas() {
    seccion("Posponer alertas (CU-08, HU-14)");
    RepositorioElectrodomesticosEnMemoria equipos;
    RepositorioTecnicosEnMemoria tecnicos;
    const CatalogoPlantillas catalogo;
    MantenimientoController mantenimiento(equipos, tecnicos, catalogo);
    AlertaController alertas(equipos);
    Electrodomestico lavadora(1, "Lavadora", "Samsung", "WW90", "", "Patio", Fecha(2025, 6, 15), std::nullopt);
    const int idTarea = lavadora.agregarTarea("Limpiar filtro de la bomba", 30, Fecha(2026, 10, 31)).getId();
    equipos.guardar(lavadora);
    const Fecha hoy(2026, 11, 25);

    (void)mantenimiento.posponerTarea(1, idTarea, 10, hoy);
    const PanelAlertas durante = alertas.generarPanel(Fecha(2026, 12, 1));
    verificar(durante.estaVacio() && durante.getTareasPospuestas() == 1,
              "Mientras esta pospuesta no aparece y el panel la cuenta como pospuesta");
    const PanelAlertas despues = alertas.generarPanel(Fecha(2026, 12, 5));
    verificar(despues.contar(EstadoTarea::VENCIDA) == 1 && despues.getTareasPospuestas() == 0,
              "El 2026-12-05 vuelve al panel como VENCIDA");
    verificar(lanzaErrorDeNegocio([&mantenimiento, &hoy] { (void)mantenimiento.posponerTarea(1, 99, 5, hoy); }),
              "Rechaza una tarea inexistente");

    (void)mantenimiento.registrarServicio(1, hoy, TipoServicio::PREVENTIVO, "Limpieza del filtro", 40000, idTarea, 0);
    verificar(!mantenimiento.consultarHistorial(1).buscarTarea(idTarea)->getPospuestaHasta().has_value(),
              "El servicio preventivo que cumple la tarea elimina la posposicion");
}

void pruebasAutenticacion() {
    seccion("AutenticacionController (CU-01, RNF-01)");
    RepositorioPropietariosEnMemoria repositorio;
    const auto limite = std::chrono::milliseconds(300);
    AutenticacionController autenticacion(repositorio, limite, limite);
    autenticacion.crearCuenta("Juan", "juan01", "Clave2026");
    verificar(autenticacion.existeCuenta(), "Crea la cuenta del propietario");
    verificar(lanzaErrorDeNegocio([&autenticacion] { autenticacion.crearCuenta("Otro", "juan01", "Clave2027"); }),
              "Rechaza un usuario repetido");
    verificar(autenticacion.iniciarSesion("juan01", "mala1234") == ResultadoAcceso::CREDENCIALES_INVALIDAS,
              "Primer intento fallido");
    (void)autenticacion.iniciarSesion("juan01", "mala1234");
    verificar(autenticacion.iniciarSesion("juan01", "mala1234") == ResultadoAcceso::ACCESO_BLOQUEADO,
              "El tercer intento fallido bloquea el acceso");
    verificar(autenticacion.iniciarSesion("juan01", "Clave2026") == ResultadoAcceso::ACCESO_BLOQUEADO,
              "Durante el bloqueo ni la clave correcta entra");
    std::this_thread::sleep_for(limite + std::chrono::milliseconds(50));
    verificar(autenticacion.iniciarSesion("juan01", "Clave2026") == ResultadoAcceso::EXITOSO,
              "Al terminar el bloqueo la clave correcta entra");
    verificar(autenticacion.sesionVigente(), "La sesion esta vigente tras iniciar");
    std::this_thread::sleep_for(limite + std::chrono::milliseconds(50));
    verificar(!autenticacion.sesionVigente(), "La sesion expira por inactividad");
}

void pruebasReportes() {
    seccion("ReporteController (CU-10, HU-12)");
    RepositorioElectrodomesticosEnMemoria repositorio;
    Electrodomestico activo(1, "Nevera", "LG", "", "", "Cocina", Fecha(2024, 1, 10), std::nullopt);
    (void)activo.registrarServicio(Fecha(2026, 3, 5), TipoServicio::PREVENTIVO, "Limpieza", 50000.0,
                                   RegistroServicio::SIN_TAREA, nullptr);
    Electrodomestico deBaja(2, "Estufa", "Haceb", "", "", "Cocina", Fecha(2020, 1, 1), std::nullopt);
    (void)deBaja.registrarServicio(Fecha(2026, 2, 1), TipoServicio::CORRECTIVO, "Cambio de perilla", 30000.0,
                                   RegistroServicio::SIN_TAREA, nullptr);
    deBaja.darDeBaja();
    repositorio.guardar(activo);
    repositorio.guardar(deBaja);
    RepositorioDocumentosEnMemoria documentos;
    const ReporteController reportes(repositorio, documentos);

    const auto reporte = reportes.generarReporteCostos(Fecha(2026, 1, 1), Fecha(2026, 12, 31));
    verificar(reporte.getLineas().size() == 2 && reporte.getTotalGeneral() == 80000.0,
              "El reporte incluye los equipos dados de baja con servicios en el periodo");
    verificar(!reporte.getLineas()[1].equipoActivo, "El equipo dado de baja queda marcado en su linea");
    verificar(lanzaErrorDeNegocio(
                  [&reportes] { (void)reportes.generarReporteCostos(Fecha(2026, 12, 31), Fecha(2026, 1, 1)); }),
              "Rechaza un periodo invertido");
}

}  // namespace

void ejecutarPruebasControladores() {
    pruebasInventario();
    pruebasMantenimiento();
    pruebasAlertas();
    pruebasPosponerAlertas();
    pruebasAutenticacion();
    pruebasReportes();
}

}  // namespace pruebas
