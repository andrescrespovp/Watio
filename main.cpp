// Watio - main.cpp
// Ventana raylib, bucle principal, pantalla de login y menus por rol.
#include "gui_comun.h"
#include "archivos.h"
#include "seguridad.h"

// Estado del formulario de login
static char textoUsuario[32] = "";
static char textoClave[32] = "";

void limpiarLogin()
{
    textoUsuario[0] = '\0';
    textoClave[0] = '\0';
}

// =====================================================================
//                               LOGIN
// =====================================================================

// Intenta entrar con lo escrito en las cajas. Si sale bien, abre la
// sesion y muestra el menu del rol.
static void intentarLogin()
{
    string mensajeError;
    int indice = iniciarSesion(textoUsuario, textoClave, mensajeError);
    if (indice == -1) {
        ponerMensaje(mensajeError, true);
        textoClave[0] = '\0';
        return;
    }
    abrirSesion(indice);
    limpiarLogin();
    volverAlMenu();
}

void dibujarLogin()
{
    dibujarMarco("Inicio de sesion");
    escribir("Bienvenido a Watio", 380, 120, 30, Color{ 20, 90, 70, 255 });
    escribir("Consumo electrico estimado por zona y area", 300, 160, 20, GRAY);

    campoTexto(Rectangle{ 350, 240, 300, 40 }, "Usuario", textoUsuario, 32, 1);
    campoClave(Rectangle{ 350, 320, 300, 40 }, "Contrasena", textoClave, 32, 2);

    if (GuiButton(Rectangle{ 350, 390, 300, 44 }, "Ingresar") || IsKeyPressed(KEY_ENTER))
        intentarLogin();
}

// =====================================================================
//                          MENUS POR ROL
// =====================================================================

// Dibuja una columna de botones y devuelve la posicion del boton
// presionado, o -1 si no se presiono ninguno.
static int dibujarBotonesMenu(const char *opciones[], int cantidad)
{
    int presionado = -1;
    for (int i = 0; i < cantidad; i++) {
        Rectangle boton = { 330, 90.0f + i * 54, 340, 44 };
        if (GuiButton(boton, opciones[i])) presionado = i;
    }
    return presionado;
}

static void salir()
{
    cerrarSesion();
    cambiarPantalla(LOGIN);
}

void dibujarMenuSoporte()
{
    dibujarMarco("Menu Soporte");
    const char *opciones[] = {
        "Registrar institucion", "Consultar / modificar instituciones",
        "Asignar / renovar licencia", "Activar / desactivar licencia",
        "Estado de licencias", "Crear usuario Administracion",
        "Restablecer contrasena Admin", "Cerrar sesion"
    };
    switch (dibujarBotonesMenu(opciones, 8)) {
    case 0: cambiarPantalla(SOP_REGISTRAR_INST); break;
    case 1: cambiarPantalla(SOP_CONSULTAR_INST); break;
    case 2: cambiarPantalla(SOP_ASIGNAR_LICENCIA); break;
    case 3: cambiarPantalla(SOP_ACTIVAR_LICENCIA); break;
    case 4: cambiarPantalla(SOP_ESTADO_LICENCIAS); break;
    case 5: cambiarPantalla(SOP_CREAR_ADMIN); break;
    case 6: cambiarPantalla(SOP_RESTABLECER_CLAVE); break;
    case 7: salir(); break;
    }
}

void dibujarMenuAdmin()
{
    dibujarMarco("Menu Administracion");
    const char *opciones[] = {
        "Zonas", "Areas", "Consumo (kWh por area y zona)",
        "Crear usuario Finanzas", "Cerrar sesion"
    };
    switch (dibujarBotonesMenu(opciones, 5)) {
    case 0: cambiarPantalla(ADM_ZONAS); break;
    case 1: cambiarPantalla(ADM_AREAS); break;
    case 2: cambiarPantalla(ADM_CONSUMO); break;
    case 3: cambiarPantalla(ADM_CREAR_FINANZAS); break;
    case 4: salir(); break;
    }
}

void dibujarMenuFinanzas()
{
    dibujarMarco("Menu Finanzas");
    const char *opciones[] = {
        "Facturas", "Resumen mensual", "Comparar meses",
        "Estimado vs facturado", "Simulador de ahorro", "Cerrar sesion"
    };
    switch (dibujarBotonesMenu(opciones, 6)) {
    case 0: cambiarPantalla(FIN_FACTURAS); break;
    case 1: cambiarPantalla(FIN_RESUMEN); break;
    case 2: cambiarPantalla(FIN_COMPARAR); break;
    case 3: cambiarPantalla(FIN_ESTIMADO); break;
    case 4: cambiarPantalla(FIN_SIMULADOR); break;
    case 5: salir(); break;
    }
}

// =====================================================================
//                                MAIN
// =====================================================================

int main()
{
    cargarTodo();   // leer los .txt (y crear el usuario soporte si no hay usuarios)

    SetTraceLogLevel(LOG_WARNING);   // raylib solo muestra avisos y errores en consola
    InitWindow(1000, 650, "Watio - MVP");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);   // que ESC no cierre la ventana por accidente
    configurarEstilo();

    // Bucle principal: cada vuelta (60 por segundo) dibuja la pantalla actual
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{ 245, 247, 246, 255 });

        switch (pantallaActual) {
        case LOGIN:                 dibujarLogin(); break;
        case MENU_SOPORTE:          dibujarMenuSoporte(); break;
        case MENU_ADMIN:            dibujarMenuAdmin(); break;
        case MENU_FINANZAS:         dibujarMenuFinanzas(); break;
        case SOP_REGISTRAR_INST:    dibujarRegistrarInstitucion(); break;
        case SOP_CONSULTAR_INST:    dibujarConsultarInstituciones(); break;
        case SOP_ASIGNAR_LICENCIA:  dibujarAsignarLicencia(); break;
        case SOP_ACTIVAR_LICENCIA:  dibujarActivarLicencia(); break;
        case SOP_ESTADO_LICENCIAS:  dibujarEstadoLicencias(); break;
        case SOP_CREAR_ADMIN:       dibujarCrearAdmin(); break;
        case SOP_RESTABLECER_CLAVE: dibujarRestablecerClave(); break;
        case ADM_ZONAS:             dibujarZonas(); break;
        case ADM_AREAS:             dibujarAreas(); break;
        case ADM_CONSUMO:           dibujarConsumo(); break;
        case ADM_CREAR_FINANZAS:    dibujarCrearFinanzas(); break;
        case FIN_FACTURAS:          dibujarFacturas(); break;
        case FIN_RESUMEN:           dibujarResumen(); break;
        case FIN_COMPARAR:          dibujarComparar(); break;
        case FIN_ESTIMADO:          dibujarEstimado(); break;
        case FIN_SIMULADOR:         dibujarSimulador(); break;
        }

        EndDrawing();
    }

    liberarEstilo();
    CloseWindow();
    return 0;
}
