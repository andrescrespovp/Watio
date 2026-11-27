@echo off
REM Compila Watio con g++ (alternativa a Visual Studio).
REM Requiere el instalador de raylib para Windows en C:\raylib (trae g++ y libraylib.a).
cd /d "%~dp0"
set PATH=C:\raylib\w64devkit\bin;%PATH%
set LOGICA=archivos.cpp seguridad.cpp soporte.cpp administracion.cpp calculos.cpp finanzas.cpp

echo Compilando probador de consola...
g++ -std=c++17 -Wall -o pruebas_consola.exe pruebas_consola.cpp %LOGICA%

echo Compilando interfaz grafica...
REM raygui_impl.c es codigo C: se compila con gcc (no g++)
gcc -c raygui_impl.c -I raylib\src -o raygui_impl.o
g++ -std=c++17 -Wall -o watio.exe main.cpp gui_comun.cpp pantallas_soporte.cpp pantallas_admin.cpp pantallas_finanzas.cpp %LOGICA% raygui_impl.o -I raylib\src -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
del raygui_impl.o

echo Listo.
