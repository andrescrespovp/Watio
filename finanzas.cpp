// Watio - finanzas.cpp
// Facturas, resumen mensual, comparacion de meses, estimado vs facturado
// y simulador de ahorro.
#include "finanzas.h"
#include "archivos.h"
#include "calculos.h"

// =====================================================================
//                              FACTURAS
// =====================================================================

// Posicion de la factura de ese periodo en la institucion, o -1.
static int buscarIndiceFacturaPorPeriodo(int idInst, const string &periodo)
{
    for (int i = 0; i < (int)listaFacturas.size(); i++) {
        if (listaFacturas[i].idInstitucion == idInst && listaFacturas[i].periodo == periodo)
            return i;
    }
    return -1;
}

// Revisa los datos de una factura. idIgnorar = id de la factura que se
// modifica (0 al registrar), para que no choque consigo misma.
static bool datosFacturaValidos(int idInst, const string &periodo, double kwh,
                                double importeBs, int idIgnorar, string &mensajeError)
{
    if (!periodoValido(periodo)) {
        mensajeError = "Periodo invalido. Use el formato AAAA-MM";
        return false;
    }
    int indice = buscarIndiceFacturaPorPeriodo(idInst, periodo);
    if (indice != -1 && listaFacturas[indice].id != idIgnorar) {
        mensajeError = "Ya existe una factura para ese periodo";
        return false;
    }
    if (kwh <= 0) {
        mensajeError = "Los kWh facturados deben ser mayores que 0";
        return false;
    }
    if (importeBs <= 0) {
        mensajeError = "El importe debe ser mayor que 0 Bs";
        return false;
    }
    return true;
}

bool registrarFactura(int idInst, const string &periodo, double kwh,
                      double importeBs, string &mensajeError)
{
    string periodoLimpio = recortarEspacios(periodo);
    if (!datosFacturaValidos(idInst, periodoLimpio, kwh, importeBs, 0, mensajeError))
        return false;
    Factura nueva;
    nueva.id = siguienteId(listaFacturas);
    nueva.idInstitucion = idInst;
    nueva.periodo = periodoLimpio;
    nueva.kwh = kwh;
    nueva.importeBs = importeBs;
    listaFacturas.push_back(nueva);
    guardarFacturas();
    return true;
}

// Facturas de la institucion, ordenadas por periodo (de la mas antigua
// a la mas reciente) con un ordenamiento burbuja sencillo.
vector<Factura> listarFacturas(int idInst)
{
    vector<Factura> resultado;
    for (int i = 0; i < (int)listaFacturas.size(); i++)
        if (listaFacturas[i].idInstitucion == idInst) resultado.push_back(listaFacturas[i]);

    for (int i = 0; i < (int)resultado.size(); i++) {
        for (int j = 0; j + 1 < (int)resultado.size() - i; j++) {
            if (resultado[j].periodo > resultado[j + 1].periodo) {
                Factura temporal = resultado[j];
                resultado[j] = resultado[j + 1];
                resultado[j + 1] = temporal;
            }
        }
    }
    return resultado;
}

bool modificarFactura(int id, int idInst, const string &periodo, double kwh,
                      double importeBs, string &mensajeError)
{
    int indice = -1;
    for (int i = 0; i < (int)listaFacturas.size(); i++)
        if (listaFacturas[i].id == id && listaFacturas[i].idInstitucion == idInst) indice = i;
    if (indice == -1) {
        mensajeError = "La factura no existe";
        return false;
    }
    string periodoLimpio = recortarEspacios(periodo);
    if (!datosFacturaValidos(idInst, periodoLimpio, kwh, importeBs, id, mensajeError))
        return false;
    listaFacturas[indice].periodo = periodoLimpio;
    listaFacturas[indice].kwh = kwh;
    listaFacturas[indice].importeBs = importeBs;
    guardarFacturas();
    return true;
}

// =====================================================================
//                              REPORTES
// =====================================================================

// Periodo del mes anterior: "2026-03" -> "2026-02", "2026-01" -> "2025-12".
string periodoAnterior(const string &periodo)
{
    int anio = stoi(periodo.substr(0, 4));   // se llama con periodos ya validados
    int mes = stoi(periodo.substr(5, 2));
    mes--;
    if (mes == 0) {
        mes = 12;
        anio--;
    }
    string textoMes = to_string(mes);
    if (mes < 10) textoMes = "0" + textoMes;
    return to_string(anio) + "-" + textoMes;
}

// Resumen de un mes: gasto, kWh facturados, kWh estimados y ahorro
// respecto al mes anterior (si hay factura del mes anterior).
bool resumenMensual(int idInst, const string &periodo, ResumenMes &salida,
                    string &mensajeError)
{
    string p = recortarEspacios(periodo);
    if (!periodoValido(p)) {
        mensajeError = "Periodo invalido. Use el formato AAAA-MM";
        return false;
    }
    int indice = buscarIndiceFacturaPorPeriodo(idInst, p);
    if (indice == -1) {
        mensajeError = "No hay factura registrada para ese periodo";
        return false;
    }
    salida.periodo = p;
    salida.gastoBs = listaFacturas[indice].importeBs;
    salida.kwhFacturados = listaFacturas[indice].kwh;
    salida.kwhEstimados = consumoInstitucionKwh(idInst);
    salida.hayAreas = cantidadAreas(idInst) > 0;

    salida.periodoAnterior = periodoAnterior(p);
    int indiceAnterior = buscarIndiceFacturaPorPeriodo(idInst, salida.periodoAnterior);
    salida.hayMesAnterior = (indiceAnterior != -1);
    salida.ahorroBs = 0;
    if (salida.hayMesAnterior)
        salida.ahorroBs = listaFacturas[indiceAnterior].importeBs - salida.gastoBs;
    return true;
}

// Compara dos meses: diferencias (B - A) y ahorro = importe A - importe B.
// A es el mes de referencia y B el mes que se compara.
bool compararMeses(int idInst, const string &periodoA, const string &periodoB,
                   Comparacion &salida, string &mensajeError)
{
    int indiceA = buscarIndiceFacturaPorPeriodo(idInst, recortarEspacios(periodoA));
    int indiceB = buscarIndiceFacturaPorPeriodo(idInst, recortarEspacios(periodoB));
    if (indiceA == -1 || indiceB == -1) {
        mensajeError = "Debe existir factura en ambos periodos";
        return false;
    }
    Factura a = listaFacturas[indiceA];
    Factura b = listaFacturas[indiceB];
    salida.kwhA = a.kwh;
    salida.kwhB = b.kwh;
    salida.importeA = a.importeBs;
    salida.importeB = b.importeBs;
    salida.diferenciaKwh = b.kwh - a.kwh;
    salida.diferenciaBs = b.importeBs - a.importeBs;
    salida.ahorroBs = a.importeBs - b.importeBs;
    return true;
}

// Contrasta el consumo estimado (total de la institucion) con los kWh
// de la factura del periodo. La diferencia es una SENAL PARA REVISAR,
// no prueba por si sola un problema.
bool estimadoVsFacturado(int idInst, const string &periodo, Contraste &salida,
                         string &mensajeError)
{
    int indice = buscarIndiceFacturaPorPeriodo(idInst, recortarEspacios(periodo));
    if (indice == -1) {
        mensajeError = "No hay factura registrada para ese periodo";
        return false;
    }
    if (cantidadAreas(idInst) == 0) {
        mensajeError = "No hay areas registradas: no se puede estimar el consumo";
        return false;
    }
    salida.kwhEstimados = consumoInstitucionKwh(idInst);
    salida.kwhFacturados = listaFacturas[indice].kwh;
    salida.diferenciaKwh = salida.kwhEstimados - salida.kwhFacturados;
    salida.porcentaje = 0;
    if (salida.kwhFacturados > 0)   // proteccion contra division entre cero
        salida.porcentaje = salida.diferenciaKwh / salida.kwhFacturados * 100.0;
    return true;
}

// Calcula cuanto se ahorraria por mes si un area se usara menos horas.
// La tarifa sale de la factura MAS RECIENTE (periodo mayor).
bool simularAhorro(int idInst, int idArea, double horasReducir,
                   Simulacion &salida, string &mensajeError)
{
    int indiceArea = -1;
    for (int i = 0; i < (int)listaAreas.size(); i++)
        if (listaAreas[i].id == idArea && listaAreas[i].idInstitucion == idInst) indiceArea = i;
    if (indiceArea == -1) {
        mensajeError = "Seleccione un area valida";
        return false;
    }
    Area area = listaAreas[indiceArea];
    if (horasReducir <= 0 || horasReducir > area.horasDia) {
        mensajeError = "Las horas a reducir deben ser mayores que 0 y no superar " +
                       formatoNumero(area.horasDia, 1) + " h";
        return false;
    }

    int indiceReciente = -1;
    for (int i = 0; i < (int)listaFacturas.size(); i++) {
        if (listaFacturas[i].idInstitucion != idInst) continue;
        if (indiceReciente == -1 || listaFacturas[i].periodo > listaFacturas[indiceReciente].periodo)
            indiceReciente = i;
    }
    if (indiceReciente == -1) {
        mensajeError = "Registre al menos una factura para conocer la tarifa";
        return false;
    }

    salida.nombreArea = area.nombre;
    salida.tarifa = tarifa(listaFacturas[indiceReciente]);
    salida.periodoTarifa = listaFacturas[indiceReciente].periodo;
    salida.kwhAhorrados = ahorroSimuladoKwh(area, horasReducir);
    salida.bsAhorrados = salida.kwhAhorrados * salida.tarifa;
    return true;
}
