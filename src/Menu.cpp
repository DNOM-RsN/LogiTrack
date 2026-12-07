#include "../include/Menu.h"
#include "../include/GrafoRutas.h"
#include "../include/Login.h"
#include "../include/Ordenamiento.h"
#include "../include/Registro.h"
#include "../include/TablaHash.h"
#include "../include/inventario.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Declarada aquí para que Menu.cpp también funcione si inventario.h aún
// no contiene esta declaración.
bool guardarInventarioEnArchivo();

static int leerOpcionMenu(const string& mensaje) {
    int valor = 0;
    cout << mensaje;

    while (!(cin >> valor)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " [Error] Entrada inválida. Ingrese un número: ";
    }

    return valor;
}

static string leerCampo(const string& mensaje) {
    string valor;

    while (true) {
        cout << mensaje;

        if (!getline(cin >> ws, valor)) {
            return "";
        }

        if (valor.find('|') == string::npos) {
            return valor;
        }

        cout << "No se permite el carácter |. Intente de nuevo.\n";
    }
}

static string escaparCampoCSVMenu(const string& valor) {
    if (valor.find_first_of(",\"\r\n") == string::npos) {
        return valor;
    }

    string resultado = "\"";
    for (char caracter : valor) {
        if (caracter == '"') resultado += '"';
        resultado += caracter;
    }
    resultado += '"';
    return resultado;
}

static bool guardarClientes(const vector<Cliente>& clientes) {
    ofstream archivo("data/clientes.txt");
    if (!archivo.is_open()) {
        cout << "No se pudo guardar data/clientes.txt\n";
        return false;
    }

    for (const Cliente& cliente : clientes) {
        archivo << cliente.id_cliente << '|'
                << cliente.nombre << '|'
                << cliente.direccion << '|'
                << cliente.ciudad << '|'
                << cliente.cedula << '|'
                << cliente.telefono << '\n';
    }

    return archivo.good();
}

static vector<Cliente> cargarClientes() {
    vector<Cliente> clientes;
    ifstream archivo("data/clientes.txt");
    string linea;

    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();

        stringstream fila(linea);
        string campos[6];

        for (int i = 0; i < 6; ++i) {
            if (!getline(fila, campos[i], '|')) break;
        }

        if (!campos[0].empty()) {
            clientes.emplace_back(
                campos[0], campos[1], campos[2], campos[3], campos[4], campos[5]);
        }
    }

    cargarPaquetesPrueba();

    vector<Paquete> paquetes;
    recolectarInorden(arbolPaquetes, paquetes);
    bool huboCambios = false;

    for (const Paquete& paquete : paquetes) {
        const Cliente datos[] = {paquete.remitente, paquete.destinatario};

        for (const Cliente& cliente : datos) {
            if (cliente.id_cliente.empty()) continue;

            const auto existente = find_if(
                clientes.begin(), clientes.end(),
                [&](const Cliente& guardado) {
                    return guardado.id_cliente == cliente.id_cliente;
                });

            if (existente == clientes.end()) {
                clientes.push_back(cliente);
                huboCambios = true;
            }
        }
    }

    if (huboCambios) guardarClientes(clientes);
    return clientes;
}

static int mayorSufijoCliente(const vector<Cliente>& clientes, char tipo) {
    int mayor = 0;
    const string prefijo = string("CLI-") + tipo + "-";

    for (const Cliente& cliente : clientes) {
        if (cliente.id_cliente.compare(0, prefijo.size(), prefijo) != 0) {
            continue;
        }
        try {
            mayor = max(
                mayor,
                stoi(cliente.id_cliente.substr(prefijo.size())));
        } catch (...) {
            // Ignora identificadores con sufijo no numérico.
        }
    }

    return mayor;
}

static string crearIdCliente(char tipo, int numero) {
    ostringstream id;
    id << "CLI-" << tipo << "-" << setw(5) << setfill('0') << numero;
    return id.str();
}

static bool agregarClienteSiNoExiste(
    vector<Cliente>& clientes,
    const Cliente& cliente) {

    const auto existente = find_if(
        clientes.begin(), clientes.end(),
        [&](const Cliente& actual) {
            return actual.id_cliente == cliente.id_cliente;
        });

    if (existente != clientes.end()) return true;
    clientes.push_back(cliente);
    return true;
}

static void guardarClientesDePaquete(const Paquete& paquete) {
    vector<Cliente> clientes = cargarClientes();
    agregarClienteSiNoExiste(clientes, paquete.remitente);
    agregarClienteSiNoExiste(clientes, paquete.destinatario);
    guardarClientes(clientes);
}

static void menuOrdenamiento() {
    cargarPaquetesPrueba();

    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    if (lista.empty()) {
        cout << "No hay paquetes para ordenar.\n";
        return;
    }

    int opcion = 0;
    do {
        cout << "\n--- ORDENAMIENTO POR PESO ---\n"
             << "1. Ordenar con Burbuja\n"
             << "2. Ordenar con QuickSort\n"
             << "3. Comparar tiempos\n"
             << "0. Volver\n";

        opcion = leerOpcionMenu("Seleccione una opción: ");

        if (opcion == 1 || opcion == 2) {
            vector<Paquete> copia = lista;
            if (opcion == 1) {
                ordenarBurbuja(copia);
                cout << "Paquetes ordenados con Burbuja:\n";
            } else {
                ordenarQuickSort(copia);
                cout << "Paquetes ordenados con QuickSort:\n";
            }

            for (const Paquete& p : copia) {
                cout << p.id_seguimiento << " | " << p.peso
                     << " kg | " << p.contenido << " | "
                     << estadoToString(p.estado) << '\n';
            }
        } else if (opcion == 3) {
            compararTiempos(lista);
        } else if (opcion != 0) {
            cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

static void menuBusquedaClientes() {
    vector<Cliente> clientes = cargarClientes();
    TablaHash tabla;

    sort(clientes.begin(), clientes.end(),
         [](const Cliente& a, const Cliente& b) {
             return a.id_cliente < b.id_cliente;
         });

    for (const Cliente& cliente : clientes) {
        tabla.insertar(cliente);
    }

    string id = leerCampo("ID del cliente: ");
    Cliente* encontrado = tabla.buscar(id);
    const int indice = busquedaBinariaCliente(clientes, id);

    if (encontrado == nullptr || indice == -1) {
        cout << "No se encontró el cliente " << id << ".\n";
        return;
    }

    cout << "\nID:        " << encontrado->id_cliente
         << "\nNombre:    " << encontrado->nombre
         << "\nCiudad:    " << encontrado->ciudad
         << "\nDirección: " << encontrado->direccion
         << "\nTeléfono:  " << encontrado->telefono << "\n";
}

static void menuGestionClientes() {
    vector<Cliente> clientes = cargarClientes();
    int opcion = 0;

    do {
        cout << "\n--- GESTIÓN DE CLIENTES ---\n"
             << "1. Listar clientes\n"
             << "2. Buscar cliente por ID\n"
             << "3. Registrar cliente\n"
             << "0. Volver\n";

        opcion = leerOpcionMenu("Seleccione una opción: ");

        if (opcion == 1) {
            if (clientes.empty()) {
                cout << "No hay clientes registrados.\n";
                continue;
            }

            for (const Cliente& cliente : clientes) {
                cout << "\nID:        " << cliente.id_cliente
                     << "\nNombre:    " << cliente.nombre
                     << "\nDirección: " << cliente.direccion
                     << "\nCiudad:    " << cliente.ciudad
                     << "\nCédula:    " << cliente.cedula
                     << "\nTeléfono:  " << cliente.telefono << "\n";
            }
        } else if (opcion == 2) {
            string id = leerCampo("ID del cliente: ");
            TablaHash tabla;
            for (const Cliente& cliente : clientes) tabla.insertar(cliente);

            Cliente* encontrado = tabla.buscar(id);
            if (encontrado == nullptr) {
                cout << "No se encontró el cliente " << id << ".\n";
            } else {
                cout << "\nID:        " << encontrado->id_cliente
                     << "\nNombre:    " << encontrado->nombre
                     << "\nDirección: " << encontrado->direccion
                     << "\nCiudad:    " << encontrado->ciudad
                     << "\nCédula:    " << encontrado->cedula
                     << "\nTeléfono:  " << encontrado->telefono << "\n";
            }
        } else if (opcion == 3) {
            Cliente nuevo;
            nuevo.id_cliente = crearIdCliente(
                'C', max(mayorSufijoCliente(clientes, 'R'),
                         mayorSufijoCliente(clientes, 'D')) + 1);

            cout << "ID asignado: " << nuevo.id_cliente << '\n';
            nuevo.nombre = leerCampo("Nombre: ");
            nuevo.direccion = leerCampo("Dirección: ");
            nuevo.ciudad = leerCampo("Ciudad: ");
            nuevo.cedula = leerCampo("Cédula: ");
            nuevo.telefono = leerCampo("Teléfono: ");

            clientes.push_back(nuevo);
            if (guardarClientes(clientes)) {
                cout << "Cliente registrado.\n";
            }
        } else if (opcion != 0) {
            cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

struct VehiculoRegistrado {
    string id;
    string placa;
    string marcaModelo;
    string capacidad;
    string idOperador;
};

static vector<VehiculoRegistrado> cargarVehiculos() {
    vector<VehiculoRegistrado> vehiculos;
    ifstream archivo("data/vehiculos.txt");
    string linea;

    while (getline(archivo, linea)) {
        stringstream fila(linea);
        VehiculoRegistrado vehiculo;

        if (getline(fila, vehiculo.id, '|') &&
            getline(fila, vehiculo.placa, '|') &&
            getline(fila, vehiculo.marcaModelo, '|') &&
            getline(fila, vehiculo.capacidad, '|')) {
            getline(fila, vehiculo.idOperador, '|');
            vehiculos.push_back(vehiculo);
        }
    }

    return vehiculos;
}

static bool guardarVehiculos(const vector<VehiculoRegistrado>& vehiculos) {
    ofstream archivo("data/vehiculos.txt");
    if (!archivo.is_open()) {
        cout << "No se pudo guardar data/vehiculos.txt\n";
        return false;
    }

    for (const VehiculoRegistrado& vehiculo : vehiculos) {
        archivo << vehiculo.id << '|'
                << vehiculo.placa << '|'
                << vehiculo.marcaModelo << '|'
                << vehiculo.capacidad << '|'
                << vehiculo.idOperador << '\n';
    }
    return archivo.good();
}

static string generarIdVehiculo(
    const vector<VehiculoRegistrado>& vehiculos) {

    int mayor = 0;
    for (const VehiculoRegistrado& vehiculo : vehiculos) {
        if (vehiculo.id.compare(0, 4, "VEH-") == 0) {
            try {
                mayor = max(mayor, stoi(vehiculo.id.substr(4)));
            } catch (...) {
                // Ignora identificadores no válidos.
            }
        }
    }

    ostringstream id;
    id << "VEH-" << setw(3) << setfill('0') << mayor + 1;
    return id.str();
}

static bool buscarVehiculoDeOperador(
    const string& idOperador,
    string& idVehiculo,
    string& placa) {

    for (const VehiculoRegistrado& vehiculo : cargarVehiculos()) {
        if (vehiculo.idOperador == idOperador) {
            idVehiculo = vehiculo.id;
            placa = vehiculo.placa;
            return true;
        }
    }
    return false;
}

static void menuVehiculos() {
    vector<VehiculoRegistrado> vehiculos = cargarVehiculos();
    int opcion = 0;

    do {
        cout << "\n--- GESTIÓN DE VEHÍCULOS ---\n"
             << "1. Listar vehículos\n"
             << "2. Registrar vehículo y asignarlo a operador\n"
             << "0. Volver\n";

        opcion = leerOpcionMenu("Seleccione una opción: ");

        if (opcion == 1) {
            if (vehiculos.empty()) {
                cout << "No hay vehículos registrados.\n";
                continue;
            }

            for (const VehiculoRegistrado& vehiculo : vehiculos) {
                cout << "\nID: " << vehiculo.id
                     << "\nPlaca: " << vehiculo.placa
                     << "\nMarca/modelo: " << vehiculo.marcaModelo
                     << "\nCapacidad: " << vehiculo.capacidad
                     << "\nOperador: "
                     << (vehiculo.idOperador.empty()
                             ? "Sin asignar"
                             : vehiculo.idOperador)
                     << '\n';

                if (!vehiculo.idOperador.empty()) {
                    Usuario* operador =
                        buscarOperadorPorId(vehiculo.idOperador);
                    if (operador != nullptr) {
                        cout << "Nombre: " << operador->nombreCompleto << '\n';
                    }
                }
            }
        } else if (opcion == 2) {
            VehiculoRegistrado nuevo;
            nuevo.id = generarIdVehiculo(vehiculos);
            cout << "ID asignado: " << nuevo.id << '\n';

            nuevo.placa = leerCampo("Placa: ");
            const auto placaExistente = find_if(
                vehiculos.begin(), vehiculos.end(),
                [&](const VehiculoRegistrado& v) {
                    return v.placa == nuevo.placa;
                });

            if (placaExistente != vehiculos.end()) {
                cout << "Ya existe un vehículo con esa placa.\n";
                continue;
            }

            nuevo.marcaModelo = leerCampo("Marca y modelo: ");
            nuevo.capacidad = leerCampo("Capacidad: ");
            nuevo.idOperador = leerCampo("ID del operador: ");

            Usuario* operador = buscarOperadorPorId(nuevo.idOperador);
            if (operador == nullptr) {
                cout << "No se encontró ese operador; no se guardó el vehículo.\n";
                continue;
            }

            vehiculos.push_back(nuevo);
            if (guardarVehiculos(vehiculos)) {
                cout << "Vehículo asignado a "
                     << operador->nombreCompleto << ".\n";
            }
        } else if (opcion != 0) {
            cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

static const char* ARCHIVO_RUTAS_OPERADORES =
    "data/rutas_operadores.txt";

static vector<string> separarRuta(const string& ruta) {
    vector<string> ciudades;
    string ciudad;
    stringstream ss(ruta);

    while (getline(ss, ciudad, '>')) {
        if (!ciudad.empty()) ciudades.push_back(ciudad);
    }
    return ciudades;
}

static string serializarRuta(const vector<string>& ciudades) {
    string resultado;
    for (size_t i = 0; i < ciudades.size(); ++i) {
        if (i != 0) resultado += '>';
        resultado += ciudades[i];
    }
    return resultado;
}

static vector<vector<string>> rutasDeOperador(const string& idOperador) {
    vector<vector<string>> rutas;
    ifstream archivo(ARCHIVO_RUTAS_OPERADORES);
    string linea;

    while (getline(archivo, linea)) {
        stringstream fila(linea);
        string id;
        string ruta;

        if (getline(fila, id, '|') && getline(fila, ruta) &&
            id == idOperador) {
            vector<string> ciudades = separarRuta(ruta);
            if (ciudades.size() >= 2) rutas.push_back(ciudades);
        }
    }

    return rutas;
}

static bool tramoAsignado(
    const string& desde,
    const string& hasta,
    const vector<vector<string>>& rutas) {

    for (const vector<string>& ruta : rutas) {
        for (size_t i = 1; i < ruta.size(); ++i) {
            if ((ruta[i - 1] == desde && ruta[i] == hasta) ||
                (ruta[i - 1] == hasta && ruta[i] == desde)) {
                return true;
            }
        }
    }
    return false;
}

static bool rutaPermitida(
    const vector<string>& recorrido,
    const vector<vector<string>>& rutasAsignadas) {

    if (recorrido.size() < 2 || rutasAsignadas.empty()) return false;

    for (size_t i = 1; i < recorrido.size(); ++i) {
        if (!tramoAsignado(
                recorrido[i - 1], recorrido[i], rutasAsignadas)) {
            return false;
        }
    }
    return true;
}

static bool seleccionarCiudad(
    const vector<string>& ciudades,
    const string& mensaje,
    string& seleccionada) {

    if (ciudades.empty()) {
        cout << "La red no contiene ciudades.\n";
        return false;
    }

    cout << "\nCiudades disponibles:\n";
    for (size_t i = 0; i < ciudades.size(); ++i) {
        cout << " " << i + 1 << ". " << ciudades[i] << '\n';
    }

    const int numero = leerOpcionMenu(mensaje);
    if (numero < 1 || numero > static_cast<int>(ciudades.size())) {
        cout << "Número de ciudad inválido.\n";
        return false;
    }

    seleccionada = ciudades[numero - 1];
    return true;
}

static void menuAsignarRutasOperador() {
    GrafoRutas grafo;
    string error;

    if (!grafo.cargarDesdeArchivo("data/red_ciudades.txt", error)) {
        cout << "[Error] " << error << '\n';
        return;
    }

    const string idOperador = leerCampo("ID del operador (ej. OP-101): ");
    Usuario* operador = buscarOperadorPorId(idOperador);
    if (operador == nullptr) {
        cout << "No se encontró ese operador.\n";
        return;
    }

    string origen;
    string destino;
    const vector<string>& ciudades = grafo.obtenerCiudades();

    if (!seleccionarCiudad(ciudades, "Número de ciudad de origen: ", origen) ||
        !seleccionarCiudad(ciudades, "Número de ciudad de destino: ", destino)) {
        return;
    }

    const GrafoRutas::Ruta ruta = grafo.dijkstra(
        origen, destino, GrafoRutas::Criterio::Distancia);

    if (ruta.ciudades.size() < 2) {
        cout << "No existe una ruta entre esas ciudades.\n";
        return;
    }

    ofstream archivo(ARCHIVO_RUTAS_OPERADORES, ios::app);
    if (!archivo.is_open()) {
        cout << "No se pudo guardar " << ARCHIVO_RUTAS_OPERADORES << ".\n";
        return;
    }

    archivo << idOperador << '|' << serializarRuta(ruta.ciudades) << '\n';
    cout << "Ruta asignada a " << operador->nombreCompleto << ": "
         << serializarRuta(ruta.ciudades) << '\n';
}

static bool registrarPaqueteOperador(const Usuario& usuario) {
    cargarPaquetesPrueba();

    const vector<vector<string>> rutasAsignadas =
        rutasDeOperador(usuario.id_operador);

    if (rutasAsignadas.empty()) {
        cout << "No tienes rutas asignadas. Contacta al administrador.\n";
        return false;
    }

    GrafoRutas grafo;
    string error;
    if (!grafo.cargarDesdeArchivo("data/red_ciudades.txt", error)) {
        cout << "[Error] " << error << '\n';
        return false;
    }

    Paquete p;
    p.id_seguimiento = generarSiguienteIdPaquete();
    cout << "\nID de seguimiento asignado: " << p.id_seguimiento << '\n';

    p.contenido = leerCampo("Contenido: ");

    cout << "Peso (kg): ";
    while (!(cin >> p.peso) || p.peso <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Peso inválido; ingrese un valor mayor que cero: ";
    }

    cout << "Prioridad (1 alta, 2 media, 3 baja): ";
    while (!(cin >> p.prioridad) || p.prioridad < 1 || p.prioridad > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Prioridad inválida; ingrese 1, 2 o 3: ";
    }

    p.fecha_envio = leerCampo("Fecha (AAAA-MM-DD): ");

    const vector<string>& ciudades = grafo.obtenerCiudades();
    if (!seleccionarCiudad(ciudades, "Número de ciudad de origen: ",
                           p.ciudad_origen) ||
        !seleccionarCiudad(ciudades, "Número de ciudad de destino: ",
                           p.ciudad_destino)) {
        return false;
    }

    const GrafoRutas::Ruta ruta = grafo.dijkstra(
        p.ciudad_origen, p.ciudad_destino,
        GrafoRutas::Criterio::Distancia);

    if (ruta.ciudades.size() < 2) {
        cout << "No existe una ruta entre esas ciudades.\n";
        return false;
    }

    if (!rutaPermitida(ruta.ciudades, rutasAsignadas)) {
        cout << "La ruta calculada no está cubierta por los tramos asignados "
                "a tu operador.\n";
        return false;
    }

    p.distancia = ruta.distanciaTotal;
    p.costo = ruta.costoTotal;
    p.operador.id_operador = usuario.id_operador;
    p.operador.nombre = usuario.nombreCompleto;
    p.operador.ruta_asignada = serializarRuta(ruta.ciudades);
    p.operador.en_servicio = true;
    p.estado = EN_TRANSITO;

    vector<Cliente> clientes = cargarClientes();

    const int siguienteRemitente = mayorSufijoCliente(clientes, 'R') + 1;
    const int siguienteDestinatario = mayorSufijoCliente(clientes, 'D') + 1;

    p.remitente.id_cliente = crearIdCliente('R', siguienteRemitente);
    p.remitente.nombre = leerCampo("Nombre del remitente: ");
    p.remitente.telefono = leerCampo("Teléfono del remitente: ");
    p.remitente.direccion = leerCampo("Dirección del remitente: ");
    p.remitente.cedula = leerCampo("Cédula del remitente: ");
    p.remitente.ciudad = p.ciudad_origen;

    p.destinatario.id_cliente = crearIdCliente('D', siguienteDestinatario);
    p.destinatario.nombre = leerCampo("Nombre del destinatario: ");
    p.destinatario.telefono = leerCampo("Teléfono del destinatario: ");
    p.destinatario.direccion = leerCampo("Punto de entrega/dirección: ");
    p.destinatario.cedula = leerCampo("Cédula del destinatario: ");
    p.destinatario.ciudad = p.ciudad_destino;
    p.punto_entrega = p.destinatario.direccion;

    buscarVehiculoDeOperador(
        usuario.id_operador,
        p.operador.id_vehiculo,
        p.operador.placa_vehiculo);

    arbolPaquetes = insertar(arbolPaquetes, p);
    if (buscar(arbolPaquetes, p.id_seguimiento) == nullptr) {
        cout << "No se pudo insertar el paquete en el inventario.\n";
        return false;
    }

    if (!guardarInventarioEnArchivo()) {
        arbolPaquetes = eliminar(arbolPaquetes, p.id_seguimiento);
        cout << "No se pudo guardar el paquete en data/paquetes.csv.\n";
        return false;
    }

    clientes.push_back(p.remitente);
    clientes.push_back(p.destinatario);
    if (!guardarClientes(clientes)) {
        cout << "Aviso: el paquete quedó guardado, pero no se pudo actualizar "
                "data/clientes.txt.\n";
    }

    cout << "Paquete registrado. Ruta: "
         << p.operador.ruta_asignada << '\n';
    return true;
}

void mostrarMenuPrincipal() {
    inicializarUsuarios();
    int opcion = 0;

    do {
        cout << "\n======================================================\n";
        cout << "            SISTEMA LOGITRACK C++ - MENU              \n";
        cout << "======================================================\n";
        cout << " 1. Iniciar Sesion (Personal: Admin / Operador)\n";
        cout << " 2. Rastrear Paquete (Cliente - Solo con ID de Envio)\n";
        cout << " 0. Salir del Sistema\n";
        cout << "------------------------------------------------------\n";

        opcion = leerOpcionMenu(" Seleccione una opcion: ");

        switch (opcion) {
            case 1: {
                Usuario* user = iniciarSesion();

                if (user != nullptr) {
                    Usuario usuarioActual = *user;

                    if (usuarioActual.rol == ROL_ADMIN) {
                        menuAdmin(usuarioActual);
                    } else {
                        menuOperador(usuarioActual);
                    }
                }
                break;
            }

            case 2:
                menuRastrearCliente();
                break;

            case 0:
                liberarArbol(arbolPaquetes);
                arbolPaquetes = nullptr;
                cout << "\n Memoria liberada. Gracias por utilizar LogiTrack C++. Saliendo...\n";
                break;

            default:
                cout << "\n [Error] Opcion invalida. Intente de nuevo.\n";
        }
    } while (opcion != 0);
}

void menuRastrearCliente() {
<<<<<<< HEAD
=======
    cargarPaquetesPrueba(); // Asegura que el inventario inicial este disponible

    string idSeguimiento;
    cout << "\n======================================================\n";
    cout << "           PORTAL DE SEGUIMIENTO - CLIENTE           \n";
    cout << "======================================================\n";
    cout << " Ingrese su ID de Seguimiento (ej: PKG-1001): ";
    cin >> idSeguimiento;

    cout << "\n [Consultando en el Arbol de Inventario...]\n";
    Nodo* encontrado = buscar(arbolPaquetes, idSeguimiento);
    if (encontrado != nullptr) {
        mostrarInfoPaquete(encontrado->dato);
    } else {
        cout << " [Aviso] No se encontro ningun paquete con el ID '" << idSeguimiento << "'.\n";
        cout << "======================================================\n";
    }
}

// Submenu Modulo 3: Ordenamiento (Burbuja, QuickSort y Comparativa)
// Pregunta por cual campo ordenar (Modulo 3).
static CriterioOrden pedirCriterio() {
    cout << "\n Ordenar por:  1. Peso   2. Prioridad   3. Fecha\n";
    int c = leerOpcionMenu(" Criterio: ");
    if (c == 2) return POR_PRIORIDAD;
    if (c == 3) return POR_FECHA;
    return POR_PESO;
}

static void menuOrdenamiento() {
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
    cargarPaquetesPrueba();

    const string id = leerCampo("ID de seguimiento (ej. PKG-1001): ");
    Nodo* encontrado = buscar(arbolPaquetes, id);

    if (encontrado == nullptr) {
        cout << "No se encontró el paquete " << id << ".\n";
        return;
    }

<<<<<<< HEAD
    const Paquete& paquete = encontrado->dato;
    cout << "\n--- ESTADO DEL ENVÍO ---\n"
         << "ID: " << paquete.id_seguimiento << '\n'
         << "Estado: " << estadoToString(paquete.estado) << '\n';

    if (!paquete.operador.id_operador.empty()) {
        cout << "Operador: " << paquete.operador.nombre << '\n'
             << "ID operador: " << paquete.operador.id_operador << '\n';
=======
    int op = 0;
    do {
        cout << "\n--- MODULO 3: ORDENAMIENTO (PESO, PRIORIDAD O FECHA) ---\n";
        cout << " 1. Ordenar con Metodo Burbuja\n";
        cout << " 2. Ordenar con QuickSort\n";
        cout << " 3. Comparar Tiempos (Burbuja vs QuickSort)\n";
        cout << " 4. Ordenamiento Externo de CSV (data/paquetes.csv)\n";
        cout << " 5. Comparar Tiempos con 100, 1000 y 10000 registros\n";
        cout << " 6. Ordenamiento Externo masivo (10000 registros)\n";
        cout << " 0. Volver\n";
        op = leerOpcionMenu(" Seleccione una opcion: ");

        if (op >= 1 && op <= 6) {
            CriterioOrden criterio = pedirCriterio();
            string campo = nombreCriterio(criterio);

            if (op == 1 || op == 2) {
                vector<Paquete> copia = lista;
                if (op == 1) {
                    ordenarBurbuja(copia, criterio);
                    cout << "\n -> Paquetes ordenados por " << campo << " (Burbuja):\n";
                } else {
                    ordenarQuickSort(copia, criterio);
                    cout << "\n -> Paquetes ordenados por " << campo << " (QuickSort):\n";
                }
                for (const Paquete& p : copia) {
                    cout << "  - " << p.id_seguimiento << " | " << p.peso << " kg | Prioridad: "
                         << prioridadToString(p.prioridad) << " | " << p.fecha_envio << " | " << p.contenido
                         << " (" << estadoToString(p.estado) << ")\n";
                }
            } else if (op == 3) {
                cout << "\n -> Comparativa de tiempos sobre " << lista.size()
                     << " paquetes (por " << campo << "):\n";
                compararTiempos(lista, criterio);
            } else if (op == 4 || op == 6) {
                // Opcion 4: archivo pequeno en bloques de 4.
                // Opcion 6: archivo de 10000 en bloques de 1000.
                string entrada = (op == 4) ? "data/paquetes.csv" : "data/paquetes_10000.csv";
                string salida = (op == 4) ? "data/paquetes_ordenados.csv"
                                          : "data/paquetes_10000_ordenados.csv";
                int bloque = (op == 4) ? 4 : 1000;

                cout << "\n -> Ordenando " << entrada << " (maximo " << bloque
                     << " registros en memoria):\n";
                if (ordenarArchivoExterno(entrada, salida, bloque, criterio)) {
                    cout << " -> Archivo maestro ordenado por " << campo << ": '" << salida << "'\n";
                } else {
                    cout << "\n [Error] No se pudo ordenar el archivo '" << entrada << "'.\n";
                }
            } else if (op == 5) {
                compararTiemposVolumenes(criterio);
            }
        } else if (op != 0) {
            cout << " [Error] Opcion invalida.\n";
        }
    } while (op != 0);
}

// Submenu Modulo 4: Busqueda de Clientes (Tabla Hash y Busqueda Binaria)
static void menuBusquedaClientes() {
    cargarPaquetesPrueba();
    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    TablaHash tabla;
    vector<Cliente> clientes;
    for (const Paquete& p : lista) {
        if (!p.remitente.id_cliente.empty()) {
            tabla.insertar(p.remitente);
            clientes.push_back(p.remitente);
        }
        if (!p.destinatario.id_cliente.empty()) {
            tabla.insertar(p.destinatario);
            clientes.push_back(p.destinatario);
        }
    }

    // Ordenamos el vector por id_cliente para poder usar Busqueda Binaria
    sort(clientes.begin(), clientes.end(),
         [](const Cliente& a, const Cliente& b) { return a.id_cliente < b.id_cliente; });

    string id;
    cout << "\n--- MODULO 4: BUSQUEDA DE CLIENTES ---\n";
    cout << " Ingrese ID de cliente (ej: C-01 a C-10): ";
    cin >> id;

    Cliente* cHash = tabla.buscar(id);
    int idxBin = busquedaBinariaCliente(clientes, id);

    if (cHash != nullptr && idxBin != -1) {
        cout << "\n -> Cliente encontrado (Tabla Hash O(1) y Binaria O(log n)):\n";
        cout << "  ID:        " << cHash->id_cliente << "\n";
        cout << "  Nombre:    " << cHash->nombre << "\n";
        cout << "  Ciudad:    " << cHash->ciudad << "\n";
        cout << "  Direccion: " << cHash->direccion << "\n";
        cout << "  Telefono:  " << cHash->telefono << "\n";
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
    } else {
        cout << "Operador: Sin operador asignado\n";
    }
}

void menuAdmin(const Usuario& user) {
    int opcion = 0;

    do {
        cout << "\n======================================================\n"
             << "PANEL DE ADMINISTRACIÓN - " << user.nombreCompleto << '\n'
             << "======================================================\n"
             << "1. Insertar paquete\n"
             << "2. Buscar paquete\n"
             << "3. Gestión de rutas y operadores\n"
             << "4. Eliminar paquete entregado\n"
             << "5. Reportes del árbol\n"
             << "6. Registrar usuario\n"
             << "7. Mostrar inventario\n"
             << "8. Ordenamiento por peso\n"
             << "9. Buscar clientes\n"
             << "10. Gestión de vehículos\n"
             << "11. Gestión de clientes\n"
             << "12. Asignar ruta completa a operador\n"
             << "0. Cerrar sesión\n";

        opcion = leerOpcionMenu("Seleccione una opción: ");

        switch (opcion) {
            case 1:
                menuInsertarPaquete();
                guardarClientesDePaquete(Paquete());
                break;
            case 2:
                menuBuscarPaquete();
                break;
            case 3:
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                mostrarMenuRutas();
                break;
            case 4:
                menuEliminarPaquete();
                break;
            case 5:
                menuReportesArbol();
                break;
            case 6:
                pantallaRegistrarUsuario();
                break;
            case 7:
                mostrarInorden();
                break;
            case 8:
                menuOrdenamiento();
                break;
            case 9:
                menuBusquedaClientes();
                break;
            case 10:
                menuVehiculos();
                break;
            case 11:
                menuGestionClientes();
                break;
            case 12:
                menuAsignarRutasOperador();
                break;
            case 0:
                cout << "Cerrando sesión de administrador...\n";
                break;
            default:
                cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

void menuOperador(const Usuario& user) {
    cargarPaquetesPrueba();

<<<<<<< HEAD
    int opcion = 0;
    do {
        cout << "\n======================================================\n"
             << "PORTAL DE OPERADOR - " << user.nombreCompleto
             << " [" << user.id_operador << "]\n"
             << "======================================================\n"
             << "1. Ver paquetes pendientes asignados\n"
             << "2. Marcar paquete como entregado\n"
             << "3. Registrar paquete en mis rutas\n"
             << "0. Cerrar sesión\n";

        opcion = leerOpcionMenu("Seleccione una opción: ");

        if (opcion == 1) {
            vector<Paquete> paquetes;
            recolectarInorden(arbolPaquetes, paquetes);
            bool encontro = false;

            for (const Paquete& paquete : paquetes) {
                if (paquete.operador.id_operador == user.id_operador &&
                    paquete.estado != ENTREGADO) {
                    encontro = true;
                    cout << paquete.id_seguimiento << " | "
                         << estadoToString(paquete.estado) << " | "
                         << paquete.ciudad_origen << " -> "
                         << paquete.ciudad_destino << '\n';
                }
            }

            if (!encontro) {
                cout << "No tienes paquetes pendientes.\n";
            }
        } else if (opcion == 2) {
            const string id = leerCampo("ID del paquete entregado: ");
            Nodo* paquete = buscar(arbolPaquetes, id);

            if (paquete == nullptr) {
                cout << "No existe ese paquete.\n";
            } else if (paquete->dato.operador.id_operador != user.id_operador) {
                cout << "El paquete no está asignado a tu operador.\n";
            } else if (paquete->dato.estado == ENTREGADO) {
                cout << "El paquete ya figura como entregado.\n";
            } else {
                paquete->dato.estado = ENTREGADO;
                if (guardarInventarioEnArchivo()) {
                    cout << "Entrega guardada; el paquete permanece en el historial.\n";
                } else {
                    paquete->dato.estado = EN_TRANSITO;
                    cout << "No se pudo guardar el cambio en el CSV.\n";
                }
            }
        } else if (opcion == 3) {
            registrarPaqueteOperador(user);
        } else if (opcion != 0) {
            cout << "Opción inválida.\n";
=======
        switch (op) {
            case 1: {
                cargarPaquetesPrueba();
                vector<Paquete> lista;
                recolectarInorden(arbolPaquetes, lista);

                cout << "\n--- MIS RUTAS ASIGNADAS (" << user.id_operador << ") ---\n";
                int total = 0;
                for (const Paquete& p : lista) {
                    if (p.operador.id_operador == user.id_operador) {
                        cout << " - " << p.id_seguimiento << " | " << p.ciudad_origen
                             << " -> " << p.ciudad_destino
                             << " (" << p.punto_entrega << ") | "
                             << estadoToString(p.estado) << "\n";
                        total++;
                    }
                }
                if (total == 0) {
                    cout << " No tienes rutas asignadas actualmente.\n";
                }
                break;
            }
            case 2: {
                cargarPaquetesPrueba();
                vector<Paquete> lista;
                recolectarInorden(arbolPaquetes, lista);

                cout << "\n--- PAQUETES EN MI UNIDAD (" << user.id_operador << ") ---\n";
                vector<Paquete> mios;
                for (const Paquete& p : lista) {
                    if (p.operador.id_operador == user.id_operador) {
                        mios.push_back(p);
                    }
                }
                if (mios.empty()) {
                    cout << " No tienes paquetes asignados en tu unidad.\n";
                } else {
                    imprimirEncabezadoTabla();
                    for (const Paquete& p : mios) {
                        imprimirFilaTabla(p);
                    }
                    imprimirPieTabla();
                }
                break;
            }
            case 3: {
                cargarPaquetesPrueba();
                vector<Paquete> lista;
                recolectarInorden(arbolPaquetes, lista);

                cout << "\n--- MARCAR PAQUETE COMO ENTREGADO ---\n";
                int pendientes = 0;
                for (const Paquete& p : lista) {
                    if (p.operador.id_operador == user.id_operador && p.estado != ENTREGADO) {
                        cout << " - " << p.id_seguimiento << " | " << p.contenido
                             << " -> " << p.ciudad_destino << "\n";
                        pendientes++;
                    }
                }
                if (pendientes == 0) {
                    cout << " No tienes paquetes pendientes por entregar.\n";
                    break;
                }

                string id;
                cout << " Ingrese el ID del paquete a entregar: ";
                cin >> id;

                Nodo* nodo = buscar(arbolPaquetes, id);
                if (nodo == nullptr) {
                    cout << " [Error] No se encontro el paquete '" << id << "'.\n";
                } else if (nodo->dato.operador.id_operador != user.id_operador) {
                    cout << " [Error] El paquete '" << id << "' no esta asignado a tu unidad.\n";
                } else if (nodo->dato.estado == ENTREGADO) {
                    cout << " [Aviso] El paquete '" << id << "' ya figuraba como ENTREGADO.\n";
                } else {
                    nodo->dato.estado = ENTREGADO;
                    guardarInventarioEnArchivo();
                    cout << " -> Paquete '" << id << "' marcado como ENTREGADO y guardado en data/paquetes.txt!\n";
                }
                break;
            }
            case 0:
                cout << "\n Cerrando sesion de Operador...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida.\n";
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
        }
    } while (opcion != 0);
}