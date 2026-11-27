// Watio - archivos.cpp
// Lectura y escritura de los archivos de texto (un registro por linea,
// campos separados por ';') y utilidades comunes.
#include "archivos.h"
#include "seguridad.h"   // para calcularHash (usuario soporte por defecto)
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cctype>

// Aqui se CREAN las listas globales declaradas con extern en tipos.h
vector<Usuario> listaUsuarios;
vector<Institucion> listaInstituciones;
vector<Zona> listaZonas;
vector<Area> listaAreas;
vector<Factura> listaFacturas;

// =====================================================================
//                         UTILIDADES DE TEXTO
// =====================================================================

// Devuelve una copia del texto en mayusculas (para comparar sin
// distinguir mayusculas: "Aula" y "AULA" se consideran iguales).
string aMayusculas(const string &texto)
{
    string resultado = texto;
    for (int i = 0; i < (int)resultado.size(); i++)
        resultado[i] = toupper((unsigned char)resultado[i]);
    return resultado;
}

// Quita los espacios del inicio y del final: "  Aula 1 " -> "Aula 1"
string recortarEspacios(const string &texto)
{
    int inicio = 0;
    int fin = (int)texto.size() - 1;
    while (inicio <= fin && isspace((unsigned char)texto[inicio])) inicio++;
    while (fin >= inicio && isspace((unsigned char)texto[fin])) fin--;
    return texto.substr(inicio, fin - inicio + 1);
}

// Parte una linea del archivo en campos usando ';' como separador.
// "1;Aula;20" -> {"1", "Aula", "20"}
vector<string> separarCampos(const string &linea)
{
    vector<string> campos;
    stringstream ss(linea);
    string campo;
    while (getline(ss, campo, ';'))
        campos.push_back(campo);
    return campos;
}

// Un nombre es valido si no esta vacio (ni solo espacios) y no tiene ';'
// (el ';' romperia el formato del archivo).
bool nombreValido(const string &texto, string &mensajeError)
{
    if (recortarEspacios(texto) == "") {
        mensajeError = "El campo no puede estar vacio";
        return false;
    }
    if (texto.find(';') != string::npos) {
        mensajeError = "No se permite el caracter ; en los textos";
        return false;
    }
    return true;
}

// =====================================================================
//                         UTILIDADES DE NUMEROS
// =====================================================================
// Usamos stringstream en lugar de stoi/stod porque stoi/stod lanzan una
// excepcion (y cierran el programa) si el texto no es un numero.

// Convierte "25" en 25. Devuelve false si el texto no es un entero ("2a", "").
bool textoAEntero(const string &texto, int &valor)
{
    stringstream ss(recortarEspacios(texto));
    int numero;
    char sobrante;
    if (!(ss >> numero)) return false;   // no empieza con un numero
    if (ss >> sobrante) return false;    // quedo basura despues: "12abc"
    valor = numero;
    return true;
}

// Igual que textoAEntero pero para numeros con decimales ("7.5").
bool textoADouble(const string &texto, double &valor)
{
    stringstream ss(recortarEspacios(texto));
    double numero;
    char sobrante;
    if (!(ss >> numero)) return false;
    if (ss >> sobrante) return false;
    valor = numero;
    return true;
}

// Version para el hash (numero entero muy grande, sin signo).
static bool textoAHash(const string &texto, unsigned long long &valor)
{
    stringstream ss(recortarEspacios(texto));
    unsigned long long numero;
    char sobrante;
    if (!(ss >> numero)) return false;
    if (ss >> sobrante) return false;
    valor = numero;
    return true;
}

// Convierte un numero en texto con cierta cantidad de decimales.
// formatoNumero(3.14159, 2) -> "3.14"
string formatoNumero(double valor, int decimales)
{
    stringstream ss;
    ss << fixed << setprecision(decimales) << valor;
    return ss.str();
}

// =====================================================================
//                              FECHAS
// =====================================================================

// Devuelve true si el caracter es un digito del 0 al 9.
static bool esDigito(char c)
{
    return c >= '0' && c <= '9';
}

// Cantidad de dias de un mes, considerando anio bisiesto en febrero.
static int diasDelMes(int mes, int anio)
{
    if (mes == 2) {
        bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
        if (bisiesto) return 29;
        return 28;
    }
    if (mes == 4 || mes == 6 || mes == 9 || mes == 11) return 30;
    return 31;
}

// Valida el formato "AAAA-MM" con mes entre 01 y 12. Ej: "2026-11"
bool periodoValido(const string &periodo)
{
    if (periodo.size() != 7 || periodo[4] != '-') return false;
    for (int i = 0; i < 7; i++)
        if (i != 4 && !esDigito(periodo[i])) return false;

    int mes = stoi(periodo.substr(5, 2));   // seguro: ya sabemos que son digitos
    return mes >= 1 && mes <= 12;
}

// Valida "AAAA-MM-DD" con dias reales del mes (incluye bisiestos).
bool fechaValida(const string &fecha)
{
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && !esDigito(fecha[i])) return false;

    int anio = stoi(fecha.substr(0, 4));
    int mes = stoi(fecha.substr(5, 2));
    int dia = stoi(fecha.substr(8, 2));
    if (anio < 1900 || mes < 1 || mes > 12) return false;
    return dia >= 1 && dia <= diasDelMes(mes, anio);
}

// Fecha de hoy en formato "AAAA-MM-DD" (se obtiene del reloj de la PC).
string fechaHoy()
{
    return fechaDentroDeDias(0);
}

// Fecha de hoy + cierta cantidad de dias, en formato "AAAA-MM-DD".
// mktime "normaliza" la fecha: 31 de enero + 1 dia = 1 de febrero.
string fechaDentroDeDias(int dias)
{
    time_t ahora = time(0);
    tm fecha = *localtime(&ahora);
    fecha.tm_mday += dias;
    mktime(&fecha);
    char texto[11];
    strftime(texto, sizeof(texto), "%Y-%m-%d", &fecha);
    return string(texto);
}

// =====================================================================
//                                IDS
// =====================================================================
// Patron: recorrer la lista buscando el id mayor y sumarle 1.

int siguienteId(const vector<Institucion> &lista)
{
    int mayor = 0;
    for (int i = 0; i < (int)lista.size(); i++)
        if (lista[i].id > mayor) mayor = lista[i].id;
    return mayor + 1;
}

int siguienteId(const vector<Zona> &lista)
{
    int mayor = 0;
    for (int i = 0; i < (int)lista.size(); i++)
        if (lista[i].id > mayor) mayor = lista[i].id;
    return mayor + 1;
}

int siguienteId(const vector<Area> &lista)
{
    int mayor = 0;
    for (int i = 0; i < (int)lista.size(); i++)
        if (lista[i].id > mayor) mayor = lista[i].id;
    return mayor + 1;
}

int siguienteId(const vector<Factura> &lista)
{
    int mayor = 0;
    for (int i = 0; i < (int)lista.size(); i++)
        if (lista[i].id > mayor) mayor = lista[i].id;
    return mayor + 1;
}

// =====================================================================
//                         BUSQUEDAS COMUNES
// =====================================================================

// Posicion de la institucion con ese id, o -1 si no existe.
int buscarIndiceInstitucion(int id)
{
    for (int i = 0; i < (int)listaInstituciones.size(); i++)
        if (listaInstituciones[i].id == id) return i;
    return -1;
}

// Posicion del usuario (sin distinguir mayusculas), o -1 si no existe.
int buscarIndiceUsuario(const string &usuario)
{
    string buscado = aMayusculas(recortarEspacios(usuario));
    for (int i = 0; i < (int)listaUsuarios.size(); i++)
        if (aMayusculas(listaUsuarios[i].usuario) == buscado) return i;
    return -1;
}

// =====================================================================
//                         CARGAR ARCHIVOS
// =====================================================================
// Patron de lectura para todos los archivos:
//   1. abrir con ifstream (si no existe, la lista queda vacia: no es error)
//   2. leer linea por linea con getline
//   3. separar campos con ';' y convertirlos
//   4. si la linea esta vacia o mal formada, se ignora (continue)

static void cargarUsuarios()
{
    listaUsuarios.clear();
    ifstream archivo("usuarios.txt");
    string linea;
    while (getline(archivo, linea)) {
        vector<string> c = separarCampos(linea);
        if (c.size() != 4) continue;
        Usuario u;
        u.usuario = c[0];
        u.rol = c[2];
        if (!textoAHash(c[1], u.hash) || !textoAEntero(c[3], u.idInstitucion)) continue;
        listaUsuarios.push_back(u);
    }
}

static void cargarInstituciones()
{
    listaInstituciones.clear();
    ifstream archivo("instituciones.txt");
    string linea;
    while (getline(archivo, linea)) {
        vector<string> c = separarCampos(linea);
        // si vigenciaHasta esta vacia, getline puede devolver 7 campos igual
        if (c.size() != 7) continue;
        Institucion inst;
        if (!textoAEntero(c[0], inst.id)) continue;
        inst.nombre = c[1];
        inst.contacto = c[2];
        inst.telefono = c[3];
        inst.tipoLicencia = c[4];
        inst.vigenciaHasta = c[5];
        inst.activa = (c[6] == "1");
        listaInstituciones.push_back(inst);
    }
}

static void cargarZonas()
{
    listaZonas.clear();
    ifstream archivo("zonas.txt");
    string linea;
    while (getline(archivo, linea)) {
        vector<string> c = separarCampos(linea);
        if (c.size() != 3) continue;
        Zona z;
        if (!textoAEntero(c[0], z.id) || !textoAEntero(c[1], z.idInstitucion)) continue;
        z.nombre = c[2];
        listaZonas.push_back(z);
    }
}

static void cargarAreas()
{
    listaAreas.clear();
    ifstream archivo("areas.txt");
    string linea;
    while (getline(archivo, linea)) {
        vector<string> c = separarCampos(linea);
        if (c.size() != 7) continue;
        Area a;
        a.nombre = c[3];
        if (!textoAEntero(c[0], a.id) || !textoAEntero(c[1], a.idInstitucion) ||
            !textoAEntero(c[2], a.idZona) || !textoADouble(c[4], a.potenciaW) ||
            !textoADouble(c[5], a.horasDia) || !textoAEntero(c[6], a.diasMes)) continue;
        listaAreas.push_back(a);
    }
}

static void cargarFacturas()
{
    listaFacturas.clear();
    ifstream archivo("facturas.txt");
    string linea;
    while (getline(archivo, linea)) {
        vector<string> c = separarCampos(linea);
        if (c.size() != 5) continue;
        Factura f;
        f.periodo = c[2];
        if (!textoAEntero(c[0], f.id) || !textoAEntero(c[1], f.idInstitucion) ||
            !textoADouble(c[3], f.kwh) || !textoADouble(c[4], f.importeBs)) continue;
        listaFacturas.push_back(f);
    }
}

// Carga todos los archivos. Si no hay usuarios, crea el usuario Soporte
// por defecto: usuario "soporte", contrasena "soporte123".
void cargarTodo()
{
    cargarUsuarios();
    cargarInstituciones();
    cargarZonas();
    cargarAreas();
    cargarFacturas();

    if (listaUsuarios.empty()) {
        Usuario soporte;
        soporte.usuario = "soporte";
        soporte.hash = calcularHash("soporte123");
        soporte.rol = ROL_SOPORTE;
        soporte.idInstitucion = 0;
        listaUsuarios.push_back(soporte);
        guardarUsuarios();
    }
}

// =====================================================================
//                         GUARDAR ARCHIVOS
// =====================================================================
// Se reescribe el archivo completo despues de cada cambio.
// precision(10) evita que un numero como 12345.678 se guarde recortado.

void guardarUsuarios()
{
    ofstream archivo("usuarios.txt");
    for (int i = 0; i < (int)listaUsuarios.size(); i++) {
        Usuario u = listaUsuarios[i];
        archivo << u.usuario << ";" << u.hash << ";" << u.rol << ";"
                << u.idInstitucion << "\n";
    }
}

void guardarInstituciones()
{
    ofstream archivo("instituciones.txt");
    for (int i = 0; i < (int)listaInstituciones.size(); i++) {
        Institucion inst = listaInstituciones[i];
        archivo << inst.id << ";" << inst.nombre << ";" << inst.contacto << ";"
                << inst.telefono << ";" << inst.tipoLicencia << ";"
                << inst.vigenciaHasta << ";" << (inst.activa ? 1 : 0) << "\n";
    }
}

void guardarZonas()
{
    ofstream archivo("zonas.txt");
    for (int i = 0; i < (int)listaZonas.size(); i++) {
        Zona z = listaZonas[i];
        archivo << z.id << ";" << z.idInstitucion << ";" << z.nombre << "\n";
    }
}

void guardarAreas()
{
    ofstream archivo("areas.txt");
    archivo.precision(10);
    for (int i = 0; i < (int)listaAreas.size(); i++) {
        Area a = listaAreas[i];
        archivo << a.id << ";" << a.idInstitucion << ";" << a.idZona << ";"
                << a.nombre << ";" << a.potenciaW << ";" << a.horasDia << ";"
                << a.diasMes << "\n";
    }
}

void guardarFacturas()
{
    ofstream archivo("facturas.txt");
    archivo.precision(10);
    for (int i = 0; i < (int)listaFacturas.size(); i++) {
        Factura f = listaFacturas[i];
        archivo << f.id << ";" << f.idInstitucion << ";" << f.periodo << ";"
                << f.kwh << ";" << f.importeBs << "\n";
    }
}
