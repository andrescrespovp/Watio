# Watio — Guía del código (MVP)

Código de **referencia** para estudiar. Cada integrante debe poder explicar los archivos de su módulo línea por línea.

> 📘 La explicación **detallada de todo el código** (cada archivo, cada función, conceptos de C++ y recorridos paso a paso) está en **[GUIA_CODIGO.md](GUIA_CODIGO.md)**.

## 1. Cómo compilar y ejecutar

### Opción A: Visual Studio (la principal)

La carpeta ya trae **todo**: el código de raylib está en `raylib\src` y se compila como parte de la solución. **No hay que descargar ni configurar raylib.**

1. Abrir **`Watio.sln`** con Visual Studio 2022 o 2026 (requiere la carga de trabajo *"Desarrollo para el escritorio con C++"*).
2. Arriba, elegir **`Debug`** y **`x64`**.
3. Presionar **F5** (o el botón ▶). La primera vez tarda ~30 s porque compila raylib.
4. Para el probador de consola: clic derecho en `pruebas_consola` → *Establecer como proyecto de inicio* → F5.

Notas:
- Si Visual Studio 2022 pregunta **"Redestinar proyectos"**, aceptar (la solución se hizo con VS 2026, toolset v145).
- Al ejecutar desde Visual Studio, los `.txt` se leen/crean en esta carpeta (`watio\`).
- En **Debug** se ve una consola negra junto a la ventana (sirve para ver errores). En **Release** solo aparece la ventana.
- Los ejecutables quedan en `bin\Debug\` y `bin\Release\`. El de **Release** funciona en cualquier PC con Windows, sin instalar nada.
- Las carpetas `bin\`, `vs\obj\` y `vs\lib\` se generan al compilar; se pueden borrar para que la carpeta pese menos.

### Opción B: g++ (sin Visual Studio)

Requiere el instalador de raylib en `C:\raylib`. Doble clic en `compilar.bat`, o en PowerShell:

```powershell
cmd /c ".\compilar.bat"
```

### Programas

- `watio` → la aplicación con ventana (raylib + raygui).
- `pruebas_consola` → prueba la lógica sin interfaz (menús con `cin`/`cout`).

**Usuario inicial:** `soporte` / `soporte123` (se crea solo si `usuarios.txt` no existe o está vacío).
Para empezar de cero, borrar los `.txt`.

## 2. Archivos y responsables

| Archivo | Qué contiene | Responsable |
|---|---|---|
| `tipos.h` | `struct` de todas las entidades y listas globales (`extern`) | Victor |
| `archivos.h/.cpp` | Cargar/guardar `.txt`, ids, validar textos, números y fechas | Victor |
| `seguridad.h/.cpp` | Hash djb2, login, licencia, sesión, crear usuarios | Victor |
| `soporte.h/.cpp` | Instituciones, licencias, usuario Admin, restablecer clave | Andres |
| `administracion.h/.cpp` | CRUD de zonas y áreas, usuarios Finanzas | Randy |
| `calculos.h/.cpp` | Fórmulas puras (kWh, tarifa, ahorro) | Randy / Andres |
| `finanzas.h/.cpp` | Facturas, resumen, comparar, estimado vs facturado, simulador | Camila / Andres |
| `pruebas_consola.cpp` | Probador de consola | Todos |
| `gui_comun.h/.cpp` | Pantallas (enum), mensajes, cajas de texto, listas, barras | Victor |
| `main.cpp` | Ventana, bucle principal, login y menús por rol | Victor |
| `pantallas_soporte.cpp` | Pantallas de Soporte | Andres |
| `pantallas_admin.cpp` | Pantallas de Administración | Randy |
| `pantallas_finanzas.cpp` | Pantallas de Finanzas y gráfico | Camila |
| `raygui.h` | Librería de controles (versión 5.1-dev) | — |
| `raygui_impl.c` | Compila el código interno de raygui (en C, porque Visual Studio no acepta su sintaxis en C++) | Victor |
| `raylib\src\` | Código fuente de raylib 6.2 (no se modifica) | — |
| `Watio.sln`, `vs\*.vcxproj` | Solución y proyectos de Visual Studio | — |
| `compilar.bat` | Compilación alternativa con g++ | — |

**Regla de oro:** los archivos de lógica (`archivos`, `seguridad`, `soporte`, `administracion`, `calculos`, `finanzas`) **no usan `cin`, `cout` ni raylib**. Reciben datos y devuelven `bool` + `mensajeError`. Por eso la misma lógica sirve para la consola y para la ventana.

## 3. Ideas clave para explicar

- **Patrón CRUD (igual en todo el proyecto):** buscar el índice (recorrer el `vector` comparando id **e** `idInstitucion`), validar, modificar el `vector` (`push_back`, asignación o `erase`) y reescribir el archivo con `guardarX()`.
- **Aislamiento entre instituciones:** toda función de Administración y Finanzas recibe `idInst` y solo toca registros con ese `idInstitucion`. La GUI siempre pasa `idInstitucionActual` (el del usuario que inició sesión).
- **Archivos:** una línea por registro y campos separados por `;`. Se lee con `getline(archivo, linea)` y luego `getline(ss, campo, ';')`. Las líneas mal formadas se saltan con `continue`.
- **Números sin excepciones:** `textoADouble`/`textoAEntero` usan `stringstream` y devuelven `false` si el texto no es un número (`stod` cerraría el programa con una excepción).
- **Hash djb2:** `hash = 5381; hash = hash * 33 + c`. Es didáctico, **no** es seguro para un sistema real.
- **Licencia:** `activa`, con vigencia y `vigenciaHasta >= hoy`. Las fechas `AAAA-MM-DD` se comparan como texto porque van de lo más grande (año) a lo más chico (día).
- **GUI en modo inmediato:** cada vuelta del `while` (60 por segundo) se redibuja todo. `GuiButton` devuelve `true` en la vuelta en que se hace clic. `pantallaActual` + `switch` = máquina de estados.

## 4. Flujo de demostración (punta a punta)

1. `soporte` → Registrar institución → Asignar licencia (fecha futura) → Crear usuario Administración.
2. Admin → Zonas (Bloque A, Bloque B) → Áreas (ej. Aula 101: 1200 W, 8 h, 22 días = **211,2 kWh**) → Consumo → Crear usuario Finanzas.
3. Finanzas → Facturas (2026-09: 1500 kWh, 1350 Bs; 2026-10: 1400 kWh, 1260 Bs) → Resumen 2026-10 (ahorro 90 Bs) → Estimado vs facturado → Simulador (Aula 101, 3 h → 79,2 kWh = 71,28 Bs con tarifa 0,90).
4. Soporte → Desactivar licencia → el Admin ya no puede entrar ("Licencia vencida o inactiva").
5. Repetir con una 2.ª institución para mostrar que no ve los datos de la primera.

## 5. Preguntas que podría hacer la profesora

**Base / seguridad (Victor)**
1. *¿Por qué no se guarda la contraseña?* Se guarda su hash; al iniciar sesión se calcula el hash de lo escrito y se comparan los números.
2. *¿Qué hace `extern`?* Avisa que la variable existe pero se crea en otro `.cpp` (`archivos.cpp`), así todos comparten la misma lista.
3. *¿Qué pasa si `usuarios.txt` no existe?* `ifstream` no abre, la lista queda vacía y `cargarTodo` crea el usuario `soporte`.

**Soporte (Andres)**
1. *¿Cómo se bloquea a una institución que no paga?* Se desactiva la licencia o vence; `iniciarSesion` llama a `licenciaPermiteEntrar` y devuelve -1.
2. *¿Por qué Soporte no ve zonas ni facturas?* Ninguna función de `soporte.cpp` ni de sus pantallas lee esas listas.
3. *¿Cómo funciona la búsqueda por nombre?* Pasa ambos textos a mayúsculas y usa `find`; si no da `string::npos`, el nombre contiene el texto.

**Administración (Randy)**
1. *¿Por qué no se puede borrar una zona con áreas?* Las áreas quedarían apuntando a un `idZona` que no existe.
2. *¿Cómo se calcula el consumo?* `potencia × horas × días / 1000` (W·h → kWh), y la zona suma sus áreas.
3. *¿Cómo evita que una institución modifique datos de otra?* `buscarIndiceZona`/`buscarIndiceArea` exigen que coincidan el id **y** el `idInstitucion`.

**Finanzas (Camila)**
1. *¿De dónde sale la tarifa?* Importe ÷ kWh de la factura (en el simulador, de la factura más reciente).
2. *¿Por qué una diferencia estimado/facturado no es un error?* Es una estimación: puede haber equipos no registrados u horarios distintos; es una señal para revisar.
3. *¿Cómo se ordenan las facturas?* Con ordenamiento burbuja comparando el texto del período (`AAAA-MM`).

## 6. Decisiones y límites a conocer

- Los textos que se muestran no llevan tildes ni ñ para evitar problemas de codificación en la consola de Windows.
- La caja de contraseña de la GUI solo acepta caracteres ASCII (letras sin tilde, números y símbolos).
- `TODO` en `soporte.cpp`: no se permite **activar** una institución que nunca tuvo licencia (regla agregada, confirmar con el equipo).
- Las facturas no se pueden eliminar (la especificación solo pide registrar, consultar y modificar).
- Finanzas ve el consumo estimado total dentro del resumen y del estimado vs facturado; en la consola tiene además la opción "Ver consumo estimado".
