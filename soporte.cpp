// Watio - soporte.cpp
// Instituciones clientes, licencias y usuarios Administracion.
#include "soporte.h"
#include "archivos.h"
#include "seguridad.h"

// Revisa los datos de una institucion. idQueSeModifica = 0 al registrar;
// al modificar es el id de la institucion (para no chocar consigo misma
// al revisar si el nombre se repite).
static bool datosInstitucionValidos(int idQueSeModifica, const string &nombre,
                                    const string &contacto, const string &telefono,
                                    string &mensajeError)
{
    if (!nombreValido(nombre, mensajeError)) return false;
    if (!nombreValido(contacto, mensajeError)) {
        mensajeError = "Contacto: " + mensajeError;
        return false;
    }
    if (!nombreValido(telefono, mensajeError)) {
        mensajeError = "Telefono: " + mensajeError;
        return false;
    }
    // El nombre debe ser unico (sin distinguir mayusculas)
    string buscado = aMayusculas(recortarEspacios(nombre));
    for (int i = 0; i < (int)listaInstituciones.size(); i++) {
        if (listaInstituciones[i].id != idQueSeModifica &&
            aMayusculas(listaInstituciones[i].nombre) == buscado) {
            mensajeError = "Ya existe una institucion con ese nombre";
            return false;
        }
    }
    return true;
}

// Da de alta una institucion. Nace SIN licencia y con activa = false.
bool registrarInstitucion(const string &nombre, const string &contacto,
                          const string &telefono, string &mensajeError)
{
    if (!datosInstitucionValidos(0, nombre, contacto, telefono, mensajeError))
        return false;

    Institucion nueva;
    nueva.id = siguienteId(listaInstituciones);
    nueva.nombre = recortarEspacios(nombre);
    nueva.contacto = recortarEspacios(contacto);
    nueva.telefono = recortarEspacios(telefono);
    nueva.tipoLicencia = "";
    nueva.vigenciaHasta = "";
    nueva.activa = false;
    listaInstituciones.push_back(nueva);
    guardarInstituciones();
    return true;
}

// Devuelve una copia de todas las instituciones.
vector<Institucion> listarInstituciones()
{
    return listaInstituciones;
}

// Devuelve las instituciones cuyo nombre CONTIENE el texto buscado
// (sin distinguir mayusculas). Texto vacio = todas.
vector<Institucion> buscarInstitucionPorNombre(const string &texto)
{
    vector<Institucion> resultado;
    string buscado = aMayusculas(recortarEspacios(texto));
    for (int i = 0; i < (int)listaInstituciones.size(); i++) {
        if (aMayusculas(listaInstituciones[i].nombre).find(buscado) != string::npos)
            resultado.push_back(listaInstituciones[i]);
    }
    return resultado;
}

// Cambia nombre, contacto y telefono de una institucion existente.
bool modificarInstitucion(int id, const string &nombre, const string &contacto,
                          const string &telefono, string &mensajeError)
{
    int indice = buscarIndiceInstitucion(id);
    if (indice == -1) {
        mensajeError = "La institucion no existe";
        return false;
    }
    if (!datosInstitucionValidos(id, nombre, contacto, telefono, mensajeError))
        return false;

    listaInstituciones[indice].nombre = recortarEspacios(nombre);
    listaInstituciones[indice].contacto = recortarEspacios(contacto);
    listaInstituciones[indice].telefono = recortarEspacios(telefono);
    guardarInstituciones();
    return true;
}

// Asigna (o renueva) la licencia: tipo y fecha de vigencia.
// La fecha debe ser real y posterior a hoy. Al asignar, queda activa.
bool asignarLicencia(int id, const string &tipo, const string &vigenciaHasta,
                     string &mensajeError)
{
    int indice = buscarIndiceInstitucion(id);
    if (indice == -1) {
        mensajeError = "La institucion no existe";
        return false;
    }
    if (!nombreValido(tipo, mensajeError)) {
        mensajeError = "Tipo de licencia: " + mensajeError;
        return false;
    }
    string fecha = recortarEspacios(vigenciaHasta);
    if (!fechaValida(fecha)) {
        mensajeError = "Fecha invalida. Use el formato AAAA-MM-DD";
        return false;
    }
    if (fecha <= fechaHoy()) {
        mensajeError = "La vigencia debe ser posterior a hoy";
        return false;
    }

    listaInstituciones[indice].tipoLicencia = aMayusculas(recortarEspacios(tipo));
    listaInstituciones[indice].vigenciaHasta = fecha;
    listaInstituciones[indice].activa = true;
    guardarInstituciones();
    return true;
}

// Activa o desactiva la licencia (solo cambia el campo activa).
bool cambiarEstadoLicencia(int id, bool activa, string &mensajeError)
{
    int indice = buscarIndiceInstitucion(id);
    if (indice == -1) {
        mensajeError = "La institucion no existe";
        return false;
    }
    // TODO: regla agregada (no estaba en la especificacion): no se puede
    // activar una institucion que nunca tuvo licencia. Confirmar con el equipo.
    if (activa && listaInstituciones[indice].vigenciaHasta == "") {
        mensajeError = "Primero asigne una licencia a la institucion";
        return false;
    }
    listaInstituciones[indice].activa = activa;
    guardarInstituciones();
    return true;
}

// Texto con el estado de la licencia, en este orden de prioridad:
// SIN LICENCIA, INACTIVA, VENCIDA, POR VENCER (30 dias o menos), ACTIVA.
string estadoLicencia(const Institucion &inst)
{
    if (inst.vigenciaHasta == "") return "SIN LICENCIA";
    if (!inst.activa) return "INACTIVA";
    if (inst.vigenciaHasta < fechaHoy()) return "VENCIDA";
    if (inst.vigenciaHasta <= fechaDentroDeDias(30)) return "POR VENCER";
    return "ACTIVA";
}

// Crea el usuario Administracion de una institucion.
bool crearUsuarioAdmin(int idInstitucion, const string &usuario,
                       const string &clave, string &mensajeError)
{
    return crearUsuario(idInstitucion, usuario, clave, ROL_ADMIN, mensajeError);
}

// Pone una contrasena temporal nueva a un usuario ADMIN.
// Soporte no ve ningun dato interno de la institucion para hacerlo.
bool restablecerClaveAdmin(const string &usuario, const string &claveNueva,
                           string &mensajeError)
{
    int indice = buscarIndiceUsuario(usuario);
    if (indice == -1 || listaUsuarios[indice].rol != ROL_ADMIN) {
        mensajeError = "No existe un usuario Administracion con ese nombre";
        return false;
    }
    if (claveNueva.size() < 4) {
        mensajeError = "La contrasena debe tener al menos 4 caracteres";
        return false;
    }
    listaUsuarios[indice].hash = calcularHash(claveNueva);
    guardarUsuarios();
    return true;
}
