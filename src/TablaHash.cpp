#include "../include/TablaHash.h"
#include <fstream>
#include <iomanip>
#include <sstream>

// Busca un cliente en un vector ordenado por ID (O(log n)).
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
TablaHash::TablaHash(size_t cantidadPosiciones) {
    if (cantidadPosiciones == 0) {
        cantidadPosiciones = 1;
    }
    tabla.resize(cantidadPosiciones);
}

// Calcula la posición de una clave usando dispersión polinomial.
size_t TablaHash::funcionHash(const string& clave) const {
    size_t hash = 0;
    for (unsigned char caracter : clave) {
        hash = hash * 31 + caracter;
    }
    return hash % tabla.size();
}

// Inserta un cliente indexado por una clave específica (ID, cédula o teléfono).
void TablaHash::insertarPorClave(const string& clave, const Cliente& cliente) {
    if (clave.empty() || tabla.empty()) {
        return;
    }

    size_t posicion = funcionHash(clave);
    for (Cliente& existente : tabla[posicion]) {
        if (existente.id_cliente == cliente.id_cliente) {
            existente = cliente;
            return;
        }
    }
    tabla[posicion].push_back(cliente);
}

// Inserta un cliente usando su id_cliente como clave principal.
void TablaHash::insertar(const Cliente& cliente) {
    insertarPorClave(cliente.id_cliente, cliente);
}

// Busca un cliente por ID, cédula o teléfono en O(1) promedio.
Cliente* TablaHash::buscar(const string& clave) {
    if (clave.empty() || tabla.empty()) {
        return nullptr;
    }

    size_t posicion = funcionHash(clave);
    for (Cliente& cliente : tabla[posicion]) {
        if (cliente.id_cliente == clave ||
            cliente.cedula == clave ||
            cliente.telefono == clave) {
            return &cliente;
        }
    }
    return nullptr;
}

// Lee todos los clientes desde data/clientes.txt (separados por '|').
vector<Cliente> cargarClientesDesdeArchivo(const string& ruta) {
    vector<Cliente> clientes;
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return clientes;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        Cliente c;
        getline(ss, c.id_cliente, '|');
        getline(ss, c.nombre, '|');
        getline(ss, c.direccion, '|');
        getline(ss, c.ciudad, '|');
        getline(ss, c.cedula, '|');
        getline(ss, c.telefono, '|');

        if (!c.id_cliente.empty()) {
            clientes.push_back(c);
        }
    }
    archivo.close();
    return clientes;
}

// Agrega un cliente nuevo al final de data/clientes.txt.
bool guardarClienteEnArchivo(const Cliente& c, const string& ruta) {
    ofstream archivo(ruta, ios::app);
    if (!archivo.is_open()) {
        return false;
    }

    archivo << c.id_cliente << "|"
            << c.nombre << "|"
            << c.direccion << "|"
            << c.ciudad << "|"
            << c.cedula << "|"
            << c.telefono << "\n";
    archivo.close();
    return true;
}

// Genera el siguiente ID automático: CLI-R-XXXX (Remitente) o CLI-D-XXXX (Destinatario).
string generarSiguienteIdCliente(const vector<Cliente>& clientes, char tipo) {
    char tipoMayus = (tipo == 'D' || tipo == 'd') ? 'D' : 'R';
    string prefijo = string("CLI-") + tipoMayus + "-";
    int mayor = 0;

    for (const Cliente& c : clientes) {
        if (c.id_cliente.compare(0, prefijo.size(), prefijo) == 0) {
            try {
                int num = stoi(c.id_cliente.substr(prefijo.size()));
                if (num > mayor) {
                    mayor = num;
                }
            } catch (...) {
                // Ignora sufijos no numéricos
            }
        }
    }

    ostringstream oss;
    oss << prefijo << setw(4) << setfill('0') << (mayor + 1);
    return oss.str();
}
