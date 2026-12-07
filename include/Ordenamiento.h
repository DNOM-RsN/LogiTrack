#pragma once

#include "Paquete.h"
#include <string>
#include <vector>

using namespace std;

// =====================================================================
// MODULO 3: Procesamiento de Historiales Masivos (Ordenacion)
// - Interna: Burbuja O(n^2) vs QuickSort O(n log n), medidos con <chrono>
// - Externa: bloques (runs) + Mezcla Directa en un archivo maestro
// =====================================================================

// Campo por el que se ordenan los paquetes.
enum CriterioOrden {
    POR_PESO,       // de menor a mayor peso
    POR_PRIORIDAD,  // 1 (alta) primero, luego 2 y 3
    POR_FECHA       // de la fecha mas antigua a la mas reciente
};

// Devuelve "peso", "prioridad" o "fecha" (para mostrar en pantalla).
string nombreCriterio(CriterioOrden criterio);

// Devuelve true si el paquete "a" debe ir ANTES que "b" segun el criterio.
bool vaAntes(const Paquete& a, const Paquete& b, CriterioOrden criterio);

// Ordenamiento interno de paquetes (por peso si no se indica criterio).
void ordenarBurbuja(vector<Paquete>& paquetes, CriterioOrden criterio = POR_PESO);
void ordenarQuickSort(vector<Paquete>& paquetes, CriterioOrden criterio = POR_PESO);

// Mide y muestra los tiempos de ambos algoritmos.
void compararTiempos(const vector<Paquete>& paquetes, CriterioOrden criterio = POR_PESO);

// Ordenamiento externo de un CSV con Mezcla Directa.
// maximoPorBloque indica cuantas filas se cargan en memoria a la vez.
bool ordenarArchivoExterno(
    const string& archivoEntrada,
    const string& archivoSalida,
    int maximoPorBloque,
    CriterioOrden criterio = POR_PESO);

// --- Pruebas con archivos de 100, 1000 y 10000 registros ---
// Lee un CSV con el formato: ID,peso,contenido,prioridad,fecha,estado,origen,destino
vector<Paquete> cargarPaquetesCSV(const string& ruta);

// Compara Burbuja vs QuickSort usando data/paquetes_100.csv, _1000.csv y _10000.csv
void compararTiemposVolumenes(CriterioOrden criterio = POR_PESO);
