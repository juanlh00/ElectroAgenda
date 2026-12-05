/**
 * @file main.cpp
 * @brief Punto de entrada de ElectroAgenda.
 *
 * Solo ensambla las capas (composition root): crea los repositorios, se los entrega a
 * los controladores y estos a la interfaz. No contiene lógica de negocio.
 */
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include "electroagenda/boundary/MenuConsola.h"
#include "electroagenda/control/AlertaController.h"
#include "electroagenda/control/AutenticacionController.h"
#include "electroagenda/control/InventarioController.h"
#include "electroagenda/control/MantenimientoController.h"
#include "electroagenda/control/ReporteController.h"
#include "electroagenda/repository/BitacoraErrores.h"
#include "electroagenda/repository/CatalogoPlantillas.h"
#include "electroagenda/repository/RepositorioDocumentos.h"
#include "electroagenda/repository/RepositorioElectrodomesticos.h"
#include "electroagenda/repository/RepositorioPropietarios.h"
#include "electroagenda/repository/RepositorioTecnicos.h"

namespace {

/** @brief Avisa al usuario si al cargar se descartaron líneas dañadas y deja el detalle en la bitácora. */
void avisarLineasDescartadas(electroagenda::BitacoraErrores& bitacora, const std::string& archivo, int cantidad) {
    if (cantidad <= 0) {
        return;
    }
    bitacora.registrar("carga", archivo + ": " + std::to_string(cantidad) + " linea(s) danada(s) omitida(s)");
    std::cout << "[!] Aviso: se omitieron " << cantidad << " registro(s) danado(s) de " << archivo
              << ". Los demas datos se cargaron normalmente.\n";
}

}  // namespace

int main() {
    using namespace electroagenda;
    const std::filesystem::path carpetaDatos = "datos";
    BitacoraErrores bitacora(carpetaDatos / "errores.log");
    try {
        RepositorioTecnicos repositorioTecnicos(carpetaDatos / "tecnicos.txt");
        RepositorioElectrodomesticos repositorioEquipos(carpetaDatos / "electrodomesticos.txt", repositorioTecnicos);
        RepositorioPropietarios repositorioPropietarios(carpetaDatos / "propietarios.txt");
        RepositorioDocumentos repositorioDocumentos(carpetaDatos / "hojas_de_vida");
        const CatalogoPlantillas catalogo;
        avisarLineasDescartadas(bitacora, "tecnicos.txt", repositorioTecnicos.getLineasDescartadas());
        avisarLineasDescartadas(bitacora, "electrodomesticos.txt", repositorioEquipos.getLineasDescartadas());
        avisarLineasDescartadas(bitacora, "propietarios.txt", repositorioPropietarios.getLineasDescartadas());

        AutenticacionController autenticacion(repositorioPropietarios);
        InventarioController inventario(repositorioEquipos, catalogo);
        MantenimientoController mantenimiento(repositorioEquipos, repositorioTecnicos, catalogo);
        AlertaController alertas(repositorioEquipos);
        ReporteController reportes(repositorioEquipos, repositorioDocumentos);

        MenuConsola menu(autenticacion, inventario, mantenimiento, alertas, reportes, bitacora);
        menu.ejecutar();
    } catch (const std::exception& error) {
        bitacora.registrar("inicio", error.what());
        std::cerr << "No se pudo iniciar ElectroAgenda. Verifique que la carpeta 'datos' junto al programa\n"
                  << "se pueda crear y modificar. El detalle tecnico quedo en " << bitacora.getRuta().string() << ".\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
