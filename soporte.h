// Watio - soporte.h
// Logica del rol Soporte y gestion tecnica (equipo de Watio).
// Soporte NUNCA lee zonas, areas ni facturas.
#ifndef SOPORTE_H
#define SOPORTE_H

#include "tipos.h"

bool registrarInstitucion(const string &nombre, const string &contacto,
                          const string &telefono, string &mensajeError);
vector<Institucion> listarInstituciones();
vector<Institucion> buscarInstitucionPorNombre(const string &texto);
bool modificarInstitucion(int id, const string &nombre, const string &contacto,
                          const string &telefono, string &mensajeError);
bool asignarLicencia(int id, const string &tipo, const string &vigenciaHasta,
                     string &mensajeError);
bool cambiarEstadoLicencia(int id, bool activa, string &mensajeError);
string estadoLicencia(const Institucion &inst);
bool crearUsuarioAdmin(int idInstitucion, const string &usuario,
                       const string &clave, string &mensajeError);
bool restablecerClaveAdmin(const string &usuario, const string &claveNueva,
                           string &mensajeError);

#endif
