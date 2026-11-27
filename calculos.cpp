// Watio - calculos.cpp
// Formulas de consumo, tarifa y ahorro.
#include "calculos.h"

// Consumo de un area en kWh por mes.
// W x horas = Wh ; dividido entre 1000 = kWh.
// Ej: 1200 W x 8 h x 22 dias / 1000 = 211.2 kWh
double consumoAreaKwh(const Area &area)
{
    return area.potenciaW * area.horasDia * area.diasMes / 1000.0;
}

// Consumo de una zona = suma del consumo de sus areas.
double consumoZonaKwh(int idInst, int idZona)
{
    double total = 0;
    for (int i = 0; i < (int)listaAreas.size(); i++) {
        if (listaAreas[i].idInstitucion == idInst && listaAreas[i].idZona == idZona)
            total += consumoAreaKwh(listaAreas[i]);
    }
    return total;
}

// Consumo estimado de toda la institucion = suma de todas sus areas.
double consumoInstitucionKwh(int idInst)
{
    double total = 0;
    for (int i = 0; i < (int)listaAreas.size(); i++) {
        if (listaAreas[i].idInstitucion == idInst)
            total += consumoAreaKwh(listaAreas[i]);
    }
    return total;
}

// Cuantas areas tiene registradas la institucion. Si es 0, el consumo
// estimado (0 kWh) NO es un dato valido y hay que avisarlo.
int cantidadAreas(int idInst)
{
    int cantidad = 0;
    for (int i = 0; i < (int)listaAreas.size(); i++)
        if (listaAreas[i].idInstitucion == idInst) cantidad++;
    return cantidad;
}

// Tarifa en Bs por kWh = importe / kWh. Devuelve 0 si kWh no es positivo
// (protege contra la division entre cero).
double tarifa(const Factura &factura)
{
    if (factura.kwh <= 0) return 0;
    return factura.importeBs / factura.kwh;
}

// kWh por mes que se dejarian de consumir si el area se usa
// "horasReducir" horas menos por dia.
double ahorroSimuladoKwh(const Area &area, double horasReducir)
{
    return horasReducir * area.potenciaW * area.diasMes / 1000.0;
}
