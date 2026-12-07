#include "../include/inventario.h"
<<<<<<< HEAD

=======
#include "../include/GrafoRutas.h"
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

<<<<<<< HEAD
=======
// Raiz del arbol, ruta del archivo .txt y bandera de carga inicial
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
Nodo* arbolPaquetes = nullptr;
bool inventarioCargado = false;
const string RUTA_PAQUETES = "data/paquetes.txt";

// Lee los operadores registrados en data/usuarios.txt (incluyendo los creados en el menu)
static vector<Operador> obtenerOperadoresDisponibles() {
    vector<Operador> lista;
    ifstream archivo("data/usuarios.txt");

    if (archivo.is_open()) {
        string linea;
        while (getline(archivo, linea)) {
            if (!linea.empty() && linea.back() == '\r') {
                linea.pop_back();
            }
            if (linea.empty()) continue;

            stringstream ss(linea);
            string user, pass, nombre, rolStr, idOp;
            getline(ss, user, ',');
            getline(ss, pass, ',');
            getline(ss, nombre, ',');
            getline(ss, rolStr, ',');
            getline(ss, idOp, ',');

            if (rolStr == "OPERADOR" && !idOp.empty()) {
                lista.push_back(Operador(idOp, nombre, "", "N/A", "N/A"));
            }
        }
        archivo.close();
    }

    if (lista.empty()) {
        lista.push_back(Operador("OP-101", "Carlos Lopez", "9900-1122", "HND-4521", "N/A"));
        lista.push_back(Operador("OP-102", "Mario Gomez", "9811-2233", "HND-7788", "N/A"));
    }

    return lista;
}

// Muestra los operadores disponibles y permite elegir uno por numero
static bool seleccionarOperador(Operador& seleccionado) {
    vector<Operador> operadores = obtenerOperadoresDisponibles();
    cout << "Operadores disponibles:\n";
    for (size_t i = 0; i < operadores.size(); i++) {
        cout << " " << (i + 1) << ". [" << operadores[i].id_operador << "] "
             << operadores[i].nombre << "\n";
    }
    cout << " 0. Sin asignar\n";
    cout << "Seleccione operador: ";

    int op = 0;
    while (!(cin >> op) || op < 0 || op > static_cast<int>(operadores.size())) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Opcion invalida. Intente de nuevo: ";
    }

    if (op == 0) {
        return false;
    }

    seleccionado = operadores[op - 1];
    return true;
}

static const string RUTA_PAQUETES = "data/paquetes.csv";

Nodo* crearNodo(const Paquete& p) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = p;
    nuevo->izquierda = nullptr;
    nuevo->derecha = nullptr;
    return nuevo;
}

Nodo* insertar(Nodo* raiz, const Paquete& p) {
    if (raiz == nullptr) {
        return crearNodo(p);
    }

    if (p.id_seguimiento < raiz->dato.id_seguimiento) {
        raiz->izquierda = insertar(raiz->izquierda, p);
    } else if (p.id_seguimiento > raiz->dato.id_seguimiento) {
        raiz->derecha = insertar(raiz->derecha, p);
    } else {
        cout << "Aviso: Ya existe un paquete con el ID "
             << p.id_seguimiento << ".\n";
    }

    return raiz;
}

Nodo* buscar(Nodo* raiz, const string& id) {
    if (raiz == nullptr || raiz->dato.id_seguimiento == id) {
        return raiz;
    }

    if (id < raiz->dato.id_seguimiento) {
        return buscar(raiz->izquierda, id);
    }
    return buscar(raiz->derecha, id);
}

Nodo* encontrarMinimo(Nodo* raiz) {
    while (raiz != nullptr && raiz->izquierda != nullptr) {
        raiz = raiz->izquierda;
    }
    return raiz;
}

Nodo* eliminar(Nodo* raiz, const string& id) {
    if (raiz == nullptr) {
        return nullptr;
    }

    if (id < raiz->dato.id_seguimiento) {
        raiz->izquierda = eliminar(raiz->izquierda, id);
    } else if (id > raiz->dato.id_seguimiento) {
        raiz->derecha = eliminar(raiz->derecha, id);
    } else {
        if (raiz->izquierda == nullptr && raiz->derecha == nullptr) {
            delete raiz;
            return nullptr;
        }

        if (raiz->izquierda == nullptr) {
            Nodo* temp = raiz->derecha;
            delete raiz;
            return temp;
        }

        if (raiz->derecha == nullptr) {
            Nodo* temp = raiz->izquierda;
            delete raiz;
            return temp;
        }

        Nodo* sucesor = encontrarMinimo(raiz->derecha);
        raiz->dato = sucesor->dato;
        raiz->derecha = eliminar(raiz->derecha, sucesor->dato.id_seguimiento);
    }

    return raiz;
}

<<<<<<< HEAD
=======
// Calcula el cobro estimado del paquete segun tarifa base, peso y prioridad
double calcularCobro(const Paquete& p) {
    double tarifaBase = 100.0;
    double costoPeso = p.peso * 25.0;
    double recargoPrioridad = 0.0;

    if (p.prioridad == 1) {
        recargoPrioridad = 100.0;
    } else if (p.prioridad == 2) {
        recargoPrioridad = 50.0;
    }

    return tarifaBase + costoPeso + recargoPrioridad;
}

// Reutiliza la funcion central mostrarInfoPaquete() de Paquete.h para ver un paquete a detalle
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
void imprimirPaquete(const Paquete& p) {
    mostrarInfoPaquete(p);
    cout << " Total a cobrar:    L. " << fixed << setprecision(2) << calcularCobro(p) << "\n";
    cout << "============================================================\n";
}

static string ajustarTexto(const string& texto, size_t ancho) {
    if (texto.size() <= ancho) {
        return texto;
    }
    if (ancho <= 2) {
        return texto.substr(0, ancho);
    }
    return texto.substr(0, ancho - 2) + "..";
}

void imprimirEncabezadoTabla() {
    cout << string(120, '=') << "\n";
    cout << left
         << setw(10) << "ID" << " | "
         << setw(19) << "Contenido" << " | "
<<<<<<< HEAD
         << setw(8) << "Peso(kg)" << " | "
         << setw(3) << "Pri" << " | "
=======
         << setw(8)  << "Peso(kg)" << " | "
         << setw(9)  << "Prioridad" << " | "
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
         << setw(10) << "Fecha" << " | "
         << setw(24) << "Estado" << " | "
         << setw(22) << "Ruta" << "\n";
    cout << string(120, '-') << "\n";
}

void imprimirFilaTabla(const Paquete& p) {
    const string ruta = p.ciudad_origen + " -> " + p.ciudad_destino;

    cout << left
         << setw(10) << ajustarTexto(p.id_seguimiento, 10) << " | "
         << setw(19) << ajustarTexto(p.contenido, 19) << " | "
<<<<<<< HEAD
         << setw(8) << fixed << setprecision(2) << p.peso << " | "
         << setw(3) << p.prioridad << " | "
=======
         << setw(8)  << fixed << setprecision(2) << p.peso << " | "
         << setw(9)  << ajustarTexto(prioridadToString(p.prioridad), 9) << " | "
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
         << setw(10) << ajustarTexto(p.fecha_envio, 10) << " | "
         << setw(24) << ajustarTexto(estadoToString(p.estado), 24) << " | "
         << setw(22) << ajustarTexto(ruta, 22) << "\n";
}

void imprimirPieTabla() {
    cout << string(120, '=') << "\n";
    cout << right;
}

void mostrarInorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    mostrarInorden(raiz->izquierda);
    imprimirFilaTabla(raiz->dato);
    mostrarInorden(raiz->derecha);
}

void mostrarPreorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    imprimirFilaTabla(raiz->dato);
    mostrarPreorden(raiz->izquierda);
    mostrarPreorden(raiz->derecha);
}

void mostrarPostorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    mostrarPostorden(raiz->izquierda);
    mostrarPostorden(raiz->derecha);
    imprimirFilaTabla(raiz->dato);
}

<<<<<<< HEAD
static vector<string> separarCamposCSV(const string& linea) {
    vector<string> campos;
    string campo;
    bool dentroDeComillas = false;

    for (size_t i = 0; i < linea.size(); ++i) {
        const char caracter = linea[i];

        if (caracter == '"') {
            if (dentroDeComillas &&
                i + 1 < linea.size() &&
                linea[i + 1] == '"') {
                campo += '"';
                ++i;
            } else {
                dentroDeComillas = !dentroDeComillas;
            }
        } else if (caracter == ',' && !dentroDeComillas) {
            campos.push_back(campo);
            campo.clear();
        } else {
            campo += caracter;
        }
=======
// Carga los paquetes unicamente desde el archivo data/paquetes.txt
void cargarPaquetesPrueba() {
    if (inventarioCargado == true) {
        return;
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
    }

<<<<<<< HEAD
    campos.push_back(campo);
    return campos;
}

static string escaparCampoCSV(const string& valor) {
    if (valor.find_first_of(",\"\r\n") == string::npos) {
        return valor;
    }

    string resultado = "\"";
    for (char caracter : valor) {
        if (caracter == '"') {
            resultado += '"';
        }
        resultado += caracter;
    }
    resultado += '"';
    return resultado;
}

static string estadoParaCSV(EstadoPaquete estado) {
    switch (estado) {
        case REGISTRADO:
            return "REGISTRADO";
        case EN_TRANSITO:
            return "EN_TRANSITO";
        case ENTREGADO:
            return "ENTREGADO";
    }
    return "REGISTRADO";
}

bool guardarInventarioEnArchivo() {
    ofstream archivo(RUTA_PAQUETES);
    if (!archivo.is_open()) {
        cerr << "No se pudo guardar " << RUTA_PAQUETES << ".\n";
        return false;
    }

    archivo
        << "ID_PAQUETE,PESO,CONTENIDO,PRIORIDAD,FECHA,ESTADO,ORIGEN,DESTINO,"
        << "ID_REMITENTE,NOMBRE_REMITENTE,TELEFONO_REMITENTE,"
        << "DIRECCION_REMITENTE,CIUDAD_REMITENTE,ID_DESTINATARIO,"
        << "NOMBRE_DESTINATARIO,TELEFONO_DESTINATARIO,"
        << "DIRECCION_DESTINATARIO,CIUDAD_DESTINATARIO,ID_OPERADOR,"
        << "NOMBRE_OPERADOR,ID_VEHICULO,PLACA,RUTA_ASIGNADA,"
        << "PUNTO_ENTREGA,DISTANCIA_KM,COSTO\n";

    vector<Paquete> paquetes;
    recolectarInorden(arbolPaquetes, paquetes);

    for (const Paquete& p : paquetes) {
        const vector<string> campos = {
            p.id_seguimiento,
            to_string(p.peso),
            p.contenido,
            to_string(p.prioridad),
            p.fecha_envio,
            estadoParaCSV(p.estado),
            p.ciudad_origen,
            p.ciudad_destino,
            p.remitente.id_cliente,
            p.remitente.nombre,
            p.remitente.telefono,
            p.remitente.direccion,
            p.remitente.ciudad,
            p.destinatario.id_cliente,
            p.destinatario.nombre,
            p.destinatario.telefono,
            p.destinatario.direccion,
            p.destinatario.ciudad,
            p.operador.id_operador,
            p.operador.nombre,
            p.operador.id_vehiculo,
            p.operador.placa_vehiculo,
            p.operador.ruta_asignada,
            p.punto_entrega,
            to_string(p.distancia),
            to_string(p.costo)
        };

        for (size_t i = 0; i < campos.size(); ++i) {
            if (i != 0) archivo << ',';
            archivo << escaparCampoCSV(campos[i]);
        }
        archivo << '\n';
    }

    return archivo.good();
}

void cargarPaquetesPrueba() {
    if (inventarioCargado) {
        return;
    }

    ifstream archivo(RUTA_PAQUETES);
    if (!archivo.is_open()) {
        archivo.open("../data/paquetes.csv");
    }

    if (!archivo.is_open()) {
        cout << "No se pudo abrir data/paquetes.csv\n";
=======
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
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
        return;
    }

    string linea;
<<<<<<< HEAD
    bool primeraFila = true;

    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            continue;
        }

        vector<string> campo = separarCamposCSV(linea);

        if (primeraFila) {
            primeraFila = false;
            if (!campo.empty() && campo[0] == "ID_PAQUETE") {
                continue;
            }
        }

        if (campo.size() != 26) {
            cout << "Fila ignorada: se esperaban 26 columnas y se encontraron "
                 << campo.size() << ".\n";
            continue;
        }

        Paquete p;
        p.id_seguimiento = campo[0];

        try {
            p.peso = stod(campo[1]);
            p.prioridad = stoi(campo[3]);
            p.distancia = stod(campo[24]);
            p.costo = stod(campo[25]);
        } catch (const exception&) {
            cout << "Fila ignorada por datos numéricos inválidos: "
                 << p.id_seguimiento << "\n";
            continue;
        }

        p.contenido = campo[2];
        p.fecha_envio = campo[4];

        if (campo[5] == "REGISTRADO") {
            p.estado = REGISTRADO;
        } else if (campo[5] == "EN_TRANSITO") {
            p.estado = EN_TRANSITO;
        } else if (campo[5] == "ENTREGADO") {
            p.estado = ENTREGADO;
        } else {
            cout << "Fila ignorada: estado desconocido para "
                 << p.id_seguimiento << ".\n";
            continue;
        }

        p.ciudad_origen = campo[6];
        p.ciudad_destino = campo[7];

        p.remitente.id_cliente = campo[8];
        p.remitente.nombre = campo[9];
        p.remitente.telefono = campo[10];
        p.remitente.direccion = campo[11];
        p.remitente.ciudad = campo[12];

        p.destinatario.id_cliente = campo[13];
        p.destinatario.nombre = campo[14];
        p.destinatario.telefono = campo[15];
        p.destinatario.direccion = campo[16];
        p.destinatario.ciudad = campo[17];

        p.operador.id_operador = campo[18];
        p.operador.nombre = campo[19];
        p.operador.id_vehiculo = campo[20];
        p.operador.placa_vehiculo = campo[21];
        p.operador.ruta_asignada = campo[22];
        p.operador.en_servicio = !campo[18].empty();

        p.punto_entrega = campo[23];

        arbolPaquetes = insertar(arbolPaquetes, p);
    }

    inventarioCargado = true;
=======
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
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
}

void recolectarInorden(Nodo* raiz, vector<Paquete>& lista) {
    if (raiz == nullptr) return;
    recolectarInorden(raiz->izquierda, lista);
    lista.push_back(raiz->dato);
    recolectarInorden(raiz->derecha, lista);
}

vector<Paquete> filtrarPorEstado(Nodo* raiz, EstadoPaquete estado) {
    vector<Paquete> todos;
    recolectarInorden(raiz, todos);

    vector<Paquete> filtrados;
    for (const Paquete& p : todos) {
        if (p.estado == estado) {
            filtrados.push_back(p);
        }
    }
    return filtrados;
}

<<<<<<< HEAD
=======
// Filtra los paquetes dentro de un rango de fechas (AAAA-MM-DD)
vector<Paquete> filtrarPorFecha(Nodo* raiz, const string& fechaInicio, const string& fechaFin) {
    vector<Paquete> todos;
    recolectarInorden(raiz, todos);

    vector<Paquete> filtrados;
    for (Paquete p : todos) {
        if (p.fecha_envio >= fechaInicio && p.fecha_envio <= fechaFin) {
            filtrados.push_back(p);
        }
    }
    return filtrados;
}

// Filtra los paquetes asignados a un id de operador
vector<Paquete> filtrarPorOperador(Nodo* raiz, const string& idOperador) {
    vector<Paquete> todos;
    recolectarInorden(raiz, todos);

    vector<Paquete> filtrados;
    for (Paquete p : todos) {
        if (p.operador.id_operador == idOperador) {
            filtrados.push_back(p);
        }
    }
    return filtrados;
}

// Cuenta cuantos paquetes hay en el arbol
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
int contarNodos(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    return 1 + contarNodos(raiz->izquierda) + contarNodos(raiz->derecha);
}

int contarHojas(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    if (raiz->izquierda == nullptr && raiz->derecha == nullptr) return 1;
    return contarHojas(raiz->izquierda) + contarHojas(raiz->derecha);
}

int calcularAltura(Nodo* raiz) {
    if (raiz == nullptr) return 0;
    const int alturaIzquierda = calcularAltura(raiz->izquierda);
    const int alturaDerecha = calcularAltura(raiz->derecha);
    return 1 + (alturaIzquierda > alturaDerecha
                    ? alturaIzquierda
                    : alturaDerecha);
}

void liberarArbol(Nodo* raiz) {
    if (raiz == nullptr) return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    delete raiz;
}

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

string generarSiguienteIdPaquete() {
    int numeroMayor = 1000;
    const string prefijo = "PKG-";

    vector<Paquete> paquetes;
    recolectarInorden(arbolPaquetes, paquetes);

    for (const Paquete& p : paquetes) {
        if (p.id_seguimiento.compare(0, prefijo.size(), prefijo) == 0) {
            try {
                const int numero = stoi(p.id_seguimiento.substr(prefijo.size()));
                if (numero > numeroMayor) {
                    numeroMayor = numero;
                }
            } catch (...) {
                // Ignora IDs con formato numérico inválido.
            }
        }
    }

    ostringstream idNuevo;
    idNuevo << "PKG-" << setw(4) << setfill('0') << numeroMayor + 1;
    return idNuevo.str();
}

void menuInsertarPaquete() {
    cargarPaquetesPrueba();

    Paquete p;
    p.id_seguimiento = generarSiguienteIdPaquete();

    cout << "\n--- INSERTAR NUEVO PAQUETE ---\n";
    cout << "ID asignado: " << p.id_seguimiento << "\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Contenido: ";
    getline(cin, p.contenido);

    cout << "Peso (kg): ";
    while (!(cin >> p.peso) || p.peso <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Peso inválido; ingrese un valor mayor a 0: ";
    }

    cout << "Prioridad (1 alta, 2 media, 3 baja): ";
    while (!(cin >> p.prioridad) || p.prioridad < 1 || p.prioridad > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Prioridad inválida; ingrese 1, 2 o 3: ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Fecha (AAAA-MM-DD): ";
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

    cout << "\n--- DATOS DEL REMITENTE (QUIEN ENVIA) ---\n";
    cout << "Nombre del remitente: ";
    getline(cin, p.remitente.nombre);
    cout << "Numero de identidad del remitente: ";
    getline(cin, p.remitente.cedula);
    cout << "Telefono del remitente: ";
    getline(cin, p.remitente.telefono);
    p.remitente.ciudad = p.ciudad_origen;

    cout << "\n--- DATOS DEL DESTINATARIO (QUIEN RECIBE) ---\n";
    cout << "Nombre del destinatario: ";
    getline(cin, p.destinatario.nombre);
<<<<<<< HEAD
    cout << "Punto de entrega: ";
    getline(cin, p.punto_entrega);

    p.estado = REGISTRADO;

    arbolPaquetes = insertar(arbolPaquetes, p);
    if (!guardarInventarioEnArchivo()) {
        arbolPaquetes = eliminar(arbolPaquetes, p.id_seguimiento);
        cout << "No se pudo guardar el paquete; registro cancelado.\n";
        return;
    }

    cout << "Paquete guardado en data/paquetes.csv.\n";
}

=======
    cout << "Numero de identidad del destinatario: ";
    getline(cin, p.destinatario.cedula);
    cout << "Telefono del destinatario: ";
    getline(cin, p.destinatario.telefono);
    cout << "Direccion / Punto de entrega: ";
    getline(cin, p.punto_entrega);
    p.destinatario.direccion = p.punto_entrega;
    p.destinatario.ciudad = p.ciudad_destino;

    Operador opElegido;
    if (seleccionarOperador(opElegido)) {
        opElegido.ruta_asignada = p.ciudad_origen + " -> " + p.ciudad_destino;
        p.operador = opElegido;
        p.estado = EN_TRANSITO;
    } else {
        p.estado = REGISTRADO;
    }

    arbolPaquetes = insertar(arbolPaquetes, p);
    guardarInventarioEnArchivo();
    cout << "-> Operacion completada y guardada en " << RUTA_PAQUETES
         << ". Total a cobrar: L. " << fixed << setprecision(2) << calcularCobro(p) << "\n";
}

// Pide un id, muestra el paquete y permite asignarle o cambiarle operador
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
void menuBuscarPaquete() {
    cargarPaquetesPrueba();

    string id;
    cout << "\n--- BUSCAR PAQUETE POR ID ---\n";
    cout << "Ingrese el ID de seguimiento: ";
    cin >> id;

    Nodo* encontrado = buscar(arbolPaquetes, id);
    if (encontrado != nullptr) {
        imprimirPaquete(encontrado->dato);

        if (encontrado->dato.estado != ENTREGADO) {
            int cambiar = 0;
            cout << "Desea asignar o cambiar operador? (1: Si, 0: No): ";
            if (cin >> cambiar && cambiar == 1) {
                Operador opElegido;
                if (seleccionarOperador(opElegido)) {
                    opElegido.ruta_asignada = encontrado->dato.ciudad_origen + " -> " + encontrado->dato.ciudad_destino;
                    encontrado->dato.operador = opElegido;
                    encontrado->dato.estado = EN_TRANSITO;
                    guardarInventarioEnArchivo();
                    cout << "-> Operador asignado correctamente.\n";
                } else {
                    encontrado->dato.operador = Operador();
                    encontrado->dato.estado = REGISTRADO;
                    guardarInventarioEnArchivo();
                    cout << "-> Paquete dejado sin asignar.\n";
                }
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    } else {
        cout << "El paquete " << id << " no existe en el inventario.\n";
    }
}

void menuEliminarPaquete() {
    cargarPaquetesPrueba();

    if (arbolPaquetes == nullptr) {
        cout << "No hay paquetes en el inventario.\n";
        return;
    }

    vector<Paquete> entregados = filtrarPorEstado(arbolPaquetes, ENTREGADO);
    if (entregados.empty()) {
        cout << "No hay paquetes entregados para eliminar.\n";
        return;
    }

    cout << "\n--- PAQUETES ENTREGADOS LISTOS PARA BAJA ---\n";
    imprimirEncabezadoTabla();
    for (const Paquete& p : entregados) {
        imprimirFilaTabla(p);
    }
    imprimirPieTabla();

    string id;
    cout << "Ingrese el ID del paquete a eliminar: ";
    cin >> id;

    Nodo* encontrado = buscar(arbolPaquetes, id);
    if (encontrado == nullptr) {
        cout << "No se encontró el paquete " << id << ".\n";
        return;
    }

    if (encontrado->dato.estado != ENTREGADO) {
        cout << "Solo se pueden eliminar paquetes entregados.\n";
        return;
    }

    arbolPaquetes = eliminar(arbolPaquetes, id);
<<<<<<< HEAD
    if (!guardarInventarioEnArchivo()) {
        cout << "Aviso: no se pudo actualizar data/paquetes.csv.\n";
=======
    guardarInventarioEnArchivo();
    cout << "-> Paquete " << id << " eliminado del inventario y actualizado en " << RUTA_PAQUETES << ".\n";
}

// Submenu para ver recorridos, filtros y datos del arbol
void menuReportesArbol() {
    cargarPaquetesPrueba();
    if (arbolPaquetes == nullptr) {
        cout << "No hay paquetes en el inventario.\n";
        return;
    }

    int op = 0;
    cout << "\n--- REPORTES Y RECORRIDOS DEL ARBOL ---\n";
    cout << "1. Recorrido Inorden (ordenado por ID)\n";
    cout << "2. Recorrido Preorden\n";
    cout << "3. Recorrido Postorden\n";
    cout << "4. Estadisticas del arbol (nodos, hojas, altura)\n";
    cout << "5. Filtrar paquetes por estado\n";
    cout << "6. Filtrar paquetes por rango de fechas\n";
    cout << "7. Filtrar paquetes por operador\n";
    cout << "Seleccione una opcion: ";
    if (!(cin >> op)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Debe ingresar un numero valido.\n";
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
        return;
    }

    cout << "Paquete eliminado y CSV actualizado.\n";
}

void menuReportesArbol() {
    cargarPaquetesPrueba();

    if (arbolPaquetes == nullptr) {
        cout << "No hay paquetes en el inventario.\n";
        return;
    }

    int opcion = 0;
    cout << "\n--- REPORTES Y RECORRIDOS DEL ARBOL ---\n"
         << "1. Recorrido Inorden\n"
         << "2. Recorrido Preorden\n"
         << "3. Recorrido Postorden\n"
         << "4. Estadísticas del árbol\n"
         << "Seleccione una opción: ";

    if (!(cin >> opcion)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Debe ingresar un número válido.\n";
        return;
    }

    if (opcion == 1) {
        imprimirEncabezadoTabla();
        mostrarInorden(arbolPaquetes);
        imprimirPieTabla();
    } else if (opcion == 2) {
        imprimirEncabezadoTabla();
        mostrarPreorden(arbolPaquetes);
        imprimirPieTabla();
    } else if (opcion == 3) {
        imprimirEncabezadoTabla();
        mostrarPostorden(arbolPaquetes);
        imprimirPieTabla();
    } else if (opcion == 4) {
        cout << "Total de paquetes: " << contarNodos(arbolPaquetes) << "\n";
        cout << "Nodos hoja: " << contarHojas(arbolPaquetes) << "\n";
<<<<<<< HEAD
        cout << "Altura del árbol: " << calcularAltura(arbolPaquetes) << "\n";
=======
        cout << "Altura del arbol: " << calcularAltura(arbolPaquetes) << "\n";
    } else if (op == 5) {
        int est = 0;
        cout << "Estado (1: Registrado, 2: En Transito, 3: Entregado): ";
        if (!(cin >> est) || est < 1 || est > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " [Error] Estado invalido.\n";
            return;
        }
        EstadoPaquete buscado = REGISTRADO;
        if (est == 2) buscado = EN_TRANSITO;
        else if (est == 3) buscado = ENTREGADO;

        vector<Paquete> lista = filtrarPorEstado(arbolPaquetes, buscado);
        if (lista.empty()) {
            cout << "No hay paquetes con ese estado.\n";
        } else {
            imprimirEncabezadoTabla();
            for (const Paquete& p : lista) {
                imprimirFilaTabla(p);
            }
            imprimirPieTabla();
        }
    } else if (op == 6) {
        string inicio, fin;
        cout << "Fecha inicio (AAAA-MM-DD): ";
        cin >> inicio;
        cout << "Fecha fin (AAAA-MM-DD): ";
        cin >> fin;

        vector<Paquete> lista = filtrarPorFecha(arbolPaquetes, inicio, fin);
        if (lista.empty()) {
            cout << "No hay paquetes en ese rango de fechas.\n";
        } else {
            imprimirEncabezadoTabla();
            for (const Paquete& p : lista) {
                imprimirFilaTabla(p);
            }
            imprimirPieTabla();
        }
    } else if (op == 7) {
        Operador opElegido;
        string idOp = "OP-000";
        if (seleccionarOperador(opElegido)) {
            idOp = opElegido.id_operador;
        }
        vector<Paquete> lista = filtrarPorOperador(arbolPaquetes, idOp);
        if (lista.empty()) {
            cout << "No hay paquetes para ese operador.\n";
        } else {
            imprimirEncabezadoTabla();
            for (const Paquete& p : lista) {
                imprimirFilaTabla(p);
            }
            imprimirPieTabla();
        }
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
    } else {
        cout << "Opción inválida.\n";
    }
}