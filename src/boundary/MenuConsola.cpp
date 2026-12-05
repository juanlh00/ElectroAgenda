/**
 * @file MenuConsola.cpp
 * @brief Implementación de las pantallas de la consola.
 *
 * Los textos visibles se escriben sin tildes para que se lean bien en cualquier
 * terminal de Windows o Linux, independientemente de su codificación.
 */
#include "electroagenda/boundary/MenuConsola.h"

#include <algorithm>
#include <cstdint>
#include <exception>
#include <iomanip>
#include <iostream>
#include <optional>
#include <vector>

#include "electroagenda/boundary/FormatoConsola.h"
#include "electroagenda/entity/AlertaMantenimiento.h"
#include "electroagenda/entity/ErrorDeNegocio.h"
#include "electroagenda/repository/ErrorDePersistencia.h"

namespace electroagenda {

namespace {

/** @brief Opciones del menú principal (evita números mágicos en el switch). */
enum class OpcionMenu : std::uint8_t {
    SALIR = 0,
    REGISTRAR_EQUIPO = 1,
    VER_INVENTARIO = 2,
    PROGRAMAR_TAREA = 3,
    PANEL_ALERTAS = 4,
    REGISTRAR_SERVICIO = 5,
    HISTORIAL = 6,
    DAR_DE_BAJA = 7,
    REPORTE_COSTOS = 8,
    HOJA_DE_VIDA = 9,
};

constexpr int kOpcionMinima = static_cast<int>(OpcionMenu::SALIR);
constexpr char kVersion[] = "2.0.0";
constexpr int kOpcionMaxima = static_cast<int>(OpcionMenu::HOJA_DE_VIDA);
constexpr int kCodigoMaximo = 999999;
constexpr int kPedirEquipo = 0;  // pantallaProgramarTarea: el usuario elige el equipo.
constexpr int kRegistrarTecnicoNuevo = -1;
constexpr int kSinTecnico = 0;
constexpr char kSalirDelAcceso[] = "0";

}  // namespace

MenuConsola::MenuConsola(AutenticacionController& autenticacion, InventarioController& inventario,
                         MantenimientoController& mantenimiento, AlertaController& alertas, ReporteController& reportes,
                         BitacoraErrores& bitacora)
    : autenticacion(autenticacion),
      inventario(inventario),
      mantenimiento(mantenimiento),
      alertas(alertas),
      reportes(reportes),
      bitacora(bitacora) {}

// ----------------------------------------------------------------------------- ciclo principal

void MenuConsola::ejecutar() {
    std::cout << "================================================================\n"
              << "  ELECTROAGENDA - Mantenimiento preventivo de electrodomesticos\n"
              << "  Version " << kVersion << " - MVP final\n"
              << "================================================================\n";
    try {
        while (true) {
            if (!autenticacion.sesionVigente()) {
                if (!pantallaAcceso()) {
                    break;
                }
                mostrarResumenAlertas();
            }
            const int opcion = mostrarMenuPrincipal();
            if (!autenticacion.sesionVigente()) {
                std::cout << "\n[!] La sesion expiro tras " << AutenticacionController::MINUTOS_INACTIVIDAD
                          << " minutos de inactividad. Inicie sesion de nuevo.\n";
                continue;
            }
            autenticacion.registrarActividad();
            if (opcion == static_cast<int>(OpcionMenu::SALIR)) {
                autenticacion.cerrarSesion();
                std::cout << "\nSesion cerrada. Hasta pronto.\n";
                break;
            }
            ejecutarOpcion(opcion);
            autenticacion.registrarActividad();
        }
    } catch (const FinDeEntrada&) {
        std::cout << "\n\nEntrada finalizada. ElectroAgenda se cierra de forma segura.\n";
    } catch (const std::exception& error) {  // Fallo fuera de una opcion del menu (p. ej., al crear la cuenta).
        bitacora.registrar("sesion", error.what());
        std::cout << "\n[!] ElectroAgenda encontro un problema y debe cerrarse. Los datos ya guardados se conservan.\n"
                  << "    El detalle tecnico quedo registrado en " << bitacora.getRuta().string() << ".\n";
    }
}

int MenuConsola::mostrarMenuPrincipal() {
    formato::titulo(std::cout, "MENU PRINCIPAL - Sesion: " + autenticacion.getPropietarioActivo().getNombre());
    std::cout << "  1. Registrar electrodomestico\n"
              << "  2. Ver inventario\n"
              << "  3. Programar tarea de mantenimiento\n"
              << "  4. Consultar panel de alertas\n"
              << "  5. Registrar servicio tecnico\n"
              << "  6. Consultar historial de un equipo\n"
              << "  7. Dar de baja un electrodomestico\n"
              << "  8. Reporte de costos por periodo\n"
              << "  9. Generar hoja de vida de un equipo (PDF)\n"
              << "  0. Cerrar sesion y salir\n";
    return lector.leerEntero("Seleccione una opcion", kOpcionMinima, kOpcionMaxima);
}

void MenuConsola::ejecutarOpcion(int opcion) {
    try {
        switch (static_cast<OpcionMenu>(opcion)) {
            case OpcionMenu::REGISTRAR_EQUIPO:
                pantallaRegistrarEquipo();
                break;
            case OpcionMenu::VER_INVENTARIO:
                pantallaInventario();
                break;
            case OpcionMenu::PROGRAMAR_TAREA:
                pantallaProgramarTarea(kPedirEquipo);
                break;
            case OpcionMenu::PANEL_ALERTAS:
                pantallaPanelAlertas();
                break;
            case OpcionMenu::REGISTRAR_SERVICIO:
                pantallaRegistrarServicio();
                break;
            case OpcionMenu::HISTORIAL:
                pantallaHistorial();
                break;
            case OpcionMenu::DAR_DE_BAJA:
                pantallaDarDeBaja();
                break;
            case OpcionMenu::REPORTE_COSTOS:
                pantallaReporteCostos();
                break;
            case OpcionMenu::HOJA_DE_VIDA:
                pantallaHojaDeVida();
                break;
            case OpcionMenu::SALIR:
                break;
        }
    } catch (const ErrorDeNegocio& error) {
        std::cout << "\n[!] No se pudo completar la operacion: " << error.what() << "\n";
    } catch (const FinDeEntrada&) {
        throw;  // Se maneja en ejecutar().
    } catch (const ErrorDePersistencia& error) {
        // RNF-04: el usuario recibe una explicacion y una accion; la causa tecnica va a la bitacora.
        bitacora.registrar("persistencia", error.what());
        std::cout << "\n[!] No se pudieron guardar los cambios en el disco. Los datos anteriores se conservan.\n"
                  << "    Cierre los archivos de ElectroAgenda abiertos en otros programas (por ejemplo, un PDF),\n"
                  << "    verifique que haya espacio disponible e intente de nuevo.\n"
                  << "    El detalle tecnico quedo registrado en " << bitacora.getRuta().string() << ".\n";
    } catch (const std::exception& error) {
        bitacora.registrar("inesperado", error.what());
        std::cout << "\n[!] Ocurrio un error inesperado y la operacion se cancelo. Puede seguir usando ElectroAgenda.\n"
                  << "    El detalle tecnico quedo registrado en " << bitacora.getRuta().string() << ".\n";
    }
}

// ----------------------------------------------------------------------------- CU-01 Iniciar sesion

bool MenuConsola::pantallaAcceso() {
    if (!autenticacion.existeCuenta()) {
        formato::titulo(std::cout, "PRIMER USO: CREAR LA CUENTA DEL PROPIETARIO");
        pantallaCrearCuenta();
    }
    formato::titulo(std::cout, "INICIAR SESION");
    while (true) {
        const std::string usuario = lector.leerTexto("Usuario (0 para salir)", true);
        if (usuario == kSalirDelAcceso) {
            return false;
        }
        const std::string contrasena = lector.leerTexto("Contrasena", true);
        switch (autenticacion.iniciarSesion(usuario, contrasena)) {
            case ResultadoAcceso::EXITOSO:
                std::cout << "\n[OK] Bienvenido(a), " << autenticacion.getPropietarioActivo().getNombre() << ".\n";
                return true;
            case ResultadoAcceso::CREDENCIALES_INVALIDAS:
                std::cout << "  [!] Usuario o contrasena incorrectos. Intentos restantes: "
                          << autenticacion.intentosRestantes() << "\n";
                break;
            case ResultadoAcceso::ACCESO_BLOQUEADO:
                std::cout << "  [!] Acceso bloqueado por " << AutenticacionController::MAX_INTENTOS
                          << " intentos fallidos. Espere " << autenticacion.segundosDeBloqueoRestantes()
                          << " segundos.\n";
                break;
        }
    }
}

void MenuConsola::pantallaCrearCuenta() {
    while (true) {
        const std::string nombre = lector.leerTexto("Nombre completo", true);
        const std::string usuario = lector.leerTexto("Usuario (4 a 20 letras o numeros)", true);
        const std::string contrasena = lector.leerTexto("Contrasena (minimo 8 caracteres, letras y numeros)", true);
        const std::string confirmacion = lector.leerTexto("Repita la contrasena", true);
        if (contrasena != confirmacion) {
            std::cout << "  [!] Las contrasenas no coinciden. Intente de nuevo.\n";
            continue;
        }
        try {
            autenticacion.crearCuenta(nombre, usuario, contrasena);
            std::cout << "[OK] Cuenta creada. La contrasena se guardo cifrada (SHA-256 con sal).\n";
            return;
        } catch (const ErrorDeNegocio& error) {
            std::cout << "  [!] " << error.what() << "\n";
        }
    }
}

void MenuConsola::mostrarResumenAlertas() {
    const PanelAlertas panel = alertas.generarPanel(Fecha::hoy());
    const int vencidas = panel.contar(EstadoTarea::VENCIDA);
    const int proximas = panel.contar(EstadoTarea::PROXIMA);
    if (vencidas + proximas == 0) {
        std::cout << "  No tiene alertas pendientes.";
    } else {
        std::cout << "  Tiene " << vencidas << " alerta(s) vencida(s) y " << proximas
                  << " proxima(s). Revise la opcion 4.";
    }
    if (panel.getTareasPospuestas() > 0) {
        std::cout << " (" << panel.getTareasPospuestas() << " pospuesta(s))";
    }
    std::cout << "\n";
}

// ----------------------------------------------------------------------------- CU-02 Registrar electrodomestico

void MenuConsola::pantallaRegistrarEquipo() {
    formato::titulo(std::cout, "REGISTRAR ELECTRODOMESTICO");
    const std::string tipo = seleccionarTipoEquipo();
    const std::string marca = lector.leerTexto("Marca", true);
    const std::string modelo = lector.leerTexto("Modelo (opcional)", false);
    const std::string serie = lector.leerTexto("Numero de serie (opcional)", false);
    const std::string ubicacion = lector.leerTexto("Ubicacion en la vivienda (opcional)", false);
    const Fecha fechaCompra = lector.leerFecha("Fecha de compra");
    const std::optional<Fecha> garantia = lector.leerFechaOpcional("Vencimiento de la garantia");

    const int idEquipo =
        inventario.registrarElectrodomestico(tipo, marca, modelo, serie, ubicacion, fechaCompra, garantia);
    std::cout << "\n[OK] Electrodomestico registrado con el codigo #" << idEquipo << ".\n";
    if (lector.confirmar("Desea programar sus tareas de mantenimiento ahora?")) {
        pantallaProgramarTarea(idEquipo);
    }
}

std::string MenuConsola::seleccionarTipoEquipo() {
    const auto tipos = inventario.listarTiposSugeridos();
    for (std::size_t i = 0; i < tipos.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << tipos[i] << "\n";
    }
    const int opcionOtro = static_cast<int>(tipos.size()) + 1;
    std::cout << "  " << opcionOtro << ". Otro tipo\n";
    const int opcion = lector.leerEntero("Tipo de electrodomestico", 1, opcionOtro);
    if (opcion == opcionOtro) {
        return lector.leerTexto("Escriba el tipo", true);
    }
    return tipos[static_cast<std::size_t>(opcion - 1)];
}

void MenuConsola::pantallaInventario() {
    formato::titulo(std::cout, "INVENTARIO DE ELECTRODOMESTICOS ACTIVOS");
    const auto activos = inventario.listarActivos();
    if (activos.empty()) {
        std::cout << "  No hay electrodomesticos registrados.\n";
        return;
    }
    std::cout << "  " << std::left << std::setw(5) << "Cod" << std::setw(20) << "Tipo" << std::setw(24)
              << "Marca / modelo" << std::setw(16) << "Ubicacion" << std::setw(8) << "Tareas" << "Garantia hasta\n";
    for (const auto& equipo : activos) {
        const auto& garantia = equipo.getGarantia();
        std::cout << "  " << std::left << std::setw(5) << equipo.getId() << std::setw(20)
                  << formato::recortar(equipo.getTipo(), 19) << std::setw(24)
                  << formato::recortar(equipo.getMarca() + " " + equipo.getModelo(), 23) << std::setw(16)
                  << formato::recortar(equipo.getUbicacion(), 15) << std::setw(8) << equipo.getTareas().size()
                  << (garantia ? garantia->getFechaVencimiento().aTexto() : "Sin garantia") << "\n";
    }
}

int MenuConsola::seleccionarEquipo(bool incluirDadosDeBaja) {
    const auto equipos = incluirDadosDeBaja ? inventario.listarTodos() : inventario.listarActivos();
    if (equipos.empty()) {
        throw ErrorDeNegocio(std::string("No hay electrodomesticos ") +
                             (incluirDadosDeBaja ? "registrados" : "activos") + ". Registre uno primero (opcion 1).");
    }
    std::cout << (incluirDadosDeBaja ? "  Electrodomesticos registrados:\n" : "  Electrodomesticos activos:\n");
    for (const auto& equipo : equipos) {
        std::cout << "    " << equipo.descripcionCorta() << (equipo.estaActivo() ? "" : "  [DADO DE BAJA]") << "\n";
    }
    while (true) {  // HU-09: un codigo que no esta en la lista se vuelve a pedir sin perder lo escrito.
        const int codigo = lector.leerEntero("Codigo del electrodomestico", 1, kCodigoMaximo);
        const bool estaEnLista = std::any_of(equipos.begin(), equipos.end(), [codigo](const Electrodomestico& equipo) {
            return equipo.getId() == codigo;
        });
        if (estaEnLista) {
            return codigo;
        }
        std::cout << "  [!] El codigo " << codigo << " no esta en la lista.\n";
    }
}

// ----------------------------------------------------------------------------- CU-03 Programar tarea

void MenuConsola::pantallaProgramarTarea(int idEquipo) {
    formato::titulo(std::cout, "PROGRAMAR TAREA DE MANTENIMIENTO");
    if (idEquipo == kPedirEquipo) {
        idEquipo = seleccionarEquipo();
    }
    const Electrodomestico equipo = inventario.obtenerEquipo(idEquipo);
    std::cout << "  Equipo: " << equipo.descripcionCorta() << "\n";
    do {
        programarUnaTarea(idEquipo, equipo);
        autenticacion.registrarActividad();
    } while (lector.confirmar("Programar otra tarea para este equipo?"));
}

void MenuConsola::programarUnaTarea(int idEquipo, const Electrodomestico& equipo) {
    const auto sugerencias = mantenimiento.sugerirTareas(idEquipo);
    int eleccion = 0;
    if (!sugerencias.empty()) {
        std::cout << "  Tareas sugeridas para " << equipo.getTipo() << ":\n";
        for (std::size_t i = 0; i < sugerencias.size(); ++i) {
            std::cout << "    " << (i + 1) << ". " << sugerencias[i].getNombre() << " (cada "
                      << sugerencias[i].getFrecuenciaDias() << " dias)\n";
        }
        std::cout << "    0. Crear una tarea personalizada\n";
        eleccion = lector.leerEntero("Opcion", 0, static_cast<int>(sugerencias.size()));
    }
    std::string nombre;
    int frecuencia = 0;
    if (eleccion > 0) {  // <<extend>> Aplicar tarea sugerida
        const PlantillaTarea& plantilla = sugerencias[static_cast<std::size_t>(eleccion - 1)];
        nombre = plantilla.getNombre();
        frecuencia = plantilla.getFrecuenciaDias();
    } else {
        nombre = lector.leerTexto("Nombre de la tarea", true);
        frecuencia = lector.leerEntero("Frecuencia en dias (1 a 3650)", 1, TareaMantenimiento::FRECUENCIA_MAXIMA);
    }
    const Fecha ultimo = lector.leerFechaConValorPorDefecto("Fecha del ultimo mantenimiento", equipo.getFechaCompra());
    try {
        const TareaMantenimiento tarea = mantenimiento.programarTarea(idEquipo, nombre, frecuencia, ultimo);
        std::cout << "[OK] Tarea programada. Proximo mantenimiento: " << tarea.calcularProximaFecha().aTexto() << " ("
                  << aTexto(tarea.obtenerEstado(Fecha::hoy())) << ").\n";
    } catch (const ErrorDeNegocio& error) {
        std::cout << "  [!] " << error.what() << "\n";
    }
}

// ----------------------------------------------------------------------------- CU-04 Panel de alertas

void MenuConsola::pantallaPanelAlertas() {
    const Fecha hoy = Fecha::hoy();
    formato::titulo(std::cout, "PANEL DE ALERTAS - " + hoy.aTexto());
    const PanelAlertas panel = alertas.generarPanel(hoy);
    std::cout << "  Vencidas: " << panel.contar(EstadoTarea::VENCIDA)
              << "   |   Proximas: " << panel.contar(EstadoTarea::PROXIMA)
              << "   |   Tareas al dia: " << panel.getTareasAlDia()
              << "   |   Pospuestas: " << panel.getTareasPospuestas() << "\n\n";
    if (panel.estaVacio()) {
        std::cout << "  No hay alertas pendientes por atender.\n";
        return;
    }
    for (const auto& alerta : panel.getAlertas()) {
        std::cout << "  " << std::left << std::setw(10) << ("[" + aTexto(alerta->getNivel()) + "]")
                  << alerta->getEquipo().descripcionCorta() << "\n"
                  << "            " << alerta->getMensaje() << " - fecha limite " << alerta->getFechaObjetivo().aTexto()
                  << "\n";
    }
    pantallaPosponerAlerta(panel, hoy);
}

// ----------------------------------------------------------------------------- CU-08 Posponer alerta

void MenuConsola::pantallaPosponerAlerta(const PanelAlertas& panel, const Fecha& hoy) {
    std::vector<const AlertaMantenimiento*> posponibles;  // Las alertas de garantia no se posponen.
    for (const auto& alerta : panel.getAlertas()) {
        if (const auto* mantenimientoPendiente = dynamic_cast<const AlertaMantenimiento*>(alerta.get())) {
            posponibles.push_back(mantenimientoPendiente);
        }
    }
    if (posponibles.empty() || !lector.confirmar("\nDesea posponer una alerta de mantenimiento?")) {
        return;
    }
    std::cout << "  Alertas de mantenimiento:\n";
    for (std::size_t i = 0; i < posponibles.size(); ++i) {
        std::cout << "    " << (i + 1) << ". " << posponibles[i]->getEquipo().descripcionCorta() << " - "
                  << posponibles[i]->getTarea().getNombre() << "\n";
    }
    const int eleccion =
        lector.leerEntero("Numero de la alerta (0 = cancelar)", 0, static_cast<int>(posponibles.size()));
    if (eleccion == 0) {
        return;
    }
    const AlertaMantenimiento& alerta = *posponibles[static_cast<std::size_t>(eleccion - 1)];
    const int dias = lector.leerEntero("Dias a posponer (1 a 30)", 1, TareaMantenimiento::DIAS_MAXIMOS_POSPOSICION);
    const TareaMantenimiento tarea =
        mantenimiento.posponerTarea(alerta.getEquipo().getId(), alerta.getTarea().getId(), dias, hoy);
    std::cout << "\n[OK] La alerta \"" << tarea.getNombre() << "\" no se mostrara hasta el "
              << tarea.getPospuestaHasta().value_or(hoy).aTexto() << ".\n"
              << "     La fecha del mantenimiento no cambia: " << tarea.calcularProximaFecha().aTexto() << ".\n";
}

// ----------------------------------------------------------------------------- CU-05 Registrar servicio

void MenuConsola::pantallaRegistrarServicio() {
    formato::titulo(std::cout, "REGISTRAR SERVICIO TECNICO");
    const int idEquipo = seleccionarEquipo();
    const Electrodomestico equipo = inventario.obtenerEquipo(idEquipo);
    const Fecha hoy = Fecha::hoy();
    std::cout << "  Plan de mantenimiento de " << equipo.descripcionCorta() << ":\n";
    formato::tablaTareas(std::cout, equipo, hoy);

    const Fecha fecha = lector.leerFechaConValorPorDefecto("Fecha del servicio", hoy);
    const int opcionTipo = lector.leerEntero("Tipo de servicio (1 = preventivo, 2 = correctivo)", 1, 2);
    const TipoServicio tipo = opcionTipo == 1 ? TipoServicio::PREVENTIVO : TipoServicio::CORRECTIVO;
    const int idTarea = seleccionarTareaCumplida(equipo, tipo);
    const std::string descripcion = lector.leerTexto("Descripcion del trabajo realizado", true);
    const double costo = lector.leerDecimal("Costo en pesos", 0.0, RegistroServicio::COSTO_MAXIMO);
    const int idTecnico = seleccionarTecnico();

    const RegistroServicio servicio =
        mantenimiento.registrarServicio(idEquipo, fecha, tipo, descripcion, costo, idTarea, idTecnico);
    std::cout << "\n[OK] Servicio #" << servicio.getId() << " registrado (" << aTexto(servicio.getTipo()) << ", "
              << formato::moneda(servicio.getCosto()) << ").\n";
    if (!servicio.cumpleTarea()) {
        return;
    }
    const Electrodomestico actualizado = inventario.obtenerEquipo(idEquipo);
    if (const TareaMantenimiento* tarea = actualizado.buscarTarea(servicio.getIdTarea()); tarea != nullptr) {
        std::cout << "     Plan actualizado: proximo \"" << tarea->getNombre() << "\" el "
                  << tarea->calcularProximaFecha().aTexto() << " (" << aTexto(tarea->obtenerEstado(hoy)) << ").\n";
    }
}

int MenuConsola::seleccionarTareaCumplida(const Electrodomestico& equipo, TipoServicio tipo) {
    if (tipo != TipoServicio::PREVENTIVO || equipo.getTareas().empty()) {
        return RegistroServicio::SIN_TAREA;
    }
    while (true) {  // HU-09: una tarea que no pertenece al equipo se vuelve a pedir.
        const int codigo = lector.leerEntero("Codigo de la tarea que cumple (0 = ninguna)", RegistroServicio::SIN_TAREA,
                                             kCodigoMaximo);
        if (codigo == RegistroServicio::SIN_TAREA || equipo.buscarTarea(codigo) != nullptr) {
            return codigo;
        }
        std::cout << "  [!] El equipo no tiene una tarea con el codigo " << codigo << ".\n";
    }
}

int MenuConsola::seleccionarTecnico() {
    const auto tecnicos = mantenimiento.listarTecnicos();
    std::cout << "  Tecnicos registrados:\n";
    if (tecnicos.empty()) {
        std::cout << "    (ninguno)\n";
    }
    int codigoMaximo = kSinTecnico;
    for (const auto& tecnico : tecnicos) {
        std::cout << "    " << tecnico->getId() << ". " << tecnico->describir() << "\n";
        codigoMaximo = std::max(codigoMaximo, tecnico->getId());
    }
    const int opcion = lector.leerEntero("Codigo del tecnico (0 = sin tecnico, -1 = registrar uno nuevo)",
                                         kRegistrarTecnicoNuevo, codigoMaximo);
    if (opcion != kRegistrarTecnicoNuevo) {
        return opcion;
    }
    // <<extend>> Registrar tecnico nuevo
    const std::string nombre = lector.leerTexto("Nombre del tecnico o empresa", true);
    const std::string telefono = lector.leerTexto("Telefono (opcional)", false);
    const auto tecnico = mantenimiento.registrarTecnico(nombre, telefono);
    std::cout << "  [OK] Tecnico registrado con el codigo " << tecnico->getId() << ".\n";
    return tecnico->getId();
}

// ----------------------------------------------------------------------------- CU-06 Historial

void MenuConsola::pantallaHistorial() {
    formato::titulo(std::cout, "HISTORIAL DEL ELECTRODOMESTICO");
    const int idEquipo = seleccionarEquipo(true);  // HU-10: el historial de los equipos dados de baja se conserva.
    const Electrodomestico equipo = mantenimiento.consultarHistorial(idEquipo);
    const Fecha hoy = Fecha::hoy();
    std::cout << "\n  " << equipo.descripcionCorta() << "\n"
              << "  Serie: " << (equipo.getNumeroSerie().empty() ? "-" : equipo.getNumeroSerie())
              << "   Compra: " << equipo.getFechaCompra().aTexto() << "   Estado: " << aTexto(equipo.getEstado())
              << "\n";
    if (const auto& garantia = equipo.getGarantia(); garantia.has_value()) {
        std::cout << "  Garantia: hasta " << garantia->getFechaVencimiento().aTexto();
        if (garantia->estaVigente(hoy)) {
            std::cout << " (vigente, " << garantia->diasRestantes(hoy) << " dias restantes)\n";
        } else {
            std::cout << " (vencida)\n";
        }
    } else {
        std::cout << "  Garantia: no registrada\n";
    }
    std::cout << "\n  Plan de mantenimiento:\n";
    formato::tablaTareas(std::cout, equipo, hoy);
    mostrarCostos(equipo);
}

void MenuConsola::mostrarCostos(const Electrodomestico& equipo) {
    std::cout << "\n  Servicios realizados:\n";
    if (equipo.getServicios().empty()) {
        std::cout << "  (Sin servicios registrados)\n";
        return;
    }
    double costoPreventivo = 0.0;
    double costoCorrectivo = 0.0;
    std::cout << "  " << std::left << std::setw(12) << "Fecha" << std::setw(12) << "Tipo" << std::setw(42)
              << "Descripcion" << std::setw(22) << "Tecnico" << "Costo\n";
    for (const auto& servicio : equipo.serviciosEnOrdenCronologico()) {
        (servicio.esPreventivo() ? costoPreventivo : costoCorrectivo) += servicio.getCosto();
        const auto& tecnico = servicio.getTecnico();
        std::cout << "  " << std::left << std::setw(12) << servicio.getFecha().aTexto() << std::setw(12)
                  << aTexto(servicio.getTipo()) << std::setw(42) << formato::recortar(servicio.getDescripcion(), 41)
                  << std::setw(22) << formato::recortar(tecnico ? tecnico->getNombre() : "-", 21)
                  << formato::moneda(servicio.getCosto()) << "\n";
    }
    std::cout << "\n  Costo preventivo: " << formato::moneda(costoPreventivo)
              << "   Costo correctivo: " << formato::moneda(costoCorrectivo)
              << "   Total: " << formato::moneda(equipo.calcularCostoTotal()) << "\n";
}

// ----------------------------------------------------------------------------- CU-07 Dar de baja

void MenuConsola::pantallaDarDeBaja() {
    formato::titulo(std::cout, "DAR DE BAJA UN ELECTRODOMESTICO");
    const int idEquipo = seleccionarEquipo();
    const Electrodomestico equipo = inventario.obtenerEquipo(idEquipo);
    if (!lector.confirmar("Confirma dar de baja " + equipo.descripcionCorta() + "?")) {
        std::cout << "  Operacion cancelada.\n";
        return;
    }
    inventario.darDeBaja(idEquipo);
    std::cout << "[OK] El equipo fue dado de baja. Su historial se conserva.\n";
}

// ----------------------------------------------------------------------------- CU-10 Reporte de costos

void MenuConsola::pantallaReporteCostos() {
    formato::titulo(std::cout, "REPORTE DE COSTOS POR PERIODO");
    const Fecha hoy = Fecha::hoy();
    Fecha desde = hoy;
    Fecha hasta = hoy;
    while (true) {  // Un periodo invertido se vuelve a pedir.
        desde = lector.leerFechaConValorPorDefecto("Fecha inicial", Fecha(hoy.getAnio(), 1, 1));
        hasta = lector.leerFechaConValorPorDefecto("Fecha final", hoy);
        if (desde <= hasta) {
            break;
        }
        std::cout << "  [!] La fecha final es anterior a la inicial. Ingrese el periodo de nuevo.\n";
    }
    const ReporteCostos reporte = reportes.generarReporteCostos(desde, hasta);
    std::cout << "\n  Periodo: " << reporte.getDesde().aTexto() << " a " << reporte.getHasta().aTexto() << "\n\n";
    if (reporte.estaVacio()) {
        std::cout << "  No hay servicios en el periodo.\n";
        return;
    }
    std::cout << "  " << std::left << std::setw(38) << "Equipo" << std::setw(11) << "Servicios" << std::setw(16)
              << "Preventivo" << std::setw(16) << "Correctivo" << "Total\n";
    for (const auto& linea : reporte.getLineas()) {
        const std::string equipo = linea.descripcion + (linea.equipoActivo ? "" : " [BAJA]");
        std::cout << "  " << std::left << std::setw(38) << formato::recortar(equipo, 37) << std::setw(11)
                  << linea.cantidadServicios << std::setw(16) << formato::moneda(linea.costoPreventivo) << std::setw(16)
                  << formato::moneda(linea.costoCorrectivo) << formato::moneda(linea.costoTotal()) << "\n";
    }
    std::cout << "  " << std::string(85, '-') << "\n"
              << "  " << std::left << std::setw(49) << "TOTAL" << std::setw(16)
              << formato::moneda(reporte.getTotalPreventivo()) << std::setw(16)
              << formato::moneda(reporte.getTotalCorrectivo()) << formato::moneda(reporte.getTotalGeneral()) << "\n";
}

// ----------------------------------------------------------------------------- CU-09 Hoja de vida en PDF

void MenuConsola::pantallaHojaDeVida() {
    formato::titulo(std::cout, "HOJA DE VIDA DEL EQUIPO (PDF)");
    const int idEquipo = seleccionarEquipo(true);  // Tambien se puede documentar un equipo dado de baja.
    const auto ruta = reportes.generarHojaDeVida(idEquipo, Fecha::hoy());
    std::cout << "\n[OK] Hoja de vida generada en:\n     " << ruta.string() << "\n"
              << "     Puede abrirla con cualquier lector de PDF y enviarla al tecnico.\n";
}

}  // namespace electroagenda
