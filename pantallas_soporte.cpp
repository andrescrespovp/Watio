// Watio - pantallas_soporte.cpp
// Pantallas del rol Soporte. Solo dibujan, leen lo que escribe el
// usuario y llaman a las funciones de soporte.cpp.
#include "gui_comun.h"
#include "soporte.h"
#include "archivos.h"
#include <cstring>

// ---- Estado de los formularios de Soporte ----
static char instNombre[64] = "";
static char instContacto[64] = "";
static char instTelefono[32] = "";
static char textoBuscar[64] = "";
static char ultimaBusqueda[64] = "";
static char licTipo[32] = "";
static char licFecha[16] = "";
static char nuevoUsuario[32] = "";
static char nuevaClave[32] = "";
static int scrollLista = 0;
static int filaActiva = -1;      // fila elegida en la lista (-1 = ninguna)
static int filaAnterior = -1;    // para detectar cuando cambia la seleccion
static int primeraFila = 0;      // para desplazar la tabla de licencias

void limpiarFormulariosSoporte()
{
    instNombre[0] = '\0';
    instContacto[0] = '\0';
    instTelefono[0] = '\0';
    textoBuscar[0] = '\0';
    ultimaBusqueda[0] = '\0';
    licTipo[0] = '\0';
    licFecha[0] = '\0';
    nuevoUsuario[0] = '\0';
    nuevaClave[0] = '\0';
    scrollLista = 0;
    filaActiva = -1;
    filaAnterior = -1;
    primeraFila = 0;
}

// Convierte las instituciones en textos para la lista: "1 - Colegio X - ACTIVA"
static vector<string> textosInstituciones(const vector<Institucion> &lista)
{
    vector<string> textos;
    for (int i = 0; i < (int)lista.size(); i++)
        textos.push_back(to_string(lista[i].id) + " - " + lista[i].nombre + " - " +
                         estadoLicencia(lista[i]));
    return textos;
}

// Id de la institucion elegida en la lista, o -1 si no hay ninguna.
static int idElegido(const vector<Institucion> &lista)
{
    if (filaActiva < 0 || filaActiva >= (int)lista.size()) return -1;
    return lista[filaActiva].id;
}

// Lista de instituciones a la izquierda (se usa en varias pantallas).
static vector<Institucion> listaIzquierda()
{
    vector<Institucion> lista = listarInstituciones();
    escribir("Seleccione una institucion:", 30, 75, 18, DARKGRAY);
    dibujarLista(Rectangle{ 30, 100, 500, 460 }, textosInstituciones(lista), scrollLista, filaActiva);
    return lista;
}

// =====================================================================

void dibujarRegistrarInstitucion()
{
    dibujarMarco("Registrar institucion");
    campoTexto(Rectangle{ 300, 120, 400, 38 }, "Nombre de la institucion", instNombre, 64, 1);
    campoTexto(Rectangle{ 300, 200, 400, 38 }, "Nombre del contacto", instContacto, 64, 2);
    campoTexto(Rectangle{ 300, 280, 400, 38 }, "Telefono", instTelefono, 32, 3);

    if (GuiButton(Rectangle{ 300, 350, 400, 44 }, "Registrar")) {
        string msg;
        bool exito = registrarInstitucion(instNombre, instContacto, instTelefono, msg);
        mostrarResultadoGui(exito, msg, "Institucion registrada (sin licencia todavia)");
        if (exito) {
            instNombre[0] = '\0';
            instContacto[0] = '\0';
            instTelefono[0] = '\0';
        }
    }
    botonVolver();
}

void dibujarConsultarInstituciones()
{
    dibujarMarco("Consultar / modificar instituciones");
    campoTexto(Rectangle{ 30, 95, 500, 36 }, "Buscar por nombre", textoBuscar, 64, 1);

    // Si cambio el texto buscado, la seleccion anterior ya no sirve
    if (strcmp(textoBuscar, ultimaBusqueda) != 0) {
        copiarTexto(ultimaBusqueda, textoBuscar, 64);
        filaActiva = -1;
        scrollLista = 0;
    }
    vector<Institucion> lista = buscarInstitucionPorNombre(textoBuscar);
    dibujarLista(Rectangle{ 30, 145, 500, 415 }, textosInstituciones(lista), scrollLista, filaActiva);

    // Al elegir una fila, copiar sus datos al formulario
    if (filaActiva != filaAnterior) {
        filaAnterior = filaActiva;
        if (filaActiva >= 0) {
            copiarTexto(instNombre, lista[filaActiva].nombre, 64);
            copiarTexto(instContacto, lista[filaActiva].contacto, 64);
            copiarTexto(instTelefono, lista[filaActiva].telefono, 32);
        }
    }

    campoTexto(Rectangle{ 570, 120, 400, 36 }, "Nombre", instNombre, 64, 2);
    campoTexto(Rectangle{ 570, 195, 400, 36 }, "Contacto", instContacto, 64, 3);
    campoTexto(Rectangle{ 570, 270, 400, 36 }, "Telefono", instTelefono, 32, 4);
    if (GuiButton(Rectangle{ 570, 330, 400, 42 }, "Guardar cambios")) {
        int id = idElegido(lista);
        if (id == -1) {
            ponerMensaje("Seleccione una institucion de la lista", true);
        } else {
            string msg;
            bool exito = modificarInstitucion(id, instNombre, instContacto, instTelefono, msg);
            mostrarResultadoGui(exito, msg, "Institucion actualizada");
        }
    }
    botonVolver();
}

void dibujarAsignarLicencia()
{
    dibujarMarco("Asignar / renovar licencia");
    vector<Institucion> lista = listaIzquierda();

    int id = idElegido(lista);
    if (id != -1) {
        Institucion inst = lista[filaActiva];
        escribir("Licencia actual: " + (inst.tipoLicencia == "" ? string("ninguna") : inst.tipoLicencia),
                 570, 100, 18, DARKGRAY);
        escribir("Vigente hasta: " + inst.vigenciaHasta, 570, 125, 18, DARKGRAY);
    }
    campoTexto(Rectangle{ 570, 190, 400, 36 }, "Tipo de licencia (ej. BASICA)", licTipo, 32, 1);
    campoTexto(Rectangle{ 570, 265, 400, 36 }, "Vigente hasta (AAAA-MM-DD)", licFecha, 16, 2);
    escribir("Hoy es " + fechaHoy(), 570, 310, 16, GRAY);

    if (GuiButton(Rectangle{ 570, 345, 400, 42 }, "Asignar / renovar")) {
        if (id == -1) {
            ponerMensaje("Seleccione una institucion de la lista", true);
        } else {
            string msg;
            bool exito = asignarLicencia(id, licTipo, licFecha, msg);
            mostrarResultadoGui(exito, msg, "Licencia asignada y activada");
        }
    }
    botonVolver();
}

void dibujarActivarLicencia()
{
    dibujarMarco("Activar / desactivar licencia");
    vector<Institucion> lista = listaIzquierda();
    int id = idElegido(lista);
    escribir("Si la licencia esta inactiva o vencida,", 570, 110, 18, DARKGRAY);
    escribir("los usuarios no pueden iniciar sesion.", 570, 135, 18, DARKGRAY);

    string msg;
    if (GuiButton(Rectangle{ 570, 190, 400, 42 }, "Activar")) {
        if (id == -1) ponerMensaje("Seleccione una institucion de la lista", true);
        else mostrarResultadoGui(cambiarEstadoLicencia(id, true, msg), msg, "Licencia activada");
    }
    if (GuiButton(Rectangle{ 570, 245, 400, 42 }, "Desactivar")) {
        if (id == -1) ponerMensaje("Seleccione una institucion de la lista", true);
        else mostrarResultadoGui(cambiarEstadoLicencia(id, false, msg), msg, "Licencia desactivada");
    }
    botonVolver();
}

// Tabla con todas las licencias. La rueda del mouse desplaza las filas.
void dibujarEstadoLicencias()
{
    dibujarMarco("Estado de licencias");
    vector<Institucion> lista = listarInstituciones();
    escribir("Hoy: " + fechaHoy() + "   (POR VENCER = vence en 30 dias o menos)", 30, 70, 18, GRAY);

    const int filasVisibles = 13;
    primeraFila -= (int)GetMouseWheelMove();
    if (primeraFila > (int)lista.size() - filasVisibles) primeraFila = (int)lista.size() - filasVisibles;
    if (primeraFila < 0) primeraFila = 0;

    float columnas[4] = { 30, 430, 600, 760 };
    const char *titulos[4] = { "Institucion", "Tipo", "Vigencia", "Estado" };
    DrawRectangle(30, 100, 940, 32, Color{ 220, 230, 225, 255 });
    for (int c = 0; c < 4; c++) escribir(titulos[c], columnas[c] + 6, 106, 18, BLACK);

    for (int i = 0; i < filasVisibles && primeraFila + i < (int)lista.size(); i++) {
        Institucion inst = lista[primeraFila + i];
        string estado = estadoLicencia(inst);
        Color color = DARKGREEN;
        if (estado == "VENCIDA" || estado == "INACTIVA") color = RED;
        else if (estado == "POR VENCER") color = ORANGE;
        else if (estado == "SIN LICENCIA") color = GRAY;

        float y = 140.0f + i * 32;
        escribir(inst.nombre, columnas[0] + 6, y, 18, BLACK);
        escribir(inst.tipoLicencia, columnas[1] + 6, y, 18, BLACK);
        escribir(inst.vigenciaHasta, columnas[2] + 6, y, 18, BLACK);
        escribir(estado, columnas[3] + 6, y, 18, color);
    }
    if (lista.empty()) escribir("(no hay instituciones)", 36, 140, 18, GRAY);
    botonVolver();
}

void dibujarCrearAdmin()
{
    dibujarMarco("Crear usuario Administracion");
    vector<Institucion> lista = listaIzquierda();
    campoTexto(Rectangle{ 570, 130, 400, 36 }, "Usuario", nuevoUsuario, 32, 1);
    campoClave(Rectangle{ 570, 205, 400, 36 }, "Contrasena inicial (min. 4)", nuevaClave, 32, 2);

    if (GuiButton(Rectangle{ 570, 265, 400, 42 }, "Crear usuario")) {
        int id = idElegido(lista);
        if (id == -1) {
            ponerMensaje("Seleccione una institucion de la lista", true);
        } else {
            string msg;
            bool exito = crearUsuarioAdmin(id, nuevoUsuario, nuevaClave, msg);
            mostrarResultadoGui(exito, msg, "Usuario Administracion creado");
            if (exito) {
                nuevoUsuario[0] = '\0';
                nuevaClave[0] = '\0';
            }
        }
    }
    botonVolver();
}

void dibujarRestablecerClave()
{
    dibujarMarco("Restablecer contrasena de Administracion");
    campoTexto(Rectangle{ 300, 140, 400, 38 }, "Usuario Administracion", nuevoUsuario, 32, 1);
    campoClave(Rectangle{ 300, 220, 400, 38 }, "Contrasena temporal (min. 4)", nuevaClave, 32, 2);

    if (GuiButton(Rectangle{ 300, 290, 400, 44 }, "Restablecer")) {
        string msg;
        bool exito = restablecerClaveAdmin(nuevoUsuario, nuevaClave, msg);
        mostrarResultadoGui(exito, msg, "Contrasena actualizada");
        if (exito) nuevaClave[0] = '\0';
    }
    botonVolver();
}
