// Watio - tipos.h
// Estructuras (struct) que usa todo el programa y las listas globales.
// Cualquier archivo .cpp que necesite los datos incluye este archivo.
#ifndef TIPOS_H
#define TIPOS_H

#include <string>
#include <vector>
using namespace std;

// Roles posibles de un usuario (se guardan como texto en usuarios.txt)
const string ROL_SOPORTE = "SOPORTE";
const string ROL_ADMIN = "ADMIN";
const string ROL_FINANZAS = "FINANZAS";

// ---------------- Entidades que se guardan en archivos ----------------

struct Usuario {
    string usuario;          // nombre de usuario, unico en todo el sistema
    unsigned long long hash; // hash djb2 de la contrasena (nunca la contrasena)
    string rol;              // "SOPORTE", "ADMIN" o "FINANZAS"
    int idInstitucion;       // 0 para SOPORTE (no pertenece a ninguna institucion)
};

struct Institucion {
    int id;                  // autoincremental, empieza en 1
    string nombre;
    string contacto;         // nombre de la persona de contacto
    string telefono;
    string tipoLicencia;     // texto libre, ej. "BASICA"
    string vigenciaHasta;    // "AAAA-MM-DD"; vacio si no tiene licencia
    bool activa;             // true = licencia activa
};

struct Zona {
    int id;
    int idInstitucion;
    string nombre;
};

struct Area {
    int id;
    int idInstitucion;
    int idZona;
    string nombre;
    double potenciaW;        // potencia total instalada en vatios (> 0)
    double horasDia;         // horas de uso por dia (mayor que 0 y hasta 24)
    int diasMes;             // dias de uso por mes (1 a 31)
};

struct Factura {
    int id;
    int idInstitucion;
    string periodo;          // "AAAA-MM"
    double kwh;              // kWh facturados (> 0)
    double importeBs;        // importe en bolivianos (> 0)
};

// ---------------- Resultados de Finanzas (no se guardan) ----------------

struct ResumenMes {
    string periodo;
    double gastoBs;          // importe de la factura del mes
    double kwhFacturados;
    double kwhEstimados;     // suma del consumo de todas las areas
    bool hayAreas;           // false si no hay areas (el estimado no es valido)
    bool hayMesAnterior;     // true si existe factura del mes anterior
    string periodoAnterior;
    double ahorroBs;         // importe mes anterior - importe de este mes
};

struct Comparacion {
    double kwhA, kwhB;
    double importeA, importeB;
    double diferenciaKwh;    // B - A
    double diferenciaBs;     // B - A
    double ahorroBs;         // importe A - importe B
};

struct Contraste {
    double kwhEstimados;
    double kwhFacturados;
    double diferenciaKwh;    // estimado - facturado
    double porcentaje;       // diferencia respecto al facturado, en %
};

struct Simulacion {
    string nombreArea;
    double kwhAhorrados;     // por mes
    double bsAhorrados;      // por mes
    double tarifa;           // Bs por kWh usada en el calculo
    string periodoTarifa;    // factura de la que salio la tarifa
};

// ---------------- Listas globales (viven en memoria) ----------------
// "extern" significa: estas variables EXISTEN, pero se crean en archivos.cpp.
// Asi todos los .cpp comparten las mismas listas.
extern vector<Usuario> listaUsuarios;
extern vector<Institucion> listaInstituciones;
extern vector<Zona> listaZonas;
extern vector<Area> listaAreas;
extern vector<Factura> listaFacturas;

#endif
