    #pragma once

#include "Paquete.h"
#include <string>
#include <vector>

using namespace std;
// Ordenamiento interno de paquetes por peso.
void ordenarBurbuja(vector<Paquete>& paquetes);
void ordenarQuickSort(vector<Paquete>& paquetes);

// Mide y muestra los tiempos de ambos algoritmos.
void compararTiempos(const vector<Paquete>& paquetes);

// Ordenamiento externo de un CSV por su primera columna numérica.
// maximoPorBloque indica cuántas filas se cargan en memoria a la vez.
bool ordenarArchivoExterno(
    const string& archivoEntrada,
    const string& archivoSalida,
    int maximoPorBloque);