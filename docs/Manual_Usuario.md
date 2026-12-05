# Manual de usuario de ElectroAgenda

**Versión 2.0.0 (MVP final)** · Autor: Juan Andrés Loaiza

ElectroAgenda le ayuda a llevar el control del mantenimiento preventivo de los electrodomésticos de su hogar: le avisa cuándo toca cada mantenimiento, cuándo vence una garantía, cuánto ha gastado y le prepara la hoja de vida de cada equipo para que se la envíe al técnico.

Las imágenes de este manual son capturas reales de la aplicación. Lo que escribe el usuario aparece en **cian**, las confirmaciones `[OK]` en verde y los avisos `[!]` en amarillo. Las capturas se tomaron con la fecha de demostración 25 de noviembre de 2026.

## Contenido

1. [Antes de empezar](#1-antes-de-empezar)
2. [Guía para el propietario del hogar](#2-guía-para-el-propietario-del-hogar)
3. [Guía para el técnico de servicio](#3-guía-para-el-técnico-de-servicio)
4. [Ejemplos de datos válidos](#4-ejemplos-de-datos-válidos)
5. [Interpretación de los mensajes del sistema](#5-interpretación-de-los-mensajes-del-sistema)
6. [Preguntas frecuentes](#6-preguntas-frecuentes)

---

## 1. Antes de empezar

| Actor | Qué hace con ElectroAgenda |
|---|---|
| **Propietario del hogar** | Es el único usuario de la aplicación. Registra sus equipos, programa los mantenimientos, revisa las alertas, registra los servicios y consulta historial, costos y hojas de vida. |
| **Técnico de servicio** | No usa la aplicación. Recibe del propietario la hoja de vida del equipo en PDF y, al terminar su trabajo, le informa la fecha, el tipo de servicio, lo que hizo y el costo. |

**Para abrir la aplicación:** haga doble clic en `bin\electroagenda.exe` o, desde una terminal en la carpeta del proyecto, escriba `bin\electroagenda.exe` (en Linux, `./bin/electroagenda`). Si aún no está compilada, siga el [Manual técnico](Manual_Tecnico.md#2-compilación-y-ejecución-desde-cero).

**Cómo se usa:** la aplicación hace una pregunta a la vez. Escriba la respuesta y presione **Enter**. Cuando una pregunta muestra un valor entre paréntesis (por ejemplo `Enter = 2026-11-25`), basta con presionar Enter para aceptarlo. Las fechas siempre se escriben como **AAAA-MM-DD**.

Sus datos se guardan solos después de cada operación, en la carpeta `datos` junto al programa. No necesita «guardar» antes de salir.

## 2. Guía para el propietario del hogar

### 2.1 Primer uso: crear la cuenta e iniciar sesión (CU-01)

La primera vez, ElectroAgenda le pide crear su cuenta. Después, cada vez que abra la aplicación solo le pedirá el usuario y la contraseña.

![Crear la cuenta e iniciar sesión](manual/img/01_primer_uso.png)

- El **usuario** debe tener entre 4 y 20 letras o números, sin espacios.
- La **contraseña** debe tener al menos 8 caracteres y combinar letras y números. Se guarda cifrada: nadie puede leerla en los archivos.
- Si se equivoca 3 veces seguidas, el acceso se bloquea 60 segundos.
- Si deja la aplicación sin usar 15 minutos, la sesión se cierra y debe ingresar de nuevo.

Al entrar, la aplicación le muestra un resumen de las alertas pendientes.

### 2.2 Menú principal

![Menú principal](manual/img/02_menu_principal.png)

| Opción | Para qué sirve | Caso de uso |
|---|---|---|
| 1 | Registrar un electrodoméstico y, si quiere, sus tareas de mantenimiento | CU-02 |
| 2 | Ver los equipos activos | CU-02 |
| 3 | Programar una tarea de mantenimiento para un equipo ya registrado | CU-03 |
| 4 | Consultar el panel de alertas y posponer una alerta | CU-04, CU-08 |
| 5 | Registrar un servicio técnico (preventivo o correctivo) | CU-05 |
| 6 | Consultar el historial completo de un equipo | CU-06 |
| 7 | Dar de baja un equipo que ya no usa (su historial se conserva) | CU-07 |
| 8 | Ver el reporte de costos por período | CU-10 |
| 9 | Generar la hoja de vida de un equipo en PDF | CU-09 |
| 0 | Cerrar la sesión y salir | — |

### 2.3 Registrar un electrodoméstico y su plan de mantenimiento (CU-02 y CU-03)

1. Elija la opción **1** y el tipo de equipo de la lista. Si su equipo no aparece, elija **8. Otro tipo** y escriba el tipo.
2. Escriba la marca (obligatoria), el modelo, el número de serie y la ubicación (opcionales).
3. Escriba la fecha de compra y, si tiene garantía, su fecha de vencimiento. Si no tiene garantía, presione Enter.
4. Responda **s** para programar las tareas de mantenimiento de una vez. ElectroAgenda le sugiere las tareas habituales para ese tipo de equipo con su frecuencia; elija una o escriba **0** para crear una personalizada.
5. Escriba la fecha en que se hizo ese mantenimiento por última vez. La aplicación calcula la próxima fecha y le dice su estado.

![Registrar un electrodoméstico y programar sus tareas](manual/img/03_registrar_equipo.png)

En la captura, la fecha `15/06/2025` se rechaza porque no está en el formato AAAA-MM-DD; la aplicación vuelve a preguntar sin perder lo que ya se había escrito.

Con la opción **2** verá el inventario de equipos activos:

![Inventario](manual/img/04_inventario.png)

### 2.4 Consultar el panel de alertas y posponer una alerta (CU-04 y CU-08)

La opción **4** muestra primero un resumen (vencidas, próximas, al día y pospuestas) y luego las alertas ordenadas de la más urgente a la menos urgente:

- **VENCIDA:** la fecha del mantenimiento ya pasó.
- **PROXIMA:** faltan 7 días o menos para el mantenimiento, o 30 días o menos para que venza la garantía.

Si hay alertas de mantenimiento, la aplicación le pregunta si quiere **posponer** alguna. Posponer sirve cuando sabe que no podrá atender una tarea en estos días: la alerta deja de aparecer durante los días que indique (de 1 a 30) y luego vuelve con su estado real. **Posponer no cambia la fecha del mantenimiento.** Las alertas de garantía no se pueden posponer.

![Panel de alertas y posposición](manual/img/05_panel_y_posponer.png)

Si registra el servicio que cumple una tarea pospuesta, la posposición se elimina automáticamente.

### 2.5 Registrar un servicio técnico (CU-05)

Use la opción **5** cada vez que se haga un mantenimiento o una reparación:

1. Escriba el código del equipo (se muestran los equipos activos).
2. Revise el plan del equipo y escriba la fecha del servicio (Enter = hoy).
3. Elija el tipo: **1 = preventivo** (mantenimiento programado) o **2 = correctivo** (reparación de una falla).
4. Si es preventivo, indique qué tarea del plan cumple. La aplicación actualiza la próxima fecha de esa tarea.
5. Escriba la descripción del trabajo y el costo en pesos.
6. Elija el técnico de la lista, escriba **0** si no hubo técnico o **-1** para registrar uno nuevo.

![Registrar un servicio técnico](manual/img/06_registrar_servicio.png)

La captura muestra tres validaciones: el código `99` no existe, `abc` no es un número e `inf` no es un costo válido. En los tres casos la aplicación explica el motivo y vuelve a preguntar.

### 2.6 Consultar el historial de un equipo (CU-06)

La opción **6** muestra los datos del equipo, la garantía, el plan de mantenimiento con su estado y los servicios en orden cronológico, con los totales preventivo, correctivo y general. También puede consultar el historial de un equipo dado de baja.

![Historial del equipo](manual/img/07_historial.png)

### 2.7 Dar de baja un electrodoméstico (CU-07)

Con la opción **7** marca un equipo que vendió, regaló o desechó. El equipo deja de aparecer en el inventario y en las alertas, pero su historial se conserva y sigue disponible en las opciones 6, 8 y 9. La aplicación le pide confirmar antes de hacerlo.

### 2.8 Reporte de costos por período (CU-10)

La opción **8** suma lo que gastó en cada equipo entre dos fechas, separado en preventivo y correctivo, con una fila de totales. Las fechas inicial y final se incluyen en el período. Los equipos dados de baja aparecen marcados con `[BAJA]`.

![Reporte de costos](manual/img/08_reporte_costos.png)

### 2.9 Generar la hoja de vida en PDF (CU-09)

La opción **9** crea un PDF con toda la información del equipo para enviárselo al técnico por correo o WhatsApp. La aplicación le muestra la ruta del archivo; en Windows será parecida a `C:\...\ElectroAgenda\datos\hojas_de_vida\equipo_1.pdf`.

![Generar la hoja de vida](manual/img/09_hoja_de_vida_consola.png)

Si genera de nuevo la hoja de vida del mismo equipo, el archivo anterior se reemplaza con la información actualizada. Antes de hacerlo, cierre el PDF si lo tiene abierto.

## 3. Guía para el técnico de servicio

### 3.1 Qué recibe

El propietario le enviará un archivo `equipo_<código>.pdf` como este:

![Hoja de vida en PDF](manual/img/14_hoja_de_vida_pdf.png)

| Sección | Qué le dice |
|---|---|
| Datos del equipo | Tipo, marca, modelo, número de serie, ubicación en la vivienda, fecha de compra y estado |
| Garantía | Fecha de vencimiento y si sigue vigente. Si está vigente, verifique las condiciones del fabricante antes de intervenir el equipo |
| Plan de mantenimiento | Las tareas programadas, cada cuántos días se hacen, la próxima fecha y su estado (AL DIA, PROXIMA o VENCIDA) |
| Servicios realizados | Fecha, tipo, descripción, técnico y costo de cada servicio anterior, en orden cronológico |
| Resumen de costos | Total gastado en mantenimiento preventivo, en reparaciones y en total |
| Técnicos que han atendido el equipo | Nombre y teléfono de quienes ya trabajaron en él |

### 3.2 Qué debe informar al propietario al terminar

Para que el propietario registre su trabajo (opción 5), entréguele estos datos, idealmente en la factura:

| Dato | Ejemplo |
|---|---|
| Fecha del servicio | 2026-11-25 |
| Tipo | Preventivo (mantenimiento programado) o correctivo (reparación) |
| Tarea del plan que cumplió, si fue preventivo | «Limpiar filtro de la bomba de desagüe» |
| Descripción del trabajo y repuestos | «Limpieza del filtro de la bomba de desagüe» |
| Costo total en pesos | 60000 |
| Su nombre o el de su empresa y su teléfono | TecniHogar, 3001234567 |

## 4. Ejemplos de datos válidos

| Dato | Formato | Válido | No válido y por qué |
|---|---|---|---|
| Usuario | 4 a 20 letras o números, sin espacios | `juan01` | `jl` (muy corto), `juan 01` (tiene espacio) |
| Contraseña | Mínimo 8 caracteres, con letras y números | `Clave2026` | `clave` (corta), `12345678` (sin letras) |
| Fecha | AAAA-MM-DD, debe existir en el calendario | `2025-06-15` | `15/06/2025` (formato), `2026-13-45` (no existe) |
| Fecha de compra, de último mantenimiento o de servicio | No puede ser posterior a hoy | `2026-11-25` | `2027-01-01` (futura) |
| Vencimiento de la garantía | Posterior a la compra; Enter si no hay | `2026-12-15` | `2024-01-01` si se compró en 2025 |
| Frecuencia de una tarea | Días entre 1 y 3650 | `30` | `0`, `4000` |
| Costo | Número entre 0 y 100.000.000, sin puntos de miles | `60000`, `60000,50` | `abc`, `inf`, `-5`, `200000000` |
| Días para posponer una alerta | Entre 1 y 30 | `10` | `0`, `31` |
| Número de serie | Libre; no puede repetirse entre equipos activos | `SN-4471` | Una serie que ya tiene otro equipo activo |
| Teléfono del técnico | Libre (opcional) | `3001234567` | — |

## 5. Interpretación de los mensajes del sistema

### 5.1 Tipos de mensaje

| Prefijo | Significado | Qué hacer |
|---|---|---|
| `[OK]` | La operación se completó y quedó guardada | Nada; puede continuar |
| `[!]` seguido de una pregunta repetida | El dato escrito no es válido; la aplicación explica por qué | Corrija el dato y vuelva a escribirlo |
| `[!] No se pudo completar la operacion: …` | Una regla del negocio impidió la operación; no se guardó nada | Lea el motivo, corrija y repita la opción |
| `[!] No se pudieron guardar los cambios en el disco…` | El archivo de datos no se pudo escribir; sus datos anteriores están intactos | Siga las indicaciones del mensaje |
| `[!] Aviso: se omitieron N registro(s) danado(s)…` | Al abrir, una línea de los archivos estaba dañada; lo demás se cargó | Puede seguir usando la aplicación; informe al soporte |

### 5.2 Estados de las tareas y las alertas

| Estado | Significado |
|---|---|
| `AL DIA` | Faltan más de 7 días para el mantenimiento |
| `PROXIMA` | Faltan 7 días o menos (o 30 días o menos para que venza la garantía) |
| `VENCIDA` | La fecha ya pasó |
| Pospuesta | La alerta está oculta por decisión suya hasta la fecha indicada; luego vuelve con su estado real |

### 5.3 Mensajes frecuentes

| Mensaje | Causa | Solución |
|---|---|---|
| `Formato de fecha invalido. Use AAAA-MM-DD.` | La fecha no tiene el formato año-mes-día | Escriba, por ejemplo, `2025-06-15` |
| `La fecha 2026-13-45 no existe en el calendario.` | Mes o día imposibles | Revise el mes (1 a 12) y el día |
| `Ingrese un numero entero entre 0 y 9.` | Opción fuera del menú | Escriba un número del menú |
| `Ingrese un valor numerico entre 0 y 100.000.000.` | El costo no es un número válido | Escriba solo dígitos, sin `$` ni puntos |
| `El codigo 99 no esta en la lista.` | El equipo no existe o está dado de baja | Escriba un código de la lista mostrada |
| `Usuario o contrasena incorrectos. Intentos restantes: 2` | Usuario o contraseña equivocados | Revise mayúsculas y minúsculas |
| `Acceso bloqueado por 3 intentos fallidos. Espere N segundos.` | Tres intentos fallidos seguidos | Espere el tiempo indicado |
| `La sesion expiro tras 15 minutos de inactividad.` | No hubo actividad en 15 minutos | Inicie sesión de nuevo |
| `Ya existe un equipo activo con el numero de serie …` | La serie ya está registrada | Verifique si el equipo ya existe (opción 2) |
| `La fecha del servicio no puede ser posterior a hoy.` | Se intentó registrar un servicio futuro | Registre el servicio cuando se haya realizado |
| `Solo se pueden posponer tareas vencidas o proximas…` | La tarea está al día | No es necesario posponerla |
| `La fecha final es anterior a la inicial.` | Período del reporte invertido | Escriba primero la fecha más antigua |

### 5.4 Capturas de los mensajes de error

**Aviso al abrir la aplicación** cuando un registro de los archivos está dañado. El resto de la información se carga con normalidad:

![Aviso al iniciar](manual/img/10_aviso_al_iniciar.png)

**Validaciones y falla de escritura.** Se rechazan la opción `12` y la fecha `2026-13-45`. Después, como el archivo de datos estaba bloqueado, el equipo no se pudo guardar: el mensaje explica qué hacer, no muestra detalles técnicos y los datos anteriores se conservan. El detalle queda en `datos/errores.log` para el soporte.

![Validaciones y falla de escritura](manual/img/11_validaciones_y_falla_de_escritura.png)

**Período invertido en el reporte de costos:**

![Período invertido](manual/img/12_periodo_invertido.png)

**La aplicación no puede crear su carpeta de datos** (por ejemplo, si la ejecuta desde una carpeta de solo lectura). Copie la carpeta del programa a un lugar donde tenga permisos, como Documentos:

![Error al iniciar](manual/img/13_error_al_iniciar.png)

## 6. Preguntas frecuentes

**¿Dónde quedan mis datos? ¿Puedo hacer una copia de seguridad?**
En la carpeta `datos`, junto al programa. Para respaldar, copie esa carpeta completa con la aplicación cerrada.

**¿Puedo usar ElectroAgenda en otro computador?**
Sí. Copie la carpeta del programa junto con `datos` y ábralo en el otro equipo.

**¿Qué pasa si se apaga el computador mientras uso la aplicación?**
Cada operación se guarda completa o no se guarda; nunca queda un archivo a medias. Solo se pierde la operación que estaba escribiendo en ese momento.

**Olvidé mi contraseña.**
La contraseña está cifrada y no se puede recuperar. Con la aplicación cerrada, renombre el archivo `datos/propietarios.txt` y al abrir la aplicación cree una cuenta nueva: sus equipos y servicios se conservan.

**¿Por qué los textos de la aplicación no llevan tildes?**
Para que se vean igual en cualquier consola de Windows o Linux. Lo que usted escriba se guarda tal cual y en el PDF las tildes se ven correctamente.
