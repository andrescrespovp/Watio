// Watio - gui_comun.cpp
// Implementacion de las piezas compartidas de la interfaz.

// (El codigo interno de raygui se compila en raygui_impl.c)
#include "gui_comun.h"
#include "seguridad.h"
#include "archivos.h"
#include <cstring>
#include <cstdio>

Pantalla pantallaActual = LOGIN;
int campoActivo = -1;

// Mensaje que se muestra abajo de la pantalla (rojo = error, verde = exito)
static string mensajeActual = "";
static bool mensajeEsError = false;

// Fuente con letras acentuadas (si no se encuentra, se usa la de raylib)
static Font fuente;
static bool fuenteCargada = false;

// =====================================================================
//                       NAVEGACION Y MENSAJES
// =====================================================================

// Cambia de pantalla y limpia formularios y mensajes de la anterior.
void cambiarPantalla(Pantalla nueva)
{
    pantallaActual = nueva;
    campoActivo = -1;
    mensajeActual = "";
    limpiarFormulariosSoporte();
    limpiarFormulariosAdmin();
    limpiarFormulariosFinanzas();
}

// Vuelve al menu que corresponde al rol del usuario conectado.
void volverAlMenu()
{
    if (rolActual == ROL_SOPORTE) cambiarPantalla(MENU_SOPORTE);
    else if (rolActual == ROL_ADMIN) cambiarPantalla(MENU_ADMIN);
    else if (rolActual == ROL_FINANZAS) cambiarPantalla(MENU_FINANZAS);
    else cambiarPantalla(LOGIN);
}

void ponerMensaje(const string &texto, bool esError)
{
    mensajeActual = texto;
    mensajeEsError = esError;
}

// Atajo: si la operacion salio bien muestra el mensaje de exito,
// si no, el mensaje de error que devolvio la logica.
void mostrarResultadoGui(bool exito, const string &mensajeError, const string &mensajeExito)
{
    if (exito) ponerMensaje(mensajeExito, false);
    else ponerMensaje(mensajeError, true);
}

// =====================================================================
//                         ESTILO Y DIBUJO
// =====================================================================

// Carga una fuente de Windows con letras latinas (a-z, tildes, enie) y
// agranda el texto de raygui.
void configurarEstilo()
{
    const char *ruta = "C:/Windows/Fonts/arial.ttf";
    if (FileExists(ruta)) {
        int letras[224];
        for (int i = 0; i < 224; i++) letras[i] = 32 + i;   // codigos 32 a 255
        fuente = LoadFontEx(ruta, 40, letras, 224);
        SetTextureFilter(fuente.texture, TEXTURE_FILTER_BILINEAR);
        GuiSetFont(fuente);
        fuenteCargada = true;
    }
    GuiSetStyle(DEFAULT, TEXT_SIZE, 18);
    GuiSetStyle(DEFAULT, TEXT_SPACING, 1);
    GuiSetStyle(LISTVIEW, LIST_ITEMS_HEIGHT, 30);
}

void liberarEstilo()
{
    if (fuenteCargada) UnloadFont(fuente);
}

// Escribe texto con la fuente de la GUI.
void escribir(const string &texto, float x, float y, float tamano, Color color)
{
    DrawTextEx(GuiGetFont(), texto.c_str(), Vector2{ x, y }, tamano, 1, color);
}

// Dibuja lo comun a todas las pantallas: barra superior con el titulo y
// el usuario, el mensaje actual y el pie con la version.
void dibujarMarco(const string &titulo)
{
    DrawRectangle(0, 0, GetScreenWidth(), 56, Color{ 20, 90, 70, 255 });
    escribir("WATIO", 20, 14, 28, Color{ 250, 210, 60, 255 });
    escribir(titulo, 130, 18, 22, RAYWHITE);
    if (usuarioActual != -1) {
        string quien = listaUsuarios[usuarioActual].usuario + " (" + rolActual + ")";
        escribir(quien, 700, 20, 18, RAYWHITE);
    }

    if (mensajeActual != "") {
        Color color = mensajeEsError ? RED : DARKGREEN;
        escribir(mensajeActual, 30, 585, 20, color);
    }

    DrawLine(0, 620, GetScreenWidth(), 620, LIGHTGRAY);
    escribir("Watio v0.1 (MVP) - Los resultados son estimaciones", 20, 627, 16, GRAY);
}

// Boton "Volver" (esquina inferior derecha). Devuelve true si se presiono.
bool botonVolver()
{
    if (GuiButton(Rectangle{ 850, 578, 120, 34 }, "Volver")) {
        volverAlMenu();
        return true;
    }
    return false;
}

// Copia un string de C++ a un arreglo de char sin pasarse del tamano.
void copiarTexto(char *destino, const string &origen, int tamano)
{
    snprintf(destino, tamano, "%s", origen.c_str());
}

// =====================================================================
//                             CONTROLES
// =====================================================================

// Caja de texto con su etiqueta encima. Solo una caja se edita a la vez:
// la que tiene idCampo == campoActivo. GuiTextBox devuelve 1 cuando se
// hace clic sobre ella (empezar a editar) o se termina de editar.
void campoTexto(Rectangle caja, const char *etiqueta, char *texto, int tamano, int idCampo)
{
    escribir(etiqueta, caja.x, caja.y - 22, 18, DARKGRAY);
    bool editando = (campoActivo == idCampo);
    if (GuiTextBox(caja, texto, tamano, editando)) {
        if (editando) campoActivo = -1;
        else campoActivo = idCampo;
    }
}

// Caja para contrasenas: guarda el texto real en "texto" pero dibuja
// asteriscos. Lee el teclado a mano con GetCharPressed (solo letras,
// numeros y simbolos basicos).
void campoClave(Rectangle caja, const char *etiqueta, char *texto, int tamano, int idCampo)
{
    escribir(etiqueta, caja.x, caja.y - 22, 18, DARKGRAY);

    // 1. Clic dentro = empezar a editar; clic fuera = dejar de editar
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(GetMousePosition(), caja)) campoActivo = idCampo;
        else if (campoActivo == idCampo) campoActivo = -1;
    }
    bool editando = (campoActivo == idCampo);

    // 2. Si se esta editando, agregar o borrar caracteres
    if (editando) {
        int largo = (int)strlen(texto);
        int tecla = GetCharPressed();
        while (tecla > 0) {
            if (tecla >= 32 && tecla <= 126 && largo < tamano - 1) {
                texto[largo] = (char)tecla;
                largo++;
                texto[largo] = '\0';
            }
            tecla = GetCharPressed();
        }
        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && largo > 0)
            texto[largo - 1] = '\0';
    }

    // 3. Dibujar la caja con un asterisco por cada caracter
    char mascara[128];
    int largo = (int)strlen(texto);
    if (largo > 127) largo = 127;
    for (int i = 0; i < largo; i++) mascara[i] = '*';
    mascara[largo] = '\0';
    GuiTextBox(caja, mascara, 128, false);
    if (editando) DrawRectangleLinesEx(caja, 2, Color{ 0, 140, 200, 255 });
}

// Lista seleccionable (GuiListView). raygui recibe los elementos en un
// solo texto separado por ';' (por eso ningun dato puede tener ';').
// "activo" queda con la posicion elegida, o -1 si no hay seleccion.
void dibujarLista(Rectangle caja, const vector<string> &elementos, int &scroll, int &activo)
{
    if (elementos.empty()) {
        DrawRectangleLinesEx(caja, 1, LIGHTGRAY);
        escribir("(sin registros)", caja.x + 10, caja.y + 10, 18, GRAY);
        activo = -1;
        return;
    }
    string textoUnido = "";
    for (int i = 0; i < (int)elementos.size(); i++) {
        if (i > 0) textoUnido += ";";
        textoUnido += elementos[i];
    }
    if (activo >= (int)elementos.size()) activo = -1;
    GuiListView(caja, textoUnido.c_str(), &scroll, &activo);
}

// Grafico de barras simple: la barra del valor mayor ocupa toda la
// altura disponible y las demas se escalan en proporcion.
void dibujarBarras(Rectangle zona, const vector<string> &etiquetas,
                   const vector<double> &valores, Color color)
{
    DrawRectangleLinesEx(zona, 1, LIGHTGRAY);
    int cantidad = (int)valores.size();
    if (cantidad == 0) return;

    double maximo = 0;
    for (int i = 0; i < cantidad; i++)
        if (valores[i] > maximo) maximo = valores[i];
    if (maximo <= 0) return;   // nada que dibujar (evita dividir entre 0)

    float anchoColumna = zona.width / cantidad;
    float alturaUtil = zona.height - 60;   // espacio para textos arriba y abajo
    float base = zona.y + zona.height - 30;
    for (int i = 0; i < cantidad; i++) {
        float alto = (float)(valores[i] / maximo) * alturaUtil;
        float x = zona.x + i * anchoColumna + anchoColumna * 0.2f;
        DrawRectangle((int)x, (int)(base - alto), (int)(anchoColumna * 0.6f), (int)alto, color);
        escribir(formatoNumero(valores[i], 1), x, base - alto - 20, 16, DARKGRAY);
        string etiqueta = etiquetas[i];
        if (etiqueta.size() > 12) etiqueta = etiqueta.substr(0, 12);   // que no se encimen
        escribir(etiqueta, x, base + 6, 16, DARKGRAY);
    }
}
