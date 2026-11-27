// Watio - calculos.h
// Formulas del sistema. Funciones "puras": solo calculan y devuelven,
// no leen teclado, no muestran nada y no tocan archivos.
#ifndef CALCULOS_H
#define CALCULOS_H

#include "tipos.h"

double consumoAreaKwh(const Area &area);
double consumoZonaKwh(int idInst, int idZona);
double consumoInstitucionKwh(int idInst);
int cantidadAreas(int idInst);
double tarifa(const Factura &factura);
double ahorroSimuladoKwh(const Area &area, double horasReducir);

#endif
