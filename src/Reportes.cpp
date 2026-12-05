#include "../include/Reportes.h"
#include "../include/Paquete.h"
#include "../include/Usuarios.h"
#include "../include/inventario.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

// Helper local para leer opciones numéricas de forma segura en el menú de reportes
static int leerOpcionReporte(const string& mensaje) {
    int valor = 0;
    cout << mensaje;
    while (!(cin >> valor)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Entrada invalida. Ingrese un numero: ";
    }
    return valor;
}

// 1. Reporte general: totales por estado y peso acumulado
void reporteResumenInventario() {
    cargarPaquetesPrueba();

    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    int registrados = 0, enTransito = 0, entregados = 0;
    double pesoTotal = 0.0;

    for (const Paquete& p : lista) {
        pesoTotal += p.peso;
        if (p.estado == REGISTRADO) registrados++;
        else if (p.estado == EN_TRANSITO) enTransito++;
        else if (p.estado == ENTREGADO) entregados++;
    }

    cout << "\n======================================================\n";
    cout << "          REPORTE GENERAL DE INVENTARIO               \n";
    cout << "======================================================\n";
    cout << " Total de Paquetes:      " << lista.size() << "\n";
    cout << "  - En Bodega (Reg.):    " << registrados << "\n";
    cout << "  - En Transito:         " << enTransito << "\n";
    cout << "  - Entregados:          " << entregados << "\n";
    cout << " Peso Total Acumulado:   " << fixed << setprecision(2) << pesoTotal << " kg\n";
    cout << "======================================================\n";
}

// 2. Reporte filtrado por nivel de prioridad (1: Alta, 2: Media, 3: Baja)
void reportePorPrioridad() {
    cargarPaquetesPrueba();

    int prioridad = leerOpcionReporte("\n Ingrese prioridad a consultar (1: Alta, 2: Media, 3: Baja): ");
    if (prioridad < 1 || prioridad > 3) {
        cout << " [Error] Prioridad invalida. Debe ser 1, 2 o 3.\n";
        return;
    }

    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    cout << "\n--- PAQUETES CON PRIORIDAD " << prioridad << " ---\n";
    int encontrados = 0;
    for (const Paquete& p : lista) {
        if (p.prioridad == prioridad) {
            cout << " - " << p.id_seguimiento << " | " << p.contenido
                 << " (" << fixed << setprecision(2) << p.peso << " kg) | "
                 << estadoToString(p.estado) << "\n";
            encontrados++;
        }
    }

    if (encontrados == 0) {
        cout << " No hay paquetes registrados con esa prioridad.\n";
    } else {
        cout << " Total encontrados: " << encontrados << "\n";
    }
}

// 3. Reporte del personal de la empresa cargado en memoria
void reporteUsuariosRegistrados() {
    cout << "\n======================================================\n";
    cout << "        REPORTE DE PERSONAL REGISTRADO                \n";
    cout << "======================================================\n";

    if (listaUsuarios.empty()) {
        cout << " No hay usuarios registrados.\n";
        return;
    }

    for (const Usuario& u : listaUsuarios) {
        cout << " Usuario: " << u.username
             << " | Rol: " << rolToString(u.rol)
             << " | Nombre: " << u.nombreCompleto;
        if (!u.id_operador.empty()) {
            cout << " [ID Unidad: " << u.id_operador << "]";
        }
        cout << "\n";
    }
    cout << " Total de cuentas: " << listaUsuarios.size() << "\n";
    cout << "======================================================\n";
}

// 4. Genera un archivo de texto con el reporte consolidado del sistema
void exportarReporteArchivo() {
    cargarPaquetesPrueba();

    const string rutaArchivo = "data/reporte_logitrack.txt";
    ofstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        cout << "\n [Error] No se pudo crear el archivo '" << rutaArchivo << "'.\n";
        return;
    }

    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    archivo << "======================================================\n";
    archivo << "           REPORTE CONSOLIDADO - LOGITRACK C++        \n";
    archivo << "======================================================\n\n";
    archivo << "1. INVENTARIO DE PAQUETES (Total: " << lista.size() << ")\n";
    archivo << "------------------------------------------------------\n";

    for (const Paquete& p : lista) {
        archivo << p.id_seguimiento << " | " << p.contenido
                << " | " << fixed << setprecision(2) << p.peso << " kg"
                << " | Prioridad: " << p.prioridad
                << " | Estado: " << estadoToString(p.estado)
                << " | Ruta: " << p.ciudad_origen << " -> " << p.ciudad_destino << "\n";
    }

    archivo << "\n2. PERSONAL DEL SISTEMA (Total: " << listaUsuarios.size() << ")\n";
    archivo << "------------------------------------------------------\n";
    for (const Usuario& u : listaUsuarios) {
        archivo << u.username << " | " << rolToString(u.rol)
                << " | " << u.nombreCompleto;
        if (!u.id_operador.empty()) {
            archivo << " | Unidad: " << u.id_operador;
        }
        archivo << "\n";
    }

    archivo.close();
    cout << "\n -> Reporte exportado exitosamente en '" << rutaArchivo << "'!\n";
}

// Menú principal del módulo de Reportes
void mostrarMenuReportes() {
    int op = 0;
    do {
        cout << "\n======================================================\n";
        cout << "              MENU DE REPORTES - LOGITRACK            \n";
        cout << "======================================================\n";
        cout << " 1. Resumen General de Inventario (Estados y Peso)\n";
        cout << " 2. Reporte de Paquetes por Prioridad\n";
        cout << " 3. Reporte de Personal (Admins y Operadores)\n";
        cout << " 4. Exportar Reporte Completo a Archivo (.txt)\n";
        cout << " 5. Recorridos y Estadisticas del Arbol (ABB)\n";
        cout << " 0. Volver al Panel de Administracion\n";
        cout << "------------------------------------------------------\n";
        op = leerOpcionReporte(" Seleccione una opcion de reporte: ");

        switch (op) {
            case 1:
                reporteResumenInventario();
                break;
            case 2:
                reportePorPrioridad();
                break;
            case 3:
                reporteUsuariosRegistrados();
                break;
            case 4:
                exportarReporteArchivo();
                break;
            case 5:
                menuReportesArbol();
                break;
            case 0:
                cout << "\n Volviendo al Panel de Administracion...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida. Intente de nuevo.\n";
        }
    } while (op != 0);
}
