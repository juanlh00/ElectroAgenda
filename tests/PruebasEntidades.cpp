/**
 * @file PruebasEntidades.cpp
 * @brief Pruebas de la capa entity: reglas de negocio puras.
 */
#include <limits>
#include <string>

#include "MarcoPruebas.h"
#include "electroagenda/entity/Electrodomestico.h"
#include "electroagenda/entity/Fecha.h"
#include "electroagenda/entity/Garantia.h"
#include "electroagenda/entity/Propietario.h"
#include "electroagenda/entity/ReporteCostos.h"
#include "electroagenda/entity/TareaMantenimiento.h"
#include "electroagenda/util/Sha256.h"

namespace pruebas {

using electroagenda::Electrodomestico;
using electroagenda::EstadoTarea;
using electroagenda::Fecha;
using electroagenda::Garantia;
using electroagenda::Propietario;
using electroagenda::RegistroServicio;
using electroagenda::ReporteCostos;
using electroagenda::TareaMantenimiento;
using electroagenda::TipoServicio;

namespace {

void pruebasFecha() {
    seccion("Entidad Fecha");
    verificar(Fecha::desdeTexto("2026-10-01").sumarDias(90) == Fecha(2026, 12, 30),
              "2026-10-01 + 90 dias = 2026-12-30");
    verificar(Fecha(2026, 12, 30).sumarDias(90) == Fecha(2027, 3, 30), "2026-12-30 + 90 dias = 2027-03-30");
    verificar(Fecha(2028, 2, 28).sumarDias(1) == Fecha(2028, 2, 29), "2028 es bisiesto (28-feb + 1 = 29-feb)");
    verificar(Fecha(2026, 1, 1).diasHasta(Fecha(2027, 1, 1)) == 365, "Entre 2026-01-01 y 2027-01-01 hay 365 dias");
    verificar(lanzaErrorDeNegocio([] { (void)Fecha::desdeTexto("2026-02-30"); }), "Rechaza 2026-02-30");
    verificar(lanzaErrorDeNegocio([] { (void)Fecha::desdeTexto("2026-13-01"); }), "Rechaza el mes 13");
    verificar(lanzaErrorDeNegocio([] { (void)Fecha::desdeTexto("01/10/2026"); }),
              "Rechaza un formato distinto de AAAA-MM-DD");
}

void pruebasTarea() {
    seccion("Entidad TareaMantenimiento");
    const TareaMantenimiento tarea(1, "Cambiar filtro de aire", 90, Fecha(2026, 10, 1));
    verificar(tarea.calcularProximaFecha() == Fecha(2026, 12, 30), "Proxima fecha = ultimo + frecuencia");
    verificar(tarea.obtenerEstado(Fecha(2026, 12, 22)) == EstadoTarea::AL_DIA, "8 dias antes: AL DIA");
    verificar(tarea.obtenerEstado(Fecha(2026, 12, 23)) == EstadoTarea::PROXIMA, "7 dias antes: PROXIMA");
    verificar(tarea.obtenerEstado(Fecha(2026, 12, 30)) == EstadoTarea::PROXIMA, "El mismo dia: PROXIMA");
    verificar(tarea.obtenerEstado(Fecha(2026, 12, 31)) == EstadoTarea::VENCIDA, "Un dia despues: VENCIDA");
    verificar(lanzaErrorDeNegocio([] { TareaMantenimiento(1, "X", 0, Fecha(2026, 1, 1)); }), "Rechaza frecuencia 0");
}

void pruebasPosposicion() {
    seccion("Posponer la alerta de una tarea (RF-13, HU-14)");
    const Fecha hoy(2026, 11, 25);
    TareaMantenimiento tarea(1, "Limpiar filtro de la bomba", 30, Fecha(2026, 10, 31));  // Vence 2026-11-30.
    tarea.posponer(10, hoy);
    verificar(tarea.getPospuestaHasta() == Fecha(2026, 12, 5), "Pospuesta 10 dias el 2026-11-25: hasta el 2026-12-05");
    verificar(tarea.estaPospuesta(Fecha(2026, 12, 4)) && !tarea.estaPospuesta(Fecha(2026, 12, 5)),
              "Sigue pospuesta el 2026-12-04 y vuelve el 2026-12-05");
    verificar(tarea.calcularProximaFecha() == Fecha(2026, 11, 30) &&
                  tarea.obtenerEstado(Fecha(2026, 12, 5)) == EstadoTarea::VENCIDA,
              "La proxima fecha no cambia: vuelve con su estado real, VENCIDA");
    tarea.registrarCumplimiento(Fecha(2026, 12, 1));
    verificar(!tarea.getPospuestaHasta().has_value(), "Cumplir la tarea elimina la posposicion");
    TareaMantenimiento vencida(2, "Revisar mangueras", 30, Fecha(2026, 9, 1));
    verificar(lanzaErrorDeNegocio([&vencida, &hoy] { vencida.posponer(0, hoy); }) &&
                  lanzaErrorDeNegocio([&vencida, &hoy] { vencida.posponer(31, hoy); }),
              "Solo se pospone de 1 a 30 dias");
    TareaMantenimiento alDia(3, "Cambiar filtro de aire", 90, Fecha(2026, 11, 1));
    verificar(lanzaErrorDeNegocio([&alDia, &hoy] { alDia.posponer(5, hoy); }), "Una tarea al dia no se pospone");
}

void pruebasElectrodomestico() {
    seccion("Entidad Electrodomestico");
    Electrodomestico equipo(1, "Aire acondicionado", "LG", "Dual", "S1", "Alcoba", Fecha(2026, 1, 10),
                            Fecha(2027, 1, 10));
    const int idTarea = equipo.agregarTarea("Cambiar filtro de aire", 90, Fecha(2026, 10, 1)).getId();
    (void)equipo.registrarServicio(Fecha(2026, 12, 30), TipoServicio::PREVENTIVO, "Cambio de filtro", 85000, idTarea,
                                   nullptr);
    verificar(equipo.buscarTarea(idTarea)->calcularProximaFecha() == Fecha(2027, 3, 30),
              "Un servicio preventivo actualiza el plan (proxima 2027-03-30)");
    verificar(lanzaErrorDeNegocio([&equipo, idTarea] {
                  (void)equipo.registrarServicio(Fecha(2026, 11, 1), TipoServicio::CORRECTIVO, "Fuga", 10, idTarea,
                                                 nullptr);
              }),
              "Un servicio correctivo no puede cumplir una tarea");
    verificar(lanzaErrorDeNegocio([&equipo, idTarea] {
                  (void)equipo.registrarServicio(Fecha(2026, 11, 1), TipoServicio::PREVENTIVO, "Filtro", 10, idTarea,
                                                 nullptr);
              }),
              "Rechaza un servicio anterior al ultimo mantenimiento");
    verificar(lanzaErrorDeNegocio([&equipo] {
                  (void)equipo.registrarServicio(Fecha(2027, 1, 5), TipoServicio::CORRECTIVO, "Revision",
                                                 std::numeric_limits<double>::infinity(), 0, nullptr);
              }),
              "Rechaza un costo que no es un numero finito (HU-08)");
    verificar(lanzaErrorDeNegocio([&equipo] {
                  (void)equipo.registrarServicio(Fecha(2027, 1, 5), TipoServicio::CORRECTIVO, "Revision",
                                                 RegistroServicio::COSTO_MAXIMO + 1.0, 0, nullptr);
              }),
              "Rechaza un costo mayor al maximo permitido (HU-08)");
    verificar(equipo.getServicios().size() == 1, "Los servicios rechazados no quedan registrados (todo o nada)");
    verificar(
        lanzaErrorDeNegocio([&equipo] { (void)equipo.agregarTarea("Cambiar filtro de aire", 30, Fecha(2026, 2, 1)); }),
        "Rechaza una tarea con nombre repetido");
    verificar(lanzaErrorDeNegocio(
                  [] { Electrodomestico(2, "Lavadora", "X", "", "", "", Fecha(2026, 5, 1), Fecha(2026, 4, 1)); }),
              "Rechaza una garantia que vence antes de la compra");
    equipo.darDeBaja();
    verificar(lanzaErrorDeNegocio([&equipo] { (void)equipo.agregarTarea("Otra", 30, Fecha(2026, 2, 1)); }),
              "Un equipo dado de baja no admite tareas nuevas");

    Electrodomestico conServicios(9, "Estufa", "Haceb", "", "", "", Fecha(2024, 1, 1), std::nullopt);
    (void)conServicios.registrarServicio(Fecha(2026, 11, 25), TipoServicio::PREVENTIVO, "Segundo", 1.0,
                                         RegistroServicio::SIN_TAREA, nullptr);
    (void)conServicios.registrarServicio(Fecha(2026, 10, 10), TipoServicio::CORRECTIVO, "Primero", 1.0,
                                         RegistroServicio::SIN_TAREA, nullptr);
    const auto ordenados = conServicios.serviciosEnOrdenCronologico();
    verificar(ordenados.front().getDescripcion() == "Primero" && ordenados.back().getDescripcion() == "Segundo",
              "El historial se muestra en orden cronologico aunque se registre en otro orden");
}

void pruebasGarantia() {
    seccion("Entidad Garantia");
    const Garantia garantia(Fecha(2026, 12, 15));
    verificar(garantia.requiereAviso(Fecha(2026, 11, 25)), "Avisa cuando faltan 20 dias");
    verificar(!garantia.requiereAviso(Fecha(2026, 11, 1)), "No avisa cuando faltan 44 dias");
    verificar(!garantia.estaVigente(Fecha(2026, 12, 16)), "Vence despues de su fecha");
}

void pruebasPropietario() {
    seccion("Entidad Propietario y SHA-256 (RNF-01)");
    verificar(
        electroagenda::Sha256::calcularHex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
        "SHA-256(\"abc\") coincide con el vector oficial de NIST");
    const Propietario propietario = Propietario::crear(1, "Juan", "juan01", "Clave2026");
    verificar(propietario.getHashContrasena().find("Clave2026") == std::string::npos &&
                  propietario.getHashContrasena().size() == 64,
              "La contrasena no se guarda en texto plano");
    verificar(propietario.verificarContrasena("Clave2026") && !propietario.verificarContrasena("clave2026"),
              "Verifica la contrasena distinguiendo mayusculas");
    verificar(lanzaErrorDeNegocio([] { (void)Propietario::crear(1, "Juan", "juan01", "corta1"); }),
              "Rechaza contrasenas de menos de 8 caracteres");
    verificar(lanzaErrorDeNegocio([] { (void)Propietario::crear(1, "Juan", "juan 01", "Clave2026"); }),
              "Rechaza usuarios con espacios");
}

void pruebasReporteCostos() {
    seccion("Entidad ReporteCostos (RF-15, HU-12)");
    Electrodomestico lavadora(1, "Lavadora", "Samsung", "WW90", "SN-1", "Patio", Fecha(2025, 6, 15), std::nullopt);
    (void)lavadora.registrarServicio(Fecha(2026, 10, 10), TipoServicio::CORRECTIVO, "Cambio de bomba", 150000.0,
                                     RegistroServicio::SIN_TAREA, nullptr);
    (void)lavadora.registrarServicio(Fecha(2026, 11, 25), TipoServicio::PREVENTIVO, "Descalcificacion", 60000.0,
                                     RegistroServicio::SIN_TAREA, nullptr);
    (void)lavadora.registrarServicio(Fecha(2026, 12, 2), TipoServicio::PREVENTIVO, "Fuera del periodo", 40000.0,
                                     RegistroServicio::SIN_TAREA, nullptr);
    ReporteCostos reporte(Fecha(2026, 10, 1), Fecha(2026, 11, 30));
    reporte.incluirEquipo(lavadora);
    const auto& lineas = reporte.getLineas();
    verificar(lineas.size() == 1 && lineas[0].costoPreventivo == 60000.0 && lineas[0].costoCorrectivo == 150000.0 &&
                  lineas[0].costoTotal() == 210000.0,
              "Suma preventivo $60.000 y correctivo $150.000: total $210.000");
    verificar(lineas.size() == 1 && lineas[0].cantidadServicios == 2, "Un servicio fuera del periodo no se cuenta");
    verificar(reporte.getTotalGeneral() == reporte.getTotalPreventivo() + reporte.getTotalCorrectivo(),
              "El total general coincide con la suma de los totales por tipo");

    ReporteCostos limites(Fecha(2026, 10, 10), Fecha(2026, 11, 25));
    limites.incluirEquipo(lavadora);
    verificar(!limites.estaVacio() && limites.getLineas()[0].cantidadServicios == 2,
              "Los limites del periodo son inclusivos");

    ReporteCostos vacio(Fecha(2025, 1, 1), Fecha(2025, 1, 31));
    vacio.incluirEquipo(lavadora);
    verificar(vacio.estaVacio(), "Un periodo sin servicios produce un reporte vacio");
    verificar(lanzaErrorDeNegocio([] { ReporteCostos(Fecha(2026, 11, 30), Fecha(2026, 10, 1)); }),
              "Rechaza un periodo con la fecha final anterior a la inicial");
}

}  // namespace

void ejecutarPruebasEntidades() {
    pruebasFecha();
    pruebasTarea();
    pruebasPosposicion();
    pruebasElectrodomestico();
    pruebasGarantia();
    pruebasPropietario();
    pruebasReporteCostos();
}

}  // namespace pruebas
