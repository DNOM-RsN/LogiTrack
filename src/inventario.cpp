#include "../include/inventario.h"
#include "../include/GrafoRutas.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

// Raiz del arbol, ruta del archivo .txt y bandera de carga inicial
Nodo* arbolPaquetes = nullptr;
bool inventarioCargado = false;
const string RUTA_PAQUETES = "data/paquetes.txt";

// Crea un nodo nuevo con los datos del paquete (pasado por referencia constante)
Nodo* crearNodo(const Paquete& p) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = p;
    nuevo->izquierda = nullptr;
    nuevo->derecha = nullptr;
    return nuevo;
}

// Inserta un paquete ordenandolo por su id_seguimiento
Nodo* insertar(Nodo* raiz, const Paquete& p) {
    if (raiz == nullptr) {
        return crearNodo(p);
    }

    if (p.id_seguimiento < raiz->dato.id_seguimiento) {
        raiz->izquierda = insertar(raiz->izquierda, p);
    } else if (p.id_seguimiento > raiz->dato.id_seguimiento) {
        raiz->derecha = insertar(raiz->derecha, p);
    } else {
        cout << "Aviso: Ya existe un paquete con el ID " << p.id_seguimiento << endl;
    }

    return raiz;
}

// Busca un paquete por su id_seguimiento
Nodo* buscar(Nodo* raiz, const string& id) {
    if (raiz == nullptr || raiz->dato.id_seguimiento == id) {
        return raiz;
    }

    if (id < raiz->dato.id_seguimiento) {
        return buscar(raiz->izquierda, id);
    } else {
        return buscar(raiz->derecha, id);
    }
}

// Busca el nodo con el id menor (sirve para eliminar nodos con dos hijos)
Nodo* encontrarMinimo(Nodo* raiz) {
    while (raiz != nullptr && raiz->izquierda != nullptr) {
        raiz = raiz->izquierda;
    }
    return raiz;
}

// Elimina un paquete del arbol segun su id_seguimiento
Nodo* eliminar(Nodo* raiz, const string& id) {
    if (raiz == nullptr) {
        return nullptr;
    }

    if (id < raiz->dato.id_seguimiento) {
        raiz->izquierda = eliminar(raiz->izquierda, id);
    } else if (id > raiz->dato.id_seguimiento) {
        raiz->derecha = eliminar(raiz->derecha, id);
    } else {
        // Caso 1: el nodo no tiene hijos
        if (raiz->izquierda == nullptr && raiz->derecha == nullptr) {
            delete raiz;
            return nullptr;
        }
        // Caso 2: solo tiene hijo derecho
        else if (raiz->izquierda == nullptr) {
            Nodo* temp = raiz->derecha;
            delete raiz;
            return temp;
        }
        // Caso 2: solo tiene hijo izquierdo
        else if (raiz->derecha == nullptr) {
            Nodo* temp = raiz->izquierda;
            delete raiz;
            return temp;
        }
        // Caso 3: tiene dos hijos, se reemplaza por el menor del lado derecho
        else {
            Nodo* sucesor = encontrarMinimo(raiz->derecha);
            raiz->dato = sucesor->dato;
            raiz->derecha = eliminar(raiz->derecha, sucesor->dato.id_seguimiento);
        }
    }

    return raiz;
}

// Reutiliza la funcion central mostrarInfoPaquete() de Paquete.h para ver un paquete a detalle
void imprimirPaquete(const Paquete& p) {
    mostrarInfoPaquete(p);
}

// Recorta un texto si supera el ancho de la columna para que la tabla no se desordene
static string ajustarTexto(const string& texto, size_t ancho) {
    if (texto.size() <= ancho) {
        return texto;
    }
    if (ancho <= 2) {
        return texto.substr(0, ancho);
    }
    return texto.substr(0, ancho - 2) + "..";
}

// Imprime los titulos de la tabla
void imprimirEncabezadoTabla() {
    cout << string(114, '=') << "\n";
    cout << left
         << setw(10) << "ID" << " | "
         << setw(19) << "Contenido" << " | "
         << setw(8)  << "Peso(kg)" << " | "
         << setw(3)  << "Pri" << " | "
         << setw(10) << "Fecha" << " | "
         << setw(24) << "Estado" << " | "
         << setw(22) << "Ruta" << "\n";
    cout << string(114, '-') << "\n";
}

// Imprime un paquete como una fila de la tabla
void imprimirFilaTabla(const Paquete& p) {
    string ruta = p.ciudad_origen + " -> " + p.ciudad_destino;
    cout << left
         << setw(10) << ajustarTexto(p.id_seguimiento, 10) << " | "
         << setw(19) << ajustarTexto(p.contenido, 19) << " | "
         << setw(8)  << fixed << setprecision(2) << p.peso << " | "
         << setw(3)  << p.prioridad << " | "
         << setw(10) << ajustarTexto(p.fecha_envio, 10) << " | "
         << setw(24) << ajustarTexto(estadoToString(p.estado), 24) << " | "
         << setw(22) << ajustarTexto(ruta, 22) << "\n";
}

// Imprime la linea final de la tabla
void imprimirPieTabla() {
    cout << string(114, '=') << "\n";
    cout << right;
}

// Recorrido inorden: izquierda, raiz, derecha
void mostrarInorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    mostrarInorden(raiz->izquierda);
    imprimirFilaTabla(raiz->dato);
    mostrarInorden(raiz->derecha);
}

// Recorrido preorden: raiz, izquierda, derecha
void mostrarPreorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    imprimirFilaTabla(raiz->dato);
    mostrarPreorden(raiz->izquierda);
    mostrarPreorden(raiz->derecha);
}

// Recorrido postorden: izquierda, derecha, raiz
void mostrarPostorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    mostrarPostorden(raiz->izquierda);
    mostrarPostorden(raiz->derecha);
    imprimirFilaTabla(raiz->dato);
}

// Carga los paquetes unicamente desde el archivo data/paquetes.txt
void cargarPaquetesPrueba() {
    if (inventarioCargado == true) {
        return;
    }
    inventarioCargado = true;

    cargarInventarioDesdeArchivo();
}

// Guarda todos los paquetes del arbol en data/paquetes.txt (separados por '|')
void guardarInventarioEnArchivo() {
    ofstream archivo(RUTA_PAQUETES);
    if (!archivo.is_open()) {
        return;
    }

    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    for (const Paquete& p : lista) {
        archivo << p.id_seguimiento << "|"
                << p.peso << "|"
                << p.contenido << "|"
                << p.prioridad << "|"
                << p.fecha_envio << "|"
                << static_cast<int>(p.estado) << "|"
                << p.ciudad_origen << "|"
                << p.ciudad_destino << "|"
                << p.punto_entrega << "|"
                << p.remitente.id_cliente << "|"
                << p.remitente.nombre << "|"
                << p.remitente.direccion << "|"
                << p.remitente.ciudad << "|"
                << p.remitente.cedula << "|"
                << p.remitente.telefono << "|"
                << p.destinatario.id_cliente << "|"
                << p.destinatario.nombre << "|"
                << p.destinatario.direccion << "|"
                << p.destinatario.ciudad << "|"
                << p.destinatario.cedula << "|"
                << p.destinatario.telefono << "|"
                << p.operador.id_operador << "|"
                << p.operador.nombre << "|"
                << p.operador.telefono << "|"
                << p.operador.placa_vehiculo << "|"
                << p.operador.ruta_asignada << "\n";
    }
    archivo.close();
}

// Carga los paquetes guardados desde data/paquetes.txt hacia el arbol ABB
void cargarInventarioDesdeArchivo() {
    ifstream archivo(RUTA_PAQUETES);
    if (!archivo.is_open()) {
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string pesoStr, prioStr, estadoStr;
        Paquete p;

        if (!getline(ss, p.id_seguimiento, '|')) continue;
        if (!getline(ss, pesoStr, '|')) continue;
        if (!getline(ss, p.contenido, '|')) continue;
        if (!getline(ss, prioStr, '|')) continue;
        if (!getline(ss, p.fecha_envio, '|')) continue;
        if (!getline(ss, estadoStr, '|')) continue;
        getline(ss, p.ciudad_origen, '|');
        getline(ss, p.ciudad_destino, '|');
        getline(ss, p.punto_entrega, '|');
        getline(ss, p.remitente.id_cliente, '|');
        getline(ss, p.remitente.nombre, '|');
        getline(ss, p.remitente.direccion, '|');
        getline(ss, p.remitente.ciudad, '|');
        getline(ss, p.remitente.cedula, '|');
        getline(ss, p.remitente.telefono, '|');
        getline(ss, p.destinatario.id_cliente, '|');
        getline(ss, p.destinatario.nombre, '|');
        getline(ss, p.destinatario.direccion, '|');
        getline(ss, p.destinatario.ciudad, '|');
        getline(ss, p.destinatario.cedula, '|');
        getline(ss, p.destinatario.telefono, '|');
        getline(ss, p.operador.id_operador, '|');
        getline(ss, p.operador.nombre, '|');
        getline(ss, p.operador.telefono, '|');
        getline(ss, p.operador.placa_vehiculo, '|');
        getline(ss, p.operador.ruta_asignada, '|');

        try {
            p.peso = stod(pesoStr);
            p.prioridad = stoi(prioStr);
            int est = stoi(estadoStr);
            if (est >= REGISTRADO && est <= ENTREGADO) {
                p.estado = static_cast<EstadoPaquete>(est);
            } else {
                p.estado = REGISTRADO;
            }
        } catch (...) {
            continue;
        }

        arbolPaquetes = insertar(arbolPaquetes, p);
    }
    archivo.close();
}

// Guarda los paquetes en un vector en orden ascendente
void recolectarInorden(Nodo* raiz, vector<Paquete>& lista) {
    if (raiz == nullptr) return;
    recolectarInorden(raiz->izquierda, lista);
    lista.push_back(raiz->dato);
    recolectarInorden(raiz->derecha, lista);
}

// Filtra los paquetes segun su estado actual
vector<Paquete> filtrarPorEstado(Nodo* raiz, EstadoPaquete estado) {
    vector<Paquete> todos;
    recolectarInorden(raiz, todos);

    vector<Paquete> filtrados;
    for (Paquete p : todos) {
        if (p.estado == estado) {
            filtrados.push_back(p);
        }
    }
    return filtrados;
}

// Cuenta cuantos paquetes hay en el arbol
int contarNodos(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    return 1 + contarNodos(raiz->izquierda) + contarNodos(raiz->derecha);
}

// Cuenta los nodos que no tienen hijos
int contarHojas(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    if (raiz->izquierda == nullptr && raiz->derecha == nullptr) return 1;
    return contarHojas(raiz->izquierda) + contarHojas(raiz->derecha);
}

// Calcula la altura maxima del arbol
int calcularAltura(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    int altIzq = calcularAltura(raiz->izquierda);
    int altDer = calcularAltura(raiz->derecha);
    return 1 + (altIzq > altDer ? altIzq : altDer);
}

// Libera la memoria de todos los nodos
void liberarArbol(Nodo* raiz) {
    if (raiz == nullptr) return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    delete raiz;
}

// Muestra el inventario completo en tabla desde el menu
void mostrarInorden() {
    cargarPaquetesPrueba();
    if (arbolPaquetes == nullptr) {
        cout << "No hay paquetes en el inventario.\n";
        return;
    }
    cout << "\n=== INVENTARIO DE PAQUETES (ORDENADO POR ID) ===\n";
    imprimirEncabezadoTabla();
    mostrarInorden(arbolPaquetes);
    imprimirPieTabla();
}

// Genera automaticamente el siguiente ID de seguimiento ("PKG-XXXX")
string generarSiguienteIdPaquete() {
    int numeroMayor = 1000;
    const string prefijo = "PKG-";

    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    for (const Paquete& p : lista) {
        if (p.id_seguimiento.compare(0, prefijo.size(), prefijo) == 0) {
            try {
                int numero = stoi(p.id_seguimiento.substr(prefijo.size()));
                if (numero > numeroMayor) {
                    numeroMayor = numero;
                }
            } catch (...) {
                // Ignora IDs con formato numerico invalido
            }
        }
    }

    ostringstream idNuevo;
    idNuevo << "PKG-" << setw(4) << setfill('0') << (numeroMayor + 1);
    return idNuevo.str();
}

// Pide los datos por consola e inserta un paquete nuevo
void menuInsertarPaquete() {
    cargarPaquetesPrueba();
    Paquete p;
    p.id_seguimiento = generarSiguienteIdPaquete();

    cout << "\n--- INSERTAR NUEVO PAQUETE ---\n";
    cout << " -> ID de seguimiento asignado automaticamente: " << p.id_seguimiento << "\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Contenido: ";
    getline(cin, p.contenido);
    cout << "Peso (kg): ";
    while (!(cin >> p.peso) || p.peso <= 0) {
        // Si el usuario escribe letras o un peso <= 0, limpiamos cin y pedimos de nuevo
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Ingrese un peso valido mayor a 0: ";
    }

    cout << "Prioridad (1: Alta, 2: Media, 3: Baja): ";
    while (!(cin >> p.prioridad) || p.prioridad < 1 || p.prioridad > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Ingrese una prioridad valida (1, 2 o 3): ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Fecha de envio (AAAA-MM-DD): ";
    getline(cin, p.fecha_envio);

    GrafoRutas grafo;
    string errorRed;
    if (grafo.cargarDesdeArchivo("data/red_ciudades.txt", errorRed) &&
        !grafo.obtenerCiudades().empty()) {
        const vector<string>& ciudades = grafo.obtenerCiudades();
        cout << "\n--- CIUDADES DISPONIBLES EN LA RED ---\n";
        for (size_t i = 0; i < ciudades.size(); i++) {
            cout << " " << (i + 1) << ". " << ciudades[i] << "\n";
        }

        int numOrigen = 0, numDestino = 0;
        cout << "Seleccione numero de ciudad origen: ";
        while (!(cin >> numOrigen) || numOrigen < 1 || numOrigen > static_cast<int>(ciudades.size())) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " [Error] Elija un numero del 1 al " << ciudades.size() << ": ";
        }

        cout << "Seleccione numero de ciudad destino: ";
        while (!(cin >> numDestino) || numDestino < 1 || numDestino > static_cast<int>(ciudades.size())) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " [Error] Elija un numero del 1 al " << ciudades.size() << ": ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        p.ciudad_origen = ciudades[numOrigen - 1];
        p.ciudad_destino = ciudades[numDestino - 1];

        const auto ruta = grafo.dijkstra(p.ciudad_origen, p.ciudad_destino, GrafoRutas::Criterio::Costo);
        if (!ruta.ciudades.empty()) {
            cout << " -> Ruta optima (" << ruta.distanciaTotal << " km) | Costo estimado: L "
                 << fixed << setprecision(2) << ruta.costoTotal << "\n";
        }
    } else {
        cout << "Ciudad origen: ";
        getline(cin, p.ciudad_origen);
        cout << "Ciudad destino: ";
        getline(cin, p.ciudad_destino);
    }

    cout << "Nombre del remitente: ";
    getline(cin, p.remitente.nombre);
    cout << "Nombre del destinatario: ";
    getline(cin, p.destinatario.nombre);
    p.estado = REGISTRADO;

    arbolPaquetes = insertar(arbolPaquetes, p);
    guardarInventarioEnArchivo();
    cout << "-> Operacion completada y guardada en " << RUTA_PAQUETES << ".\n";
}

// Pide un id y muestra el paquete si existe
void menuBuscarPaquete() {
    cargarPaquetesPrueba();
    string id;
    cout << "\n--- BUSCAR PAQUETE POR ID ---\n";
    cout << "Ingrese el ID de seguimiento: ";
    cin >> id;

    Nodo* encontrado = buscar(arbolPaquetes, id);
    if (encontrado != nullptr) {
        imprimirPaquete(encontrado->dato);
    } else {
        cout << "El paquete " << id << " no existe en el inventario.\n";
    }
}

// Muestra los paquetes entregados en tabla y elimina el id elegido
void menuEliminarPaquete() {
    cargarPaquetesPrueba();
    if (arbolPaquetes == nullptr) {
        cout << "No hay paquetes en el inventario.\n";
        return;
    }

    vector<Paquete> entregados = filtrarPorEstado(arbolPaquetes, ENTREGADO);
    cout << "\n--- PAQUETES ENTREGADOS LISTOS PARA BAJA ---\n";
    if (entregados.empty()) {
        cout << "No hay paquetes marcados como ENTREGADO para eliminar.\n";
        return;
    }

    imprimirEncabezadoTabla();
    for (Paquete p : entregados) {
        imprimirFilaTabla(p);
    }
    imprimirPieTabla();

    string id;
    cout << "Ingrese el ID del paquete a eliminar del arbol: ";
    cin >> id;

    Nodo* encontrado = buscar(arbolPaquetes, id);
    if (encontrado == nullptr) {
        cout << "No se encontro el paquete " << id << ".\n";
        return;
    }

    if (encontrado->dato.estado != ENTREGADO) {
        cout << " [Error] Solo se pueden dar de baja paquetes entregados. Estado actual: "
             << estadoToString(encontrado->dato.estado) << ".\n";
        return;
    }

    arbolPaquetes = eliminar(arbolPaquetes, id);
    guardarInventarioEnArchivo();
    cout << "-> Paquete " << id << " eliminado del inventario y actualizado en " << RUTA_PAQUETES << ".\n";
}

// Submenu para ver recorridos y datos del arbol
void menuReportesArbol() {
    cargarPaquetesPrueba();
    int op = 0;
    cout << "\n--- REPORTES Y RECORRIDOS DEL ARBOL ---\n";
    cout << "1. Recorrido Inorden (ordenado por ID)\n";
    cout << "2. Recorrido Preorden\n";
    cout << "3. Recorrido Postorden\n";
    cout << "4. Estadisticas del arbol (nodos, hojas, altura)\n";
    cout << "Seleccione una opcion: ";
    if (!(cin >> op)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Debe ingresar un numero valido.\n";
        return;
    }

    if (op == 1) {
        cout << "\n=== RECORRIDO INORDEN ===\n";
        imprimirEncabezadoTabla();
        mostrarInorden(arbolPaquetes);
        imprimirPieTabla();
    } else if (op == 2) {
        cout << "\n=== RECORRIDO PREORDEN ===\n";
        imprimirEncabezadoTabla();
        mostrarPreorden(arbolPaquetes);
        imprimirPieTabla();
    } else if (op == 3) {
        cout << "\n=== RECORRIDO POSTORDEN ===\n";
        imprimirEncabezadoTabla();
        mostrarPostorden(arbolPaquetes);
        imprimirPieTabla();
    } else if (op == 4) {
        cout << "Total de paquetes (nodos): " << contarNodos(arbolPaquetes) << "\n";
        cout << "Nodos hoja: " << contarHojas(arbolPaquetes) << "\n";
        cout << "Altura del arbol: " << calcularAltura(arbolPaquetes) << "\n";
    } else {
        cout << "Opcion invalida.\n";
    }
}