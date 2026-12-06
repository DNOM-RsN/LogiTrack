#pragma once

#include "Paquete.h"
#include <list>
#include <string>
#include <vector>

using namespace std;
// Busca un cliente dentro de un vector ordenado por id_cliente.
int busquedaBinariaCliente(
    const vector<Cliente>& clientes,
    const string& id);

// Tabla hash de clientes usando encadenamiento.
class TablaHash {
private:
    // Cada posición contiene una lista para resolver colisiones.
    vector<list<Cliente>> tabla;

    // Calcula en qué posición se guarda un ID.
    size_t funcionHash(const string& id) const;

public:
    // Crea una tabla con la cantidad de posiciones indicada.
    explicit TablaHash(size_t cantidadPosiciones = 101);

    // Inserta un cliente en la tabla.
    void insertar(const Cliente& cliente);

    // Busca y devuelve un puntero al cliente, o nullptr si no existe.
    Cliente* buscar(const string& id);
};