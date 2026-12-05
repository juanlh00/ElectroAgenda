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

#include "electroagenda/boundary/MenuConsola.h"
#include "electroagenda/control/AlertaController.h"
#include "electroagenda/control/AutenticacionController.h"
#include "electroagenda/control/InventarioController.h"
#include "electroagenda/control/MantenimientoController.h"
#include "electroagenda/control/ReporteController.h"
#include "electroagenda/repository/CatalogoPlantillas.h"
#include "electroagenda/repository/RepositorioDocumentos.h"
#include "electroagenda/repository/RepositorioElectrodomesticos.h"
#include "electroagenda/repository/RepositorioPropietarios.h"
#include "electroagenda/repository/RepositorioTecnicos.h"

int main() {
    using namespace electroagenda;
    try {
        const std::filesystem::path carpetaDatos = "datos";
        RepositorioTecnicos repositorioTecnicos(carpetaDatos / "tecnicos.txt");
        RepositorioElectrodomesticos repositorioEquipos(carpetaDatos / "electrodomesticos.txt", repositorioTecnicos);
        RepositorioPropietarios repositorioPropietarios(carpetaDatos / "propietarios.txt");
        RepositorioDocumentos repositorioDocumentos(carpetaDatos / "hojas_de_vida");
        const CatalogoPlantillas catalogo;

        AutenticacionController autenticacion(repositorioPropietarios);
        InventarioController inventario(repositorioEquipos, catalogo);
        MantenimientoController mantenimiento(repositorioEquipos, repositorioTecnicos, catalogo);
        AlertaController alertas(repositorioEquipos);
        ReporteController reportes(repositorioEquipos, repositorioDocumentos);

        MenuConsola menu(autenticacion, inventario, mantenimiento, alertas, reportes);
        menu.ejecutar();
    } catch (const std::exception& error) {
        std::cerr << "Error critico al iniciar ElectroAgenda: " << error.what() << "\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
