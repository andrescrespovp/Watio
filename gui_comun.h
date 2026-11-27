// Watio - gui_comun.h
// Piezas compartidas de la interfaz grafica (raylib + raygui):
// lista de pantallas, cambio de pantalla, mensajes, cajas de texto,
// listas y grafico de barras. La GUI SOLO llama funciones de logica.
#ifndef GUI_COMUN_H
#define GUI_COMUN_H

#include "raylib.h"
#include "raygui.h"
#include "tipos.h"

// Todas las pantallas del programa (maquina de estados).
enum Pantalla {
    LOGIN,
    MENU_SOPORTE, MENU_ADMIN, MENU_FINANZAS,
    // Soporte
    SOP_REGISTRAR_INST, SOP_CONSULTAR_INST, SOP_ASIGNAR_LICENCIA,
    SOP_ACTIVAR_LICENCIA, SOP_ESTADO_LICENCIAS, SOP_CREAR_ADMIN,
    SOP_RESTABLECER_CLAVE,
    // Administracion
    ADM_ZONAS, ADM_AREAS, ADM_CONSUMO, ADM_CREAR_FINANZAS,
    // Finanzas
    FIN_FACTURAS, FIN_RESUMEN, FIN_COMPARAR, FIN_ESTIMADO, FIN_SIMULADOR
};

extern Pantalla pantallaActual;
extern int campoActivo;   // id de la caja de texto que se esta editando (-1 = ninguna)

// ---- Navegacion y mensajes ----
void cambiarPantalla(Pantalla nueva);
void volverAlMenu();
void ponerMensaje(const string &texto, bool esError);
void mostrarResultadoGui(bool exito, const string &mensajeError, const string &mensajeExito);

// ---- Estilo y dibujo general ----
void configurarEstilo();
void liberarEstilo();
void escribir(const string &texto, float x, float y, float tamano, Color color);
void dibujarMarco(const string &titulo);
bool botonVolver();

// ---- Controles ----
void campoTexto(Rectangle caja, const char *etiqueta, char *texto, int tamano, int idCampo);
void campoClave(Rectangle caja, const char *etiqueta, char *texto, int tamano, int idCampo);
void dibujarLista(Rectangle caja, const vector<string> &elementos, int &scroll, int &activo);
void dibujarBarras(Rectangle zona, const vector<string> &etiquetas,
                   const vector<double> &valores, Color color);
void copiarTexto(char *destino, const string &origen, int tamano);

// ---- Pantallas (cada una en su archivo) ----
void dibujarLogin();
void dibujarMenuSoporte();
void dibujarMenuAdmin();
void dibujarMenuFinanzas();
void limpiarLogin();

void dibujarRegistrarInstitucion();
void dibujarConsultarInstituciones();
void dibujarAsignarLicencia();
void dibujarActivarLicencia();
void dibujarEstadoLicencias();
void dibujarCrearAdmin();
void dibujarRestablecerClave();
void limpiarFormulariosSoporte();

void dibujarZonas();
void dibujarAreas();
void dibujarConsumo();
void dibujarCrearFinanzas();
void limpiarFormulariosAdmin();

void dibujarFacturas();
void dibujarResumen();
void dibujarComparar();
void dibujarEstimado();
void dibujarSimulador();
void limpiarFormulariosFinanzas();

#endif
