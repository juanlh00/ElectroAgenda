# =============================================================================
# ElectroAgenda - Sprint 1 (Nucleo funcional del MVP)
# Compilacion:  cmake -S . -B build  &&  cmake --build build
# Pruebas:      ctest --test-dir build --output-on-failure
# =============================================================================
cmake_minimum_required(VERSION 3.16)
project(ElectroAgenda VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ELECTROAGENDA_ADVERTENCIAS_COMO_ERRORES "Tratar las advertencias como errores" OFF)

# Advertencias estrictas para todos los objetivos del proyecto.
add_library(electroagenda_opciones INTERFACE)
if(MSVC)
    target_compile_options(electroagenda_opciones INTERFACE /W4 /utf-8 /permissive-)
    target_compile_definitions(electroagenda_opciones INTERFACE _CRT_SECURE_NO_WARNINGS)
    if(ELECTROAGENDA_ADVERTENCIAS_COMO_ERRORES)
        target_compile_options(electroagenda_opciones INTERFACE /WX)
    endif()
else()
    target_compile_options(electroagenda_opciones INTERFACE -Wall -Wextra -Wpedantic -Wconversion
                                                            -Wsign-conversion -Wnon-virtual-dtor -Wold-style-cast)
    if(ELECTROAGENDA_ADVERTENCIAS_COMO_ERRORES)
        target_compile_options(electroagenda_opciones INTERFACE -Werror)
    endif()
endif()

# -----------------------------------------------------------------------------
# Nucleo: capas entity, repository, control y util (sin interfaz de usuario).
# -----------------------------------------------------------------------------
add_library(electroagenda_nucleo STATIC
    src/entity/Fecha.cpp
    src/entity/Propietario.cpp
    src/entity/Garantia.cpp
    src/entity/Tecnico.cpp
    src/entity/PlantillaTarea.cpp
    src/entity/TareaMantenimiento.cpp
    src/entity/RegistroServicio.cpp
    src/entity/Electrodomestico.cpp
    src/entity/Alerta.cpp
    src/entity/AlertaMantenimiento.cpp
    src/entity/AlertaGarantia.cpp
    src/entity/PanelAlertas.cpp
    src/entity/ReporteCostos.cpp
    src/repository/ArchivoDeTexto.cpp
    src/repository/RepositorioPropietarios.cpp
    src/repository/RepositorioTecnicos.cpp
    src/repository/RepositorioElectrodomesticos.cpp
    src/repository/CatalogoPlantillas.cpp
    src/repository/RepositorioDocumentos.cpp
    src/repository/BitacoraErrores.cpp
    src/control/AutenticacionController.cpp
    src/control/InventarioController.cpp
    src/control/MantenimientoController.cpp
    src/control/AlertaController.cpp
    src/control/ReporteController.cpp
    src/util/Sha256.cpp
    src/util/Moneda.cpp
    src/util/DocumentoPdf.cpp
)
target_include_directories(electroagenda_nucleo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(electroagenda_nucleo PRIVATE electroagenda_opciones)

# -----------------------------------------------------------------------------
# Aplicacion de consola (capa boundary + main).
# -----------------------------------------------------------------------------
add_executable(electroagenda
    src/main.cpp
    src/boundary/LectorEntrada.cpp
    src/boundary/FormatoConsola.cpp
    src/boundary/MenuConsola.cpp
)
target_link_libraries(electroagenda PRIVATE electroagenda_nucleo electroagenda_opciones)

# -----------------------------------------------------------------------------
# Pruebas automatizadas.
# -----------------------------------------------------------------------------
enable_testing()
add_executable(pruebas
    tests/main_pruebas.cpp
    tests/PruebasEntidades.cpp
    tests/PruebasRepositorios.cpp
    tests/PruebasControladores.cpp
    tests/PruebasEntrada.cpp
    tests/PruebasDocumentos.cpp
    tests/PruebasRendimiento.cpp
    src/boundary/LectorEntrada.cpp
)
target_include_directories(pruebas PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
target_link_libraries(pruebas PRIVATE electroagenda_nucleo electroagenda_opciones)
add_test(NAME pruebas_electroagenda COMMAND pruebas)
