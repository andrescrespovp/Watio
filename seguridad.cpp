// Watio - seguridad.cpp
// Autenticacion: hash djb2, login con comprobacion de licencia y sesion.
#include "seguridad.h"
#include "archivos.h"

// Variables de sesion: guardan QUIEN esta usando el programa.
int usuarioActual = -1;
string rolActual = "";
int idInstitucionActual = 0;

// Hash djb2 escrito a mano.
//   hash = 5381
//   por cada caracter c: hash = hash * 33 + c
// Convierte la contrasena en un numero grande; en el archivo se guarda
// ese numero, nunca la contrasena. Si el numero pasa el maximo de
// unsigned long long simplemente "da la vuelta" (no es error).
// AVISO: es un hash DIDACTICO. NO es seguro para un sistema real.
unsigned long long calcularHash(const string &clave)
{
    unsigned long long hash = 5381;
    for (int i = 0; i < (int)clave.size(); i++) {
        // (unsigned char) evita valores negativos con letras como la enie
        hash = hash * 33 + (unsigned char)clave[i];
    }
    return hash;
}

// Una institucion puede entrar si su licencia esta activa, tiene fecha
// de vigencia y esa fecha es hoy o posterior. Las fechas "AAAA-MM-DD" se
// pueden comparar como texto: "2026-12-01" > "2026-11-30".
bool licenciaPermiteEntrar(const Institucion &inst)
{
    if (!inst.activa) return false;
    if (inst.vigenciaHasta == "") return false;
    return inst.vigenciaHasta >= fechaHoy();
}

// Valida usuario y contrasena.
// Devuelve la posicion del usuario en listaUsuarios, o -1 si falla
// (y explica el motivo en mensajeError).
int iniciarSesion(const string &usuario, const string &clave, string &mensajeError)
{
    int indice = buscarIndiceUsuario(usuario);
    if (indice == -1 || listaUsuarios[indice].hash != calcularHash(clave)) {
        mensajeError = "Usuario o contrasena incorrectos";
        return -1;
    }

    // Soporte no pertenece a ninguna institucion: no se revisa licencia.
    if (listaUsuarios[indice].rol != ROL_SOPORTE) {
        int indiceInst = buscarIndiceInstitucion(listaUsuarios[indice].idInstitucion);
        if (indiceInst == -1 || !licenciaPermiteEntrar(listaInstituciones[indiceInst])) {
            mensajeError = "Licencia vencida o inactiva";
            return -1;
        }
    }
    return indice;
}

// Guarda en las variables de sesion los datos del usuario que entro.
void abrirSesion(int indiceUsuario)
{
    usuarioActual = indiceUsuario;
    rolActual = listaUsuarios[indiceUsuario].rol;
    idInstitucionActual = listaUsuarios[indiceUsuario].idInstitucion;
}

// Limpia la sesion: ya no hay nadie conectado.
void cerrarSesion()
{
    usuarioActual = -1;
    rolActual = "";
    idInstitucionActual = 0;
}

// Crea un usuario nuevo. Reglas: institucion existente, nombre de usuario
// valido y unico en todo el sistema, contrasena de al menos 4 caracteres.
bool crearUsuario(int idInstitucion, const string &usuario, const string &clave,
                  const string &rol, string &mensajeError)
{
    if (buscarIndiceInstitucion(idInstitucion) == -1) {
        mensajeError = "La institucion no existe";
        return false;
    }
    if (!nombreValido(usuario, mensajeError)) return false;
    string nombreLimpio = recortarEspacios(usuario);
    if (nombreLimpio.find(' ') != string::npos) {
        mensajeError = "El usuario no puede tener espacios";
        return false;
    }
    if (buscarIndiceUsuario(nombreLimpio) != -1) {
        mensajeError = "Ese nombre de usuario ya existe";
        return false;
    }
    if (clave.size() < 4) {
        mensajeError = "La contrasena debe tener al menos 4 caracteres";
        return false;
    }

    Usuario nuevo;
    nuevo.usuario = nombreLimpio;
    nuevo.hash = calcularHash(clave);
    nuevo.rol = rol;
    nuevo.idInstitucion = idInstitucion;
    listaUsuarios.push_back(nuevo);
    guardarUsuarios();
    return true;
}
