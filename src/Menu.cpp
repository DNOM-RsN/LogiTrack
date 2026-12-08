#include "../include/Menu.h"
#include "../include/GrafoRutas.h"
#include "../include/Login.h"
#include "../include/Ordenamiento.h"
#include "../include/Registro.h"
#include "../include/TablaHash.h"
#include "../include/inventario.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

// Helper reutilizable: lee un entero de forma segura.
// Si el usuario escribe letras por error, limpia cin y vuelve a pedir el dato.
static int leerOpcionMenu(const string& mensaje) {
    int valor = 0;
    cout << mensaje;
    while (!(cin >> valor)) {
        cin.clear(); // Restaura el estado valido de cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta la linea invalida
        cout << " [Error] Entrada invalida. Ingrese un numero: ";
    }
    return valor;
}

void mostrarMenuPrincipal() {
    inicializarUsuarios(); // Carga usuarios existentes desde data/usuarios.txt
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
                    // Copiamos los datos del usuario antes de entrar al menu,
                    // asi aunque se registren mas usuarios el puntero no queda invalido.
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
                // Liberamos la memoria dinamica del arbol antes de cerrar el programa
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
    cargarPaquetesPrueba();
    vector<Paquete> lista;
    recolectarInorden(arbolPaquetes, lista);

    if (lista.empty()) {
        cout << "\n [Aviso] No hay paquetes para ordenar.\n";
        return;
    }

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

// Submenu Modulo 4: Busqueda de Clientes (Tabla Hash O(1) y Busqueda Binaria O(log n))
static void menuBusquedaClientes() {
    int op = 0;
    do {
        vector<Cliente> clientes = cargarClientesDesdeArchivo("data/clientes.txt");

        TablaHash tabla;
        for (const Cliente& c : clientes) {
            tabla.insertar(c); // Indexa por id_cliente
            if (!c.cedula.empty()) {
                tabla.insertarPorClave(c.cedula, c); // Indexa por identidad
            }
            if (!c.telefono.empty()) {
                tabla.insertarPorClave(c.telefono, c); // Indexa por telefono
            }
        }

        cout << "\n--- MODULO 4: CLIENTES (TABLA HASH Y BUSQUEDA BINARIA) ---\n";
        cout << " 1. Buscar Cliente (por ID, Identidad o Telefono)\n";
        cout << " 2. Registrar Nuevo Cliente (en data/clientes.txt)\n";
        cout << " 3. Listar Clientes Registrados (" << clientes.size() << ")\n";
        cout << " 0. Volver\n";
        op = leerOpcionMenu(" Seleccione una opcion: ");

        if (op == 1) {
            if (clientes.empty()) {
                cout << "\n [Aviso] No hay clientes registrados en data/clientes.txt.\n";
                continue;
            }

            // Ordenamos copia por id_cliente para verificar tambien con Busqueda Binaria
            vector<Cliente> ordenados = clientes;
            sort(ordenados.begin(), ordenados.end(),
                 [](const Cliente& a, const Cliente& b) { return a.id_cliente < b.id_cliente; });

            string clave;
            cout << " Ingrese ID (ej: CLI-R-0013), Identidad o Telefono: ";
            cin >> clave;

            Cliente* cHash = tabla.buscar(clave);
            int idxBin = busquedaBinariaCliente(ordenados, clave);

            if (cHash != nullptr) {
                cout << "\n -> Cliente encontrado (Tabla Hash O(1))";
                if (idxBin != -1) {
                    cout << " [Posicion Binaria: " << idxBin << "]";
                }
                cout << ":\n";
                cout << "  ID:        " << cHash->id_cliente << "\n";
                cout << "  Nombre:    " << cHash->nombre << "\n";
                cout << "  Identidad: " << (cHash->cedula.empty() ? "N/D" : cHash->cedula) << "\n";
                cout << "  Telefono:  " << cHash->telefono << "\n";
                cout << "  Ciudad:    " << cHash->ciudad << "\n";
                cout << "  Direccion: " << cHash->direccion << "\n";
            } else {
                cout << "\n [Aviso] No se encontro ningun cliente con '" << clave << "'.\n";
            }
        } else if (op == 2) {
            int tipo = leerOpcionMenu(" Tipo de cliente (1: Remitente, 2: Destinatario): ");
            char letraTipo = (tipo == 2) ? 'D' : 'R';

            Cliente nuevo;
            nuevo.id_cliente = generarSiguienteIdCliente(clientes, letraTipo);
            cout << " -> ID de cliente asignado automaticamente: " << nuevo.id_cliente << "\n";

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " Nombre completo: ";
            getline(cin, nuevo.nombre);
            cout << " Numero de identidad: ";
            getline(cin, nuevo.cedula);
            cout << " Telefono: ";
            getline(cin, nuevo.telefono);

            if (!seleccionarCiudadDeRed(" Seleccione numero de ciudad: ", nuevo.ciudad)) {
                cout << " Ciudad: ";
                getline(cin, nuevo.ciudad);
            }

            cout << " Direccion: ";
            getline(cin, nuevo.direccion);

            if (guardarClienteEnArchivo(nuevo, "data/clientes.txt")) {
                cout << "\n -> Cliente guardado exitosamente en data/clientes.txt!\n";
            } else {
                cout << "\n [Error] No se pudo guardar en data/clientes.txt.\n";
            }
        } else if (op == 3) {
            cout << "\n--- CLIENTES REGISTRADOS (data/clientes.txt) ---\n";
            for (const Cliente& c : clientes) {
                cout << " - " << c.id_cliente << " | " << c.nombre
                     << " | Tel: " << c.telefono << " | " << c.ciudad << "\n";
            }
        } else if (op != 0) {
            cout << " [Error] Opcion invalida.\n";
        }
    } while (op != 0);
}

void menuAdmin(const Usuario& user) {
    int op = 0;
    do {
        cout << "\n======================================================\n";
        cout << "         PANEL DE ADMINISTRACION - LOGITRACK          \n";
        cout << " Administrador: " << user.nombreCompleto << "\n";
        cout << "======================================================\n";
        cout << " 1. Insercion de Nuevos Paquetes (Arbol ABB)\n";
        cout << " 2. Busqueda de Paquetes por ID\n";
        cout << " 3. Gestion de Rutas y Operadores (Grafos)\n";
        cout << " 4. Eliminacion de Paquetes Entregados\n";
        cout << " 5. Generacion de Reportes y Recorridos (In-Orden)\n";
        cout << " 6. Crear / Registrar Nuevo Usuario\n";
        cout << " 7. Mostrar Inventario Completo\n";
        cout << " 8. Ordenamiento y Tiempos (Burbuja / QuickSort)\n";
        cout << " 9. Busqueda de Clientes (Tabla Hash / Binaria)\n";
        cout << " 0. Cerrar Sesion\n";
        cout << "------------------------------------------------------\n";
        op = leerOpcionMenu(" Seleccione una opcion: ");

        switch (op) {
            case 1: // Modulo 1: Insertar paquete en el Arbol ABB
                menuInsertarPaquete();
                break;
            case 2: // Modulo 1: Buscar paquete por ID
                menuBuscarPaquete();
                break;
            case 3: // Modulo 2: Red de Distribucion y Rutas (Grafos)
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                mostrarMenuRutas();
                break;
            case 4: // Modulo 1: Dar de baja paquetes entregados
                menuEliminarPaquete();
                break;
            case 5: // Modulo 1: Recorridos y estadisticas del arbol
                menuReportesArbol();
                break;
            case 6: // Registro de nuevos usuarios
                pantallaRegistrarUsuario();
                break;
            case 7: // Acceso rapido al listado In-Orden
                mostrarInorden();
                break;
            case 8: // Modulo 3: Burbuja, QuickSort y Comparativa
                menuOrdenamiento();
                break;
            case 9: // Modulo 4: Tabla Hash y Busqueda Binaria
                menuBusquedaClientes();
                break;
            case 0:
                cout << "\n Cerrando sesion de Administrador...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida.\n";
        }
    } while (op != 0);
}

void menuOperador(const Usuario& user) {
    int op = 0;
    do {
        cout << "\n======================================================\n";
        cout << "            PORTAL DE OPERADOR / CONDUCTOR            \n";
        cout << " Operador: " << user.nombreCompleto << " [ID: " << user.id_operador << "]\n";
        cout << "======================================================\n";
        cout << " 1. Ver Mi Ruta Asignada\n";
        cout << " 2. Ver Paquetes en Mi Unidad\n";
        cout << " 3. Marcar Paquete como Entregado\n";
        cout << " 0. Cerrar Sesion\n";
        cout << "------------------------------------------------------\n";
        op = leerOpcionMenu(" Seleccione una opcion: ");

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
        }
    } while (op != 0);
}
