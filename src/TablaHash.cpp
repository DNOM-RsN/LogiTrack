#include "../include/TablaHash.h"

// Busca un cliente en un vector ordenado por ID.
// Devuelve su posición o -1 si no lo encuentra.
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

    return -1;
}

// Crea la tabla hash con la cantidad de posiciones solicitada.
// Evita que la tabla tenga tamaño cero, porque eso causaría una división por cero.
TablaHash::TablaHash(size_t cantidadPosiciones) {
    if (cantidadPosiciones == 0) {
        cantidadPosiciones = 1;
    }

    tabla.resize(cantidadPosiciones);
}

// Calcula la posición de un cliente a partir de su ID.
// La multiplicación y suma distribuyen los caracteres del ID entre las posiciones.
size_t TablaHash::funcionHash(const string& id) const {
    size_t hash = 0;

    for (unsigned char caracter : id) {
        hash = hash * 31 + caracter;
    }

    return hash % tabla.size();
}

// Inserta un cliente.
// Si ya existe otro con el mismo ID, actualiza sus datos en vez de duplicarlo.
void TablaHash::insertar(const Cliente& cliente) {
    if (cliente.id_cliente.empty()) {
        return;
    }

    size_t posicion = funcionHash(cliente.id_cliente);

    for (Cliente& existente : tabla[posicion]) {
        if (existente.id_cliente == cliente.id_cliente) {
            existente = cliente;
            return;
        }
    }

    tabla[posicion].push_back(cliente);
}

// Busca un cliente por ID.
// La función hash señala la lista donde debería estar; luego se revisan
// sus elementos para resolver posibles colisiones.
Cliente* TablaHash::buscar(const string& id) {
    if (id.empty() || tabla.empty()) {
        return nullptr;
    }

    size_t posicion = funcionHash(id);

    for (Cliente& cliente : tabla[posicion]) {
        if (cliente.id_cliente == id) {
            return &cliente;
        }
    }

    return nullptr;
}