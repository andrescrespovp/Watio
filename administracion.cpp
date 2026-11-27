// Watio - administracion.cpp
// CRUD de zonas y areas (mismo patron: registrar, listar, modificar,
// eliminar) y creacion de usuarios Finanzas.
#include "administracion.h"
#include "archivos.h"
#include "seguridad.h"

// =====================================================================
//                               ZONAS
// =====================================================================

// Posicion de la zona en listaZonas SOLO si pertenece a idInst; si no, -1.
// Asi una institucion nunca puede tocar zonas de otra.
static int buscarIndiceZona(int id, int idInst)
{
    for (int i = 0; i < (int)listaZonas.size(); i++)
        if (listaZonas[i].id == id && listaZonas[i].idInstitucion == idInst) return i;
    return -1;
}

// true si en la institucion ya hay OTRA zona con ese nombre.
static bool nombreZonaRepetido(int idInst, const string &nombre, int idIgnorar)
{
    string buscado = aMayusculas(recortarEspacios(nombre));
    for (int i = 0; i < (int)listaZonas.size(); i++) {
        if (listaZonas[i].idInstitucion == idInst && listaZonas[i].id != idIgnorar &&
            aMayusculas(listaZonas[i].nombre) == buscado) return true;
    }
    return false;
}

bool registrarZona(int idInst, const string &nombre, string &mensajeError)
{
    if (!nombreValido(nombre, mensajeError)) return false;
    if (nombreZonaRepetido(idInst, nombre, 0)) {
        mensajeError = "Ya existe una zona con ese nombre";
        return false;
    }
    Zona nueva;
    nueva.id = siguienteId(listaZonas);
    nueva.idInstitucion = idInst;
    nueva.nombre = recortarEspacios(nombre);
    listaZonas.push_back(nueva);
    guardarZonas();
    return true;
}

// Devuelve solo las zonas de la institucion indicada.
vector<Zona> listarZonas(int idInst)
{
    vector<Zona> resultado;
    for (int i = 0; i < (int)listaZonas.size(); i++)
        if (listaZonas[i].idInstitucion == idInst) resultado.push_back(listaZonas[i]);
    return resultado;
}

bool modificarZona(int id, int idInst, const string &nombre, string &mensajeError)
{
    int indice = buscarIndiceZona(id, idInst);
    if (indice == -1) {
        mensajeError = "La zona no existe";
        return false;
    }
    if (!nombreValido(nombre, mensajeError)) return false;
    if (nombreZonaRepetido(idInst, nombre, id)) {
        mensajeError = "Ya existe una zona con ese nombre";
        return false;
    }
    listaZonas[indice].nombre = recortarEspacios(nombre);
    guardarZonas();
    return true;
}

// Elimina la zona solo si NO tiene areas (si no, las areas quedarian
// apuntando a una zona que no existe).
bool eliminarZona(int id, int idInst, string &mensajeError)
{
    int indice = buscarIndiceZona(id, idInst);
    if (indice == -1) {
        mensajeError = "La zona no existe";
        return false;
    }
    for (int i = 0; i < (int)listaAreas.size(); i++) {
        if (listaAreas[i].idZona == id) {
            mensajeError = "No se puede eliminar: la zona tiene areas";
            return false;
        }
    }
    // erase borra el elemento que esta en la posicion "indice"
    listaZonas.erase(listaZonas.begin() + indice);
    guardarZonas();
    return true;
}

// Nombre de una zona de la institucion, o "(sin zona)" si no existe.
string nombreZona(int idZona, int idInst)
{
    int indice = buscarIndiceZona(idZona, idInst);
    if (indice == -1) return "(sin zona)";
    return listaZonas[indice].nombre;
}

// =====================================================================
//                               AREAS
// =====================================================================

static int buscarIndiceArea(int id, int idInst)
{
    for (int i = 0; i < (int)listaAreas.size(); i++)
        if (listaAreas[i].id == id && listaAreas[i].idInstitucion == idInst) return i;
    return -1;
}

// Revisa todos los datos de un area (se usa al registrar y al modificar).
// idIgnorar = id del area que se modifica (0 al registrar).
static bool datosAreaValidos(int idInst, int idZona, const string &nombre,
                             double potenciaW, double horasDia, int diasMes,
                             int idIgnorar, string &mensajeError)
{
    if (buscarIndiceZona(idZona, idInst) == -1) {
        mensajeError = "Seleccione una zona valida";
        return false;
    }
    if (!nombreValido(nombre, mensajeError)) return false;
    string buscado = aMayusculas(recortarEspacios(nombre));
    for (int i = 0; i < (int)listaAreas.size(); i++) {
        if (listaAreas[i].idInstitucion == idInst && listaAreas[i].id != idIgnorar &&
            aMayusculas(listaAreas[i].nombre) == buscado) {
            mensajeError = "Ya existe un area con ese nombre";
            return false;
        }
    }
    if (potenciaW <= 0) {
        mensajeError = "La potencia debe ser mayor que 0 W";
        return false;
    }
    if (horasDia <= 0 || horasDia > 24) {
        mensajeError = "Las horas por dia deben estar entre 0 y 24";
        return false;
    }
    if (diasMes < 1 || diasMes > 31) {
        mensajeError = "Los dias por mes deben estar entre 1 y 31";
        return false;
    }
    return true;
}

bool registrarArea(int idInst, int idZona, const string &nombre, double potenciaW,
                   double horasDia, int diasMes, string &mensajeError)
{
    if (!datosAreaValidos(idInst, idZona, nombre, potenciaW, horasDia, diasMes, 0,
                          mensajeError)) return false;
    Area nueva;
    nueva.id = siguienteId(listaAreas);
    nueva.idInstitucion = idInst;
    nueva.idZona = idZona;
    nueva.nombre = recortarEspacios(nombre);
    nueva.potenciaW = potenciaW;
    nueva.horasDia = horasDia;
    nueva.diasMes = diasMes;
    listaAreas.push_back(nueva);
    guardarAreas();
    return true;
}

vector<Area> listarAreas(int idInst)
{
    vector<Area> resultado;
    for (int i = 0; i < (int)listaAreas.size(); i++)
        if (listaAreas[i].idInstitucion == idInst) resultado.push_back(listaAreas[i]);
    return resultado;
}

bool modificarArea(int id, int idInst, int idZona, const string &nombre,
                   double potenciaW, double horasDia, int diasMes,
                   string &mensajeError)
{
    int indice = buscarIndiceArea(id, idInst);
    if (indice == -1) {
        mensajeError = "El area no existe";
        return false;
    }
    if (!datosAreaValidos(idInst, idZona, nombre, potenciaW, horasDia, diasMes, id,
                          mensajeError)) return false;
    listaAreas[indice].idZona = idZona;
    listaAreas[indice].nombre = recortarEspacios(nombre);
    listaAreas[indice].potenciaW = potenciaW;
    listaAreas[indice].horasDia = horasDia;
    listaAreas[indice].diasMes = diasMes;
    guardarAreas();
    return true;
}

bool eliminarArea(int id, int idInst, string &mensajeError)
{
    int indice = buscarIndiceArea(id, idInst);
    if (indice == -1) {
        mensajeError = "El area no existe";
        return false;
    }
    listaAreas.erase(listaAreas.begin() + indice);
    guardarAreas();
    return true;
}

// =====================================================================
//                          USUARIOS FINANZAS
// =====================================================================

bool crearUsuarioFinanzas(int idInst, const string &usuario, const string &clave,
                          string &mensajeError)
{
    return crearUsuario(idInst, usuario, clave, ROL_FINANZAS, mensajeError);
}
