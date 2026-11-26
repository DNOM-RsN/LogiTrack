#include "../include/Login.h"
#include <iostream>

using namespace std;

// El login realiza únicamente el proceso de autenticación
Usuario* iniciarSesion() {
    string user, pass;
    cout << "\n======================================================\n";
    cout << "               INICIO DE SESION                       \n";
    cout << "======================================================\n";
    cout << " (Usuario por defecto: 'admin' | Contrasenia: 'admin')\n";
    cout << " Usuario: ";
    cin >> user;
    cout << " Contrasenia: ";
    cin >> pass;

    Usuario* logueado = autenticarUsuario(user, pass);

    if (logueado != nullptr) {
        cout << "\n -> Acceso concedido. Bienvenido/a, " << logueado->nombreCompleto << "!\n";
        return logueado;
    } else {
        cout << "\n [Alerta] Usuario o contrasenia incorrectos.\n";
        return nullptr;
    }
}
