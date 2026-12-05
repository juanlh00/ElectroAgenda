# ElectroAgenda

**Control de vencimiento y mantenimiento preventivo de electrodomésticos del hogar.**
Versión 2.0.0 — MVP final · Aplicación de Metodologías de Diseño de Software · Institución Universitaria Salazar y Herrera.

ElectroAgenda es una aplicación de consola en C++17 que permite al propietario de un hogar registrar sus electrodomésticos, programar su mantenimiento preventivo, consultar y posponer las alertas de vencimiento, llevar el historial de servicios técnicos con sus costos, obtener un reporte de costos por período y generar la hoja de vida de cada equipo en PDF para enviársela al técnico.

| Documento | Contenido |
|---|---|
| [`docs/Manual_Tecnico.md`](docs/Manual_Tecnico.md) | Requisitos del entorno, compilación desde cero, persistencia y guía para extender el sistema |
| [`docs/Manual_Usuario.md`](docs/Manual_Usuario.md) | Guía por actor, ejemplos de datos válidos e interpretación de los mensajes |
| [`docs/ESTANDARES_DE_CODIGO.md`](docs/ESTANDARES_DE_CODIGO.md) | Normas de programación del proyecto |

```bash
git clone https://github.com/juanlh00/ElectroAgenda.git
```

## Requisitos

- Compilador con soporte de C++17: **g++ 9 o superior** (MinGW-w64 en Windows) o **Visual Studio 2019 o superior**.
- **CMake 3.16 o superior** (opcional).
- No usa librerías externas.

## Compilar y ejecutar

### Opción 1: scripts (la más sencilla)

| Sistema | Compilar | Ejecutar |
|---|---|---|
| Windows | `scripts\compilar.bat` | `bin\electroagenda.exe` |
| Linux / macOS / Git Bash | `./scripts/compilar.sh` | `./bin/electroagenda` |

Las pruebas quedan en `bin\pruebas.exe` (Windows) o `./bin/pruebas` (Linux).

### Opción 2: CMake

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/electroagenda
```

### Opción 3: g++ directo

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/*/*.cpp -o electroagenda
g++ -std=c++17 -Wall -Wextra -Iinclude -Itests tests/*.cpp src/boundary/LectorEntrada.cpp src/entity/*.cpp src/control/*.cpp src/repository/*.cpp src/util/*.cpp -o pruebas
```

Los datos se guardan en la carpeta `datos/`, que se crea en el lugar desde donde se ejecuta el programa. Allí quedan también las hojas de vida en PDF (`datos/hojas_de_vida/`) y la bitácora de errores técnicos (`datos/errores.log`).

## Modo demostración

La fecha actual se toma del reloj del sistema. Para que la demostración sea repetible, `scripts/demo.bat` (o `scripts/demo.sh`) ejecuta la aplicación con una carpeta de datos limpia y la fecha fijada en **2026-11-25** mediante la variable de entorno `ELECTROAGENDA_HOY`.

## Estructura del proyecto

```
ElectroAgenda/
├── include/electroagenda/
│   ├── boundary/     MenuConsola, LectorEntrada, FormatoConsola
│   ├── control/      AutenticacionController, InventarioController, MantenimientoController,
│   │                 AlertaController, ReporteController, ResultadoAcceso
│   ├── repository/   IRepositorioPropietarios, IRepositorioElectrodomesticos, IRepositorioTecnicos,
│   │                 IRepositorioDocumentos, RepositorioPropietarios, RepositorioElectrodomesticos,
│   │                 RepositorioTecnicos, RepositorioDocumentos, ArchivoDeTexto, CatalogoPlantillas,
│   │                 BitacoraErrores, ErrorDePersistencia
│   ├── entity/       Electrodomestico, Garantia, TareaMantenimiento, RegistroServicio, Tecnico,
│   │                 Propietario, PlantillaTarea, Alerta, AlertaMantenimiento, AlertaGarantia,
│   │                 PanelAlertas, ReporteCostos, Fecha, EstadoEquipo, EstadoTarea, TipoServicio,
│   │                 ErrorDeNegocio
│   └── util/         Sha256, DocumentoPdf, Moneda
├── src/              Implementaciones (.cpp) con la misma estructura y main.cpp
├── tests/            Pruebas por capa y dobles de prueba (repositorios en memoria)
├── docs/             Manuales técnico y de usuario, estándares, diagramas UML/C4 y Doxyfile
├── scripts/          Compilación y demostración para Windows y Linux
├── .gitattributes    Finales de línea (LF; CRLF para los .bat)
├── .clang-format     Formato automático del código
├── .clang-tidy       Reglas de análisis estático
└── CMakeLists.txt
```

## Arquitectura

El código sigue una arquitectura en cuatro capas que corresponde a los estereotipos del diagrama de clases:

```
boundary  ──►  control  ──►  repository (interfaces)  ──►  entity
```

- La interfaz (`boundary`) solo llama a los controladores; nunca accede a los repositorios.
- Los controladores dependen de las interfaces `IRepositorio*`, no de los archivos. Por eso las pruebas pueden reemplazar los repositorios por versiones en memoria.
- Las reglas de negocio viven en las entidades (`entity`), que no dependen de ninguna otra capa.
- `src/main.cpp` solo crea los objetos y los conecta.

El detalle de las normas de programación está en [`docs/ESTANDARES_DE_CODIGO.md`](docs/ESTANDARES_DE_CODIGO.md).

## Casos de uso implementados

| Caso de uso | Opción del menú | Controlador |
|---|---|---|
| CU-01 Iniciar sesión (y crear la cuenta en el primer uso) | Al abrir el programa | `AutenticacionController` |
| CU-02 Registrar electrodoméstico | 1 | `InventarioController` |
| CU-03 Programar tarea de mantenimiento | 3 (o al registrar un equipo) | `MantenimientoController` |
| CU-04 Consultar panel de alertas | 4 | `AlertaController` |
| CU-05 Registrar servicio técnico | 5 | `MantenimientoController` |
| CU-06 Consultar historial del equipo | 6 | `MantenimientoController` |
| CU-07 Dar de baja un electrodoméstico | 7 | `InventarioController` |
| CU-08 Posponer una alerta (extiende CU-04) | 4, al final del panel | `MantenimientoController` |
| CU-09 Generar la hoja de vida del equipo en PDF | 9 | `ReporteController` |
| CU-10 Consultar el reporte de costos por período | 8 | `ReporteController` |

## Calidad

- Compila sin advertencias con `-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wold-style-cast`.
- Sin hallazgos de clang-tidy con la configuración `.clang-tidy`.
- 119 pruebas automatizadas (entidades, repositorios, controladores, lectura de datos, documentos PDF y rendimiento), también ejecutadas con AddressSanitizer y UndefinedBehaviorSanitizer.
- Documentación de la API con Doxygen: `doxygen docs/Doxyfile`.

## Formato de los archivos de datos

| Archivo | Registro |
|---|---|
| `datos/propietarios.txt` | `id\|nombre\|usuario\|sal\|hashSHA256` |
| `datos/tecnicos.txt` | `id\|nombre\|telefono` |
| `datos/electrodomesticos.txt` | `E\|id\|tipo\|marca\|modelo\|serie\|ubicacion\|fechaCompra\|estado\|vencimientoGarantia` |
| | `T\|idEquipo\|idTarea\|nombre\|frecuenciaDias\|fechaUltimo\|pospuestaHasta` (fecha o `-`) |
| | `S\|idEquipo\|idServicio\|fecha\|tipo\|descripcion\|costo\|idTarea\|idTecnico` |

| `datos/hojas_de_vida/equipo_<id>.pdf` | Hoja de vida del equipo (PDF 1.4, se reemplaza al generarla de nuevo) |
| `datos/errores.log` | `fecha hora \| origen \| detalle técnico` |

Las líneas `T` de 6 campos (versión 1.0 del Sprint 1) se siguen cargando sin posposición, de modo que los datos anteriores no se pierden al actualizar.

Cada guardado escribe primero un archivo `.tmp` y luego lo renombra sobre el original, de modo que un cierre inesperado no deja datos a medias. Si la escritura falla, el repositorio deshace el cambio en memoria, el usuario recibe un mensaje claro y el detalle técnico queda en `datos/errores.log`.
