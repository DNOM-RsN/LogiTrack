#include "../include/GrafoRutas.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <utility>

// Modulo 2: carga de ciudades y carreteras con distancia y costo.
bool GrafoRutas::cargarDesdeArchivo(const std::string& archivo, std::string& error) {
    std::ifstream datos(archivo);
    if (!datos) {
        error = "No se pudo abrir " + archivo;
        return false;
    }

    GrafoRutas nuevaRed;
    std::string linea;
    int numero = 0;
    while (std::getline(datos, linea)) {
        ++numero;
        // Quita el marcador que algunos editores agregan al comienzo del UTF-8.
        if (numero == 1 && linea.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            linea.erase(0, 3);
        }

        std::istringstream fila(linea);
        fila >> std::ws;
        if (fila.eof() || fila.peek() == '#') {
            continue;
        }

        std::string origen;
        if (!(fila >> std::quoted(origen)) || origen.empty()) {
            error = archivo + ", linea " + std::to_string(numero) + ": ciudad de origen invalida.";
            return false;
        }
        fila >> std::ws;
        if (fila.eof()) {
            nuevaRed.agregarCiudad(origen);
            continue;
        }

        std::string destino;
        double distancia;
        double costo;
        char extra;
        if (!(fila >> std::quoted(destino) >> distancia >> costo) || destino.empty() ||
            !std::isfinite(distancia) || !std::isfinite(costo) || distancia < 0 || costo < 0 ||
            (fila >> extra)) {
            error = archivo + ", linea " + std::to_string(numero) +
                    ": se espera CiudadA CiudadB DistanciaKm Costo con pesos no negativos.";
            return false;
        }

        int desde = nuevaRed.agregarCiudad(origen);
        int hasta = nuevaRed.agregarCiudad(destino);
        nuevaRed.adyacencias[desde].push_back({hasta, distancia, costo});
        nuevaRed.adyacencias[hasta].push_back({desde, distancia, costo});
    }

    if (datos.bad() || nuevaRed.ciudades.empty()) {
        error = "No se pudo leer una red de ciudades de " + archivo;
        return false;
    }

    // Se reemplaza la red solo si se pudo leer el archivo completo.
    *this = std::move(nuevaRed);
    error.clear();
    return true;
}

int GrafoRutas::agregarCiudad(const std::string& ciudad) {
    int indice = static_cast<int>(ciudades.size());
    const auto agregado = indices.emplace(ciudad, indice);
    if (agregado.second) {
        ciudades.push_back(ciudad);
        adyacencias.emplace_back();
    }
    return agregado.first->second;
}

int GrafoRutas::indiceCiudad(const std::string& ciudad) const {
    const auto encontrado = indices.find(ciudad);
    if (encontrado == indices.end()) {
        return -1;
    }
    return encontrado->second;
}

const std::vector<std::string>& GrafoRutas::obtenerCiudades() const {
    return ciudades;
}

// BFS usa una cola para visitar cada ciudad en la menor cantidad de saltos.
std::vector<GrafoRutas::CiudadAlcanzable> GrafoRutas::bfs(const std::string& origen,
                                                       int maximoSaltos) const {
    int inicio = indiceCiudad(origen);
    if (inicio == -1 || maximoSaltos < 0) {
        return {};
    }

    std::vector<CiudadAlcanzable> alcanzables;
    std::vector<int> saltos(ciudades.size(), -1);
    std::queue<int> pendientes;
    saltos[inicio] = 0;
    pendientes.push(inicio);

    while (!pendientes.empty()) {
        int actual = pendientes.front();
        pendientes.pop();
        alcanzables.push_back({ciudades[actual], saltos[actual]});
        if (saltos[actual] == maximoSaltos) {
            continue;
        }

        for (const Arista& arista : adyacencias[actual]) {
            int vecina = arista.destino;
            if (saltos[vecina] == -1) {
                saltos[vecina] = saltos[actual] + 1;
                pendientes.push(vecina);
            }
        }
    }
    return alcanzables;
}

// DFS recorre una rama antes de regresar a las otras ciudades vecinas.
std::vector<std::string> GrafoRutas::dfs(const std::string& origen) const {
    std::vector<std::string> recorrido;
    int inicio = indiceCiudad(origen);
    if (inicio != -1) {
        std::vector<bool> visitadas(ciudades.size(), false);
        visitarDfs(inicio, visitadas, recorrido);
    }
    return recorrido;
}

void GrafoRutas::visitarDfs(int actual, std::vector<bool>& visitadas,
                           std::vector<std::string>& recorrido) const {
    visitadas[actual] = true;
    recorrido.push_back(ciudades[actual]);
    for (const Arista& arista : adyacencias[actual]) {
        if (!visitadas[arista.destino]) {
            visitarDfs(arista.destino, visitadas, recorrido);
        }
    }
}

// Dijkstra atiende primero la ciudad con menor distancia o costo acumulado.
GrafoRutas::Ruta GrafoRutas::dijkstra(const std::string& origen, const std::string& destino,
                                     Criterio criterio) const {
    int inicio = indiceCiudad(origen);
    int fin = indiceCiudad(destino);
    if (inicio == -1 || fin == -1) {
        return {};
    }

    struct PasoAnterior {
        int ciudad = -1;
        double distancia = 0;
        double costo = 0;
    };

    const double infinito = std::numeric_limits<double>::infinity();
    const bool porCosto = criterio == Criterio::Costo;
    std::vector<double> pesos(ciudades.size(), infinito);
    std::vector<PasoAnterior> anteriores(ciudades.size());
    using Entrada = std::pair<double, int>; // Peso acumulado e indice de ciudad.
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<Entrada>> pendientes;

    pesos[inicio] = 0;
    pendientes.push({0, inicio});
    while (!pendientes.empty()) {
        double pesoActual = pendientes.top().first;
        int actual = pendientes.top().second;
        pendientes.pop();
        if (pesoActual > pesos[actual]) {
            continue;
        }
        if (actual == fin) {
            break;
        }

        for (const Arista& arista : adyacencias[actual]) {
            int vecina = arista.destino;
            double nuevoPeso = pesoActual + (porCosto ? arista.costo : arista.distancia);
            if (nuevoPeso < pesos[vecina]) {
                pesos[vecina] = nuevoPeso;
                anteriores[vecina] = {actual, arista.distancia, arista.costo};
                pendientes.push({nuevoPeso, vecina});
            }
        }
    }

    if (pesos[fin] == infinito) {
        return {};
    }

    Ruta ruta;
    // Los enlaces anteriores permiten reconstruir la ruta y sumar ambos pesos.
    for (int ciudad = fin; ciudad != -1; ciudad = anteriores[ciudad].ciudad) {
        ruta.ciudades.push_back(ciudades[ciudad]);
        ruta.distanciaTotal += anteriores[ciudad].distancia;
        ruta.costoTotal += anteriores[ciudad].costo;
    }
    std::reverse(ruta.ciudades.begin(), ruta.ciudades.end());
    return ruta;
}

namespace {

bool leerEntero(const char* mensaje, int& valor) {
    while (true) {
        std::cout << mensaje;
        std::string linea;
        if (!std::getline(std::cin, linea)) {
            return false;
        }
        std::istringstream entrada(linea);
        char extra;
        if ((entrada >> valor) && !(entrada >> extra)) {
            return true;
        }
        std::cout << "Ingresa un numero entero.\n";
    }
}

bool leerCiudad(const std::vector<std::string>& ciudades, const char* mensaje, std::string& ciudad) {
    int numero;
    if (!leerEntero(mensaje, numero)) {
        return false;
    }
    if (numero < 1 || static_cast<std::size_t>(numero) > ciudades.size()) {
        std::cout << "El numero de ciudad no esta en la lista.\n";
        return false;
    }
    ciudad = ciudades[numero - 1];
    return true;
}

void mostrarRecorrido(const std::vector<std::string>& ciudades) {
    const char* separador = "";
    for (const std::string& ciudad : ciudades) {
        std::cout << separador << ciudad;
        separador = " -> ";
    }
    std::cout << '\n';
}

} // namespace

// Modulo 2: submenu accesible desde el panel de administracion.
void mostrarMenuRutas() {
    GrafoRutas grafo;
    std::string error;
    if (!grafo.cargarDesdeArchivo("data/red_ciudades.txt", error)) {
        std::cout << "\n [Error] " << error << '\n';
        return;
    }

    const auto& ciudades = grafo.obtenerCiudades();
    while (std::cin) {
        std::cout << "\n--- Modulo 2: Red de Distribucion y Rutas ---\n"
                  << "1. Ver ciudades\n"
                  << "2. Ciudades alcanzables en N saltos (BFS)\n"
                  << "3. Recorrido en profundidad (DFS)\n"
                  << "4. Ruta por distancia o costo (Dijkstra)\n"
                  << "0. Volver\n";

        int opcion;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            return;
        }
        if (opcion < 1 || opcion > 4) {
            std::cout << "Elige una opcion del menu.\n";
            continue;
        }

        std::cout << "\nCiudades de la red:\n";
        for (std::size_t i = 0; i < ciudades.size(); ++i) {
            std::cout << i + 1 << ". " << ciudades[i] << '\n';
        }
        if (opcion == 1) {
            continue;
        }

        std::string origen;
        if (!leerCiudad(ciudades, "Numero de ciudad de origen: ", origen)) {
            continue;
        }

        if (opcion == 2) {
            int saltos;
            if (!leerEntero("Maximo de saltos: ", saltos)) {
                return;
            }
            if (saltos < 0) {
                std::cout << "El maximo de saltos debe ser cero o mayor.\n";
                continue;
            }
            for (const auto& alcance : grafo.bfs(origen, saltos)) {
                std::cout << alcance.ciudad << " (" << alcance.saltos
                          << (alcance.saltos == 1 ? " salto)\n" : " saltos)\n");
            }
        } else if (opcion == 3) {
            std::cout << "Recorrido DFS: ";
            mostrarRecorrido(grafo.dfs(origen));
        } else {
            std::string destino;
            if (!leerCiudad(ciudades, "Numero de ciudad de destino: ", destino)) {
                continue;
            }

            int eleccion;
            if (!leerEntero("Criterio (1. Distancia, 2. Costo): ", eleccion)) {
                return;
            }
            if (eleccion != 1 && eleccion != 2) {
                std::cout << "Elige 1 para distancia o 2 para costo.\n";
                continue;
            }
            auto criterio = eleccion == 1 ? GrafoRutas::Criterio::Distancia : GrafoRutas::Criterio::Costo;
            const auto ruta = grafo.dijkstra(origen, destino, criterio);
            if (ruta.ciudades.empty()) {
                std::cout << "No hay una ruta entre " << origen << " y " << destino << ".\n";
            } else {
                std::cout << "Ruta: ";
                mostrarRecorrido(ruta.ciudades);
                std::cout << "Distancia total: " << ruta.distanciaTotal << " km\n"
                          << "Costo total: L " << ruta.costoTotal << '\n';
            }
        }
    }
}

// Helper compartido: carga las ciudades de data/red_ciudades.txt, las muestra y devuelve la elegida.
bool seleccionarCiudadDeRed(const std::string& mensaje, std::string& ciudadElegida) {
    GrafoRutas grafo;
    std::string error;
    if (!grafo.cargarDesdeArchivo("data/red_ciudades.txt", error) ||
        grafo.obtenerCiudades().empty()) {
        return false;
    }

    const auto& ciudades = grafo.obtenerCiudades();
    std::cout << "\n--- CIUDADES DISPONIBLES EN LA RED ---\n";
    for (std::size_t i = 0; i < ciudades.size(); ++i) {
        std::cout << " " << (i + 1) << ". " << ciudades[i] << '\n';
    }

    int numero = 0;
    std::cout << mensaje;
    while (!(std::cin >> numero) || numero < 1 || numero > static_cast<int>(ciudades.size())) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << " [Error] Elija un numero del 1 al " << ciudades.size() << ": ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    ciudadElegida = ciudades[numero - 1];
    return true;
}
