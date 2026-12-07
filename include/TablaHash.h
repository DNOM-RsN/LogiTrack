#pragma once

#include "Paquete.h"
#include <list>
#include <string>
#include <vector>

using namespace std;

// Busca un cliente dentro de un vector ordenado por id_cliente (O(log n)).
int busquedaBinariaCliente(
    const vector<Cliente>& clientes,
    const string& id);

// Tabla hash de clientes usando encadenamiento (O(1) promedio).
class TablaHash {
private:
    // Cada posición contiene una lista para resolver colisiones.
    vector<list<Cliente>> tabla;

    // Calcula en qué posición se guarda una clave.
    size_t funcionHash(const string& clave) const;

public:
    // Crea una tabla con la cantidad de posiciones indicada.
    explicit TablaHash(size_t cantidadPosiciones = 101);

    // Inserta un cliente usando su id_cliente como clave.
    void insertar(const Cliente& cliente);

    // Inserta un cliente indexado por otra clave (ej: cédula o teléfono).
    void insertarPorClave(const string& clave, const Cliente& cliente);

    // Busca por id_cliente, cédula o teléfono y devuelve puntero o nullptr.
    Cliente* buscar(const string& clave);
};

// Persistencia y generación automática de IDs en data/clientes.txt
vector<Cliente> cargarClientesDesdeArchivo(const string& ruta = "data/clientes.txt");
bool guardarClienteEnArchivo(const Cliente& c, const string& ruta = "data/clientes.txt");
string generarSiguienteIdCliente(const vector<Cliente>& clientes, char tipo);
