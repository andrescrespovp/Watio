// Watio - pruebas_consola.cpp
// Probador en CONSOLA de toda la logica (sin interfaz grafica).
// Es el unico archivo, junto con la GUI, que usa cin y cout: la logica
// solo recibe datos y devuelve resultados.
#include <iostream>
#include <string>
#include "tipos.h"
#include "archivos.h"
#include "seguridad.h"
#include "soporte.h"
#include "administracion.h"
#include "calculos.h"
#include "finanzas.h"
using namespace std;

void menuSoporte();
void menuAdmin();
void menuFinanzas();

// =====================================================================
//                     LECTURA SEGURA DEL TECLADO
// =====================================================================
// Se usa getline (lee la linea completa, con espacios) y luego se
// convierte. Si el usuario escribe letras donde va un numero, se repite.

string leerTexto(const string &pregunta)
{
    string texto;
    cout << pregunta;
    getline(cin, texto);
    return texto;
}

double leerDouble(const string &pregunta)
{
    double valor;
    while (!textoADouble(leerTexto(pregunta), valor))
        cout << "Debe ingresar un numero.\n";
    return valor;
}

int leerEntero(const string &pregunta)
{
    int valor;
    while (!textoAEntero(leerTexto(pregunta), valor))
        cout << "Debe ingresar un numero entero.\n";
    return valor;
}

// Muestra "OK" o el mensaje de error que devolvio la logica.
void mostrarResultado(bool exito, const string &mensajeError)
{
    if (exito) cout << ">> Operacion realizada correctamente\n";
    else cout << ">> Error: " << mensajeError << "\n";
}

// =====================================================================
//                               MAIN
// =====================================================================

int main()
{
    cargarTodo();
    int opcion;
    do {
        cout << "\n===== WATIO (probador de consola) =====\n";
        cout << "1. Iniciar sesion\n";
        cout << "0. Salir\n";
        opcion = leerEntero("Ingrese su opcion: ");
        if (opcion == 1) {
            string usuario = leerTexto("Usuario: ");
            string clave = leerTexto("Contrasena: ");
            string mensajeError;
            int indice = iniciarSesion(usuario, clave, mensajeError);
            if (indice == -1) {
                cout << ">> " << mensajeError << "\n";
            } else {
                abrirSesion(indice);
                cout << "\nBienvenido " << listaUsuarios[indice].usuario
                     << " (" << rolActual << ")\n";
                if (rolActual == ROL_SOPORTE) menuSoporte();
                else if (rolActual == ROL_ADMIN) menuAdmin();
                else if (rolActual == ROL_FINANZAS) menuFinanzas();
                cerrarSesion();
            }
        } else if (opcion != 0) {
            cout << "Opcion invalida\n";
        }
    } while (opcion != 0);
    return 0;
}

// =====================================================================
//                              SOPORTE
// =====================================================================

void mostrarInstituciones(const vector<Institucion> &lista)
{
    if (lista.empty()) {
        cout << "(no hay instituciones)\n";
        return;
    }
    for (int i = 0; i < (int)lista.size(); i++) {
        cout << lista[i].id << ") " << lista[i].nombre << " | Contacto: "
             << lista[i].contacto << " | Tel: " << lista[i].telefono
             << " | Licencia: " << lista[i].tipoLicencia << " hasta "
             << lista[i].vigenciaHasta << " | " << estadoLicencia(lista[i]) << "\n";
    }
}

void menuSoporte()
{
    int opcion;
    do {
        cout << "\n--- MENU SOPORTE ---\n";
        cout << "1. Registrar institucion\n";
        cout << "2. Consultar/modificar instituciones\n";
        cout << "3. Asignar/renovar licencia\n";
        cout << "4. Activar/desactivar licencia\n";
        cout << "5. Estado de licencias\n";
        cout << "6. Crear usuario Administracion\n";
        cout << "7. Restablecer contrasena de Administracion\n";
        cout << "0. Cerrar sesion\n";
        opcion = leerEntero("Opcion: ");
        string msg;
        switch (opcion) {
        case 1: {
            string nombre = leerTexto("Nombre de la institucion: ");
            string contacto = leerTexto("Nombre del contacto: ");
            string telefono = leerTexto("Telefono: ");
            mostrarResultado(registrarInstitucion(nombre, contacto, telefono, msg), msg);
            break;
        }
        case 2: {
            mostrarInstituciones(buscarInstitucionPorNombre(leerTexto("Buscar (Enter = todas): ")));
            int id = leerEntero("Id a modificar (0 = ninguna): ");
            if (id == 0) break;
            string nombre = leerTexto("Nuevo nombre: ");
            string contacto = leerTexto("Nuevo contacto: ");
            string telefono = leerTexto("Nuevo telefono: ");
            mostrarResultado(modificarInstitucion(id, nombre, contacto, telefono, msg), msg);
            break;
        }
        case 3: {
            mostrarInstituciones(listarInstituciones());
            int id = leerEntero("Id de la institucion: ");
            string tipo = leerTexto("Tipo de licencia: ");
            string fecha = leerTexto("Vigente hasta (AAAA-MM-DD): ");
            mostrarResultado(asignarLicencia(id, tipo, fecha, msg), msg);
            break;
        }
        case 4: {
            mostrarInstituciones(listarInstituciones());
            int id = leerEntero("Id de la institucion: ");
            int estado = leerEntero("1 = activar, 0 = desactivar: ");
            mostrarResultado(cambiarEstadoLicencia(id, estado == 1, msg), msg);
            break;
        }
        case 5:
            cout << "Hoy: " << fechaHoy() << "\n";
            mostrarInstituciones(listarInstituciones());
            break;
        case 6: {
            mostrarInstituciones(listarInstituciones());
            int id = leerEntero("Id de la institucion: ");
            string usuario = leerTexto("Usuario: ");
            string clave = leerTexto("Contrasena inicial: ");
            mostrarResultado(crearUsuarioAdmin(id, usuario, clave, msg), msg);
            break;
        }
        case 7: {
            string usuario = leerTexto("Usuario Administracion: ");
            string clave = leerTexto("Contrasena temporal: ");
            mostrarResultado(restablecerClaveAdmin(usuario, clave, msg), msg);
            break;
        }
        case 0: break;
        default: cout << "Opcion invalida\n";
        }
    } while (opcion != 0);
}

// =====================================================================
//                           ADMINISTRACION
// =====================================================================

void mostrarZonas()
{
    vector<Zona> zonas = listarZonas(idInstitucionActual);
    if (zonas.empty()) cout << "(no hay zonas)\n";
    for (int i = 0; i < (int)zonas.size(); i++)
        cout << zonas[i].id << ") " << zonas[i].nombre << "\n";
}

void mostrarAreas()
{
    vector<Area> areas = listarAreas(idInstitucionActual);
    if (areas.empty()) cout << "(no hay areas)\n";
    for (int i = 0; i < (int)areas.size(); i++) {
        cout << areas[i].id << ") " << areas[i].nombre << " | Zona: "
             << nombreZona(areas[i].idZona, idInstitucionActual) << " | "
             << areas[i].potenciaW << " W | " << areas[i].horasDia << " h/dia | "
             << areas[i].diasMes << " dias/mes\n";
    }
}

// Pide los datos de un area y la registra o modifica (idArea = 0: registrar).
void formularioArea(int idArea)
{
    mostrarZonas();
    int idZona = leerEntero("Id de la zona: ");
    string nombre = leerTexto("Nombre del area: ");
    double potencia = leerDouble("Potencia total instalada (W): ");
    double horas = leerDouble("Horas de uso por dia: ");
    int dias = leerEntero("Dias de uso por mes: ");
    string msg;
    bool exito;
    if (idArea == 0)
        exito = registrarArea(idInstitucionActual, idZona, nombre, potencia, horas, dias, msg);
    else
        exito = modificarArea(idArea, idInstitucionActual, idZona, nombre, potencia, horas, dias, msg);
    mostrarResultado(exito, msg);
}

// Tabla de consumo estimado por area y total por zona.
void mostrarConsumo()
{
    int idInst = idInstitucionActual;
    if (cantidadAreas(idInst) == 0) {
        cout << "Aviso: no hay areas registradas; no se puede estimar el consumo.\n";
        return;
    }
    cout << "Consumo ESTIMADO (kWh/mes):\n";
    vector<Area> areas = listarAreas(idInst);
    for (int i = 0; i < (int)areas.size(); i++)
        cout << "  " << areas[i].nombre << ": " << formatoNumero(consumoAreaKwh(areas[i]), 2) << "\n";
    cout << "Por zona:\n";
    vector<Zona> zonas = listarZonas(idInst);
    for (int i = 0; i < (int)zonas.size(); i++)
        cout << "  " << zonas[i].nombre << ": "
             << formatoNumero(consumoZonaKwh(idInst, zonas[i].id), 2) << "\n";
    cout << "TOTAL institucion: " << formatoNumero(consumoInstitucionKwh(idInst), 2) << "\n";
}

void menuAdmin()
{
    int opcion;
    do {
        cout << "\n--- MENU ADMINISTRACION ---\n";
        cout << "1. Listar zonas\n2. Registrar zona\n3. Modificar zona\n4. Eliminar zona\n";
        cout << "5. Listar areas\n6. Registrar area\n7. Modificar area\n8. Eliminar area\n";
        cout << "9. Consumo (kWh por area y zona)\n10. Crear usuario Finanzas\n";
        cout << "0. Cerrar sesion\n";
        opcion = leerEntero("Opcion: ");
        string msg;
        int id;
        switch (opcion) {
        case 1: mostrarZonas(); break;
        case 2:
            mostrarResultado(registrarZona(idInstitucionActual, leerTexto("Nombre de la zona: "), msg), msg);
            break;
        case 3:
            mostrarZonas();
            id = leerEntero("Id de la zona: ");
            mostrarResultado(modificarZona(id, idInstitucionActual, leerTexto("Nuevo nombre: "), msg), msg);
            break;
        case 4:
            mostrarZonas();
            id = leerEntero("Id de la zona: ");
            mostrarResultado(eliminarZona(id, idInstitucionActual, msg), msg);
            break;
        case 5: mostrarAreas(); break;
        case 6: formularioArea(0); break;
        case 7:
            mostrarAreas();
            formularioArea(leerEntero("Id del area a modificar: "));
            break;
        case 8:
            mostrarAreas();
            id = leerEntero("Id del area: ");
            mostrarResultado(eliminarArea(id, idInstitucionActual, msg), msg);
            break;
        case 9: mostrarConsumo(); break;
        case 10: {
            string usuario = leerTexto("Usuario: ");
            string clave = leerTexto("Contrasena: ");
            mostrarResultado(crearUsuarioFinanzas(idInstitucionActual, usuario, clave, msg), msg);
            break;
        }
        case 0: break;
        default: cout << "Opcion invalida\n";
        }
    } while (opcion != 0);
}

// =====================================================================
//                              FINANZAS
// =====================================================================

void mostrarFacturas()
{
    vector<Factura> facturas = listarFacturas(idInstitucionActual);
    if (facturas.empty()) cout << "(no hay facturas)\n";
    for (int i = 0; i < (int)facturas.size(); i++) {
        cout << facturas[i].id << ") " << facturas[i].periodo << " | "
             << formatoNumero(facturas[i].kwh, 2) << " kWh | "
             << formatoNumero(facturas[i].importeBs, 2) << " Bs | tarifa "
             << formatoNumero(tarifa(facturas[i]), 4) << " Bs/kWh\n";
    }
}

void opcionResumen()
{
    ResumenMes r;
    string msg;
    if (!resumenMensual(idInstitucionActual, leerTexto("Periodo (AAAA-MM): "), r, msg)) {
        mostrarResultado(false, msg);
        return;
    }
    cout << "Gasto: " << formatoNumero(r.gastoBs, 2) << " Bs\n";
    cout << "Consumo facturado: " << formatoNumero(r.kwhFacturados, 2) << " kWh\n";
    if (r.hayAreas) cout << "Consumo estimado: " << formatoNumero(r.kwhEstimados, 2) << " kWh (estimacion)\n";
    else cout << "Consumo estimado: sin areas registradas\n";
    if (r.hayMesAnterior) cout << "Ahorro respecto a " << r.periodoAnterior << ": " << formatoNumero(r.ahorroBs, 2) << " Bs\n";
    else cout << "Ahorro: sin mes anterior (" << r.periodoAnterior << ")\n";
}

void opcionComparar()
{
    Comparacion c;
    string msg;
    string a = leerTexto("Mes de referencia A (AAAA-MM): ");
    string b = leerTexto("Mes a comparar B (AAAA-MM): ");
    if (!compararMeses(idInstitucionActual, a, b, c, msg)) {
        mostrarResultado(false, msg);
        return;
    }
    cout << "Diferencia de consumo (B - A): " << formatoNumero(c.diferenciaKwh, 2) << " kWh\n";
    cout << "Diferencia de gasto (B - A): " << formatoNumero(c.diferenciaBs, 2) << " Bs\n";
    cout << "Ahorro (A - B): " << formatoNumero(c.ahorroBs, 2) << " Bs\n";
}

void opcionEstimadoVsFacturado()
{
    Contraste c;
    string msg;
    if (!estimadoVsFacturado(idInstitucionActual, leerTexto("Periodo (AAAA-MM): "), c, msg)) {
        mostrarResultado(false, msg);
        return;
    }
    cout << "Estimado: " << formatoNumero(c.kwhEstimados, 2) << " kWh\n";
    cout << "Facturado: " << formatoNumero(c.kwhFacturados, 2) << " kWh\n";
    cout << "Diferencia: " << formatoNumero(c.diferenciaKwh, 2) << " kWh ("
         << formatoNumero(c.porcentaje, 1) << " %)\n";
    cout << "Nota: es una estimacion; una diferencia es una senal para revisar.\n";
}

void opcionSimulador()
{
    vector<Area> areas = listarAreas(idInstitucionActual);
    for (int i = 0; i < (int)areas.size(); i++)
        cout << areas[i].id << ") " << areas[i].nombre << " (" << areas[i].horasDia << " h/dia)\n";
    int idArea = leerEntero("Id del area: ");
    double horas = leerDouble("Horas diarias a reducir: ");
    Simulacion s;
    string msg;
    if (!simularAhorro(idInstitucionActual, idArea, horas, s, msg)) {
        mostrarResultado(false, msg);
        return;
    }
    cout << "Area: " << s.nombreArea << "\n";
    cout << "Ahorro: " << formatoNumero(s.kwhAhorrados, 2) << " kWh/mes = "
         << formatoNumero(s.bsAhorrados, 2) << " Bs/mes\n";
    cout << "(tarifa " << formatoNumero(s.tarifa, 4) << " Bs/kWh de la factura " << s.periodoTarifa << ")\n";
}

void menuFinanzas()
{
    int opcion;
    do {
        cout << "\n--- MENU FINANZAS ---\n";
        cout << "1. Listar facturas\n2. Registrar factura\n3. Modificar factura\n";
        cout << "4. Resumen mensual\n5. Comparar meses\n6. Estimado vs facturado\n";
        cout << "7. Simulador de ahorro\n8. Ver consumo estimado\n0. Cerrar sesion\n";
        opcion = leerEntero("Opcion: ");
        string msg;
        switch (opcion) {
        case 1: mostrarFacturas(); break;
        case 2: {
            string periodo = leerTexto("Periodo (AAAA-MM): ");
            double kwh = leerDouble("kWh facturados: ");
            double importe = leerDouble("Importe (Bs): ");
            mostrarResultado(registrarFactura(idInstitucionActual, periodo, kwh, importe, msg), msg);
            break;
        }
        case 3: {
            mostrarFacturas();
            int id = leerEntero("Id de la factura: ");
            string periodo = leerTexto("Periodo (AAAA-MM): ");
            double kwh = leerDouble("kWh facturados: ");
            double importe = leerDouble("Importe (Bs): ");
            mostrarResultado(modificarFactura(id, idInstitucionActual, periodo, kwh, importe, msg), msg);
            break;
        }
        case 4: opcionResumen(); break;
        case 5: opcionComparar(); break;
        case 6: opcionEstimadoVsFacturado(); break;
        case 7: opcionSimulador(); break;
        case 8: mostrarConsumo(); break;
        case 0: break;
        default: cout << "Opcion invalida\n";
        }
    } while (opcion != 0);
}
