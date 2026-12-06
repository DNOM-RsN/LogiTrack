#include "../include/Ordenamiento.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdexcept>

// Ordena una parte del vector usando QuickSort.
void quickSortParte(
    std::vector<Paquete>& paquetes,
    int izquierda,
    int derecha) {

    int i = izquierda;
    int j = derecha;

    // El elemento del centro se usa como pivote.
    double pivote = paquetes[(izquierda + derecha) / 2].peso;

    while (i <= j) {
        // Busca desde la izquierda un peso que deba ir a la derecha.
        while (paquetes[i].peso < pivote) {
            i++;
        }

        // Busca desde la derecha un peso que deba ir a la izquierda.
        while (paquetes[j].peso > pivote) {
            j--;
        }

        // Intercambia los elementos fuera de lugar.
        if (i <= j) {
            std::swap(paquetes[i], paquetes[j]);
            i++;
            j--;
        }
    }

    // Ordena recursivamente la mitad izquierda.
    if (izquierda < j) {
        quickSortParte(paquetes, izquierda, j);
    }

    // Ordena recursivamente la mitad derecha.
    if (i < derecha) {
        quickSortParte(paquetes, i, derecha);
    }
}

// Ordena el vector completo con QuickSort.
void ordenarQuickSort(std::vector<Paquete>& paquetes) {
    if (paquetes.size() > 1) {
        quickSortParte(
            paquetes,
            0,
            static_cast<int>(paquetes.size()) - 1);
    }
}

// Ordena paquetes comparando cada elemento con el siguiente (con corte temprano).
void ordenarBurbuja(std::vector<Paquete>& paquetes) {
    int n = static_cast<int>(paquetes.size());
    for (int i = 0; i < n - 1; i++) {
        bool huboIntercambio = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (paquetes[j].peso > paquetes[j + 1].peso) {
                std::swap(paquetes[j], paquetes[j + 1]);
                huboIntercambio = true;
            }
        }
        // Si no hubo intercambios en esta pasada, el vector ya esta ordenado.
        if (!huboIntercambio) {
            break;
        }
    }
}

// Ordena copias para no cambiar el vector que recibe el programa.
void compararTiempos(const std::vector<Paquete>& paquetes) {
    std::vector<Paquete> copiaBurbuja = paquetes;
    std::vector<Paquete> copiaQuickSort = paquetes;

    auto inicioBurbuja = std::chrono::high_resolution_clock::now();
    ordenarBurbuja(copiaBurbuja);
    auto finBurbuja = std::chrono::high_resolution_clock::now();

    auto inicioQuickSort = std::chrono::high_resolution_clock::now();
    ordenarQuickSort(copiaQuickSort);
    auto finQuickSort = std::chrono::high_resolution_clock::now();

    auto usBurbuja =
        std::chrono::duration_cast<std::chrono::microseconds>(
            finBurbuja - inicioBurbuja).count();
    auto usQuickSort =
        std::chrono::duration_cast<std::chrono::microseconds>(
            finQuickSort - inicioQuickSort).count();

    std::cout << "Burbuja:   " << usBurbuja << " microsegundos ("
              << (usBurbuja / 1000.0) << " ms)\n";
    std::cout << "QuickSort: " << usQuickSort << " microsegundos ("
              << (usQuickSort / 1000.0) << " ms)\n";
}

// Representa una fila del CSV y su valor numérico de ordenamiento.
struct RegistroArchivo {
    double clave;
    std::string linea;
};

// Lee la columna del peso (2da columna) de una fila CSV: ID,peso,...
double obtenerClave(const std::string& linea) {
    std::stringstream separador(linea);
    std::string idCampo;
    std::string pesoCampo;

    std::getline(separador, idCampo, ',');
    if (!std::getline(separador, pesoCampo, ',') || pesoCampo.empty()) {
        throw std::runtime_error("Fila CSV sin columna de peso");
    }

    return std::stod(pesoCampo);
}

// Ordena un CSV usando bloques temporales.
bool ordenarArchivoExterno(
    const std::string& archivoEntrada,
    const std::string& archivoSalida,
    int maximoPorBloque) {

    if (maximoPorBloque <= 0) {
        return false;
    }

    std::ifstream entrada(archivoEntrada);

    if (!entrada.is_open()) {
        return false;
    }

    std::vector<std::string> archivosTemporales;
    std::vector<RegistroArchivo> bloque;
    std::string linea;
    int numeroBloque = 0;

    // Lee el archivo y solo mantiene un bloque limitado en memoria.
    while (std::getline(entrada, linea)) {
        if (linea.empty()) {
            continue;
        }

        try {
            RegistroArchivo registro;
            registro.clave = obtenerClave(linea);
            registro.linea = linea;
            bloque.push_back(registro);
        } catch (...) {
            // Omite las filas cuyo primer campo no es numérico.
            continue;
        }

        // Cuando el bloque está lleno, se ordena y se guarda.
        if (static_cast<int>(bloque.size()) == maximoPorBloque) {
            std::sort(
                bloque.begin(),
                bloque.end(),
                [](const RegistroArchivo& a, const RegistroArchivo& b) {
                    return a.clave < b.clave;
                });

            std::string nombreTemporal =
                archivoSalida + "_bloque_" +
                std::to_string(numeroBloque) + ".tmp";

            std::ofstream temporal(nombreTemporal);

            for (const RegistroArchivo& registro : bloque) {
                temporal << registro.linea << '\n';
            }

            temporal.close();
            archivosTemporales.push_back(nombreTemporal);
            bloque.clear();
            numeroBloque++;
        }
    }

    entrada.close();

    // Guarda el último bloque si quedó incompleto.
    if (!bloque.empty()) {
        std::sort(
            bloque.begin(),
            bloque.end(),
            [](const RegistroArchivo& a, const RegistroArchivo& b) {
                return a.clave < b.clave;
            });

        std::string nombreTemporal =
            archivoSalida + "_bloque_" +
            std::to_string(numeroBloque) + ".tmp";

        std::ofstream temporal(nombreTemporal);

        for (const RegistroArchivo& registro : bloque) {
            temporal << registro.linea << '\n';
        }

        temporal.close();
        archivosTemporales.push_back(nombreTemporal);
    }

    // Si no hubo filas validas, no hay nada que mezclar.
    if (archivosTemporales.empty()) {
        return false;
    }

    // Abre todos los bloques temporales.
    std::vector<std::ifstream> entradasTemporales;
    entradasTemporales.reserve(archivosTemporales.size());

    for (const std::string& nombre : archivosTemporales) {
        entradasTemporales.emplace_back(nombre);
    }

    // La cola entrega primero el registro con menor clave.
    struct Comparar {
        bool operator()(
            const std::pair<double, int>& a,
            const std::pair<double, int>& b) const {
            return a.first > b.first;
        }
    };

    std::priority_queue<
        std::pair<double, int>,
        std::vector<std::pair<double, int>>,
        Comparar
    > pendientes;

    std::vector<std::string> lineaActual(entradasTemporales.size());

    // Lee la primera fila de cada bloque temporal.
    for (int i = 0; i < static_cast<int>(entradasTemporales.size()); i++) {
        if (std::getline(entradasTemporales[i], lineaActual[i])) {
            pendientes.push({obtenerClave(lineaActual[i]), i});
        }
    }

    std::ofstream salida(archivoSalida);

    if (!salida.is_open()) {
        for (std::ifstream& temporal : entradasTemporales) {
            temporal.close();
        }
        for (const std::string& nombre : archivosTemporales) {
            std::remove(nombre.c_str());
        }
        return false;
    }

    // Toma la fila menor y luego lee la siguiente fila de su bloque.
    while (!pendientes.empty()) {
        int indiceArchivo = pendientes.top().second;
        pendientes.pop();

        salida << lineaActual[indiceArchivo] << '\n';

        if (std::getline(
                entradasTemporales[indiceArchivo],
                lineaActual[indiceArchivo])) {
            pendientes.push({
                obtenerClave(lineaActual[indiceArchivo]),
                indiceArchivo
            });
        }
    }

    salida.close();

    // Cierra los archivos temporales.
    for (std::ifstream& temporal : entradasTemporales) {
        temporal.close();
    }

    // Borra los bloques usados para el ordenamiento.
    for (const std::string& nombre : archivosTemporales) {
        std::remove(nombre.c_str());
    }

    return true;
}