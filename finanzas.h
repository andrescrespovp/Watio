// Watio - finanzas.h
// Logica del rol Finanzas: facturas y reportes.
// Todas las funciones reciben idInst y solo usan datos de esa institucion.
#ifndef FINANZAS_H
#define FINANZAS_H

#include "tipos.h"

// ---- Facturas (registrar, consultar, modificar) ----
bool registrarFactura(int idInst, const string &periodo, double kwh,
                      double importeBs, string &mensajeError);
vector<Factura> listarFacturas(int idInst);
bool modificarFactura(int id, int idInst, const string &periodo, double kwh,
                      double importeBs, string &mensajeError);

// ---- Reportes ----
string periodoAnterior(const string &periodo);
bool resumenMensual(int idInst, const string &periodo, ResumenMes &salida,
                    string &mensajeError);
bool compararMeses(int idInst, const string &periodoA, const string &periodoB,
                   Comparacion &salida, string &mensajeError);
bool estimadoVsFacturado(int idInst, const string &periodo, Contraste &salida,
                         string &mensajeError);
bool simularAhorro(int idInst, int idArea, double horasReducir,
                   Simulacion &salida, string &mensajeError);

#endif
