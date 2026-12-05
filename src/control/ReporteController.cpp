/**
 * @file ReporteController.cpp
 * @brief Implementación de ReporteController.
 */
#include "electroagenda/control/ReporteController.h"

#include <set>
#include <string>
#include <vector>

#include "electroagenda/entity/ErrorDeNegocio.h"
#include "electroagenda/entity/EstadoEquipo.h"
#include "electroagenda/entity/EstadoTarea.h"
#include "electroagenda/entity/TipoServicio.h"
#include "electroagenda/util/Moneda.h"

namespace electroagenda {

namespace {

std::string valorODefecto(const std::string& valor) {
    return valor.empty() ? "-" : valor;
}

}  // namespace

ReporteController::ReporteController(const IRepositorioElectrodomesticos& repositorioEquipos,
                                     IRepositorioDocumentos& repositorioDocumentos)
    : repositorioEquipos(repositorioEquipos), repositorioDocumentos(repositorioDocumentos) {}

ReporteCostos ReporteController::generarReporteCostos(const Fecha& desde, const Fecha& hasta) const {
    ReporteCostos reporte(desde, hasta);
    for (const auto& equipo : repositorioEquipos.listarTodos()) {
        reporte.incluirEquipo(equipo);
    }
    return reporte;
}

std::filesystem::path ReporteController::generarHojaDeVida(int idEquipo, const Fecha& hoy) {
    const auto equipo = repositorioEquipos.buscarPorId(idEquipo);
    if (!equipo.has_value()) {
        throw ErrorDeNegocio("No existe un electrodomestico con el codigo " + std::to_string(idEquipo) + ".");
    }
    const DocumentoPdf documento = construirHojaDeVida(*equipo, hoy);
    return repositorioDocumentos.guardar("equipo_" + std::to_string(idEquipo) + ".pdf", documento.generar());
}

DocumentoPdf ReporteController::construirHojaDeVida(const Electrodomestico& equipo, const Fecha& hoy) {
    // Anchos de columna (caracteres Courier) de las tablas; cada fila mide menos de 93 caracteres.
    const std::vector<std::size_t> columnasTareas = {6, 38, 12, 13, 10};
    const std::vector<std::size_t> columnasServicios = {12, 12, 30, 22, 14};
    DocumentoPdf documento("Hoja de vida del equipo #" + std::to_string(equipo.getId()));
    documento.agregarLinea("Hoja de vida del electrodoméstico", EstiloLinea::TITULO);
    documento.agregarLinea("Generada por ElectroAgenda el " + hoy.aTexto() + ".");
    documento.agregarEspacio();

    documento.agregarLinea("Datos del equipo", EstiloLinea::SUBTITULO);
    documento.agregarLinea("Código: " + std::to_string(equipo.getId()) + "     Tipo: " + equipo.getTipo());
    documento.agregarLinea("Marca: " + equipo.getMarca() + "     Modelo: " + valorODefecto(equipo.getModelo()));
    documento.agregarLinea("Número de serie: " + valorODefecto(equipo.getNumeroSerie()) +
                           "     Ubicación: " + valorODefecto(equipo.getUbicacion()));
    documento.agregarLinea("Fecha de compra: " + equipo.getFechaCompra().aTexto() +
                           "     Estado: " + aTexto(equipo.getEstado()));
    documento.agregarEspacio();

    documento.agregarLinea("Garantía", EstiloLinea::SUBTITULO);
    if (const auto& garantia = equipo.getGarantia(); garantia.has_value()) {
        std::string texto = "Vence el " + garantia->getFechaVencimiento().aTexto();
        texto += garantia->estaVigente(hoy)
                     ? " (vigente, " + std::to_string(garantia->diasRestantes(hoy)) + " días restantes)."
                     : " (vencida).";
        documento.agregarLinea(texto);
    } else {
        documento.agregarLinea("No registrada.");
    }
    documento.agregarEspacio();

    documento.agregarLinea("Plan de mantenimiento", EstiloLinea::SUBTITULO);
    if (equipo.getTareas().empty()) {
        documento.agregarLinea("El equipo no tiene tareas programadas.");
    } else {
        documento.agregarFilaTabla({"Cód.", "Tarea", "Cada", "Próxima", "Estado"}, columnasTareas, true);
        for (const auto& tarea : equipo.getTareas()) {
            documento.agregarFilaTabla(
                {std::to_string(tarea.getId()), tarea.getNombre(), std::to_string(tarea.getFrecuenciaDias()) + " días",
                 tarea.calcularProximaFecha().aTexto(), aTexto(tarea.obtenerEstado(hoy))},
                columnasTareas);
        }
    }
    documento.agregarEspacio();

    documento.agregarLinea("Servicios realizados", EstiloLinea::SUBTITULO);
    double costoPreventivo = 0.0;
    double costoCorrectivo = 0.0;
    std::set<std::string> tecnicos;
    if (equipo.getServicios().empty()) {
        documento.agregarLinea("Sin servicios registrados.");
    } else {
        documento.agregarFilaTabla({"Fecha", "Tipo", "Descripción", "Técnico", "Costo"}, columnasServicios, true);
        for (const auto& servicio : equipo.serviciosEnOrdenCronologico()) {
            (servicio.esPreventivo() ? costoPreventivo : costoCorrectivo) += servicio.getCosto();
            const auto& tecnico = servicio.getTecnico();
            if (tecnico) {
                tecnicos.insert(tecnico->describir());
            }
            documento.agregarFilaTabla(
                {servicio.getFecha().aTexto(), aTexto(servicio.getTipo()), servicio.getDescripcion(),
                 tecnico ? tecnico->getNombre() : "-", Moneda::formatear(servicio.getCosto())},
                columnasServicios);
        }
    }
    documento.agregarEspacio();

    documento.agregarLinea("Resumen de costos", EstiloLinea::SUBTITULO);
    documento.agregarLinea("Preventivo: " + Moneda::formatear(costoPreventivo) +
                           "     Correctivo: " + Moneda::formatear(costoCorrectivo) +
                           "     Total: " + Moneda::formatear(equipo.calcularCostoTotal()));
    if (!tecnicos.empty()) {
        documento.agregarEspacio();
        documento.agregarLinea("Técnicos que han atendido el equipo", EstiloLinea::SUBTITULO);
        for (const auto& tecnico : tecnicos) {
            documento.agregarLinea("- " + tecnico);
        }
    }
    return documento;
}

}  // namespace electroagenda
