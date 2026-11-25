#include "../include/Login.h"
#include <iostream>

using namespace std;

void mostrarPantallaLogin() {
    inicializarUsuarios(); // Carga usuarios existentes desde archivo
    int opcion = 0;

    do {
        cout << "\n======================================================\n";
        cout << "      SISTEMA LOGITRACK C++ - CONTROL DE ACCESO       \n";
        cout << "======================================================\n";
        cout << " 1. Iniciar Sesion (Personal: Admin / Operador)\n";
        cout << " 2. Rastrear Paquete (Cliente - Solo con ID de Envio)\n";
        cout << " 0. Salir del Sistema\n";
        cout << "------------------------------------------------------\n";
        cout << " Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                procesarLoginPersonal();
                break;
            case 2:
                rastrearPaqueteCliente();
                break;
            case 0:
                cout << "\n Gracias por utilizar LogiTrack C++. Saliendo...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida. Intente de nuevo.\n";
        }
    } while (opcion != 0);
}

// 1. Acceso para el personal de la empresa
void procesarLoginPersonal() {
    string user, pass;
    cout << "\n--- INICIO DE SESION (EMPRESA / PERSONAL) ---\n";
    cout << " Usuario: ";
    cin >> user;
    cout << " Contrasenia: ";
    cin >> pass;

    Usuario* logueado = autenticarUsuario(user, pass);

    if (logueado != nullptr) {
        cout << "\n -> Acceso concedido. Bienvenido/a, " << logueado->nombreCompleto << "!\n";
        
        if (logueado->rol == ROL_ADMIN) {
            menuAdmin(logueado);
        } else {
            menuOperador(logueado);
        }
    } else {
        cout << "\n [Alerta] Usuario o contrasenia incorrectos.\n";
    }
}

// 2. Acceso del cliente: SOLO consulta con el ID de seguimiento (sin login)
void rastrearPaqueteCliente() {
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

// 3. Panel de Administración (Empresa)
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
        cout << " 6. Crear Nuevo Usuario (Admin u Operador)\n";
        cout << " 0. Cerrar Sesion\n";
        cout << "------------------------------------------------------\n";
        cout << " Seleccione una opcion: ";
        cin >> op;

        switch (op) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                cout << "\n [Modulo conectado con el equipo de trabajo...]\n";
                break;
            case 6:
                subMenuCrearUsuario();
                break;
            case 0:
                cout << "\n Cerrando sesion de Administrador...\n";
                break;
            default:
                cout << "\n [Error] Opcion invalida.\n";
        }
    } while (op != 0);
}

// 4. Panel del Operador (Conductor)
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

// 5. Función para que el Admin cree nuevos usuarios (Admin u Operador)
void subMenuCrearUsuario() {
    string user, pass, nombre, idOp = "";
    int tipoRol = 0;

    cout << "\n--- CREAR NUEVO USUARIO EN EL SISTEMA ---\n";
    cout << " Seleccione el Rol:\n";
    cout << "  1. Administrador (Empresa)\n";
    cout << "  2. Operador (Conductor de Ruta)\n";
    cout << " Opcion: ";
    cin >> tipoRol;

    if (tipoRol != 1 && tipoRol != 2) {
        cout << " [Error] Rol invalido.\n";
        return;
    }

    cout << " Nombre Completo: ";
    cin.ignore();
    getline(cin, nombre);
    cout << " Nombre de Usuario (login): ";
    cin >> user;
    cout << " Contrasenia: ";
    cin >> pass;

    RolUsuario rol = (tipoRol == 1) ? ROL_ADMIN : ROL_OPERADOR;

    if (rol == ROL_OPERADOR) {
        cout << " Asigne un ID de Operador (ej: OP-105): ";
        cin >> idOp;
    }

    if (registrarUsuario(user, pass, nombre, rol, idOp)) {
        cout << "\n -> Usuario '" << user << "' creado y guardado exitosamente en el sistema!\n";
    } else {
        cout << "\n [Error] El usuario '" << user << "' ya existe.\n";
    }
}
