#pragma once

#include <string>
#include <unordered_map>
#include <vector>

// Modulo 2: Red de Distribucion y Rutas (Grafos).
class GrafoRutas {
public:
    enum class Criterio { Distancia, Costo };

    struct CiudadAlcanzable {
        std::string ciudad;
        int saltos;
    };

    struct Ruta {
        std::vector<std::string> ciudades;
        double distanciaTotal = 0;
        double costoTotal = 0;
    };

    // Formato: CiudadA CiudadB DistanciaKm Costo. Las carreteras son de doble sentido.
    // Los nombres con espacios van entre comillas. Una ciudad sola queda aislada.
    bool cargarDesdeArchivo(const std::string& archivo, std::string& error);

    const std::vector<std::string>& obtenerCiudades() const;
    std::vector<CiudadAlcanzable> bfs(const std::string& origen, int maximoSaltos) const;
    std::vector<std::string> dfs(const std::string& origen) const;
    Ruta dijkstra(const std::string& origen, const std::string& destino,
                  Criterio criterio = Criterio::Distancia) const;

private:
    struct Arista {
        int destino;
        double distancia;
        double costo;
    };

    int agregarCiudad(const std::string& ciudad);
    int indiceCiudad(const std::string& ciudad) const;
    void visitarDfs(int actual, std::vector<bool>& visitadas,
                    std::vector<std::string>& recorrido) const;

    std::vector<std::string> ciudades;
    std::unordered_map<std::string, int> indices;
    // adyacencias[i] contiene las carreteras que salen de ciudades[i].
    std::vector<std::vector<Arista>> adyacencias;
};

void mostrarMenuRutas();
bool seleccionarCiudadDeRed(const std::string& mensaje, std::string& ciudadElegida);
