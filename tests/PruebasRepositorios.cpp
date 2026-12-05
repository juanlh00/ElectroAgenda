/**
 * @file PruebasRepositorios.cpp
 * @brief Pruebas de la capa repository: persistencia real en archivos (RNF-03).
 */
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>

#include "MarcoPruebas.h"
#include "electroagenda/repository/BitacoraErrores.h"
#include "electroagenda/repository/ErrorDePersistencia.h"
#include "electroagenda/repository/RepositorioElectrodomesticos.h"
#include "electroagenda/repository/RepositorioPropietarios.h"
#include "electroagenda/repository/RepositorioTecnicos.h"

namespace pruebas {

using electroagenda::BitacoraErrores;
using electroagenda::Electrodomestico;
using electroagenda::ErrorDePersistencia;
using electroagenda::Fecha;
using electroagenda::Propietario;
using electroagenda::RegistroServicio;
using electroagenda::RepositorioElectrodomesticos;
using electroagenda::RepositorioPropietarios;
using electroagenda::RepositorioTecnicos;
using electroagenda::Tecnico;
using electroagenda::TipoServicio;

namespace {

void prepararDatos(const std::filesystem::path& carpeta) {
    RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
    RepositorioElectrodomesticos equipos(carpeta / "electrodomesticos.txt", tecnicos);
    auto tecnico = std::make_shared<Tecnico>(1, "Servitec", "3001234567");
    tecnicos.guardar(tecnico);

    Electrodomestico lavadora(1, "Lavadora", "Samsung", "WF45 | Pro", "SN-1", "Patio", Fecha(2025, 3, 1), std::nullopt);
    const int idTarea = lavadora.agregarTarea("Descalcificar y limpiar el tambor", 30, Fecha(2025, 3, 1)).getId();
    (void)lavadora.registrarServicio(Fecha(2025, 4, 2), TipoServicio::PREVENTIVO, "Descalcificacion", 60000, idTarea,
                                     tecnico);
    (void)lavadora.registrarServicio(Fecha(2025, 5, 5), TipoServicio::CORRECTIVO, "Cambio de bomba", 180000,
                                     RegistroServicio::SIN_TAREA, tecnico);
    equipos.guardar(lavadora);
}

void pruebasElectrodomesticos() {
    seccion("RepositorioElectrodomesticos");
    const auto carpeta = carpetaTemporal("repositorios");
    prepararDatos(carpeta);

    RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
    RepositorioElectrodomesticos equipos(carpeta / "electrodomesticos.txt", tecnicos);
    const auto encontrado = equipos.buscarPorId(1);
    verificar(encontrado.has_value(), "Al reiniciar se recupera el equipo guardado");
    if (!encontrado.has_value()) {
        return;
    }
    const Electrodomestico& recuperado = *encontrado;
    verificar(recuperado.getTareas().size() == 1 && recuperado.getServicios().size() == 2,
              "El equipo recuperado conserva su tarea y sus 2 servicios");
    verificar(recuperado.getTareas().front().getFechaUltimo() == Fecha(2025, 4, 2),
              "Se recupera el plan actualizado por el servicio");
    verificar(recuperado.getModelo() == "WF45 / Pro", "El separador | dentro de un texto no corrompe el archivo");
    verificar(recuperado.getServicios().front().getTecnico() == recuperado.getServicios().back().getTecnico(),
              "Ambos servicios comparten la misma instancia de Tecnico (agregacion)");
    verificar(recuperado.calcularCostoTotal() == 240000.0, "Costo total recuperado = 240000");
    verificar(!std::filesystem::exists(carpeta / "electrodomesticos.txt.tmp"),
              "La escritura atomica no deja archivos temporales");

    std::ofstream(carpeta / "electrodomesticos.txt", std::ios::app) << "E|linea|corrupta\n";
    RepositorioElectrodomesticos conLineaCorrupta(carpeta / "electrodomesticos.txt", tecnicos);
    verificar(conLineaCorrupta.getLineasDescartadas() == 1 && conLineaCorrupta.buscarPorId(1).has_value(),
              "Una linea corrupta se descarta sin perder los demas registros");
}

void pruebasPosposicionPersistida() {
    seccion("RepositorioElectrodomesticos: posposicion (HU-14)");
    const auto carpeta = carpetaTemporal("posposicion");
    {
        RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
        RepositorioElectrodomesticos equipos(carpeta / "electrodomesticos.txt", tecnicos);
        Electrodomestico lavadora(1, "Lavadora", "LG", "", "", "", Fecha(2025, 1, 1), std::nullopt);
        (void)lavadora.agregarTarea("Limpiar filtro", 30, Fecha(2026, 10, 31));
        lavadora.buscarTarea(1)->posponer(10, Fecha(2026, 11, 25));
        equipos.guardar(lavadora);
    }
    RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
    RepositorioElectrodomesticos recargado(carpeta / "electrodomesticos.txt", tecnicos);
    const auto equipo = recargado.buscarPorId(1);
    verificar(equipo.has_value() && equipo->getTareas().front().getPospuestaHasta() == Fecha(2026, 12, 5),
              "La posposicion se conserva al reiniciar (linea T con 7 campos)");

    std::ofstream(carpeta / "sprint1.txt") << "E|1|Lavadora|LG|||Patio|2025-01-01|ACTIVO|-\n"
                                              "T|1|1|Limpiar filtro|30|2026-10-31\n";
    RepositorioElectrodomesticos formatoAnterior(carpeta / "sprint1.txt", tecnicos);
    const auto anterior = formatoAnterior.buscarPorId(1);
    verificar(formatoAnterior.getLineasDescartadas() == 0 && anterior.has_value() &&
                  anterior->getTareas().size() == 1 && !anterior->getTareas().front().getPospuestaHasta().has_value(),
              "Carga los datos del Sprint 1 (linea T con 6 campos)");
}

void pruebasFallaDeEscritura() {
    seccion("Control de errores de persistencia (RNF-03, RNF-04)");
    const auto carpeta = carpetaTemporal("falla_escritura");
    RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
    RepositorioElectrodomesticos equipos(carpeta / "electrodomesticos.txt", tecnicos);
    equipos.guardar(Electrodomestico(1, "Lavadora", "LG", "", "", "Patio", Fecha(2025, 1, 1), std::nullopt));

    // Una carpeta con el nombre del archivo temporal impide escribir, como un disco lleno o bloqueado.
    std::filesystem::create_directory(carpeta / "electrodomesticos.txt.tmp");
    bool fallo = false;
    try {
        equipos.guardar(Electrodomestico(1, "Lavadora", "LG", "", "", "Cocina", Fecha(2025, 1, 1), std::nullopt));
    } catch (const ErrorDePersistencia&) {
        fallo = true;
    }
    const auto enMemoria = equipos.buscarPorId(1);
    verificar(fallo && enMemoria.has_value() && enMemoria->getUbicacion() == "Patio",
              "Si el archivo no se puede escribir, la memoria conserva los datos anteriores");
    try {
        equipos.guardar(Electrodomestico(2, "Estufa", "Haceb", "", "", "", Fecha(2025, 1, 1), std::nullopt));
    } catch (const ErrorDePersistencia&) {  // NOLINT(bugprone-empty-catch): se espera el fallo.
    }
    verificar(!equipos.buscarPorId(2).has_value(), "Un equipo nuevo que no se pudo guardar no queda registrado");
    std::filesystem::remove(carpeta / "electrodomesticos.txt.tmp");
    RepositorioElectrodomesticos recargado(carpeta / "electrodomesticos.txt", tecnicos);
    const auto enDisco = recargado.buscarPorId(1);
    verificar(enDisco.has_value() && enDisco->getUbicacion() == "Patio", "El archivo en disco quedo intacto");

    BitacoraErrores bitacora(carpeta / "registro" / "errores.log");
    bitacora.registrar("persistencia", "No se pudo escribir el archivo\nX.tmp");
    std::ifstream lectura(carpeta / "registro" / "errores.log");
    const std::string linea((std::istreambuf_iterator<char>(lectura)), std::istreambuf_iterator<char>());
    verificar(linea.find(" | persistencia | No se pudo escribir el archivo X.tmp\n") != std::string::npos,
              "La bitacora guarda fecha, origen y detalle en una sola linea");
    std::ofstream(carpeta / "archivo") << "x";
    BitacoraErrores imposible(carpeta / "archivo" / "errores.log");
    imposible.registrar("prueba", "no debe lanzar");  // noexcept: si lanzara, la prueba terminaria aqui.
    verificar(true, "Si la bitacora no se puede escribir, no oculta el error original (no lanza)");
}

void pruebasPropietarios() {
    seccion("RepositorioPropietarios");
    const auto carpeta = carpetaTemporal("propietarios");
    {
        RepositorioPropietarios repositorio(carpeta / "propietarios.txt");
        repositorio.guardar(Propietario::crear(1, "Juan", "juan01", "Clave2026"));
    }
    std::ifstream archivo(carpeta / "propietarios.txt");
    const std::string contenido((std::istreambuf_iterator<char>(archivo)), std::istreambuf_iterator<char>());
    verificar(contenido.find("Clave2026") == std::string::npos, "El archivo no contiene la contrasena en texto plano");

    RepositorioPropietarios recargado(carpeta / "propietarios.txt");
    const auto propietario = recargado.buscarPorUsuario("juan01");
    verificar(propietario.has_value() && propietario->verificarContrasena("Clave2026"),
              "La cuenta recuperada valida la contrasena original");
}

}  // namespace

void ejecutarPruebasRepositorios() {
    pruebasElectrodomesticos();
    pruebasPosposicionPersistida();
    pruebasFallaDeEscritura();
    pruebasPropietarios();
}

}  // namespace pruebas
