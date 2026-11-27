// Watio - administracion.h
// Logica del rol Administracion: zonas, areas y usuarios Finanzas.
// TODAS las funciones reciben idInst (la institucion del usuario que
// inicio sesion) y solo tocan registros de esa institucion.
#ifndef ADMINISTRACION_H
#define ADMINISTRACION_H

#include "tipos.h"

// ---- Zonas ----
bool registrarZona(int idInst, const string &nombre, string &mensajeError);
vector<Zona> listarZonas(int idInst);
bool modificarZona(int id, int idInst, const string &nombre, string &mensajeError);
bool eliminarZona(int id, int idInst, string &mensajeError);
string nombreZona(int idZona, int idInst);

// ---- Areas ----
bool registrarArea(int idInst, int idZona, const string &nombre, double potenciaW,
                   double horasDia, int diasMes, string &mensajeError);
vector<Area> listarAreas(int idInst);
bool modificarArea(int id, int idInst, int idZona, const string &nombre,
                   double potenciaW, double horasDia, int diasMes,
                   string &mensajeError);
bool eliminarArea(int id, int idInst, string &mensajeError);

// ---- Usuarios ----
bool crearUsuarioFinanzas(int idInst, const string &usuario, const string &clave,
                          string &mensajeError);

#endif
