#include "../include/TablaHash.h"

using namespace std;

// Crea la tabla. El valor 101 se usa si se recibe tamaño cero.
TablaHash::TablaHash(size_t cantidadPosiciones)
    : tabla(cantidadPosiciones == 0 ? 101 : cantidadPosiciones) {}

// Calcula un número a partir de los caracteres del ID.
size_t TablaHash::funcionHash(const string& id) const {
    size_t resultado = 0;

    for (char caracter : id) {
        resultado = resultado * 31 + caracter;
    }

    return resultado % tabla.size();
}

// Inserta un cliente en la lista correspondiente a su hash.
void TablaHash::insertar(const Cliente& cliente) {
    size_t posicion = funcionHash(cliente.id_cliente);

    // Si el ID ya existe, reemplaza sus datos.
    for (Cliente& existente : tabla[posicion]) {
        if (existente.id_cliente == cliente.id_cliente) {
            existente = cliente;
            return;
        }
    }

    // Si no estaba, se agrega al final de la lista.
    tabla[posicion].push_back(cliente);
}

// Busca un cliente solo en la lista de su posición hash.
Cliente* TablaHash::buscar(const std::string& id) {
    size_t posicion = funcionHash(id);

    for (Cliente& cliente : tabla[posicion]) {
        if (cliente.id_cliente == id) {
            return &cliente;
        }
    }

    return nullptr;
}

// Busca un cliente en un vector ordenado por id_cliente.
int busquedaBinariaCliente(
    const vector<Cliente>& clientes,
    const string& id) {

    int izquierda = 0;
    int derecha = static_cast<int>(clientes.size()) - 1;

    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;

        if (clientes[medio].id_cliente == id) {
            return medio;
        }

        if (clientes[medio].id_cliente < id) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }

    // -1 significa que no se encontró el ID.
    return -1;
}