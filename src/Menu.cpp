#include "../include/Menu.h"
#include "../include/GrafoRutas.h"
#include "../include/Login.h"
#include "../include/Registro.h"
#include "../include/inventario.h"
#include <iostream>
#include <limits>

using namespace std;

void mostrarMenuPrincipal() {
    inicializarUsuarios(); // Carga usuarios existentes desde data/usuarios.txt
    int opcion = 0;

    do {
        cout << "\n======================================================\n";
        cout << "            SISTEMA LOGITRACK C++ - MENU              \n";
        cout << "======================================================\n";
        cout << " 1. Iniciar Sesion (Personal: Admin / Operador)\n";
        cout << " 2. Crear / Registrar Nuevo Usuario\n";
        cout << " 3. Rastrear Paquete (Cliente - Solo con ID de Envio)\n";
        cout << " 0. Salir del Sistema\n";
        cout << "------------------------------------------------------\n";
        cout << " Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: {
                Usuario* user = iniciarSesion();
                if (user != nullptr) {
                    if (user->rol == ROL_ADMIN) {
                        menuAdmin(user);
                    } else {
                        menuOperador(user);
                    }
                }
                break;
            }
            case 2:
                pantallaRegistrarUsuario();
                break;
            case 3:
                menuRastrearCliente();
                break;
            case 0:
                cout << "\n Gracias por utilizar LogiTrack C++. Saliendo...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida. Intente de nuevo.\n";
        }
    } while (opcion != 0 && cin);
}

void menuRastrearCliente() {
    string idSeguimiento;
    cout << "\n======================================================\n";
    cout << "           PORTAL DE SEGUIMIENTO - CLIENTE           \n";
    cout << "======================================================\n";
    cout << " Ingrese su ID de Seguimiento (ej: PKG-1001): ";
    cin >> idSeguimiento;

    cout << "\n [Consultando en el Arbol de Inventario...]\n";
    cout << " -> Paquete #" << idSeguimiento << "\n";
    cout << " Estado:    En Transito hacia Central de Destino\n";
    cout << " Operador:  Carlos Lopez (Unidad OP-101)\n";
    cout << " Ruta:      San Pedro Sula -> Tegucigalpa\n";
    cout << "======================================================\n";
}

void menuAdmin(Usuario* user) {
    int op = 0;
    do {
        cout << "\n======================================================\n";
        cout << "         PANEL DE ADMINISTRACION - LOGITRACK          \n";
        cout << " Administrador: " << user->nombreCompleto << "\n";
        cout << "======================================================\n";
        cout << " 1. Insercion de Nuevos Paquetes (Arbol ABB / AVL)\n";
        cout << " 2. Busqueda de Paquetes por ID\n";
        cout << " 3. Gestion de Rutas y Operadores (Grafos)\n";
        cout << " 4. Eliminacion de Paquetes Entregados\n";
        cout << " 5. Generacion de Reportes y Recorridos (In-Orden)\n";
        cout << " 6. Crear / Registrar Nuevo Usuario\n";
        cout << " 7. mostrar inventario\n";
        cout << " 0. Cerrar Sesion\n";
        cout << "------------------------------------------------------\n";
        cout << " Seleccione una opcion: ";
        cin >> op;

        switch (op) {
            case 1:
            case 2:
            case 4:
            case 5:
                cout << "\n [Modulo conectado con el equipo de trabajo...]\n";
                break;
            case 3: // Modulo 2: Red de Distribucion y Rutas.
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                mostrarMenuRutas();
                break;
            case 6:
                pantallaRegistrarUsuario();
                break;
                case 7:
                mostrarInorden();
                break;
            case 0:
                cout << "\n Cerrando sesion de Administrador...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida.\n";
        }
    } while (op != 0 && cin);
}

void menuOperador(Usuario* user) {
    int op = 0;
    do {
        cout << "\n======================================================\n";
        cout << "            PORTAL DE OPERADOR / CONDUCTOR            \n";
        cout << " Operador: " << user->nombreCompleto << " [ID: " << user->id_operador << "]\n";
        cout << "======================================================\n";
        cout << " 1. Ver Mi Ruta Asignada\n";
        cout << " 2. Ver Paquetes en Mi Unidad\n";
        cout << " 3. Marcar Paquete como Entregado\n";
        cout << " 0. Cerrar Sesion\n";
        cout << "------------------------------------------------------\n";
        cout << " Seleccione una opcion: ";
        cin >> op;

        if (op != 0) {
            cout << "\n [Actualizando estado en el sistema...]\n";
        }
    } while (op != 0);
}
