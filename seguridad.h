// Watio - seguridad.h
// Hash de contrasenas, inicio de sesion, sesion actual y creacion de usuarios.
#ifndef SEGURIDAD_H
#define SEGURIDAD_H

#include "tipos.h"

// ---- Variables de la sesion actual (se crean en seguridad.cpp) ----
extern int usuarioActual;          // posicion en listaUsuarios, -1 = nadie
extern string rolActual;           // "" si no hay sesion
extern int idInstitucionActual;    // 0 para SOPORTE o sin sesion

unsigned long long calcularHash(const string &clave);
bool licenciaPermiteEntrar(const Institucion &inst);
int iniciarSesion(const string &usuario, const string &clave, string &mensajeError);
void abrirSesion(int indiceUsuario);
void cerrarSesion();

// Crea un usuario con el rol indicado. La usan Soporte (rol ADMIN)
// y Administracion (rol FINANZAS).
bool crearUsuario(int idInstitucion, const string &usuario, const string &clave,
                  const string &rol, string &mensajeError);

#endif
