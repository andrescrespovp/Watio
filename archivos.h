// Watio - archivos.h
// Cargar y guardar los archivos de texto, calcular ids y utilidades
// de texto, numeros y fechas que usan todos los modulos.
#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "tipos.h"

// ---- Archivos ----
void cargarTodo();
void guardarUsuarios();
void guardarInstituciones();
void guardarZonas();
void guardarAreas();
void guardarFacturas();

// ---- Ids: (mayor id existente) + 1, o 1 si la lista esta vacia ----
int siguienteId(const vector<Institucion> &lista);
int siguienteId(const vector<Zona> &lista);
int siguienteId(const vector<Area> &lista);
int siguienteId(const vector<Factura> &lista);

// ---- Busquedas comunes (devuelven la posicion en el vector o -1) ----
int buscarIndiceInstitucion(int id);
int buscarIndiceUsuario(const string &usuario);

// ---- Texto ----
string aMayusculas(const string &texto);
string recortarEspacios(const string &texto);
vector<string> separarCampos(const string &linea);
bool nombreValido(const string &texto, string &mensajeError);

// ---- Numeros (convierten sin lanzar errores; devuelven false si no es numero) ----
bool textoAEntero(const string &texto, int &valor);
bool textoADouble(const string &texto, double &valor);
string formatoNumero(double valor, int decimales);

// ---- Fechas ----
bool periodoValido(const string &periodo);
bool fechaValida(const string &fecha);
string fechaHoy();
string fechaDentroDeDias(int dias);

#endif
