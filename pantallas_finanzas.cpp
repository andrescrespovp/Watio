// Watio - pantallas_finanzas.cpp
// Pantallas del rol Finanzas: facturas, resumen, comparacion,
// estimado vs facturado y simulador. Siempre con idInstitucionActual.
#include "gui_comun.h"
#include "finanzas.h"
#include "administracion.h"
#include "calculos.h"
#include "archivos.h"
#include "seguridad.h"

// ---- Estado de los formularios de Finanzas ----
static char facPeriodo[16] = "";
static char facKwh[16] = "";
static char facImporte[16] = "";
static char periodoA[16] = "";
static char periodoB[16] = "";
static char horasReducir[16] = "";
static int scrollLista = 0, filaActiva = -1, filaAnterior = -1;

// Resultados guardados para mostrarlos en cada cuadro (frame)
static bool hayResultado = false;
static ResumenMes resumen;
static Comparacion comparacion;
static Contraste contraste;
static Simulacion simulacion;

void limpiarFormulariosFinanzas()
{
    facPeriodo[0] = '\0';
    facKwh[0] = '\0';
    facImporte[0] = '\0';
    periodoA[0] = '\0';
    periodoB[0] = '\0';
    horasReducir[0] = '\0';
    scrollLista = 0;
    filaActiva = -1;
    filaAnterior = -1;
    hayResultado = false;
}

// Escribe una fila "etiqueta: valor" de un resultado.
static void filaResultado(const string &etiqueta, const string &valor, float y)
{
    escribir(etiqueta, 300, y, 20, DARKGRAY);
    escribir(valor, 600, y, 20, BLACK);
}

// =====================================================================
//                              FACTURAS
// =====================================================================

// Lee las cajas y registra (idFactura = 0) o modifica una factura.
static void guardarFactura(int idFactura)
{
    double kwh, importe;
    if (!textoADouble(facKwh, kwh) || !textoADouble(facImporte, importe)) {
        ponerMensaje("kWh e importe deben ser numeros (use punto decimal)", true);
        return;
    }
    string msg;
    if (idFactura == 0)
        mostrarResultadoGui(registrarFactura(idInstitucionActual, facPeriodo, kwh, importe, msg),
                            msg, "Factura registrada");
    else
        mostrarResultadoGui(modificarFactura(idFactura, idInstitucionActual, facPeriodo, kwh, importe, msg),
                            msg, "Factura modificada");
}

void dibujarFacturas()
{
    dibujarMarco("Facturas");
    vector<Factura> facturas = listarFacturas(idInstitucionActual);
    vector<string> textos;
    for (int i = 0; i < (int)facturas.size(); i++)
        textos.push_back(facturas[i].periodo + " | " + formatoNumero(facturas[i].kwh, 2) + " kWh | " +
                         formatoNumero(facturas[i].importeBs, 2) + " Bs | " +
                         formatoNumero(tarifa(facturas[i]), 3) + " Bs/kWh");
    escribir("Facturas registradas:", 30, 75, 18, DARKGRAY);
    dibujarLista(Rectangle{ 30, 100, 520, 460 }, textos, scrollLista, filaActiva);

    if (filaActiva != filaAnterior) {
        filaAnterior = filaActiva;
        if (filaActiva >= 0) {
            copiarTexto(facPeriodo, facturas[filaActiva].periodo, 16);
            copiarTexto(facKwh, formatoNumero(facturas[filaActiva].kwh, 2), 16);
            copiarTexto(facImporte, formatoNumero(facturas[filaActiva].importeBs, 2), 16);
        }
    }

    campoTexto(Rectangle{ 580, 130, 390, 36 }, "Periodo (AAAA-MM)", facPeriodo, 16, 1);
    campoTexto(Rectangle{ 580, 205, 390, 36 }, "kWh facturados", facKwh, 16, 2);
    campoTexto(Rectangle{ 580, 280, 390, 36 }, "Importe (Bs)", facImporte, 16, 3);

    if (GuiButton(Rectangle{ 580, 340, 190, 40 }, "Registrar")) guardarFactura(0);
    if (GuiButton(Rectangle{ 780, 340, 190, 40 }, "Modificar")) {
        if (filaActiva < 0) ponerMensaje("Seleccione una factura de la lista", true);
        else guardarFactura(facturas[filaActiva].id);
    }
    if (GuiButton(Rectangle{ 580, 390, 390, 36 }, "Limpiar formulario")) limpiarFormulariosFinanzas();
    botonVolver();
}

// =====================================================================
//                          RESUMEN MENSUAL
// =====================================================================

void dibujarResumen()
{
    dibujarMarco("Resumen financiero mensual");
    campoTexto(Rectangle{ 300, 100, 250, 36 }, "Periodo (AAAA-MM)", periodoA, 16, 1);
    if (GuiButton(Rectangle{ 570, 100, 150, 36 }, "Ver resumen")) {
        string msg;
        hayResultado = resumenMensual(idInstitucionActual, periodoA, resumen, msg);
        if (!hayResultado) ponerMensaje(msg, true);
        else ponerMensaje("", false);
    }

    if (hayResultado) {
        filaResultado("Gasto del mes:", formatoNumero(resumen.gastoBs, 2) + " Bs", 180);
        filaResultado("Consumo facturado:", formatoNumero(resumen.kwhFacturados, 2) + " kWh", 215);
        if (resumen.hayAreas)
            filaResultado("Consumo estimado:", formatoNumero(resumen.kwhEstimados, 2) + " kWh (estimacion)", 250);
        else
            filaResultado("Consumo estimado:", "sin areas registradas", 250);
        if (resumen.hayMesAnterior)
            filaResultado("Ahorro vs " + resumen.periodoAnterior + ":", formatoNumero(resumen.ahorroBs, 2) + " Bs", 285);
        else
            filaResultado("Ahorro:", "sin mes anterior (" + resumen.periodoAnterior + ")", 285);
        escribir("Ahorro positivo = se gasto menos que el mes anterior.", 300, 330, 16, GRAY);
    }
    botonVolver();
}

// =====================================================================
//                          COMPARAR MESES
// =====================================================================

void dibujarComparar()
{
    dibujarMarco("Comparar periodos y ahorro");
    campoTexto(Rectangle{ 300, 100, 190, 36 }, "Mes de referencia A", periodoA, 16, 1);
    campoTexto(Rectangle{ 510, 100, 190, 36 }, "Mes a comparar B", periodoB, 16, 2);
    if (GuiButton(Rectangle{ 300, 150, 400, 38 }, "Comparar")) {
        string msg;
        hayResultado = compararMeses(idInstitucionActual, periodoA, periodoB, comparacion, msg);
        if (!hayResultado) ponerMensaje(msg, true);
        else ponerMensaje("", false);
    }

    if (hayResultado) {
        filaResultado("Consumo A / B:", formatoNumero(comparacion.kwhA, 2) + " / " +
                      formatoNumero(comparacion.kwhB, 2) + " kWh", 220);
        filaResultado("Gasto A / B:", formatoNumero(comparacion.importeA, 2) + " / " +
                      formatoNumero(comparacion.importeB, 2) + " Bs", 255);
        filaResultado("Diferencia de consumo (B-A):", formatoNumero(comparacion.diferenciaKwh, 2) + " kWh", 290);
        filaResultado("Diferencia de gasto (B-A):", formatoNumero(comparacion.diferenciaBs, 2) + " Bs", 325);
        filaResultado("Ahorro (A-B):", formatoNumero(comparacion.ahorroBs, 2) + " Bs", 360);
    }
    botonVolver();
}

// =====================================================================
//                       ESTIMADO VS FACTURADO
// =====================================================================

void dibujarEstimado()
{
    dibujarMarco("Estimado vs facturado");
    campoTexto(Rectangle{ 30, 100, 250, 36 }, "Periodo (AAAA-MM)", periodoA, 16, 1);
    if (GuiButton(Rectangle{ 300, 100, 150, 36 }, "Comparar")) {
        string msg;
        hayResultado = estimadoVsFacturado(idInstitucionActual, periodoA, contraste, msg);
        if (!hayResultado) ponerMensaje(msg, true);
        else ponerMensaje("", false);
    }

    if (hayResultado) {
        escribir("kWh estimados:  " + formatoNumero(contraste.kwhEstimados, 2), 30, 180, 20, BLACK);
        escribir("kWh facturados: " + formatoNumero(contraste.kwhFacturados, 2), 30, 215, 20, BLACK);
        escribir("Diferencia: " + formatoNumero(contraste.diferenciaKwh, 2) + " kWh (" +
                 formatoNumero(contraste.porcentaje, 1) + " %)", 30, 250, 20, BLACK);
        escribir("Es una ESTIMACION. Una diferencia es una senal", 30, 310, 18, DARKGRAY);
        escribir("para revisar (equipos no registrados, horarios", 30, 335, 18, DARKGRAY);
        escribir("distintos...), no una falla confirmada.", 30, 360, 18, DARKGRAY);

        vector<string> nombres;
        nombres.push_back("Estimado");
        nombres.push_back("Facturado");
        vector<double> valores;
        valores.push_back(contraste.kwhEstimados);
        valores.push_back(contraste.kwhFacturados);
        dibujarBarras(Rectangle{ 530, 100, 440, 420 }, nombres, valores, Color{ 230, 140, 40, 255 });
    }
    botonVolver();
}

// =====================================================================
//                         SIMULADOR DE AHORRO
// =====================================================================

void dibujarSimulador()
{
    dibujarMarco("Simulador de ahorro");
    vector<Area> areas = listarAreas(idInstitucionActual);
    vector<string> textos;
    for (int i = 0; i < (int)areas.size(); i++)
        textos.push_back(areas[i].nombre + " (" + formatoNumero(areas[i].horasDia, 1) + " h/dia)");
    escribir("Elija un area:", 30, 75, 18, DARKGRAY);
    dibujarLista(Rectangle{ 30, 100, 500, 460 }, textos, scrollLista, filaActiva);

    campoTexto(Rectangle{ 570, 130, 400, 36 }, "Horas diarias a reducir", horasReducir, 16, 1);
    if (GuiButton(Rectangle{ 570, 185, 400, 40 }, "Simular")) {
        double horas;
        string msg;
        if (filaActiva < 0) {
            ponerMensaje("Seleccione un area de la lista", true);
            hayResultado = false;
        } else if (!textoADouble(horasReducir, horas)) {
            ponerMensaje("Las horas deben ser un numero (use punto decimal)", true);
            hayResultado = false;
        } else {
            hayResultado = simularAhorro(idInstitucionActual, areas[filaActiva].id, horas, simulacion, msg);
            if (!hayResultado) ponerMensaje(msg, true);
            else ponerMensaje("", false);
        }
    }

    if (hayResultado) {
        escribir("Area: " + simulacion.nombreArea, 570, 260, 20, BLACK);
        escribir("Ahorro: " + formatoNumero(simulacion.kwhAhorrados, 2) + " kWh/mes", 570, 295, 22,
                 Color{ 20, 90, 70, 255 });
        escribir("Ahorro: " + formatoNumero(simulacion.bsAhorrados, 2) + " Bs/mes", 570, 330, 22,
                 Color{ 20, 90, 70, 255 });
        escribir("Tarifa " + formatoNumero(simulacion.tarifa, 3) + " Bs/kWh (factura " +
                 simulacion.periodoTarifa + ")", 570, 375, 16, GRAY);
        escribir("Resultado estimado.", 570, 400, 16, GRAY);
    }
    botonVolver();
}
