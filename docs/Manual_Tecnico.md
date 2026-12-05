# Manual técnico de ElectroAgenda

**Versión 2.0.0 (MVP final)** · Aplicación de Metodologías de Diseño de Software · Institución Universitaria Salazar y Herrera
Autor: Juan Andrés Loaiza · Repositorio: <https://github.com/juanlh00/ElectroAgenda> (rama `main`, etiqueta `v2.0.0-mvp-final`)

Este manual está dirigido a quien necesite compilar, ejecutar, mantener o extender ElectroAgenda. El uso de la aplicación se describe en el [Manual de usuario](Manual_Usuario.md) y las normas de programación en [ESTANDARES_DE_CODIGO.md](ESTANDARES_DE_CODIGO.md).

## Contenido

1. [Requisitos del entorno](#1-requisitos-del-entorno)
2. [Compilación y ejecución desde cero](#2-compilación-y-ejecución-desde-cero)
3. [Arquitectura y estructura de carpetas](#3-arquitectura-y-estructura-de-carpetas)
4. [Persistencia y estructura de archivos](#4-persistencia-y-estructura-de-archivos)
5. [Control de errores](#5-control-de-errores)
6. [Pruebas y verificación de calidad](#6-pruebas-y-verificación-de-calidad)
7. [Guía de extensibilidad orientada a objetos](#7-guía-de-extensibilidad-orientada-a-objetos)
8. [Flujo de trabajo con Git](#8-flujo-de-trabajo-con-git)
9. [Solución de problemas](#9-solución-de-problemas)

---

## 1. Requisitos del entorno

| Componente | Versión mínima | Uso | Obligatorio |
|---|---|---|---|
| Compilador C++17 | g++ 9 (MinGW-w64 en Windows), clang 10 o Visual Studio 2019 | Compilar la aplicación y las pruebas | Sí |
| Git | 2.30 | Clonar el repositorio | Sí (o descargar el ZIP) |
| CMake | 3.16 | Construcción multiplataforma y `ctest` | No |
| clang-format / clang-tidy | 14 | Formato y análisis estático | No |
| Doxygen | 1.9 | Documentación de la API (`docs/Doxyfile`) | No |
| Java 11 + PlantUML | 1.2023 | Regenerar los diagramas de `docs/diagramas` | No |
| Lector de PDF | Cualquiera (Edge, Chrome, Adobe) | Abrir las hojas de vida generadas | No |

- **Sin librerías externas.** El código usa solo la biblioteca estándar de C++17 (RNF-06): el cifrado SHA-256 y el generador de PDF están escritos en el propio proyecto.
- **Sistemas operativos probados:** Windows 10/11 (ejecutable compilado con MinGW-w64) y Linux (Ubuntu 24.04 con g++ 13 y clang 18).
- **Recursos:** menos de 5 MB de disco y menos de 20 MB de memoria. La carga de 200 equipos con 5.000 servicios y el cálculo del panel tardan menos de 1 segundo (prueba de rendimiento, RNF-02).

## 2. Compilación y ejecución desde cero

### 2.1 Windows con MinGW-w64 (recomendado)

1. **Instalar el compilador.** Descargue MSYS2 desde <https://www.msys2.org>, instálelo y, en la terminal *MSYS2 UCRT64*, ejecute:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake git
   ```
   Alternativa sin instalador: descargue WinLibs (<https://winlibs.com>, versión UCRT, 64 bits) y descomprímalo en `C:\mingw64`.
2. **Agregar el compilador al PATH.** Agregue `C:\msys64\ucrt64\bin` (o `C:\mingw64\bin`) a la variable de entorno `Path` del usuario y abra una nueva ventana de *Símbolo del sistema*.
3. **Verificar la instalación:**
   ```bat
   g++ --version
   ```
   Debe mostrar la versión 9 o superior.
4. **Obtener el código:**
   ```bat
   git clone https://github.com/juanlh00/ElectroAgenda.git
   cd ElectroAgenda
   git checkout v2.0.0-mvp-final
   ```
5. **Compilar** la aplicación y las pruebas:
   ```bat
   scripts\compilar.bat
   ```
   El script compila con `-std=c++17 -Wall -Wextra -Wpedantic -O2` y deja `bin\electroagenda.exe` y `bin\pruebas.exe`.
6. **Ejecutar las pruebas** (deben terminar con `0 fallidas`):
   ```bat
   bin\pruebas.exe
   ```
7. **Ejecutar la aplicación:**
   ```bat
   bin\electroagenda.exe
   ```
   La carpeta `datos\` se crea en la carpeta desde la que se ejecuta el programa.

### 2.2 Linux o macOS

```bash
sudo apt install g++ cmake git          # Debian/Ubuntu (en macOS: xcode-select --install)
git clone https://github.com/juanlh00/ElectroAgenda.git
cd ElectroAgenda && git checkout v2.0.0-mvp-final
./scripts/compilar.sh
./bin/pruebas
./bin/electroagenda
```

### 2.3 Con CMake (cualquier sistema)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/electroagenda            # En Windows: build\electroagenda.exe
```

- Para tratar las advertencias como errores, agregue `-DELECTROAGENDA_ADVERTENCIAS_COMO_ERRORES=ON`.
- Con Visual Studio, genere la solución con `cmake -S . -B build -G "Visual Studio 17 2022"` y abra `build\ElectroAgenda.sln`.
- El archivo `CMakeLists.txt` define tres objetivos: `electroagenda_nucleo` (biblioteca estática con las capas entity, repository, control y util), `electroagenda` (aplicación de consola) y `pruebas`.

### 2.4 Modo demostración

La fecha actual se toma del reloj del sistema. Para repetir una demostración con resultados idénticos:

| Sistema | Comando | Efecto |
|---|---|---|
| Windows | `scripts\demo.bat` | Compila si hace falta, crea `datos_demo\` vacía y ejecuta con la fecha 2026-11-25 |
| Linux | `./scripts/demo.sh` | Igual que en Windows |
| Manual | `set ELECTROAGENDA_HOY=2026-11-25` (Windows) o `ELECTROAGENDA_HOY=2026-11-25 ./bin/electroagenda` | Fija la fecha con la variable de entorno `ELECTROAGENDA_HOY` |

## 3. Arquitectura y estructura de carpetas

ElectroAgenda sigue una arquitectura en cuatro capas que corresponde uno a uno con los estereotipos del diagrama de clases (`docs/diagramas/fig4_clases.png`):

```
boundary  ──►  control  ──►  repository (interfaces)  ──►  entity
   MenuConsola      *Controller        IRepositorio*              Electrodomestico, Fecha...
```

| Carpeta | Estereotipo | Clases | Responsabilidad |
|---|---|---|---|
| `include/electroagenda/boundary`, `src/boundary` | «boundary» | `MenuConsola`, `LectorEntrada`, `FormatoConsola` | Menús, lectura validada de datos y presentación. Atrapa las excepciones y muestra mensajes comprensibles. |
| `.../control` | «control» | `AutenticacionController`, `InventarioController`, `MantenimientoController`, `AlertaController`, `ReporteController` | Un controlador por grupo de casos de uso; coordinan entidades y repositorios. |
| `.../repository` | «repository» | `IRepositorio*` (interfaces), `Repositorio*`, `ArchivoDeTexto`, `CatalogoPlantillas`, `BitacoraErrores`, `ErrorDePersistencia` | Persistencia en archivos, documentos PDF y bitácora técnica. |
| `.../entity` | «entity» | `Electrodomestico`, `Garantia`, `TareaMantenimiento`, `RegistroServicio`, `Tecnico`, `Propietario`, `Alerta` y sus subclases, `PanelAlertas`, `ReporteCostos`, `Fecha`, enumeraciones, `ErrorDeNegocio` | Modelo de dominio y reglas de negocio; no depende de ninguna otra capa. |
| `.../util` | «utility» | `Sha256`, `DocumentoPdf`, `Moneda` | Servicios técnicos sin estado de negocio. |
| `src/main.cpp` | — | — | *Composition root*: crea los repositorios, se los entrega a los controladores y estos al menú. |
| `tests/` | — | Pruebas por capa y `dobles/RepositoriosEnMemoria.h` | 119 pruebas automatizadas. |
| `docs/` | — | Manuales, estándares, diagramas UML/C4, `Doxyfile` | Documentación. |
| `scripts/` | — | `compilar`, `demo` (`.bat` y `.sh`) | Compilación y demostración. |

**Reglas que se verifican en revisión de código:**

- La capa boundary nunca usa un repositorio: solo llama a los controladores.
- Los controladores dependen de las interfaces `IRepositorio*`, no de las clases que escriben archivos (principio de inversión de dependencias). Por eso las pruebas reemplazan los repositorios por dobles en memoria.
- Las reglas de negocio viven en las entidades y se protegen con `ErrorDeNegocio`: un objeto inválido no se puede construir.
- Las entidades se pasan por copia o por referencia constante; la memoria dinámica usa `std::unique_ptr` (composición de alertas) y `std::shared_ptr` (técnico compartido por varios servicios).

**Flujos críticos de extremo a extremo** (detallados en las figuras 5 y 6 del documento de entrega):

| Flujo | Recorrido por capas |
|---|---|
| Registrar servicio (CU-05) | `MenuConsola` → `MantenimientoController::registrarServicio` → `Electrodomestico::registrarServicio` → `TareaMantenimiento::registrarCumplimiento` → `RepositorioElectrodomesticos::guardar` (escritura atómica) |
| Panel de alertas y posposición (CU-04 y CU-08) | `MenuConsola` → `AlertaController::generarPanel` → `TareaMantenimiento::obtenerEstado` / `estaPospuesta` → `PanelAlertas`; luego `MantenimientoController::posponerTarea` → `RepositorioElectrodomesticos::guardar` |
| Hoja de vida en PDF (CU-09) | `MenuConsola` → `ReporteController::generarHojaDeVida` → `DocumentoPdf::generar` → `RepositorioDocumentos::guardar` (binario y atómico) |
| Reporte de costos (CU-10) | `MenuConsola` → `ReporteController::generarReporteCostos` → `ReporteCostos::incluirEquipo` |

## 4. Persistencia y estructura de archivos

Todos los datos quedan en la carpeta `datos/`, junto al lugar desde donde se ejecuta el programa:

```
datos/
├── propietarios.txt          Cuenta del propietario (contraseña con sal y SHA-256)
├── electrodomesticos.txt     Equipos con su garantía, tareas y servicios
├── tecnicos.txt              Técnicos y empresas reutilizables
├── errores.log               Bitácora técnica (solo aparece si hubo errores)
└── hojas_de_vida/
    └── equipo_<codigo>.pdf   Hoja de vida generada con la opción 9
```

### 4.1 Formato de los archivos de texto

Cada línea es un registro con campos separados por `|`. Si un texto escrito por el usuario contiene `|` o un salto de línea, se reemplaza por `/` antes de guardar (`ArchivoDeTexto::limpiarCampo`).

| Archivo | Registro | Ejemplo |
|---|---|---|
| `propietarios.txt` | `id\|nombre\|usuario\|sal\|hashSHA256` | `1\|Juan Andres Loaiza\|juan01\|9f2c…\|5be1…` |
| `tecnicos.txt` | `id\|nombre\|telefono` | `1\|TecniHogar\|3001234567` |
| `electrodomesticos.txt` | `E\|id\|tipo\|marca\|modelo\|serie\|ubicacion\|fechaCompra\|estado\|vencimientoGarantia` | `E\|1\|Lavadora\|Samsung\|WW90\|SN-4471\|Patio\|2025-06-15\|ACTIVO\|2026-12-15` |
| | `T\|idEquipo\|idTarea\|nombre\|frecuenciaDias\|fechaUltimo\|pospuestaHasta` | `T\|1\|1\|Descalcificar y limpiar el tambor\|30\|2026-10-26\|2026-12-05` |
| | `S\|idEquipo\|idServicio\|fecha\|tipo\|descripcion\|costo\|idTarea\|idTecnico` | `S\|1\|1\|2026-11-25\|PREVENTIVO\|Limpieza del filtro…\|60000.00\|2\|1` |

- Las fechas usan el formato ISO `AAAA-MM-DD`. Un `-` indica «sin garantía» o «sin posposición».
- `idTarea = 0` significa que el servicio no cumple ninguna tarea; `idTecnico = 0`, que no tiene técnico.
- **Compatibilidad:** las líneas `T` de 6 campos de la versión 1.0 (Sprint 1) se siguen cargando sin posposición.

### 4.2 Garantías de integridad (RNF-03)

1. **Escritura atómica.** Cada guardado escribe un archivo `.tmp` y luego lo renombra sobre el original. Un cierre inesperado deja el archivo anterior completo o el nuevo completo, nunca uno a medias.
2. **Reversión en memoria.** Si la escritura falla, el repositorio restaura el estado anterior del objeto en memoria y lanza `ErrorDePersistencia`. Lo que el usuario ve y lo que hay en disco siempre coinciden.
3. **Tolerancia a líneas dañadas.** Al iniciar, una línea que no se puede interpretar se descarta y se cuenta; las demás se cargan. El usuario ve un aviso y el detalle queda en `errores.log`.
4. **Contraseña protegida.** Solo se guarda la sal aleatoria y el resumen SHA-256 de `sal + contraseña` (RNF-01).

### 4.3 Hojas de vida en PDF

`DocumentoPdf` escribe a mano un PDF 1.4 (ISO 32000-1, sección 7): catálogo, árbol de páginas, cuatro fuentes estándar (Helvetica, Helvetica-Bold, Courier y Courier-Bold) con codificación WinAnsi, un flujo de contenido por página, tabla `xref` con la posición en bytes de cada objeto y `trailer`.

- El texto se convierte de UTF-8 a WinAnsi (`á` = `0xE1`, `ñ` = `0xF1`). Si un byte no es UTF-8 válido se interpreta como CP850, la codificación de la consola de Windows en español, de modo que las tildes escritas en la consola también se ven bien.
- Los caracteres `(`, `)` y `\` se escapan. Cuando el texto llega al margen inferior se abre otra página y cada página lleva el pie «Página N de M».
- `RepositorioDocumentos` escribe en **modo binario** (en Windows el modo texto convertiría `\n` en `\r\n` y dañaría la tabla `xref`) y de forma atómica. Si el PDF está abierto y bloqueado por otro programa, el temporal se borra y se informa al usuario.

### 4.4 Bitácora de errores

`datos/errores.log` recibe una línea por error con el formato `AAAA-MM-DD HH:MM:SS | origen | detalle`. Los orígenes son `carga` (línea dañada), `persistencia` (fallo de escritura), `inesperado` (excepción no prevista dentro de una opción), `sesion` y `inicio`. `BitacoraErrores::registrar` es `noexcept`: si la bitácora no se puede escribir, no oculta el error original.

## 5. Control de errores

| Escenario | Capa | Mecanismo | Respuesta al usuario |
|---|---|---|---|
| Dato con formato inválido (texto en un número, fecha `15/06/2025` o `2026-13-45`) | boundary | `LectorEntrada` valida la sintaxis y el rango y vuelve a preguntar | `[!] Formato de fecha invalido. Use AAAA-MM-DD.` / `[!] La fecha 2026-13-45 no existe en el calendario.` |
| Costo no numérico, infinito o mayor a $100.000.000 | boundary y entity | `leerDecimal` con `std::isfinite` y rango; `RegistroServicio` lanza `ErrorDeNegocio` como segunda barrera | `[!] Ingrese un valor numerico entre 0 y 100.000.000.` |
| Código de equipo o de tarea inexistente | boundary | `seleccionarEquipo` y `seleccionarTareaCumplida` vuelven a preguntar | `[!] El codigo 99 no esta en la lista.` |
| Regla de negocio violada (serie repetida, fecha futura, posponer una tarea al día, período invertido) | entity y control | `ErrorDeNegocio` atrapado en `MenuConsola::ejecutarOpcion` | `[!] No se pudo completar la operacion: <motivo>` y vuelve al menú |
| Credenciales incorrectas o intentos agotados | control | `AutenticacionController` devuelve `ResultadoAcceso`; bloqueo de 60 s tras 3 intentos | `[!] Usuario o contrasena incorrectos. Intentos restantes: 2` |
| Falla al escribir en disco (archivo bloqueado, disco lleno, sin permisos) | repository | Escritura atómica, reversión en memoria, `ErrorDePersistencia`, registro en `errores.log` | Mensaje con la acción sugerida, **sin trazas técnicas** |
| Línea dañada en un archivo de datos | repository | Se descarta y se cuenta al cargar; se registra en `errores.log` | `[!] Aviso: se omitieron 1 registro(s) danado(s) de electrodomesticos.txt.` |
| Excepción no prevista dentro de una opción | boundary | `catch (std::exception)` en `ejecutarOpcion`; detalle a la bitácora | `[!] Ocurrio un error inesperado y la operacion se cancelo.` La aplicación sigue |
| No se puede crear la carpeta `datos` al iniciar | `main` | `catch` en el *composition root*; código de salida 1 | `No se pudo iniciar ElectroAgenda. Verifique que la carpeta 'datos'…` |
| Fin de la entrada (Ctrl+Z en Windows, Ctrl+D en Linux) | boundary | `LectorEntrada` lanza `FinDeEntrada` | `Entrada finalizada. ElectroAgenda se cierra de forma segura.` |

## 6. Pruebas y verificación de calidad

El ejecutable `pruebas` corre 119 pruebas automatizadas agrupadas por capa:

| Archivo | Qué prueba |
|---|---|
| `tests/PruebasEntidades.cpp` | Fechas, estados de tareas, posposición, garantía, servicios, costos, reporte de costos y contraseñas |
| `tests/PruebasRepositorios.cpp` | Persistencia y recarga, separador `\|`, líneas dañadas, compatibilidad con 6 campos, falla de escritura y bitácora |
| `tests/PruebasControladores.cpp` | Casos de uso con repositorios en memoria (inventario, mantenimiento, alertas, posposición, autenticación y reportes) |
| `tests/PruebasEntrada.cpp` | Validación de la entrada con `LectorEntrada` sobre flujos simulados |
| `tests/PruebasDocumentos.cpp` | Estructura del PDF (encabezado, `xref`, paginación, WinAnsi), escritura binaria y hoja de vida |
| `tests/PruebasRendimiento.cpp` | Carga de 200 equipos y 5.000 servicios en menos de 1 segundo |

Verificaciones adicionales usadas en la entrega final:

```bash
# Formato
clang-format --dry-run --Werror $(git ls-files '*.h' '*.cpp')
# Análisis estático (sin hallazgos)
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON && clang-tidy -p build src/*/*.cpp src/main.cpp tests/*.cpp
# Memoria y comportamiento indefinido
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"
cmake --build build-asan && ./build-asan/pruebas
# Validación del PDF generado
qpdf --check datos/hojas_de_vida/equipo_1.pdf
# Documentación de la API
doxygen docs/Doxyfile        # Genera docs/api/html/index.html
```

## 7. Guía de extensibilidad orientada a objetos

El diseño se preparó para crecer sin modificar el código que ya funciona (principio abierto/cerrado). Estos son los puntos de extensión y los pasos para cada uno.

### 7.1 Agregar un nuevo tipo de alerta

*Ejemplo: avisar cuando un equipo cumple 10 años de uso.*

1. Cree `AlertaVidaUtil` como subclase de `Alerta` en `entity/` e implemente `getMensaje()` y `getNivel()`.
2. En `AlertaController::generarPanel`, agregue la condición y `panel.agregar(std::make_unique<AlertaVidaUtil>(...))`.
3. `MenuConsola` no cambia: muestra cualquier alerta mediante la llamada polimórfica `alerta->getMensaje()`.
4. Agregue la prueba en `PruebasControladores.cpp` y la clase en el diagrama de clases.

### 7.2 Cambiar el mecanismo de persistencia

*Ejemplo: guardar en SQLite en lugar de archivos de texto.*

1. Implemente `IRepositorioElectrodomesticos` (y las demás interfaces que necesite) en una clase nueva, por ejemplo `RepositorioElectrodomesticosSqlite`.
2. Cambie una sola línea en `src/main.cpp` para construir la clase nueva.
3. Ningún controlador ni entidad cambia, y sus pruebas siguen pasando porque usan los dobles en memoria.
4. Respete el contrato: `guardar()` persiste de inmediato y, si falla, deja la memoria como estaba y lanza `ErrorDePersistencia`.

### 7.3 Agregar un reporte o documento

1. Agregue el método al `ReporteController` (o cree un controlador nuevo si el reporte es de otro dominio).
2. Arme el contenido con `DocumentoPdf` (`agregarLinea`, `agregarFilaTabla`, `agregarEspacio`) y guárdelo con `IRepositorioDocumentos::guardar`. El controlador nunca escribe archivos directamente.
3. Si el reporte tiene cálculos, póngalos en una entidad (como `ReporteCostos`) para poder probarlos sin la consola.

### 7.4 Agregar una opción al menú

1. Agregue el valor al `enum class OpcionMenu` y actualice `kOpcionMaxima` en `MenuConsola.cpp`.
2. Agregue la línea del menú en `mostrarMenuPrincipal`, el `case` en `ejecutarOpcion` y el método `pantalla…`.
3. Lea los datos con `LectorEntrada` (nunca con `std::cin` directo) y delegue la lógica al controlador.
4. Las excepciones `ErrorDeNegocio` y `ErrorDePersistencia` ya se atrapan en `ejecutarOpcion`.

### 7.5 Agregar tareas sugeridas para un tipo de equipo

Agregue las filas `{tipo, nombre, frecuenciaDias}` en `src/repository/CatalogoPlantillas.cpp`. El tipo aparece automáticamente en el menú de registro.

### 7.6 Agregar una interfaz gráfica

La lógica está en los controladores, que no conocen la consola. Una interfaz gráfica (por ejemplo, con Qt 6) es otra capa boundary que recibe los mismos controladores desde un `main` propio y comparte los archivos de `datos/` con la versión de consola.

### 7.7 Lista de verificación para cualquier cambio

- [ ] Prueba automatizada nueva o actualizada; `pruebas` termina con `0 fallidas`.
- [ ] Sin advertencias con `-Wall -Wextra -Wpedantic -Wconversion` y sin hallazgos de clang-tidy.
- [ ] Comentarios Doxygen en español en los métodos públicos.
- [ ] Diagramas actualizados en `docs/diagramas` (fuente `.puml` y PNG).
- [ ] Commit con Conventional Commits y la referencia de la historia: `feat: … (HU-xx)`.

## 8. Flujo de trabajo con Git

| Rama | Uso |
|---|---|
| `main` | Versión estable entregada. Solo recibe fusiones desde `develop` y cada versión se etiqueta. |
| `develop` | Integración continua de las historias terminadas. |
| `feature/HU-xx-descripcion` | Una rama por historia de usuario; se fusiona a `develop` con `git merge --no-ff`. |

| Etiqueta | Contenido |
|---|---|
| `v1.0.0-sprint1` | Núcleo funcional del Sprint 1 (CU-01 a CU-07) |
| `v2.0.0-mvp-final` | MVP final: correcciones de la revisión (HU-08 a HU-11), reporte de costos (HU-12), hoja de vida en PDF (HU-13), posposición de alertas (HU-14) y control de errores |

## 9. Solución de problemas

| Síntoma | Causa probable | Solución |
|---|---|---|
| `'g++' no se reconoce como un comando interno o externo` | El compilador no está en el `PATH` | Repita el paso 2 de la sección 2.1 y abra una terminal nueva |
| `error: 'filesystem' is not a namespace-name` | Compilador anterior a g++ 9 | Actualice MinGW-w64 o use MSYS2 |
| `Permission denied` al compilar `bin\electroagenda.exe` | La aplicación sigue abierta | Ciérrela (opción 0) y compile de nuevo |
| Las tildes se ven como símbolos en la consola | La consola usa otra página de códigos | Los textos del programa no llevan tildes; los datos se guardan tal como se escriben y el PDF los convierte correctamente |
| `[!] No se pudieron guardar los cambios en el disco` | Archivo bloqueado, disco lleno o carpeta de solo lectura | Cierre el PDF o el archivo abierto, libere espacio y revise `datos/errores.log` |
| La hoja de vida no se actualiza | El PDF está abierto en un lector que lo bloquea | Cierre el lector y genere la hoja de vida de nuevo |
