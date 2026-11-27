// Watio - pantallas_admin.cpp
// Pantallas del rol Administracion: zonas, areas, consumo y usuarios
// Finanzas. Siempre se trabaja con idInstitucionActual.
#include "gui_comun.h"
#include "administracion.h"
#include "calculos.h"
#include "archivos.h"
#include "seguridad.h"

// ---- Estado de los formularios de Administracion ----
static char zonaNombre[64] = "";
static char areaNombre[64] = "";
static char areaPotencia[16] = "";
static char areaHoras[16] = "";
static char areaDias[16] = "";
static char nuevoUsuario[32] = "";
static char nuevaClave[32] = "";
static int scrollLista = 0, filaActiva = -1, filaAnterior = -1;
static int scrollZonas = 0, zonaActiva = -1;    // lista de zonas del formulario de areas
static int primeraFila = 0;                      // desplazamiento de la tabla de consumo

void limpiarFormulariosAdmin()
{
    zonaNombre[0] = '\0';
    areaNombre[0] = '\0';
    areaPotencia[0] = '\0';
    areaHoras[0] = '\0';
    areaDias[0] = '\0';
    nuevoUsuario[0] = '\0';
    nuevaClave[0] = '\0';
    scrollLista = 0;
    filaActiva = -1;
    filaAnterior = -1;
    scrollZonas = 0;
    zonaActiva = -1;
    primeraFila = 0;
}

// =====================================================================
//                               ZONAS
// =====================================================================

void dibujarZonas()
{
    dibujarMarco("Zonas");
    vector<Zona> zonas = listarZonas(idInstitucionActual);
    vector<string> textos;
    for (int i = 0; i < (int)zonas.size(); i++)
        textos.push_back(to_string(zonas[i].id) + " - " + zonas[i].nombre);

    escribir("Zonas de la institucion:", 30, 75, 18, DARKGRAY);
    dibujarLista(Rectangle{ 30, 100, 500, 460 }, textos, scrollLista, filaActiva);

    if (filaActiva != filaAnterior) {   // se eligio otra zona: llevar su nombre al formulario
        filaAnterior = filaActiva;
        if (filaActiva >= 0) copiarTexto(zonaNombre, zonas[filaActiva].nombre, 64);
    }

    campoTexto(Rectangle{ 570, 130, 400, 36 }, "Nombre de la zona", zonaNombre, 64, 1);

    string msg;
    if (GuiButton(Rectangle{ 570, 190, 400, 40 }, "Registrar nueva")) {
        bool exito = registrarZona(idInstitucionActual, zonaNombre, msg);
        mostrarResultadoGui(exito, msg, "Zona registrada");
        if (exito) zonaNombre[0] = '\0';
    }
    if (GuiButton(Rectangle{ 570, 240, 400, 40 }, "Modificar seleccionada")) {
        if (filaActiva < 0) ponerMensaje("Seleccione una zona de la lista", true);
        else mostrarResultadoGui(modificarZona(zonas[filaActiva].id, idInstitucionActual, zonaNombre, msg),
                                 msg, "Zona modificada");
    }
    if (GuiButton(Rectangle{ 570, 290, 400, 40 }, "Eliminar seleccionada")) {
        if (filaActiva < 0) {
            ponerMensaje("Seleccione una zona de la lista", true);
        } else {
            bool exito = eliminarZona(zonas[filaActiva].id, idInstitucionActual, msg);
            mostrarResultadoGui(exito, msg, "Zona eliminada");
            if (exito) {
                filaActiva = -1;
                zonaNombre[0] = '\0';
            }
        }
    }
    botonVolver();
}

// =====================================================================
//                               AREAS
// =====================================================================

// Lee las cajas del formulario de areas y llama a registrar o modificar.
// idArea = 0 para registrar. Primero revisa que los numeros sean numeros.
static void guardarArea(int idArea, const vector<Zona> &zonas)
{
    double potencia, horas;
    int dias;
    if (zonaActiva < 0 || zonaActiva >= (int)zonas.size()) {
        ponerMensaje("Seleccione la zona del area", true);
        return;
    }
    if (!textoADouble(areaPotencia, potencia) || !textoADouble(areaHoras, horas) ||
        !textoAEntero(areaDias, dias)) {
        ponerMensaje("Potencia, horas y dias deben ser numeros (use punto decimal)", true);
        return;
    }
    string msg;
    int idZona = zonas[zonaActiva].id;
    if (idArea == 0)
        mostrarResultadoGui(registrarArea(idInstitucionActual, idZona, areaNombre, potencia, horas, dias, msg),
                            msg, "Area registrada");
    else
        mostrarResultadoGui(modificarArea(idArea, idInstitucionActual, idZona, areaNombre, potencia, horas, dias, msg),
                            msg, "Area modificada");
}

// Copia los datos de un area a las cajas del formulario.
static void cargarAreaEnFormulario(const Area &area, const vector<Zona> &zonas)
{
    copiarTexto(areaNombre, area.nombre, 64);
    copiarTexto(areaPotencia, formatoNumero(area.potenciaW, 0), 16);
    copiarTexto(areaHoras, formatoNumero(area.horasDia, 1), 16);
    copiarTexto(areaDias, to_string(area.diasMes), 16);
    zonaActiva = -1;
    for (int i = 0; i < (int)zonas.size(); i++)
        if (zonas[i].id == area.idZona) zonaActiva = i;
}

void dibujarAreas()
{
    dibujarMarco("Areas");
    vector<Zona> zonas = listarZonas(idInstitucionActual);
    vector<Area> areas = listarAreas(idInstitucionActual);

    vector<string> textosAreas;
    for (int i = 0; i < (int)areas.size(); i++)
        textosAreas.push_back(areas[i].nombre + " (" + nombreZona(areas[i].idZona, idInstitucionActual) +
                              ") " + formatoNumero(areas[i].potenciaW, 0) + " W, " +
                              formatoNumero(areas[i].horasDia, 1) + " h, " + to_string(areas[i].diasMes) + " d");
    escribir("Areas registradas:", 30, 75, 18, DARKGRAY);
    dibujarLista(Rectangle{ 30, 100, 520, 460 }, textosAreas, scrollLista, filaActiva);
    if (filaActiva != filaAnterior) {
        filaAnterior = filaActiva;
        if (filaActiva >= 0) cargarAreaEnFormulario(areas[filaActiva], zonas);
    }

    vector<string> textosZonas;
    for (int i = 0; i < (int)zonas.size(); i++) textosZonas.push_back(zonas[i].nombre);
    escribir("Zona:", 580, 75, 18, DARKGRAY);
    dibujarLista(Rectangle{ 580, 100, 390, 110 }, textosZonas, scrollZonas, zonaActiva);

    campoTexto(Rectangle{ 580, 245, 390, 34 }, "Nombre del area", areaNombre, 64, 1);
    campoTexto(Rectangle{ 580, 315, 185, 34 }, "Potencia total (W)", areaPotencia, 16, 2);
    campoTexto(Rectangle{ 785, 315, 185, 34 }, "Horas por dia", areaHoras, 16, 3);
    campoTexto(Rectangle{ 580, 385, 185, 34 }, "Dias por mes", areaDias, 16, 4);

    string msg;
    if (GuiButton(Rectangle{ 580, 440, 125, 40 }, "Registrar")) guardarArea(0, zonas);
    if (GuiButton(Rectangle{ 712, 440, 125, 40 }, "Modificar")) {
        if (filaActiva < 0) ponerMensaje("Seleccione un area de la lista", true);
        else guardarArea(areas[filaActiva].id, zonas);
    }
    if (GuiButton(Rectangle{ 845, 440, 125, 40 }, "Eliminar")) {
        if (filaActiva < 0) {
            ponerMensaje("Seleccione un area de la lista", true);
        } else {
            bool exito = eliminarArea(areas[filaActiva].id, idInstitucionActual, msg);
            mostrarResultadoGui(exito, msg, "Area eliminada");
            if (exito) filaActiva = -1;
        }
    }
    if (GuiButton(Rectangle{ 580, 490, 390, 36 }, "Limpiar formulario")) {
        limpiarFormulariosAdmin();
    }
    botonVolver();
}

// =====================================================================
//                              CONSUMO
// =====================================================================

// Tabla de kWh por area (izquierda) y grafico de kWh por zona (derecha).
void dibujarConsumo()
{
    dibujarMarco("Consumo estimado (kWh por mes)");
    int idInst = idInstitucionActual;
    if (cantidadAreas(idInst) == 0) {
        escribir("No hay areas registradas: no se puede estimar el consumo.", 30, 100, 20, RED);
        escribir("Registre zonas y areas primero.", 30, 130, 20, DARKGRAY);
        botonVolver();
        return;
    }

    // --- Tabla por area (rueda del mouse para desplazar) ---
    vector<Area> areas = listarAreas(idInst);
    const int filasVisibles = 12;
    primeraFila -= (int)GetMouseWheelMove();
    if (primeraFila > (int)areas.size() - filasVisibles) primeraFila = (int)areas.size() - filasVisibles;
    if (primeraFila < 0) primeraFila = 0;

    DrawRectangle(30, 75, 470, 30, Color{ 220, 230, 225, 255 });
    escribir("Area", 36, 80, 18, BLACK);
    escribir("Zona", 220, 80, 18, BLACK);
    escribir("kWh/mes", 390, 80, 18, BLACK);
    for (int i = 0; i < filasVisibles && primeraFila + i < (int)areas.size(); i++) {
        Area a = areas[primeraFila + i];
        float y = 112.0f + i * 30;
        escribir(a.nombre, 36, y, 18, BLACK);
        escribir(nombreZona(a.idZona, idInst), 220, y, 18, DARKGRAY);
        escribir(formatoNumero(consumoAreaKwh(a), 2), 390, y, 18, BLACK);
    }
    escribir("TOTAL institucion: " + formatoNumero(consumoInstitucionKwh(idInst), 2) + " kWh/mes",
             30, 485, 20, Color{ 20, 90, 70, 255 });
    escribir("Valores ESTIMADOS a partir de potencia y horas de uso.", 30, 515, 16, GRAY);

    // --- Grafico por zona ---
    vector<Zona> zonas = listarZonas(idInst);
    vector<string> nombres;
    vector<double> valores;
    for (int i = 0; i < (int)zonas.size(); i++) {
        nombres.push_back(zonas[i].nombre);
        valores.push_back(consumoZonaKwh(idInst, zonas[i].id));
    }
    escribir("Consumo por zona (kWh/mes)", 530, 75, 18, DARKGRAY);
    dibujarBarras(Rectangle{ 530, 100, 440, 420 }, nombres, valores, Color{ 40, 150, 110, 255 });
    botonVolver();
}

// =====================================================================
//                         USUARIOS FINANZAS
// =====================================================================

void dibujarCrearFinanzas()
{
    dibujarMarco("Crear usuario Finanzas");
    campoTexto(Rectangle{ 300, 140, 400, 38 }, "Usuario", nuevoUsuario, 32, 1);
    campoClave(Rectangle{ 300, 220, 400, 38 }, "Contrasena (min. 4)", nuevaClave, 32, 2);

    if (GuiButton(Rectangle{ 300, 290, 400, 44 }, "Crear usuario")) {
        string msg;
        bool exito = crearUsuarioFinanzas(idInstitucionActual, nuevoUsuario, nuevaClave, msg);
        mostrarResultadoGui(exito, msg, "Usuario Finanzas creado");
        if (exito) {
            nuevoUsuario[0] = '\0';
            nuevaClave[0] = '\0';
        }
    }
    botonVolver();
}
