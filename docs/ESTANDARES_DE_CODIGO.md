# Estándares de código de ElectroAgenda

Este documento define las normas de programación que sigue el código fuente del proyecto. Su objetivo es que cualquier integrante pueda leer, modificar y revisar el código con los mismos criterios.

## 1. Referencias normativas

| Referencia | Uso en el proyecto |
|---|---|
| ISO/IEC 14882:2017 (C++17) | Versión del lenguaje. Solo se usa la biblioteca estándar; no hay dependencias externas. |
| C++ Core Guidelines (B. Stroustrup y H. Sutter) | Diseño de clases, manejo de recursos (RAII), punteros inteligentes, regla de cero/cinco y manejo de errores. |
| Google C++ Style Guide (adaptada) | Formato, organización de archivos, guardas de inclusión y orden de los `#include`. |
| Principios SOLID (R. C. Martin) | Responsabilidad única por clase e inversión de dependencias mediante interfaces de repositorio. |
| Clean Code (R. C. Martin) | Nombres descriptivos, funciones cortas y sin números mágicos. |
| ISO/IEC 25010 | Atributos de calidad de los requisitos no funcionales (seguridad, rendimiento, fiabilidad, usabilidad, mantenibilidad y portabilidad). |

## 2. Estructura de carpetas

```
ElectroAgenda/
├── include/electroagenda/   Encabezados públicos (.h), una carpeta por capa
│   ├── boundary/            «boundary»   Interfaz de consola
│   ├── control/             «control»    Casos de uso
│   ├── repository/          «repository» Interfaces y persistencia en archivos
│   ├── entity/              «entity»     Modelo de dominio y reglas de negocio
│   └── util/                «utility»    Servicios técnicos (SHA-256, PDF, moneda)
├── src/                     Implementaciones (.cpp) con la misma división por capa
│   └── main.cpp             Punto de entrada: solo ensambla las capas
├── tests/                   Pruebas automatizadas, separadas por capa
│   └── dobles/              Repositorios en memoria para probar los controladores
├── docs/                    Estándares, diagramas UML/C4 y configuración de Doxygen
├── scripts/                 Compilación y demostración en Windows y Linux
└── CMakeLists.txt           Construcción multiplataforma
```

### Regla de dependencias entre capas

```
boundary  ──►  control  ──►  repository (interfaces)  ──►  entity
                  │                                          ▲
                  └──────────────────────────────────────────┘
```

- **boundary** solo conoce a **control**. Nunca incluye archivos de `repository`.
- **control** depende de las **interfaces** `IRepositorio*`, no de las clases que usan archivos (principio de inversión de dependencias).
- **entity** no depende de ninguna otra capa; contiene las reglas de negocio.
- `src/main.cpp` es el único lugar donde se crean las clases concretas y se conectan entre sí (*composition root*).

## 3. Convenciones de nombres

Los identificadores están en español, sin tildes ni ñ, para mantener la trazabilidad con los diagramas UML.

| Elemento | Convención | Ejemplo |
|---|---|---|
| Clase | `PascalCase`, sustantivo singular | `TareaMantenimiento`, `RegistroServicio` |
| Interfaz | Prefijo `I` + `PascalCase` | `IRepositorioElectrodomesticos` |
| Controlador | Sustantivo + sufijo `Controller` | `MantenimientoController` |
| Método | `camelCase`, verbo en infinitivo | `registrarServicio()`, `calcularProximaFecha()` |
| Consulta booleana | Prefijo `es`, `esta`, `existe`, `requiere` | `estaActivo()`, `requiereAviso()` |
| Atributo | `camelCase`, mismo nombre que en el diagrama de clases | `fechaUltimo`, `frecuenciaDias` |
| Constante de clase | `UPPER_SNAKE_CASE` con `static constexpr` | `DIAS_ANTICIPACION`, `MAX_INTENTOS` |
| Constante interna de un `.cpp` | Prefijo `k` + `PascalCase` | `kCamposPorLinea`, `kOpcionMaxima` |
| Enumeración | `enum class` en `PascalCase`; valores en `UPPER_SNAKE_CASE` | `EstadoTarea::VENCIDA` |
| Espacio de nombres | Minúsculas | `electroagenda`, `electroagenda::formato` |
| Archivo | Igual al nombre de la clase que contiene | `TareaMantenimiento.h` / `TareaMantenimiento.cpp` |
| Guarda de inclusión | `ELECTROAGENDA_<CAPA>_<ARCHIVO>_H` | `ELECTROAGENDA_ENTITY_FECHA_H` |

Los parámetros del constructor pueden llamarse igual que el atributo que inicializan; dentro del cuerpo del constructor se usa `this->` para referirse al atributo.

## 4. Archivos y encabezados

1. Una clase por archivo: la declaración en `include/electroagenda/<capa>/Clase.h` y la implementación en `src/<capa>/Clase.cpp`.
2. Todo el código vive dentro del espacio de nombres `electroagenda`.
3. Cada archivo empieza con un comentario Doxygen `@file` y `@brief`.
4. Orden de los `#include`: primero el encabezado propio (en el `.cpp`), luego la biblioteca estándar y por último los encabezados del proyecto, cada grupo en orden alfabético y separado por una línea en blanco.
5. Los encabezados del proyecto se incluyen con su ruta completa: `#include "electroagenda/entity/Fecha.h"`.
6. Prohibido `using namespace` en archivos `.h`.
7. Las funciones auxiliares que solo usa un `.cpp` van en un espacio de nombres anónimo.

## 5. Diseño de clases

- **Encapsulamiento:** todos los atributos son `private` (o `protected` en una clase base abstracta). El acceso es por métodos.
- **Responsabilidad única:** cada clase cumple un solo rol de su capa (por ejemplo, `ArchivoDeTexto` solo lee y escribe archivos; los repositorios solo convierten registros en entidades).
- **Composición antes que herencia:** los repositorios **componen** un `ArchivoDeTexto` en lugar de heredar de él. La herencia se reserva para el polimorfismo real (`Alerta` → `AlertaMantenimiento`, `AlertaGarantia`) y para implementar interfaces.
- **Interfaces:** las clases `IRepositorio*` son abstractas puras, con destructor virtual y sin copia ni movimiento.
- **Corrección de `const`:** todo método que no modifica el objeto es `const`; los parámetros que no se copian se pasan como `const&`.
- **`[[nodiscard]]`** en consultas y fábricas cuyo resultado no debe ignorarse.
- **`explicit`** en constructores de un solo parámetro.
- **`final`** en las clases que no están diseñadas para heredarse.
- **Regla de cero o de cinco:** las entidades usan la regla de cero (copiables por defecto); los controladores, la interfaz y las clases base polimórficas eliminan explícitamente copia y movimiento.
- **Inicializadores por defecto** de los atributos cuando el valor inicial no depende del constructor (`int intentosFallidos = 0;`).
- **Gestión de memoria:** nunca se usa `new` ni `delete`. Composición exclusiva con `std::unique_ptr` o por valor; agregación con `std::shared_ptr`; asociación sin propiedad con referencias o punteros `const`.
- **Sin números mágicos:** los valores de negocio son constantes con nombre (`DIAS_AVISO = 30`) y las opciones del menú son una `enum class`.

## 6. Manejo de errores

| Excepción | Capa | Cuándo se lanza |
|---|---|---|
| `ErrorDeNegocio` | entity | Se viola una regla del dominio (fecha inexistente, costo negativo, servicio anterior al último mantenimiento). |
| `ErrorDePersistencia` | repository | Un archivo de datos no se puede crear, escribir o reemplazar. |
| `FinDeEntrada` | boundary | La entrada estándar se cierra (Ctrl+Z / Ctrl+D). |

- Las reglas se validan **antes** de modificar el estado (operaciones todo o nada).
- La capa boundary captura las excepciones, muestra un mensaje y regresa al menú: el programa nunca se cierra por un dato inválido.
- No se permiten bloques `catch` vacíos; si un error se ignora a propósito, se explica en un comentario.

## 7. Documentación y comentarios

- Cada clase y cada método público se documentan con Doxygen: `@brief`, y cuando aplica `@param`, `@return` y `@throws`. Solo se exceptúan los accesores `get` triviales y las sobrescrituras (`override`), que heredan la documentación de su interfaz.
- El estereotipo UML de cada clase se indica en su comentario (`<<entity>>`, `<<control>>`, …) para mantener la trazabilidad con el diagrama de clases.
- Los comentarios explican el **porqué** de una decisión, no repiten lo que el código ya dice.
- La documentación HTML se genera con `doxygen docs/Doxyfile`.

## 8. Formato

- El formato lo aplica automáticamente **clang-format** con el archivo `.clang-format` (estilo Google, sangría de 4 espacios y líneas de máximo 120 caracteres).
- Archivos en UTF-8 con fin de línea LF (`.editorconfig` y `.gitattributes`); los scripts `.bat` usan CRLF.
- Llaves en la misma línea de la instrucción y siempre presentes, incluso en bloques de una línea.
- Los textos que se muestran en la consola se escriben sin tildes para que se vean bien en cualquier terminal de Windows o Linux.

## 9. Calidad y verificación

Antes de entregar o subir cambios, el código debe cumplir:

1. **Compilar sin advertencias** con `-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wold-style-cast` (g++) o `/W4` (Visual Studio). CMake permite tratarlas como errores con `-DELECTROAGENDA_ADVERTENCIAS_COMO_ERRORES=ON`.
2. **Pasar el análisis estático** de clang-tidy con la configuración `.clang-tidy` (C++ Core Guidelines, bugprone, modernize, performance y readability).
3. **Pasar el 100 % de las pruebas automatizadas** (`ctest` o `bin/pruebas`).
4. **No presentar errores de memoria** al ejecutar las pruebas con AddressSanitizer y UndefinedBehaviorSanitizer (`-fsanitize=address,undefined`).

## 10. Control de versiones

- Mensajes de commit con el formato *Conventional Commits*: `tipo: descripción en imperativo`.
  - `feat:` nueva funcionalidad · `fix:` corrección · `refactor:` cambio interno sin alterar el comportamiento · `test:` pruebas · `docs:` documentación · `build:` compilación.
  - Ejemplo: `feat: registrar servicio tecnico y actualizar el plan de mantenimiento`.
- Ramas: `main` (versión entregable), `develop` (integración) y `feature/<nombre>` para cada historia de usuario (por ejemplo, `feature/HU-05-registrar-servicio`).
- No se suben archivos generados: `build/`, `bin/`, `datos/` ni ejecutables (`.gitignore`).

## 11. Lista de verificación para revisar código

- [ ] La clase está en la carpeta de su capa y respeta la regla de dependencias.
- [ ] Los nombres siguen la tabla de la sección 3 y coinciden con el diagrama de clases.
- [ ] Los atributos son privados y los métodos de consulta son `const`.
- [ ] No hay `new`, `delete`, números mágicos ni `catch` vacíos.
- [ ] Las reglas de negocio se validan antes de modificar el estado.
- [ ] La clase y sus métodos públicos tienen comentarios Doxygen.
- [ ] El código está formateado con clang-format.
- [ ] Compila sin advertencias y todas las pruebas pasan.
