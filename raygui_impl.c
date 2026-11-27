// Watio - raygui_impl.c
// raygui es una libreria de "un solo archivo" (raygui.h). Su codigo se
// compila UNA sola vez en todo el proyecto, aqui.
// Es un archivo .c (lenguaje C) y no .cpp porque raygui usa sintaxis
// de C, como (Rectangle){ 0, 0, 10, 10 }, que Visual Studio no acepta
// en C++. El resto del proyecto solo incluye raygui.h para usar sus
// funciones.

// Amplian el limite de texto de las listas (GuiListView)
#define RAYGUI_TEXTSPLIT_MAX_ITEMS 512
#define RAYGUI_TEXTSPLIT_MAX_TEXT_SIZE 16384

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
