#include "../include/Ordenamiento.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

// =====================================================================
// PARTE 1: CRITERIO DE ORDEN (peso, prioridad o fecha)
// Toda la decision de "quien va primero" esta en vaAntes(). Asi Burbuja,
// QuickSort y la Mezcla Directa ordenan exactamente con la misma regla.
// =====================================================================

std::string nombreCriterio(CriterioOrden criterio) {
    if (criterio == POR_PRIORIDAD) {
        return "prioridad";
    }
    if (criterio == POR_FECHA) {
        return "fecha";
    }
    return "peso";
}

bool vaAntes(const Paquete& a, const Paquete& b, CriterioOrden criterio) {
    if (criterio == POR_PRIORIDAD) {
        return a.prioridad < b.prioridad;
    }
    if (criterio == POR_FECHA) {
        // Las fechas "AAAA-MM-DD" se pueden comparar como texto.
        return a.fecha_envio < b.fecha_envio;
    }
    return a.peso < b.peso;
}

// Revisa que ningun paquete deba ir antes que el anterior.
static bool estaOrdenado(const std::vector<Paquete>& paquetes, CriterioOrden criterio) {
    for (size_t i = 1; i < paquetes.size(); i++) {
        if (vaAntes(paquetes[i], paquetes[i - 1], criterio)) {
            return false;
        }
    }
    return true;
}

// =====================================================================
// PARTE 2: ORDENACION INTERNA
// =====================================================================

// Ordena una parte del vector usando QuickSort.
void quickSortParte(
    std::vector<Paquete>& paquetes,
    int izquierda,
    int derecha,
    CriterioOrden criterio) {

    int i = izquierda;
    int j = derecha;

    // El elemento del centro se usa como pivote.
    Paquete pivote = paquetes[(izquierda + derecha) / 2];

    while (i <= j) {
        // Busca desde la izquierda un paquete que deba ir a la derecha del pivote.
        while (vaAntes(paquetes[i], pivote, criterio)) {
            i++;
        }

        // Busca desde la derecha un paquete que deba ir a la izquierda del pivote.
        while (vaAntes(pivote, paquetes[j], criterio)) {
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
        quickSortParte(paquetes, izquierda, j, criterio);
    }

    // Ordena recursivamente la mitad derecha.
    if (i < derecha) {
        quickSortParte(paquetes, i, derecha, criterio);
    }
}

// Ordena el vector completo con QuickSort.
void ordenarQuickSort(std::vector<Paquete>& paquetes, CriterioOrden criterio) {
    if (paquetes.size() > 1) {
        quickSortParte(
            paquetes,
            0,
            static_cast<int>(paquetes.size()) - 1,
            criterio);
    }
}

// Ordena paquetes comparando cada elemento con el siguiente (con corte temprano).
void ordenarBurbuja(std::vector<Paquete>& paquetes, CriterioOrden criterio) {
    int n = static_cast<int>(paquetes.size());
    for (int i = 0; i < n - 1; i++) {
        bool huboIntercambio = false;
        for (int j = 0; j < n - i - 1; j++) {
            // Si el de la derecha debe ir antes, estan al reves: se intercambian.
            if (vaAntes(paquetes[j + 1], paquetes[j], criterio)) {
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
void compararTiempos(const std::vector<Paquete>& paquetes, CriterioOrden criterio) {
    std::vector<Paquete> copiaBurbuja = paquetes;
    std::vector<Paquete> copiaQuickSort = paquetes;

    auto inicioBurbuja = std::chrono::high_resolution_clock::now();
    ordenarBurbuja(copiaBurbuja, criterio);
    auto finBurbuja = std::chrono::high_resolution_clock::now();

    auto inicioQuickSort = std::chrono::high_resolution_clock::now();
    ordenarQuickSort(copiaQuickSort, criterio);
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

// =====================================================================
// PARTE 3: LECTURA Y ESCRITURA DE CSV
// Formato: ID,peso,contenido,prioridad,fecha,estado,origen,destino
// =====================================================================

// Convierte el texto del CSV ("EN_TRANSITO") al valor del enum.
static EstadoPaquete textoAEstado(const std::string& texto) {
    if (texto == "EN_TRANSITO") {
        return EN_TRANSITO;
    }
    if (texto == "ENTREGADO") {
        return ENTREGADO;
    }
    return REGISTRADO;
}

// Convierte el enum al texto que se guarda en el CSV.
static std::string estadoATexto(EstadoPaquete estado) {
    if (estado == EN_TRANSITO) {
        return "EN_TRANSITO";
    }
    if (estado == ENTREGADO) {
        return "ENTREGADO";
    }
    return "REGISTRADO";
}

// Convierte una linea del CSV en un paquete. Devuelve false si la linea esta mal.
static bool lineaAPaquete(const std::string& linea, Paquete& p) {
    std::vector<std::string> campos;
    std::stringstream separador(linea);
    std::string campo;
    while (std::getline(separador, campo, ',')) { // corta la linea en cada coma
        campos.push_back(campo);
    }

    if (campos.size() < 8) {
        return false; // Fila incompleta.
    }

    try {
        p.id_seguimiento = campos[0];
        p.peso = std::stod(campos[1]);       // texto -> decimal
        p.contenido = campos[2];
        p.prioridad = std::stoi(campos[3]);  // texto -> entero
        p.fecha_envio = campos[4];
        p.estado = textoAEstado(campos[5]);
        p.ciudad_origen = campos[6];
        p.ciudad_destino = campos[7];
    } catch (...) {
        return false; // Algun numero venia con letras.
    }
    return true;
}

// Convierte un paquete en una linea de texto separada por comas.
static std::string paqueteALinea(const Paquete& p) {
    std::ostringstream linea;
    linea << p.id_seguimiento << "," << p.peso << "," << p.contenido << ","
          << p.prioridad << "," << p.fecha_envio << "," << estadoATexto(p.estado) << ","
          << p.ciudad_origen << "," << p.ciudad_destino;
    return linea.str();
}

// Lee todo un CSV y devuelve sus paquetes en un vector.
std::vector<Paquete> cargarPaquetesCSV(const std::string& ruta) {
    std::vector<Paquete> paquetes;
    std::ifstream archivo(ruta);
    std::string linea;

    while (std::getline(archivo, linea)) {
        Paquete p;
        if (!linea.empty() && lineaAPaquete(linea, p)) {
            paquetes.push_back(p);
        }
    }
    return paquetes;
}

// Lee la siguiente linea valida de un archivo abierto.
static bool leerSiguiente(std::ifstream& archivo, std::string& linea, Paquete& p) {
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && lineaAPaquete(linea, p)) {
            return true;
        }
    }
    return false; // Se acabo el archivo.
}

// =====================================================================
// PARTE 4: ORDENACION EXTERNA CON MEZCLA DIRECTA
// =====================================================================

// Guarda un bloque ya ordenado en un archivo temporal.
static void guardarBloque(const std::vector<Paquete>& bloque, const std::string& nombre) {
    std::ofstream temporal(nombre);
    for (const Paquete& p : bloque) {
        temporal << paqueteALinea(p) << '\n';
    }
}

// Mezcla dos archivos ordenados (A y B) en uno solo, tambien ordenado.
// En memoria solo hay UN paquete de cada archivo a la vez.
static void mezclarDosArchivos(
    const std::string& archivoA,
    const std::string& archivoB,
    const std::string& archivoSalida,
    CriterioOrden criterio) {

    std::ifstream entradaA(archivoA);
    std::ifstream entradaB(archivoB);
    std::ofstream salida(archivoSalida);

    std::string lineaA, lineaB;
    Paquete paqueteA, paqueteB;
    bool hayA = leerSiguiente(entradaA, lineaA, paqueteA);
    bool hayB = leerSiguiente(entradaB, lineaB, paqueteB);

    // Mientras los dos archivos tengan datos, se escribe el que vaya primero.
    while (hayA && hayB) {
        if (vaAntes(paqueteB, paqueteA, criterio)) {
            salida << lineaB << '\n';
            hayB = leerSiguiente(entradaB, lineaB, paqueteB);
        } else {
            salida << lineaA << '\n';
            hayA = leerSiguiente(entradaA, lineaA, paqueteA);
        }
    }

    // Lo que sobre de un archivo ya esta ordenado: se copia tal cual.
    while (hayA) {
        salida << lineaA << '\n';
        hayA = leerSiguiente(entradaA, lineaA, paqueteA);
    }
    while (hayB) {
        salida << lineaB << '\n';
        hayB = leerSiguiente(entradaB, lineaB, paqueteB);
    }
}

// Ordena un CSV que "no cabe en memoria" usando bloques y Mezcla Directa.
bool ordenarArchivoExterno(
    const std::string& archivoEntrada,
    const std::string& archivoSalida,
    int maximoPorBloque,
    CriterioOrden criterio) {

    if (maximoPorBloque <= 0) {
        return false;
    }

    std::ifstream entrada(archivoEntrada);
    if (!entrada.is_open()) {
        return false;
    }

    // ---- FASE 1: crear los bloques (runs) ordenados ----
    // Se leen como maximo "maximoPorBloque" paquetes, se ordenan en memoria
    // con QuickSort y se guardan en un archivo temporal.
    std::vector<std::string> bloques;
    std::vector<Paquete> bloque;
    std::string linea;
    Paquete p;
    bool hayMas = leerSiguiente(entrada, linea, p);

    while (hayMas) {
        bloque.push_back(p);
        hayMas = leerSiguiente(entrada, linea, p);

        // El bloque se guarda cuando se llena o cuando se acaba el archivo.
        if (static_cast<int>(bloque.size()) == maximoPorBloque || !hayMas) {
            ordenarQuickSort(bloque, criterio);
            std::string nombre = archivoSalida + "_pasada0_bloque" +
                                 std::to_string(bloques.size()) + ".tmp";
            guardarBloque(bloque, nombre);
            bloques.push_back(nombre);
            bloque.clear(); // Se libera la memoria para el siguiente bloque.
        }
    }
    entrada.close();

    // Si no hubo filas validas, no hay nada que mezclar.
    if (bloques.empty()) {
        return false;
    }

    std::cout << " Fase 1: " << bloques.size() << " bloque(s) de maximo "
              << maximoPorBloque << " registros, ordenados por " << nombreCriterio(criterio) << ".\n";

    // ---- FASE 2: MEZCLA DIRECTA ----
    // Los bloques se mezclan de dos en dos. Cada pasada deja la mitad
    // de archivos (pero el doble de grandes), hasta que queda uno solo.
    int pasada = 1;
    while (bloques.size() > 1) {
        std::vector<std::string> nuevos;

        for (size_t i = 0; i + 1 < bloques.size(); i += 2) {
            std::string nombre = archivoSalida + "_pasada" + std::to_string(pasada) +
                                 "_bloque" + std::to_string(nuevos.size()) + ".tmp";
            mezclarDosArchivos(bloques[i], bloques[i + 1], nombre, criterio);
            std::remove(bloques[i].c_str());     // Borra los que ya se mezclaron.
            std::remove(bloques[i + 1].c_str());
            nuevos.push_back(nombre);
        }

        // Si la cantidad era impar, el ultimo pasa solo a la siguiente pasada.
        if (bloques.size() % 2 == 1) {
            nuevos.push_back(bloques.back());
        }

        std::cout << " Fase 2, pasada " << pasada << ": " << bloques.size()
                  << " -> " << nuevos.size() << " archivo(s).\n";
        bloques = nuevos;
        pasada++;
    }

    // El ultimo archivo que queda es el archivo maestro ordenado.
    std::remove(archivoSalida.c_str()); // En Windows, rename falla si ya existe.
    if (std::rename(bloques[0].c_str(), archivoSalida.c_str()) != 0) {
        std::remove(bloques[0].c_str());
        return false;
    }
    return true;
}

// =====================================================================
// PARTE 5: PRUEBAS DE RENDIMIENTO CON 100, 1000 Y 10000 REGISTROS
// =====================================================================

void compararTiemposVolumenes(CriterioOrden criterio) {
    const std::string archivos[] = {
        "data/paquetes_100.csv",
        "data/paquetes_1000.csv",
        "data/paquetes_10000.csv"
    };

    std::cout << "\n==============================================================\n";
    std::cout << "  COMPARATIVA: Burbuja O(n^2) vs QuickSort O(n log n)\n";
    std::cout << "  Ordenando por: " << nombreCriterio(criterio) << "\n";
    std::cout << "==============================================================\n";
    std::cout << std::left << std::setw(11) << " Registros"
              << std::right << std::setw(15) << "Burbuja (ms)"
              << std::setw(17) << "QuickSort (ms)"
              << std::setw(16) << "Diferencia" << "\n";
    std::cout << "--------------------------------------------------------------\n";

    for (const std::string& ruta : archivos) {
        std::vector<Paquete> paquetes = cargarPaquetesCSV(ruta);
        if (paquetes.empty()) {
            std::cout << " [Aviso] No se pudo leer " << ruta << "\n";
            continue;
        }

        // Los dos algoritmos reciben exactamente los mismos datos.
        std::vector<Paquete> copiaBurbuja = paquetes;
        std::vector<Paquete> copiaQuickSort = paquetes;

        auto inicio = std::chrono::high_resolution_clock::now();
        ordenarBurbuja(copiaBurbuja, criterio);
        auto fin = std::chrono::high_resolution_clock::now();
        double msBurbuja = std::chrono::duration<double, std::milli>(fin - inicio).count();

        inicio = std::chrono::high_resolution_clock::now();
        ordenarQuickSort(copiaQuickSort, criterio);
        fin = std::chrono::high_resolution_clock::now();
        double msQuickSort = std::chrono::duration<double, std::milli>(fin - inicio).count();

        bool correcto = estaOrdenado(copiaBurbuja, criterio) && estaOrdenado(copiaQuickSort, criterio);

        std::cout << " " << std::left << std::setw(10) << paquetes.size()
                  << std::right << std::fixed << std::setprecision(3)
                  << std::setw(15) << msBurbuja
                  << std::setw(17) << msQuickSort
                  << std::setw(10) << std::setprecision(1)
                  << (msQuickSort > 0 ? msBurbuja / msQuickSort : 0.0) << " veces"
                  << (correcto ? "" : "  [ERROR: no quedo ordenado]") << "\n";
        std::cout << std::left << std::defaultfloat; // Restaura el formato normal
    }

    std::cout << "==============================================================\n";
    std::cout << " Al multiplicar los datos x10, Burbuja tarda cerca de x100 mas,\n";
    std::cout << " mientras QuickSort solo un poco mas de x10.\n";
}
