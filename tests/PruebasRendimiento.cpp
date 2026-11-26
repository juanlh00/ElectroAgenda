/**
 * @file PruebasRendimiento.cpp
 * @brief Prueba de carga del requisito RNF-02.
 */
#include <chrono>
#include <iostream>
#include <string>

#include "MarcoPruebas.h"
#include "electroagenda/control/AlertaController.h"
#include "electroagenda/repository/RepositorioElectrodomesticos.h"
#include "electroagenda/repository/RepositorioTecnicos.h"

namespace pruebas {

using electroagenda::AlertaController;
using electroagenda::Electrodomestico;
using electroagenda::Fecha;
using electroagenda::RepositorioElectrodomesticos;
using electroagenda::RepositorioTecnicos;
using electroagenda::TipoServicio;

namespace {

constexpr int kEquipos = 200;
constexpr int kTareasPorEquipo = 5;
constexpr int kServiciosPorEquipo = 25;
constexpr long long kLimiteMilisegundos = 1000;

void crearDatosDeCarga(const std::filesystem::path& carpeta) {
    RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
    RepositorioElectrodomesticos equipos(carpeta / "electrodomesticos.txt", tecnicos);
    for (int i = 1; i <= kEquipos; ++i) {
        Electrodomestico equipo(i, "Lavadora", "Marca", "M", "S" + std::to_string(i), "Casa", Fecha(2020, 1, 1),
                                Fecha(2027, 1, 1));
        for (int t = 1; t <= kTareasPorEquipo; ++t) {
            (void)equipo.agregarTarea("Tarea " + std::to_string(t), 30 * t, Fecha(2020, 1, 1));
        }
        for (int s = 1; s <= kServiciosPorEquipo; ++s) {
            (void)equipo.registrarServicio(Fecha(2020, 1, 1).sumarDias(s * 30), TipoServicio::PREVENTIVO, "Servicio",
                                           50000, 1 + (s % kTareasPorEquipo), nullptr);
        }
        equipos.guardar(equipo);
    }
}

}  // namespace

void ejecutarPruebasRendimiento() {
    seccion("Rendimiento (RNF-02)");
    const auto carpeta = carpetaTemporal("rendimiento");
    crearDatosDeCarga(carpeta);

    const auto inicio = std::chrono::steady_clock::now();
    RepositorioTecnicos tecnicos(carpeta / "tecnicos.txt");
    RepositorioElectrodomesticos equipos(carpeta / "electrodomesticos.txt", tecnicos);
    AlertaController controlador(equipos);
    const auto panel = controlador.generarPanel(Fecha(2026, 11, 25));
    const auto milisegundos =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - inicio).count();

    std::cout << "          200 equipos, 1.000 tareas y 5.000 servicios: carga + panel en " << milisegundos << " ms\n";
    verificar(equipos.listarTodos().size() == static_cast<std::size_t>(kEquipos) && !panel.estaVacio(),
              "Se cargan los 200 equipos y se genera el panel");
    verificar(milisegundos < kLimiteMilisegundos, "Carga y panel de alertas en menos de 1 segundo");
}

}  // namespace pruebas
