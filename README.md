# Watio

[![Lenguaje](https://img.shields.io/badge/Lenguaje-C%2B%2B-blue)](https://github.com/andrescrespovp/Watio)
[![Plataforma](https://img.shields.io/badge/Plataforma-Windows-lightgrey)](https://github.com/andrescrespovp/Watio)

**Watio** es una plataforma SaaS inteligente en etapa MVP para analizar, estimar y optimizar el consumo eléctrico por ambiente en instituciones y empresas.

El sistema permite gestionar instituciones, zonas y áreas, calcular consumos estimados, registrar facturas y comparar los datos estimados con los facturados. Incluye una interfaz gráfica desarrollada con `raylib` y `raygui` y un probador de consola para validar la lógica sin interfaz gráfica.

## Características

- Inicio de sesión con roles: **Soporte**, **Administración** y **Finanzas**.
- Gestión de instituciones y licencias.
- Administración de zonas y áreas por institución.
- Estimación de consumo en kWh:

  ```text
  kWh = potencia (W) × horas por día × días por mes / 1000
  ```

- Registro y consulta de facturas mensuales.
- Resumen mensual y comparación entre períodos.
- Contraste entre consumo estimado y consumo facturado.
- Simulación de ahorro al reducir las horas de uso de un área.
- Persistencia local en archivos de texto (`.txt`).
- Aislamiento de datos entre instituciones.

## Roles del sistema

### Soporte

- Registrar y consultar instituciones.
- Asignar o renovar licencias.
- Activar o desactivar licencias.
- Consultar el estado de las licencias.
- Crear usuarios de Administración.
- Restablecer contraseñas de Administración.

### Administración

- Gestionar zonas de una institución.
- Gestionar áreas dentro de las zonas.
- Consultar el consumo por área y zona.
- Crear usuarios de Finanzas.

### Finanzas

- Registrar y consultar facturas.
- Consultar el resumen mensual.
- Comparar el consumo y el importe de diferentes meses.
- Comparar el consumo estimado con el facturado.
- Simular ahorros potenciales.

## Tecnologías

- C++17
- C
- [raylib](https://www.raylib.com/) para la ventana y el bucle gráfico
- raygui para los controles de la interfaz
- Visual Studio 2022/2026
- Archivos de texto para persistencia local

> Se incluye el código de raylib y raygui en el repositorio. No es necesario descargar estas librerías para compilar desde Visual Studio.

## Requisitos

### Visual Studio

- Windows
- Visual Studio 2022 o 2026
- Carga de trabajo **Desarrollo para el escritorio con C++**

### Compilación alternativa con g++

- Windows
- Intalador de raylib en `C:\raylib`
- El kit de desarrollo incluido por el instalador de raylib

## Instalación y ejecución

### Visual Studio

1. Clona el repositorio:

   ```powershell
   git clone https://github.com/andrescrespovp/Watio.git
   cd Watio
   ```

2. Abre `Watio.sln` con Visual Studio.
3. Selecciona la configuración **Debug** y la plataforma **x64**.
4. Presiona **F5** para ejecutar la aplicación.

Para ejecutar las pruebas de consola:

1. Haz clic derecho sobre el proyecto `pruebas_consola`.
2. Selecciona **Establecer como proyecto de inicio**.
3. Presiona **F5**.

> Visual Studio puede ofrecer **Redestinar proyectos** si se abre con una versión distinta a la utilizada para crear la solución. Aceptar la opción permite actualizar el proyecto al toolset instalado.

### g++ en Windows

Desde PowerShell, ejecuta:

```powershell
cmd /c ".\compilar.bat"
```

Esto genera:

- `watio.exe`: aplicación con interfaz gráfica.
- `pruebas_consola.exe`: probador de la lógica.

El script espera encontrar el instalador de raylib en `C:\raylib`.

## Uso inicial

Al no existir usuarios o estar vacío `usuarios.txt`, el sistema crea automáticamente el usuario inicial:

- Usuario: `soporte`
- Contraseña: `soporte123`

Para comenzar con datos vacíos, elimina los archivos `.txt` de la raíz antes de ejecutar el programa.

## Persistencia de datos

Los datos se almacenan localmente en archivos separados por punto y coma (`;`):

| Archivo | Contenido |
|---|---|
| `usuarios.txt` | Usuarios, hashes de contraseña y roles |
| `instituciones.txt` | Instituciones y licencias |
| `zonas.txt` | Zonas por institución |
| `areas.txt` | Áreas, potencia, horas y días de uso |
| `facturas.txt` | Facturas registradas por institución |

Las líneas mal formadas se omiten al cargar los datos. Las contraseñas no se guardan directamente: se almacena el valor generado por el hash djb2.

> El hash djb2 incluido es una medida didáctica de aprendizaje y no debe considerarse criptografía segura para una aplicación de producción.

## Arquitectura del proyecto

```text
Watio/
├── main.cpp                    Punto de entrada y navegación principal
├── tipos.h                     Estructuras y colecciones globales
├── archivos.cpp/.h             Carga y guardado de datos
├── seguridad.cpp/.h            Sesiones, permisos y hash de contraseñas
├── soporte.cpp/.h              Gestión de instituciones y licencias
├── administracion.cpp/.h       Zonas, áreas y usuarios de Administración
├── calculos.cpp/.h             Fórmulas de consumo y ahorro
├── finanzas.cpp/.h             Facturas y análisis financiero
├── gui_comun.cpp/.h            Componentes compartidos de la interfaz
├── pantallas_*.cpp             Pantallas por módulo
├── pruebas_consola.cpp         Pruebas de consola
├── raygui.h                    Biblioteca raygui
├── raygui_impl.c               Implementación de raygui
├── raylib/                     Código fuente de raylib
├── Watio.sln                   Solución de Visual Studio
└── compilar.bat                Compilación alternativa con g++
```

## Flujo de demostración

1. Inicia como usuario `soporte`.
2. Registra una institución y asigna una licencia con una fecha futura.
3. Crea un usuario de Administración.
4. Inicia sesión como Administración y registra zonas y áreas.
5. Consulta el consumo estimado por área y zona.
6. Crea un usuario de Finanzas.
7. Inicia sesión como Finanzas y registra facturas mensuales.
8. Consulta el resumen, compara meses y ejecuta el simulador de ahorro.

## Pruebas

El proyecto incluye `pruebas_consola.cpp`, un ejecutable independiente que permite verificar los módulos de lógica mediante menús de consola.

Ejecuta el proyecto `pruebas_consola` desde Visual Studio o compila todo con `compilar.bat` y ejecuta:

```powershell
.\pruebas_consola.exe
```

## Limitaciones conocidas

- Persistencia local basada en archivos de texto; no utiliza una base de datos.
- La autenticación usa un hash didáctico y no una biblioteca criptográfica moderna.
- La aplicación está orientada a Windows y a la ejecución local.
- Las facturas pueden registrarse y modificarse según la lógica existente; no se incluyen operaciones de eliminación.
- El cálculo de consumo utiliza datos estimados y puede diferir del consumo real facturado.

## Documentación adicional

- [`GUIA.md`](GUIA.md): guía rápida de compilación, módulos y demostración.
- [`GUIA_CODIGO.md`](GUIA_CODIGO.md): explicación detallada del código y los conceptos utilizados.

## Autoría

Proyecto desarrollado por:

- Andres Crespo
- Victor
- Randy
- Camila

## Licencia

Este repositorio no incluye actualmente un archivo de licencia. Antes de distribuirlo públicamente o utilizarlo en producción, se recomienda definir una licencia explícita.
