#include "../include/Registro.h"
#include <iostream>
#include <limits>

using namespace std;

// Pantalla separada para registrar nuevos usuarios en el sistema (Admin u Operador)
void pantallaRegistrarUsuario() {
    string user, pass, nombre, idOp = "";
    int tipoRol = 0;

    cout << "\n======================================================\n";
    cout << "           REGISTRO DE NUEVO USUARIO                  \n";
    cout << "======================================================\n";
    cout << " Seleccione el Rol:\n";
    cout << "  1. Administrador (Empresa)\n";
    cout << "  2. Operador (Conductor de Ruta)\n";
    cout << " Opcion: ";

    if (!(cin >> tipoRol) || (tipoRol != 1 && tipoRol != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n [Error] Rol invalido.\n";
        return;
    }

    cout << " Nombre Completo: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, nombre);
    cout << " Nombre de Usuario (login): ";
    cin >> user;
    cout << " Contrasenia: ";
    cin >> pass;

    RolUsuario rol = (tipoRol == 1) ? ROL_ADMIN : ROL_OPERADOR;

    if (rol == ROL_OPERADOR) {
        idOp = generarSiguienteIdOperador();
        cout << " -> ID de Operador asignado automaticamente: " << idOp << "\n";
    }

    if (registrarUsuario(user, pass, nombre, rol, idOp)) {
        cout << "\n -> Usuario '" << user << "' creado y guardado exitosamente en data/usuarios.txt!\n";
    } else {
        cout << "\n [Error] El usuario '" << user << "' ya existe.\n";
    }
}
