# Watio — Guía completa del código

Esta guía explica **todo el código** de Watio: cada archivo, cada función y cada concepto de C++ que aparece. El objetivo es que cualquier integrante pueda abrir cualquier archivo y explicar qué hace cada parte.

**Cómo leerla:**
1. Lean las secciones 1 a 3 (visión general, cómo se guardan los datos y conceptos de C++). Son la base para todo lo demás.
2. Después lean en detalle **su módulo** en la sección 4.
3. Al final, la sección 5 sigue tres operaciones completas paso a paso, "desde el clic hasta el archivo". Es la mejor práctica para la defensa.

> Consejo: tengan el código abierto al lado mientras leen. Cada función se nombra igual que en el código, así se puede buscar con **Ctrl+F** (en Visual Studio, **Ctrl+,** busca funciones por nombre).

---

## Índice

1. [Visión general: las tres capas](#1-visión-general-las-tres-capas)
2. [¿Dónde se guardan los datos?](#2-dónde-se-guardan-los-datos)
3. [Conceptos de C++ usados en el proyecto](#3-conceptos-de-c-usados-en-el-proyecto)
4. [Archivo por archivo, función por función](#4-archivo-por-archivo-función-por-función)
   - 4.1 `tipos.h` · 4.2 `archivos.h/.cpp` · 4.3 `seguridad.h/.cpp` · 4.4 `soporte.h/.cpp` · 4.5 `administracion.h/.cpp` · 4.6 `calculos.h/.cpp` · 4.7 `finanzas.h/.cpp` · 4.8 `pruebas_consola.cpp` · 4.9 `raygui_impl.c` · 4.10 `gui_comun.h/.cpp` · 4.11 `main.cpp` · 4.12 `pantallas_*.cpp`
5. [Recorridos completos](#5-recorridos-completos-del-clic-al-archivo)
6. [Cómo modificar o agregar algo](#6-cómo-modificar-o-agregar-algo)
7. [Limitaciones conocidas](#7-limitaciones-conocidas-para-responder-con-honestidad)

---

## 1. Visión general: las tres capas

El programa está dividido en **tres capas**. Cada capa solo habla con la de abajo:

```
┌──────────────────────────────────────────────────────────────┐
│  PRESENTACIÓN  (lo que ve el usuario)                        │
│  main.cpp, gui_comun.cpp, pantallas_*.cpp  → ventana raylib  │
│  pruebas_consola.cpp                       → consola cin/cout│
└───────────────────────────┬──────────────────────────────────┘
                            │ llama funciones y muestra resultados
┌───────────────────────────▼──────────────────────────────────┐
│  LÓGICA  (reglas del negocio, sin cin/cout/raylib)           │
│  seguridad.cpp  soporte.cpp  administracion.cpp              │
│  finanzas.cpp   calculos.cpp                                 │
└───────────────────────────┬──────────────────────────────────┘
                            │ lee/modifica los vectores y guarda
┌───────────────────────────▼──────────────────────────────────┐
│  DATOS  (estructuras + archivos .txt)                        │
│  tipos.h (structs y listas)   archivos.cpp (cargar/guardar)  │
└──────────────────────────────────────────────────────────────┘
```

**¿Por qué así?** La lógica **no sabe** si la usa una ventana o una consola: recibe datos por parámetros y devuelve resultados. Por eso hay **dos programas con la misma lógica**:

- `pruebas_consola` (probador con `cin`/`cout`)
- `watio` (ventana con raylib)

Si un cálculo está mal, se corrige en un solo lugar y se arregla en los dos.

### La "firma" típica de una función de lógica

```cpp
bool registrarZona(int idInst, const string &nombre, string &mensajeError);
```

- Devuelve `bool`: `true` si salió bien, `false` si no.
- Si falla, escribe el motivo en `mensajeError` (que se pasa **por referencia**, ver 3.6).
- Quien la llama decide cómo mostrar el mensaje: la consola lo imprime con `cout` y la ventana lo dibuja en rojo.

### Quién incluye a quién (`#include`)

```
tipos.h  ←  archivos.h  ←  seguridad.h, soporte.h, administracion.h, calculos.h, finanzas.h
                                   ↑
               pruebas_consola.cpp  y  gui_comun.h (+ raylib.h, raygui.h)
                                                  ↑
                         main.cpp, gui_comun.cpp, pantallas_*.cpp
```

---

## 2. ¿Dónde se guardan los datos?

**Respuesta corta: los datos NO se borran al cerrar el programa.** Se guardan en archivos de texto (`.txt`) **en el mismo momento** en que se hace cada cambio, y se vuelven a leer cada vez que el programa arranca.

### El ciclo de vida de los datos

```
Programa arranca ──► cargarTodo()  lee los 5 .txt y llena los vectores en memoria
       │
       ▼
Usuario registra/modifica/elimina algo
       │
       ├─► se cambia el vector en memoria (push_back, asignación o erase)
       └─► guardarX()  REESCRIBE el .txt completo con el contenido del vector
       │
       ▼
Programa se cierra ──► la memoria se libera, pero los .txt quedan en el disco
```

Como se guarda **después de cada operación**, aunque el programa se cierre de golpe (o se corte la luz) se conserva todo lo que ya se confirmó.

### Los 5 archivos

| Archivo | Ejemplo de una línea | Campos |
|---|---|---|
| `usuarios.txt` | `admin1;6383257999;ADMIN;1` | usuario ; hash ; rol ; idInstitucion |
| `instituciones.txt` | `1;Colegio San Jose;Ana Perez;77712345;BASICA;2027-06-30;1` | id ; nombre ; contacto ; teléfono ; tipo ; vigencia ; activa (1/0) |
| `zonas.txt` | `1;1;Bloque A` | id ; idInstitucion ; nombre |
| `areas.txt` | `1;1;1;Aula 101;1200;8;22` | id ; idInst ; idZona ; nombre ; potenciaW ; horasDia ; diasMes |
| `facturas.txt` | `2;1;2026-10;1400;1260` | id ; idInst ; periodo ; kWh ; importeBs |

Observen que en `usuarios.txt` **no aparece la contraseña**, solo su hash (ver 4.3).

### ¿En qué carpeta quedan?

Los archivos se abren con nombres sin ruta (`"usuarios.txt"`), por lo que se crean en la **carpeta de trabajo** del programa:

| Cómo se ejecuta | Dónde quedan los `.txt` |
|---|---|
| Visual Studio (F5) | En la carpeta `watio\` (lo configuré así en el proyecto) |
| Doble clic en `bin\Release\watio.exe` | En `bin\Release\`, junto al `.exe` |
| `compilar.bat` + doble clic en `watio.exe` | En `watio\`, junto al `.exe` |

⚠️ **Importante:** si un día ejecutan desde Visual Studio y otro día con doble clic en `bin\Release\watio.exe`, verán **datos distintos**, porque son carpetas distintas. Para la demo, elijan una forma y usen siempre esa.

- **Para empezar de cero:** borren los `.txt`. Al arrancar, el programa crea solo el usuario `soporte`.
- **Para preparar la demo:** carguen los datos una vez y copien los `.txt` como respaldo.
- Se pueden abrir con el Bloc de notas. Si los editan a mano, respeten el formato: una línea por registro, campos separados por `;`. Una línea mal escrita se **ignora** sin romper el programa.

---

## 3. Conceptos de C++ usados en el proyecto

Cada concepto con un ejemplo **sacado del propio código**.

### 3.1 `#include` y archivos `.h` / `.cpp`
- Un **`.h`** (cabecera) **declara** qué existe: structs y firmas de funciones.
- Un **`.cpp`** **define** cómo funciona cada función.
- `#include "archivos.h"` copia el contenido de esa cabecera en el lugar del include. Así el compilador sabe que la función existe aunque esté escrita en otro `.cpp`.
- Las comillas `"..."` se usan para nuestros archivos y los `<...>` para la librería estándar.

### 3.2 Guardas de inclusión
```cpp
#ifndef TIPOS_H
#define TIPOS_H
...
#endif
```
Evitan que un `.h` se incluya **dos veces** en el mismo `.cpp`, lo que daría el error "redefinición de struct". La primera vez `TIPOS_H` no existe y se copia el contenido; la segunda vez ya existe y se salta.

### 3.3 `using namespace std;`
Permite escribir `string` y `vector` en lugar de `std::string` y `std::vector`. Es el estilo del ejemplo de la profesora.

### 3.4 `struct`
Agrupa varios datos de una misma cosa:
```cpp
struct Zona {
    int id;
    int idInstitucion;
    string nombre;
};
Zona z;           // una variable de tipo Zona
z.nombre = "Bloque A";   // se accede a cada campo con punto
```

### 3.5 `vector`
Arreglo que **crece solo**. Reemplaza al `Usuario usuarios[MAX]` del ejemplo de la profesora, que tenía un límite fijo.

| Operación | Código | Qué hace |
|---|---|---|
| Agregar al final | `listaZonas.push_back(nueva);` | Agrega un elemento |
| Cantidad | `listaZonas.size()` | Cuántos elementos hay |
| Acceder | `listaZonas[i]` | Elemento en la posición `i` (empieza en 0) |
| Borrar | `listaZonas.erase(listaZonas.begin() + i);` | Borra el de la posición `i`. `begin()` apunta al primero y `+ i` avanza `i` lugares |
| Vaciar | `listaZonas.clear();` | Deja la lista vacía |
| ¿Vacío? | `listaZonas.empty()` | `true` si no tiene elementos |

**`(int)lista.size()`:** `size()` devuelve un número sin signo (`size_t`). Se convierte a `int` para compararlo con `i` sin advertencias del compilador.

### 3.6 Paso por valor, por referencia `&` y `const &`

| Forma | Ejemplo | Significado |
|---|---|---|
| Por valor | `int idInst` | La función recibe una **copia**. Si la cambia, el original no cambia |
| Por referencia | `string &mensajeError` | La función trabaja **sobre la variable original**. Así "devuelve" más de un valor |
| Referencia constante | `const string &nombre` | No copia (más rápido) **y** no permite modificarla |

Ejemplo de por qué sirve la referencia:
```cpp
string msg;                                   // vacío
bool ok = registrarZona(1, "", msg);          // falla
// ahora msg vale "El campo no puede estar vacio": la función escribió en NUESTRA variable
```

### 3.7 `extern` (variables globales compartidas)
En `tipos.h`:
```cpp
extern vector<Zona> listaZonas;   // "esta lista EXISTE, pero se crea en otro archivo"
```
En `archivos.cpp`:
```cpp
vector<Zona> listaZonas;          // aquí se crea de verdad (una sola vez)
```
Así **todos los `.cpp` usan la misma lista**. Sin `extern`, cada archivo crearía su propia lista, o el enlazador daría el error "definido más de una vez".

### 3.8 `static` (dos significados distintos)
1. **Delante de una función o variable global de un `.cpp`** (`static int buscarIndiceZona(...)`, `static char zonaNombre[64]`): es **privada de ese archivo**. Por eso `pantallas_admin.cpp` y `pantallas_finanzas.cpp` pueden tener cada uno su propia `filaActiva` sin chocar. Se usa en funciones "ayudantes" que solo usa ese módulo.
2. En este proyecto **no** se usa `static` dentro de funciones. Solo el significado 1.

### 3.9 `const`
```cpp
const string ROL_ADMIN = "ADMIN";
```
Una constante: no se puede cambiar. Si escribimos `ROL_ADMIN` en vez de `"ADMIN"` en todo el código, el compilador detecta los errores de tipeo, como `ROL_ADMN`. Con el texto entre comillas, el error pasaría sin aviso.

### 3.10 Sobrecarga de funciones
En `archivos.cpp` hay **cuatro** funciones llamadas `siguienteId`:
```cpp
int siguienteId(const vector<Institucion> &lista);
int siguienteId(const vector<Zona> &lista);
...
```
C++ elige cuál usar según el **tipo del parámetro**. `siguienteId(listaZonas)` llama a la versión de `Zona`.

### 3.11 Métodos de `string` que usamos

| Código | Qué hace | Ejemplo |
|---|---|---|
| `texto.size()` | Largo | `"Hola".size()` → 4 |
| `texto[i]` | Carácter en la posición `i` | `"Hola"[0]` → `'H'` |
| `texto.find("x")` | Posición donde aparece, o `string::npos` si no está | `"Aula 1".find(";")` → `npos` |
| `texto.substr(inicio, cantidad)` | Pedazo del texto | `"2026-11".substr(5, 2)` → `"11"` |
| `a == b`, `a < b` | Comparar (orden alfabético) | `"2026-09" < "2026-10"` → `true` |
| `a + b` | Unir textos | `"Hola " + nombre` |
| `to_string(n)` | Número → texto | `to_string(5)` → `"5"` |
| `stoi(t)` | Texto → entero (¡lanza excepción si no es número!) | Solo se usa cuando ya se validaron los dígitos |

### 3.12 Archivos: `ifstream`, `ofstream`, `getline`
```cpp
ifstream archivo("zonas.txt");      // abrir para LEER (si no existe, no pasa nada)
string linea;
while (getline(archivo, linea)) {   // lee una línea; devuelve false al llegar al final
    ...
}

ofstream archivo("zonas.txt");      // abrir para ESCRIBIR (borra el contenido anterior)
archivo << z.id << ";" << z.nombre << "\n";
```
El archivo se cierra solo cuando termina la función (la variable `archivo` "muere").

### 3.13 `stringstream` (leer desde un texto como si fuera `cin`)
```cpp
stringstream ss("1;Aula;20");
string campo;
getline(ss, campo, ';');   // campo = "1"   (el tercer parámetro es el separador)
getline(ss, campo, ';');   // campo = "Aula"
```
También sirve para convertir texto a número **sin excepciones**:
```cpp
stringstream ss("12abc");
int n;
ss >> n;            // n = 12, funciona
char sobrante;
ss >> sobrante;     // ¡quedó 'a'! → el texto NO era un número limpio
```

### 3.14 Conversiones (casts)
- `(int)valor` convierte a entero.
- `(unsigned char)c` convierte un carácter a número **sin signo** (0–255). Se usa en el hash y en `toupper`, porque letras como `ñ` son negativas en un `char` normal y causarían errores.

### 3.15 `enum` y `switch`
```cpp
enum Pantalla { LOGIN, MENU_SOPORTE, MENU_ADMIN, ... };
Pantalla pantallaActual = LOGIN;

switch (pantallaActual) {
case LOGIN: dibujarLogin(); break;
...
}
```
Un `enum` es una lista de nombres fijos (internamente son 0, 1, 2…). Con el `switch` se elige qué pantalla dibujar. Esto se llama **máquina de estados**.

### 3.16 Arreglos de `char` (solo en la interfaz)
```cpp
static char zonaNombre[64] = "";
```
raygui necesita un `char[]` para escribir lo que teclea el usuario. Un texto en C termina con `'\0'`, así que `zonaNombre[0] = '\0';` **vacía** el texto. Para pasar de `string` a `char[]` usamos `copiarTexto` (ver 4.10). De `char[]` a `string` la conversión es automática.

### 3.17 Operador ternario `? :`
```cpp
archivo << (inst.activa ? 1 : 0);
```
Significa "si `inst.activa` es verdadero usa 1, si no usa 0". Es un `if/else` corto.

### 3.18 Inicialización con llaves (raylib)
```cpp
Rectangle{ 30, 100, 500, 460 }   // x, y, ancho, alto
Color{ 20, 90, 70, 255 }         // rojo, verde, azul, opacidad (0–255)
Vector2{ x, y }                  // un punto
```
Crea un struct de raylib dando sus campos en orden.

---

## 4. Archivo por archivo, función por función

### 4.1 `tipos.h` — las estructuras de datos

**Constantes de rol:** `ROL_SOPORTE`, `ROL_ADMIN` y `ROL_FINANZAS` son los textos que se guardan en `usuarios.txt`.

**Las 5 entidades (se guardan en archivos):**

| struct | Campos importantes | Notas |
|---|---|---|
| `Usuario` | `usuario`, `hash`, `rol`, `idInstitucion` | `hash` es `unsigned long long` (entero grande sin signo). Soporte tiene `idInstitucion = 0` |
| `Institucion` | `id`, `nombre`, `contacto`, `telefono`, `tipoLicencia`, `vigenciaHasta`, `activa` | Sin licencia: `vigenciaHasta` vacío |
| `Zona` | `id`, `idInstitucion`, `nombre` | |
| `Area` | `id`, `idInstitucion`, `idZona`, `nombre`, `potenciaW`, `horasDia`, `diasMes` | `idZona` "apunta" a una Zona |
| `Factura` | `id`, `idInstitucion`, `periodo`, `kwh`, `importeBs` | `periodo` = `"AAAA-MM"` |

**Relaciones (como en una base de datos):**
```
Institucion (id) ◄── Usuario.idInstitucion
                 ◄── Zona.idInstitucion ◄── Area.idZona
                 ◄── Area.idInstitucion
                 ◄── Factura.idInstitucion
```
Cada registro guarda el **id** del registro "padre". Así, para saber las zonas de la institución 1 se recorren todas y se toman las que tienen `idInstitucion == 1`.

**Las 4 estructuras de resultado** (`ResumenMes`, `Comparacion`, `Contraste`, `Simulacion`) **no se guardan** en archivos. Sirven para que una función de Finanzas devuelva **varios números a la vez** (se pasan por referencia y la función los llena).

**Las listas globales** (`extern vector<...>`) son la "base de datos en memoria". Ver 3.7.

---

### 4.2 `archivos.h` / `archivos.cpp` — base común

Al inicio, `archivos.cpp` **crea** las 5 listas globales (sin `extern`).

#### Utilidades de texto

**`aMayusculas(texto)`** devuelve una copia en mayúsculas. Recorre cada carácter y le aplica `toupper`. Sirve para comparar **sin distinguir mayúsculas**: así `"Aula"` y `"AULA"` cuentan como el mismo nombre.

**`recortarEspacios(texto)`** quita los espacios del principio y del final:
- `inicio` avanza mientras haya espacios al comienzo.
- `fin` retrocede mientras haya espacios al final.
- Devuelve `substr(inicio, fin - inicio + 1)`.
- Ejemplo: `"  Aula 1 "` → `"Aula 1"`. Si todo son espacios, devuelve `""`.

**`separarCampos(linea)`** parte `"1;Aula;20"` en el vector `{"1","Aula","20"}`. Usa `stringstream` + `getline(ss, campo, ';')` en un `while`.

**`nombreValido(texto, mensajeError)`** comprueba dos cosas:
1. Que no esté vacío ni sea solo espacios (`recortarEspacios(texto) == ""`).
2. Que no tenga `;`, porque rompería el formato del archivo (`texto.find(';') != string::npos`).

#### Utilidades de números

**`textoAEntero(texto, valor)`** y **`textoADouble(texto, valor)`** siguen 4 pasos:
1. Crean un `stringstream` con el texto ya recortado.
2. `if (!(ss >> numero)) return false;`: si no empieza con un número, falla.
3. `if (ss >> sobrante) return false;`: si después del número quedó algo (`"12abc"`), falla.
4. Si todo salió bien, copian el número en `valor` (por referencia) y devuelven `true`.

**¿Por qué no `stoi`/`stod`?** Porque con texto inválido **lanzan una excepción** y, como no usamos `try/catch`, el programa se cerraría.

**`textoAHash`** es igual, pero para `unsigned long long`. Es `static` porque solo se usa en este archivo, al cargar `usuarios.txt`.

**`formatoNumero(valor, decimales)`** convierte un número a texto con decimales fijos: `formatoNumero(3.14159, 2)` → `"3.14"`. Usa `fixed` + `setprecision`.

#### Fechas

- **`esDigito(c)`**: devuelve `true` si `c` está entre `'0'` y `'9'`.
- **`diasDelMes(mes, anio)`**: 28/29 en febrero según si el año es bisiesto; 30 en abril, junio, septiembre y noviembre; 31 en el resto.
  - Regla de bisiesto: divisible entre 4 y no entre 100, **o** divisible entre 400.
- **`periodoValido("AAAA-MM")`**: largo 7, guion en la posición 4, el resto dígitos y mes entre 1 y 12. Recién ahí usa `stoi`, que ya es seguro porque se validaron los dígitos.
- **`fechaValida("AAAA-MM-DD")`**: igual, con guiones en las posiciones 4 y 7. Además comprueba que el día exista en ese mes (`2027-02-30` es inválida).
- **`fechaHoy()`**: devuelve `fechaDentroDeDias(0)`.
- **`fechaDentroDeDias(dias)`** usa `<ctime>`:
  1. `time(0)` obtiene la hora actual de la PC.
  2. `localtime` la convierte a día, mes y año (struct `tm`).
  3. Se suma `dias` a `tm_mday`.
  4. `mktime` **normaliza** la fecha: el día 35 de noviembre pasa a ser el 5 de diciembre.
  5. `strftime` la escribe como `"AAAA-MM-DD"`.
- **¿Por qué se pueden comparar fechas como texto?** En `"AAAA-MM-DD"` el año va primero, luego el mes y luego el día, todos con los mismos dígitos. El orden alfabético coincide con el orden cronológico: `"2026-12-01" > "2026-11-30"`.

#### Ids

**`siguienteId(lista)`** recorre la lista buscando el `id` mayor y devuelve `mayor + 1` (o 1 si está vacía). Un id borrado "del medio" nunca se reutiliza. Pero si se borra **el último** (por ejemplo, la zona 5 cuando no hay ninguna mayor), el próximo registro vuelve a recibir el id 5. No causa problemas, porque al borrar no queda nada que apunte a ese id: una zona con áreas no se puede borrar.

#### Búsquedas comunes

- **`buscarIndiceInstitucion(id)`** → **posición** en el vector, o `-1`. Es el patrón de **búsqueda lineal** del ejemplo de la profesora.
- **`buscarIndiceUsuario(usuario)`** → igual, comparando en mayúsculas (así `Admin1` encuentra a `admin1`).

> **Índice vs id:** el **id** es el número permanente del registro (está en el archivo). El **índice** es la posición en el vector en este momento (0, 1, 2…) y cambia si se borra algo. Para modificar `listaZonas[i]` necesitamos el índice; para relacionar registros, el id.

#### Cargar archivos (`cargarUsuarios`, `cargarInstituciones`, `cargarZonas`, `cargarAreas`, `cargarFacturas`)

Todas siguen **el mismo patrón**:
```cpp
listaZonas.clear();                       // 1. vaciar la lista
ifstream archivo("zonas.txt");            // 2. abrir (si no existe, el while no entra)
string linea;
while (getline(archivo, linea)) {         // 3. línea por línea
    vector<string> c = separarCampos(linea);
    if (c.size() != 3) continue;          // 4. cantidad de campos incorrecta → saltar
    Zona z;
    if (!textoAEntero(c[0], z.id) || ...) continue;   // 5. número inválido → saltar
    z.nombre = c[2];
    listaZonas.push_back(z);              // 6. agregar a memoria
}
```
`continue` salta al siguiente ciclo del `while`. Así una línea vacía o dañada **se ignora** y el programa no se cae.

En `cargarInstituciones`, la última columna se convierte con `inst.activa = (c[6] == "1");`. La comparación ya da `true` o `false`.

**`cargarTodo()`** llama a las 5 funciones de carga. Si `listaUsuarios` quedó vacía (primera vez), crea el usuario por defecto `soporte`/`soporte123` (guardando el **hash**, no la clave) y lo guarda.

#### Guardar archivos (`guardarUsuarios`, …, `guardarFacturas`)

Abren el archivo con `ofstream`, que **borra el contenido anterior**, y escriben **toda la lista** de nuevo, un registro por línea con `;`. Se llaman después de **cada** alta, modificación o baja.

`archivo.precision(10);` (en áreas y facturas) hace que un número como `12345.678` se guarde completo. Por defecto C++ usa solo 6 cifras y lo guardaría como `12345.7`.

---

### 4.3 `seguridad.h` / `seguridad.cpp` — autenticación

#### Variables de sesión
```cpp
int usuarioActual = -1;        // índice en listaUsuarios (-1 = nadie conectado)
string rolActual = "";
int idInstitucionActual = 0;
```
Guardan **quién está usando el programa**. Todas las pantallas de Admin y Finanzas usan `idInstitucionActual` para filtrar.

#### `calcularHash(clave)` — hash djb2
```cpp
unsigned long long hash = 5381;
for (...) hash = hash * 33 + (unsigned char)clave[i];
```
Convierte la contraseña en un número. **Ejemplo a mano** con la clave `"ab"` (`'a'` = 97, `'b'` = 98 en ASCII):
- Inicio: 5381
- Con `'a'`: 5381 × 33 + 97 = **177670**
- Con `'b'`: 177670 × 33 + 98 = **5863208**

En el archivo se guarda `5863208`, nunca `"ab"`. Algunos detalles:
- **La misma clave siempre da el mismo número**, y eso permite comparar.
- **Desbordamiento:** con claves largas el número supera el máximo de `unsigned long long`. En tipos sin signo eso **da la vuelta** (empieza de nuevo desde 0), lo cual está definido y no es error.
- **Es didáctico:** un atacante podría probar millones de claves por segundo. Los sistemas reales usan algoritmos lentos y con "sal" (bcrypt, Argon2).

#### `licenciaPermiteEntrar(inst)`
Devuelve `true` solo si la licencia está `activa`, **y** tiene fecha, **y** `vigenciaHasta >= fechaHoy()`.

#### `iniciarSesion(usuario, clave, mensajeError)`
1. Busca el usuario con `buscarIndiceUsuario`.
2. Si no existe, **o** si el hash de la clave escrita es distinto del guardado, devuelve `-1` con el mensaje "Usuario o contrasena incorrectos". Es **el mismo mensaje** en ambos casos a propósito, para no revelar qué usuarios existen.
3. Si el rol **no** es SOPORTE, busca su institución y revisa la licencia. Si falla, devuelve `-1` con "Licencia vencida o inactiva".
4. Si todo está bien, devuelve el **índice** del usuario.

Comparado con el `login()` del ejemplo de la profesora, se agregan: el hash, el rol, la institución y la licencia.

#### `abrirSesion(indice)` / `cerrarSesion()`
Llenan o limpian las variables de sesión.

#### `crearUsuario(idInstitucion, usuario, clave, rol, mensajeError)`
Revisa las reglas **en orden** y se detiene en la primera que falla:
1. La institución existe.
2. El nombre es válido (no vacío, sin `;`).
3. No tiene espacios.
4. No existe otro usuario igual en **todo** el sistema.
5. La clave tiene al menos 4 caracteres.

Si todo está bien, crea el `Usuario` con el **hash**, lo agrega con `push_back` y guarda. La usan Soporte (rol ADMIN) y Administración (rol FINANZAS), así el código no se repite.

---

### 4.4 `soporte.h` / `soporte.cpp` — instituciones y licencias

**`datosInstitucionValidos(idQueSeModifica, nombre, contacto, telefono, msg)`** (`static`, ayudante):
- Valida los 3 textos.
- Revisa que el nombre no se repita, **ignorando la propia institución** cuando se está modificando (`listaInstituciones[i].id != idQueSeModifica`). Al registrar se pasa `0`, que nunca es un id real, así que no ignora ninguna.

| Función | Qué hace paso a paso |
|---|---|
| `registrarInstitucion` | Valida los datos, crea la `Institucion` con `siguienteId`, **sin licencia** (`activa=false`, vigencia vacía), `push_back` y guarda |
| `listarInstituciones` | Devuelve una **copia** de la lista completa |
| `buscarInstitucionPorNombre(texto)` | Pasa el texto y cada nombre a mayúsculas. Si `find` lo encuentra (≠ `npos`), lo agrega al resultado. Texto vacío = todas (el texto vacío "se encuentra" en cualquier nombre) |
| `modificarInstitucion` | Busca el índice. Si existe, valida y reemplaza nombre, contacto y teléfono. Guarda |
| `asignarLicencia(id, tipo, fecha)` | Busca la institución, valida el tipo, la fecha (formato real) y que sea **posterior a hoy**. Guarda el tipo en mayúsculas, la fecha y `activa = true`. Sirve para asignar **y** para renovar |
| `cambiarEstadoLicencia(id, activa)` | Solo cambia `activa`. Regla extra (`TODO`): no deja activar una institución que nunca tuvo licencia |
| `estadoLicencia(inst)` | Devuelve el texto del estado revisando **en este orden**: sin fecha → `SIN LICENCIA`; no activa → `INACTIVA`; fecha < hoy → `VENCIDA`; fecha ≤ hoy+30 días → `POR VENCER`; si no → `ACTIVA`. El orden importa: una licencia inactiva y vencida muestra `INACTIVA` |
| `crearUsuarioAdmin` | Llama a `crearUsuario(..., ROL_ADMIN, ...)` |
| `restablecerClaveAdmin(usuario, claveNueva)` | Busca el usuario; si no existe **o no es ADMIN**, da error (Soporte no puede tocar usuarios Finanzas ni a sí mismo). Valida el largo, reemplaza el **hash** y guarda |

**Aislamiento:** este archivo nunca lee `listaZonas`, `listaAreas` ni `listaFacturas`. Así se cumple "Soporte no ve datos internos".

---

### 4.5 `administracion.h` / `administracion.cpp` — zonas, áreas, usuarios Finanzas

Este archivo es **el mejor ejemplo del patrón CRUD**. Las zonas y las áreas siguen exactamente los mismos pasos.

#### Ayudantes de búsqueda (`static`)
```cpp
static int buscarIndiceZona(int id, int idInst)
{
    for (...)
        if (listaZonas[i].id == id && listaZonas[i].idInstitucion == idInst) return i;
    return -1;
}
```
**Esta es la clave del aislamiento entre instituciones.** No basta con que el id exista: además tiene que ser **de la institución del usuario**. Si alguien intenta modificar la zona 7 y esa zona pertenece a otra institución, la función responde `-1` ("no existe").

`buscarIndiceArea` es igual, pero para áreas.

**`nombreZonaRepetido(idInst, nombre, idIgnorar)`** devuelve `true` si **en la misma institución** hay **otra** zona con ese nombre. Dos instituciones distintas sí pueden tener cada una su "Bloque A".

#### Zonas

| Función | Pasos |
|---|---|
| `registrarZona` | Valida el nombre → revisa que no se repita → crea con `siguienteId` y el `idInst` del usuario → `push_back` → `guardarZonas()` |
| `listarZonas(idInst)` | Recorre todas y devuelve **solo** las de esa institución (filtro) |
| `modificarZona` | Busca el índice (con verificación de institución) → valida → cambia el nombre → guarda |
| `eliminarZona` | Busca el índice → **si alguna área tiene ese `idZona`, no deja borrar** (las áreas quedarían "huérfanas") → `erase` → guarda |
| `nombreZona(idZona, idInst)` | Devuelve el nombre de la zona, o `"(sin zona)"`. Lo usan las pantallas para mostrar la zona de cada área |

#### Áreas

**`datosAreaValidos(...)`** concentra **todas** las reglas en un solo lugar, para no repetirlas al registrar y al modificar:
- La zona existe **y** es de la institución.
- El nombre es válido y único en la institución.
- `potenciaW > 0`.
- `0 < horasDia ≤ 24`.
- `1 ≤ diasMes ≤ 31`.

`registrarArea`, `listarAreas`, `modificarArea` y `eliminarArea` siguen el mismo patrón que las zonas.

#### Usuarios Finanzas
`crearUsuarioFinanzas` → `crearUsuario(..., ROL_FINANZAS, ...)`. El `idInst` es el del Admin conectado, así que el usuario nuevo **queda en su misma institución**.

---

### 4.6 `calculos.h` / `calculos.cpp` — fórmulas puras

"Puras" significa que solo calculan: no leen el teclado, no muestran nada y no guardan archivos. Son las más fáciles de probar.

| Función | Fórmula | Ejemplo |
|---|---|---|
| `consumoAreaKwh(area)` | `potenciaW × horasDia × diasMes / 1000` | 1200 × 8 × 22 / 1000 = **211,2 kWh** |
| `consumoZonaKwh(idInst, idZona)` | Suma de `consumoAreaKwh` de las áreas de esa zona | Aula 101 (211,2) + Laboratorio (360) = **571,2** |
| `consumoInstitucionKwh(idInst)` | Suma de todas las áreas de la institución | 211,2 + 360 + 110 = **681,2** |
| `cantidadAreas(idInst)` | Cuenta las áreas | Si es 0, el "0 kWh" **no es un dato válido** y hay que avisar |
| `tarifa(factura)` | `importeBs / kwh` (devuelve 0 si kWh ≤ 0) | 1260 / 1400 = **0,90 Bs/kWh** |
| `ahorroSimuladoKwh(area, horas)` | `horas × potenciaW × diasMes / 1000` | 3 × 1200 × 22 / 1000 = **79,2 kWh** |

**¿Por qué `/ 1000.0` y no `/ 1000`?** Con `1000.0` la división es con decimales. Como `potenciaW` ya es `double`, también funcionaría con `1000`, pero `1000.0` deja clara la intención.

**¿Por qué se divide entre 1000?** W × h = Wh (vatios-hora), y 1 kWh = 1000 Wh.

---

### 4.7 `finanzas.h` / `finanzas.cpp` — facturas y reportes

#### Facturas

- **`buscarIndiceFacturaPorPeriodo(idInst, periodo)`** (`static`): encuentra la factura de ese mes **en esa institución**.
- **`datosFacturaValidos(...)`** valida 3 cosas:
  - Formato del período.
  - **Una sola factura por mes**: si ya existe una con ese período y no es la misma que se está modificando, da error.
  - kWh > 0 e importe > 0.
- **`registrarFactura`** y **`modificarFactura`**: mismo patrón CRUD. El período se guarda recortado.
- **`listarFacturas(idInst)`**: filtra por institución y luego **ordena por período** con **ordenamiento burbuja**:
  ```cpp
  for (i ...)                      // repetir n veces
      for (j ...)                  // recorrer pares vecinos
          if (resultado[j].periodo > resultado[j + 1].periodo) {
              Factura temporal = resultado[j];      // intercambio
              resultado[j] = resultado[j + 1];      // con variable
              resultado[j + 1] = temporal;          // temporal
          }
  ```
  En cada pasada, el período más grande "sube" al final, como una burbuja.

#### Reportes

**`periodoAnterior("2026-03")`** → `"2026-02"`. Si el mes es enero (`mes` queda en 0), pasa a diciembre del año anterior. Agrega el `"0"` delante de los meses menores a 10.

**`resumenMensual(idInst, periodo, salida, msg)`**
1. Valida el período y que exista su factura.
2. Llena `salida` con el gasto, los kWh facturados, los kWh estimados (`consumoInstitucionKwh`) y si hay áreas.
3. Busca la factura del mes anterior. Si existe: **ahorro = importe anterior − importe actual** (positivo = se gastó menos).

**`compararMeses(idInst, A, B, salida, msg)`**
- Ambas facturas deben existir.
- Calcula `diferenciaKwh = B − A`, `diferenciaBs = B − A` y `ahorroBs = A − B`.
- A es el mes de **referencia** (el "antes") y B el que se compara (el "después").

**`estimadoVsFacturado(idInst, periodo, salida, msg)`**
- Exige la factura del período **y** al menos un área.
- `diferencia = estimado − facturado`.
- `porcentaje = diferencia / facturado × 100`, con un `if` que evita dividir entre 0.
- Un número negativo significa que la factura cobró **más** de lo estimado. Eso es una **señal para revisar** (equipos no registrados, horarios reales distintos), no una prueba de un problema.

**`simularAhorro(idInst, idArea, horasReducir, salida, msg)`**
1. Busca el área (de la institución).
2. Valida `0 < horasReducir ≤ horasDia`: no se pueden reducir más horas de las que se usa.
3. Busca la factura **más reciente**: la de período mayor, comparando textos.
4. `kWh ahorrados = ahorroSimuladoKwh(area, horas)` y `Bs ahorrados = kWh × tarifa`.

---

### 4.8 `pruebas_consola.cpp` — probador de consola

Es el único archivo que usa `cin`/`cout`. No tiene lógica propia: solo pregunta datos, llama a las funciones de lógica y muestra el resultado. Sigue la estructura del ejemplo de la profesora.

**Lectura segura del teclado:**
- `leerTexto(pregunta)` muestra la pregunta y lee **toda la línea** con `getline(cin, texto)`, incluidos los espacios (por ejemplo, "Colegio San Jose").
- `leerDouble` y `leerEntero` repiten la pregunta en un `while` hasta que el texto sea un número válido (usan `textoADouble`/`textoAEntero`).
- **¿Por qué no `cin >> numero`?** Si el usuario escribe letras, `cin` queda en estado de error y el programa entra en un bucle infinito. Además, mezclar `cin >>` con `getline` deja "saltos de línea" pendientes. Leyendo siempre con `getline`, ambos problemas desaparecen.

**`mostrarResultado(exito, msg)`** imprime "Operacion realizada correctamente" o "Error: …".

**`main()`**
1. Llama a `cargarTodo()`.
2. Muestra el menú en un `do { ... } while (opcion != 0)`.
3. En "Iniciar sesión": si `iniciarSesion` devuelve un índice válido, llama a `abrirSesion`.
4. Según `rolActual`, entra a `menuSoporte()`, `menuAdmin()` o `menuFinanzas()`. Al salir del menú llama a `cerrarSesion()`.

**Menús por rol:** cada uno es un `do/while` con un `switch`.
- Los `case` que declaran variables llevan llaves `{ }`. En C++ no se puede "saltar" por encima de la declaración de una variable de otro `case`.
- `formularioArea(idArea)` reutiliza el mismo formulario para registrar (`idArea == 0`) y modificar.
- `mostrarConsumo()` está en el bloque de Administración, pero también la usa el menú de Finanzas (opción 8), que puede **ver** el consumo.

---

### 4.9 `raygui_impl.c` — el código interno de raygui

raygui es una librería de **un solo archivo** (`raygui.h`) que trae dos partes:
- **Declaraciones:** se leen en cada `#include`.
- **Implementación:** solo se compila si antes se escribe `#define RAYGUI_IMPLEMENTATION`.

Hay que compilar la implementación **una sola vez** en todo el proyecto. Si no, aparece el error "función definida varias veces". Por eso existe este archivo.

**¿Por qué es `.c` y no `.cpp`?** raygui está escrito en C y usa sintaxis como `(Rectangle){ 0, 0, 10, 10 }`, que Visual Studio **no acepta en C++**. Al ser `.c`, se compila como C. Dentro de `raygui.h` hay un `extern "C"` que permite que nuestros `.cpp` llamen a esas funciones de C.

Los dos `#define RAYGUI_TEXTSPLIT_...` agrandan el límite interno de texto de las listas. Sin ellos, las listas largas se cortarían.

---

### 4.10 `gui_comun.h` / `gui_comun.cpp` — piezas compartidas de la interfaz

#### Cómo funciona una interfaz de "modo inmediato" (raygui)

Esto es lo **más importante** para entender la interfaz:

- El programa **redibuja toda la pantalla 60 veces por segundo**. Cada vuelta del bucle se llama "cuadro" (*frame*).
- En cada cuadro se llaman las funciones de dibujo **en orden**.
- `GuiButton(rect, "Registrar")` **dibuja** el botón **y** devuelve `true` **solo en el cuadro en que se hizo clic**. Por eso se escribe:
  ```cpp
  if (GuiButton(Rectangle{ 570, 190, 400, 40 }, "Registrar nueva")) {
      // este bloque se ejecuta UNA vez, cuando se hace clic
  }
  ```
- No hay "objetos botón" guardados: si en un cuadro no se llama a `GuiButton`, ese botón no existe. Por eso cambiar de pantalla es tan simple: se dejan de llamar las funciones de la pantalla anterior.
- Lo que sí hay que **recordar entre cuadros** (el texto escrito, la fila elegida) se guarda en **variables globales `static`** de cada archivo de pantallas.

#### Variables y funciones de navegación

| Elemento | Qué es / qué hace |
|---|---|
| `enum Pantalla` | Lista de todas las pantallas: `LOGIN`, los 3 menús y una por cada opción de menú |
| `pantallaActual` | La pantalla que se dibuja ahora |
| `campoActivo` | Id de la caja de texto que se está editando (`-1` = ninguna). Así **solo una caja recibe el teclado a la vez** |
| `mensajeActual`, `mensajeEsError` | El mensaje de abajo (rojo o verde). Son `static`: solo este archivo los toca, los demás usan `ponerMensaje` |
| `cambiarPantalla(nueva)` | Cambia `pantallaActual`, quita el foco del teclado, borra el mensaje y **limpia todos los formularios**, para que al volver no aparezcan datos viejos |
| `volverAlMenu()` | Va al menú que corresponde a `rolActual` |
| `ponerMensaje(texto, esError)` | Fija el mensaje a mostrar |
| `mostrarResultadoGui(exito, msgError, msgExito)` | Atajo: muestra el mensaje de éxito en verde o el de error en rojo |

#### Estilo y dibujo

**`configurarEstilo()`**
- Si existe `C:/Windows/Fonts/arial.ttf`, la carga con `LoadFontEx` incluyendo los caracteres del 32 al 255. Ese rango trae las letras con tilde y la ñ, por si el usuario las escribe.
- La activa en raygui con `GuiSetFont`.
- Agranda el texto (`TEXT_SIZE` 18) y la altura de las filas de las listas.

**`liberarEstilo()`** libera la fuente de la memoria al cerrar (`UnloadFont`).

**`escribir(texto, x, y, tamano, color)`** dibuja texto con la fuente de la GUI usando `DrawTextEx` de raylib. Recibe `string` y lo pasa como `.c_str()`, porque raylib es una librería de C.

**`dibujarMarco(titulo)`** dibuja lo que es común a todas las pantallas:
- La barra verde superior con "WATIO", el título y el usuario conectado.
- El mensaje actual (rojo o verde).
- El pie: "Watio v0.1 (MVP) - Los resultados son estimaciones".

**`botonVolver()`** es el botón de abajo a la derecha. Si se presiona, llama a `volverAlMenu()`.

**`copiarTexto(destino, origen, tamano)`** copia un `string` a un `char[]` **sin pasarse del tamaño** del arreglo, usando `snprintf`. Si se escribe fuera del arreglo, se corrompe memoria.

#### Controles

**`campoTexto(caja, etiqueta, texto, tamano, idCampo)`**
```cpp
bool editando = (campoActivo == idCampo);
if (GuiTextBox(caja, texto, tamano, editando)) {   // devuelve 1 al hacer clic o al terminar
    if (editando) campoActivo = -1;      // estaba editando → deja de editar
    else campoActivo = idCampo;          // no estaba editando → empieza a editar
}
```
`GuiTextBox` solo acepta teclado si se le pasa `editando = true`. Cada pantalla numera sus cajas (1, 2, 3…) para distinguirlas.

**`campoClave(...)`** es la caja de contraseña. raygui no trae una caja con asteriscos, así que se arma a mano en 3 pasos:
1. **Clic:** si se hizo clic dentro de la caja, se activa; si fue fuera y estaba activa, se desactiva (`CheckCollisionPointRec` dice si el mouse está dentro del rectángulo).
2. **Teclado:** si está activa, se leen las teclas con `GetCharPressed()` en un `while`, porque puede haber varias en el mismo cuadro. Se agrega cada carácter al final del texto y se corre el `'\0'`. Con `BACKSPACE` se borra el último carácter (`IsKeyPressedRepeat` permite mantener la tecla apretada).
3. **Dibujo:** se arma un texto `mascara` con un `*` por cada carácter y se dibuja **ese** texto, no el real. Si la caja está activa, se le pone un borde azul.

**`dibujarLista(caja, elementos, scroll, activo)`**
- `GuiListView` de raygui no recibe un vector: recibe **un solo texto** con los elementos separados por `;` (`"Aula 1;Aula 2;Oficina"`). Por eso los nombres no pueden tener `;`.
- Si no hay elementos, dibuja "(sin registros)".
- `scroll` y `activo` se pasan **por referencia**, para que raygui actualice la fila elegida (`activo`, `-1` = ninguna) y el desplazamiento.

**`dibujarBarras(zona, etiquetas, valores, color)`** — gráfico de barras:
1. Busca el valor **máximo**. Si es 0, no dibuja nada (evita dividir entre 0).
2. Divide el ancho en columnas iguales (`anchoColumna = ancho / cantidad`).
3. Altura de cada barra: `valor / maximo × alturaUtil`. La barra mayor ocupa toda la altura y las demás quedan **proporcionales**.
4. Cada barra ocupa el 60 % de su columna (`* 0.6f`), con un margen del 20 % (`* 0.2f`).
5. En raylib la **y crece hacia abajo**, por eso la barra empieza en `base - alto`.
6. Escribe el valor encima y la etiqueta abajo (cortada a 12 letras).

---

### 4.11 `main.cpp` — ventana, login y menús

#### Login
- **Estado:** `textoUsuario[32]` y `textoClave[32]` (`static`). `limpiarLogin()` los vacía.
- **`intentarLogin()`** llama a `iniciarSesion` con los dos textos:
  - Si falla: muestra el error y **borra solo la contraseña**.
  - Si funciona: `abrirSesion`, limpia el formulario y `volverAlMenu()` (que abre el menú del rol).
- **`dibujarLogin()`** dibuja el marco, los títulos, la caja de usuario (id 1) y la de contraseña (id 2). Si se presiona "Ingresar" **o** la tecla Enter (`IsKeyPressed(KEY_ENTER)`), llama a `intentarLogin()`.

#### Menús
- **`dibujarBotonesMenu(opciones, cantidad)`** recibe un arreglo de textos y dibuja una columna de botones. La posición `y` de cada uno es `90 + i × 54`, así quedan uno debajo del otro. Devuelve el número del botón presionado, o `-1`.
- **`dibujarMenuSoporte/Admin/Finanzas()`**: cada uno define su arreglo de opciones y, con un `switch` sobre el botón presionado, llama a `cambiarPantalla(...)`.
- **Esto es el control de permisos por rol en la interfaz:** el menú de Admin simplemente **no tiene** botones de Finanzas, y viceversa.
- **`salir()`** hace `cerrarSesion()` y vuelve al `LOGIN`.

#### `main()`
```cpp
cargarTodo();                         // 1. leer los .txt
SetTraceLogLevel(LOG_WARNING);        // 2. raylib solo avisa errores en la consola
InitWindow(1000, 650, "Watio - MVP"); // 3. abrir ventana de 1000 x 650
SetTargetFPS(60);                     // 4. 60 cuadros por segundo
SetExitKey(KEY_NULL);                 // 5. que ESC no cierre la ventana
configurarEstilo();                   // 6. fuente y tamaños

while (!WindowShouldClose()) {        // 7. hasta que se cierre con la X
    BeginDrawing();
    ClearBackground(...);             //    borrar el cuadro anterior
    switch (pantallaActual) { ... }   //    dibujar SOLO la pantalla actual
    EndDrawing();                     //    mostrar el cuadro terminado
}
liberarEstilo();                      // 8. liberar la fuente
CloseWindow();                        // 9. cerrar ventana
```
No hace falta "guardar al salir": todo ya se guardó en cada operación (ver sección 2).

---

### 4.12 `pantallas_soporte.cpp`, `pantallas_admin.cpp`, `pantallas_finanzas.cpp`

Los tres archivos siguen **el mismo patrón**. Primero se explica el patrón y luego lo particular de cada pantalla.

#### El patrón de una pantalla con lista + formulario

```cpp
void dibujarZonas()
{
    dibujarMarco("Zonas");                                   // 1. marco común

    vector<Zona> zonas = listarZonas(idInstitucionActual);   // 2. pedir datos a la LÓGICA
    vector<string> textos;                                   // 3. convertirlos a texto
    for (...) textos.push_back(to_string(zonas[i].id) + " - " + zonas[i].nombre);
    dibujarLista(..., textos, scrollLista, filaActiva);      // 4. dibujar la lista

    if (filaActiva != filaAnterior) {                        // 5. ¿se eligió otra fila?
        filaAnterior = filaActiva;
        if (filaActiva >= 0) copiarTexto(zonaNombre, zonas[filaActiva].nombre, 64);
    }                                                        //    → llevar datos al formulario

    campoTexto(..., "Nombre de la zona", zonaNombre, 64, 1); // 6. formulario

    if (GuiButton(..., "Registrar nueva")) {                 // 7. botón → llamar LÓGICA
        bool exito = registrarZona(idInstitucionActual, zonaNombre, msg);
        mostrarResultadoGui(exito, msg, "Zona registrada");  // 8. mostrar resultado
        if (exito) zonaNombre[0] = '\0';                     // 9. limpiar si salió bien
    }
    botonVolver();                                           // 10. volver al menú
}
```

Puntos clave para explicar:
- **Paso 2:** la lista se pide **en cada cuadro**. Si algo cambia (por ejemplo, se registra una zona), en el cuadro siguiente ya aparece. Con pocos datos esto es instantáneo.
- **Paso 5 (`filaActiva` vs `filaAnterior`):** `filaActiva` la cambia raygui al hacer clic. Comparándola con el valor del cuadro anterior se detecta **el momento** del cambio, y solo entonces se copian los datos al formulario. Si se copiaran en todos los cuadros, el usuario no podría editar las cajas, porque se sobrescribirían 60 veces por segundo.
- **`zonas[filaActiva].id`:** la fila elegida es una **posición** en el vector devuelto, y de ahí se obtiene el **id** real para pasarlo a la lógica.
- **Validación de números en la GUI:** antes de llamar a la lógica se convierte el texto de la caja con `textoADouble`/`textoAEntero`. Si falla, se muestra "deben ser números" y **no** se llama a la lógica (ver `guardarArea` y `guardarFactura`).
- **`limpiarFormulariosX()`:** pone todos los `char[]` en `'\0'` y las selecciones en `-1`. La llama `cambiarPantalla`.
- **Nada de cálculos en las pantallas:** los kWh, la tarifa y los ahorros vienen de funciones de lógica. La pantalla solo los **muestra** con `formatoNumero`.

#### `pantallas_soporte.cpp`

- **Ayudantes:**
  - `textosInstituciones(lista)` arma textos del tipo `"1 - Colegio X - ACTIVA"`.
  - `idElegido(lista)` devuelve el id de la fila elegida, o `-1`.
  - `listaIzquierda()` dibuja la lista de instituciones a la izquierda. La usan 3 pantallas.

| Pantalla | Particularidades |
|---|---|
| `dibujarRegistrarInstitucion` | Solo un formulario de 3 cajas + botón. Limpia al registrar bien |
| `dibujarConsultarInstituciones` | Caja de búsqueda arriba. Si el texto buscado cambió (`strcmp` con `ultimaBusqueda`), reinicia la selección, porque las posiciones de la lista filtrada cambian |
| `dibujarAsignarLicencia` | Muestra la licencia actual de la elegida, la fecha de hoy y las cajas de tipo y fecha |
| `dibujarActivarLicencia` | Dos botones: Activar y Desactivar |
| `dibujarEstadoLicencias` | **Tabla dibujada a mano** con `escribir`. Las columnas se ubican en las posiciones `x` del arreglo `columnas[4]`. El color depende del estado. **Desplazamiento:** `primeraFila -= GetMouseWheelMove()` (la rueda devuelve +1 o −1) y se limita entre 0 y `cantidad - filasVisibles` |
| `dibujarCrearAdmin` | Lista de instituciones + usuario + `campoClave` |
| `dibujarRestablecerClave` | Usuario + clave temporal (no muestra datos de la institución) |

#### `pantallas_admin.cpp`

| Pantalla | Particularidades |
|---|---|
| `dibujarZonas` | Es el patrón de arriba, con 3 botones: Registrar, Modificar y Eliminar |
| `dibujarAreas` | **Dos listas:** áreas (izquierda) y zonas (derecha, para elegir la zona del área). `cargarAreaEnFormulario` copia los números con `formatoNumero` y **busca la posición** de la zona del área para dejarla marcada. `guardarArea(idArea, zonas)` valida que haya zona y números, y llama a `registrarArea` (`idArea == 0`) o a `modificarArea` |
| `dibujarConsumo` | Si no hay áreas, muestra un **aviso** (no muestra "0 kWh"). Si hay: tabla de áreas con kWh (con rueda del mouse), total de la institución y gráfico de barras por zona con `dibujarBarras` |
| `dibujarCrearFinanzas` | Usuario + `campoClave`. Usa `idInstitucionActual`, así que el usuario Finanzas queda en la institución del Admin |

#### `pantallas_finanzas.cpp`

- **Resultados entre cuadros:** variables `static` `resumen`, `comparacion`, `contraste` y `simulacion`, más `hayResultado`.
  - Al presionar el botón se llama **una vez** a la lógica, que llena la estructura.
  - Los cuadros siguientes solo **dibujan** lo guardado.
  - Si se recalculara en cada cuadro, se repetiría el trabajo 60 veces por segundo.
- **`filaResultado(etiqueta, valor, y)`**: escribe "etiqueta: valor" en dos columnas.

| Pantalla | Particularidades |
|---|---|
| `dibujarFacturas` | Lista ordenada por período (muestra también la tarifa), formulario y botones Registrar y Modificar. `guardarFactura` valida que kWh e importe sean números |
| `dibujarResumen` | Período + botón. Si no hay áreas o no hay mes anterior, lo **dice** en lugar de mostrar 0 |
| `dibujarComparar` | Dos períodos (A = referencia, B = comparado) y 5 filas de resultado |
| `dibujarEstimado` | Resultado + texto aclarando que es una **señal para revisar** + gráfico de 2 barras (estimado vs facturado) |
| `dibujarSimulador` | Lista de áreas + horas a reducir. Valida la selección y el número antes de llamar a `simularAhorro`. Muestra la tarifa usada y de qué factura salió |

---

## 5. Recorridos completos (del clic al archivo)

### 5.1 Iniciar sesión como `admin1`

1. `main()` → `cargarTodo()` ya llenó `listaUsuarios` desde `usuarios.txt`.
2. Cada cuadro: `switch` → `dibujarLogin()`.
3. El usuario hace clic en la caja "Usuario". `GuiTextBox` devuelve 1 → `campoActivo = 1`. Escribe `admin1`.
4. Hace clic en "Contraseña" → `campoClave` pone `campoActivo = 2` y guarda `1234` en `textoClave`, dibujando `****`.
5. Clic en "Ingresar" → `intentarLogin()` → `iniciarSesion("admin1", "1234", msg)`:
   - `buscarIndiceUsuario` → índice 1.
   - `calcularHash("1234")` == hash guardado ✔.
   - El rol es ADMIN → `buscarIndiceInstitucion(1)` → `licenciaPermiteEntrar` ✔.
   - Devuelve 1.
6. `abrirSesion(1)` → `rolActual = "ADMIN"`, `idInstitucionActual = 1`.
7. `volverAlMenu()` → `cambiarPantalla(MENU_ADMIN)`.
8. En el cuadro siguiente, el `switch` llama a `dibujarMenuAdmin()`.

### 5.2 Registrar el área "Aula 101"

1. Menú Admin → botón "Areas" → `cambiarPantalla(ADM_AREAS)` (limpia los formularios).
2. `dibujarAreas()`: el usuario elige "Bloque A" en la lista de zonas (`zonaActiva = 0`) y escribe `Aula 101`, `1200`, `8` y `22` en las cajas.
3. Clic en "Registrar" → `guardarArea(0, zonas)`:
   - Hay zona elegida ✔.
   - `textoADouble("1200")` ✔, `textoADouble("8")` ✔, `textoAEntero("22")` ✔.
   - Llama a `registrarArea(1, zonas[0].id, "Aula 101", 1200, 8, 22, msg)`.
4. `registrarArea` → `datosAreaValidos`: la zona es de la institución 1 ✔, nombre válido y no repetido ✔, números en rango ✔.
5. Crea el `Area` con `id = siguienteId(listaAreas)` → `listaAreas.push_back(nueva)`.
6. **`guardarAreas()`** reescribe `areas.txt` y agrega la línea `1;1;1;Aula 101;1200;8;22`. **Ya quedó en el disco.**
7. Devuelve `true` → `mostrarResultadoGui` → "Area registrada" en verde.
8. En el cuadro siguiente, `listarAreas(1)` ya incluye el aula y aparece en la lista.

### 5.3 Simular un ahorro de 3 horas en "Aula 101"

1. Finanzas → "Simulador de ahorro" → `dibujarSimulador()`.
2. El usuario elige "Aula 101" (`filaActiva = 0`) y escribe `3`.
3. Clic en "Simular" → `textoADouble("3")` ✔ → `simularAhorro(1, areas[0].id, 3, simulacion, msg)`:
   - Encuentra el área (8 h/día) → 0 < 3 ≤ 8 ✔.
   - Factura más reciente: `2026-10` (1400 kWh, 1260 Bs).
   - `tarifa` = 1260 / 1400 = 0,90.
   - `ahorroSimuladoKwh` = 3 × 1200 × 22 / 1000 = 79,2 kWh.
   - Bs = 79,2 × 0,90 = 71,28.
4. `hayResultado = true`. En los cuadros siguientes se dibuja: "Ahorro: 79.20 kWh/mes" y "Ahorro: 71.28 Bs/mes".

---

## 6. Cómo modificar o agregar algo

**Agregar un campo a una entidad** (ejemplo: `email` en `Institucion`). Hay que tocar, en orden:
1. `tipos.h`: agregar `string email;` al struct.
2. `archivos.cpp`:
   - En `cargarInstituciones`, cambiar `c.size() != 7` por `!= 8` y leer `c[7]`.
   - En `guardarInstituciones`, escribir `<< ";" << inst.email`.
3. `soporte.cpp`: agregar el parámetro a `registrarInstitucion` y `modificarInstitucion`, y validarlo.
4. `soporte.h`: actualizar las firmas.
5. Las pantallas y `pruebas_consola.cpp`: agregar la caja o la pregunta.
6. ⚠️ Los `.txt` viejos tienen 7 campos y **se ignorarían**. Hay que borrarlos o agregarles el campo a mano.

**Agregar una pantalla nueva:**
1. Agregar el nombre al `enum Pantalla` (`gui_comun.h`).
2. Declarar `void dibujarX();` en `gui_comun.h` y escribirla en el archivo de pantallas del rol.
3. Agregar el `case` en el `switch` de `main()`.
4. Agregar el botón en el menú del rol.

**Agregar un archivo `.cpp` nuevo:** en Visual Studio, clic derecho en el proyecto → *Agregar* → *Elemento existente*. En `compilar.bat`, agregarlo a la línea de `g++`.

---

## 7. Limitaciones conocidas (para responder con honestidad)

- **El consumo estimado es igual todos los meses:** se calcula con las áreas **actuales** y no guarda historia. Si se cambian las horas de un área, el estimado de meses pasados también cambia.
- **Hash didáctico:** djb2 no es seguro para un sistema real (ver 4.3).
- **Sin borrado de instituciones ni de facturas:** la especificación del MVP no lo pide.
- **Un solo usuario a la vez:** si dos personas usaran el programa en la misma carpeta al mismo tiempo, una podría sobrescribir los cambios de la otra (cada guardado reescribe el archivo entero).
- **La caja de contraseña solo acepta ASCII** (sin tildes ni ñ).
- **Los textos de pantalla no llevan tildes,** para evitar problemas de codificación en la consola de Windows.
- **La fecha de "hoy" sale del reloj de la PC:** si la PC tiene mal la fecha, el estado de las licencias será incorrecto.
