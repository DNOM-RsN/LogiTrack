#pragma once
#include <string>
#include <vector>
#include <iostream>

using namespace std;

// Roles del personal de la empresa
enum RolUsuario {
    ROL_ADMIN,      // Administrador general de la empresa
    ROL_OPERADOR    // Conductor / Transportista de ruta
};

// Estructura de Usuario del Sistema
struct Usuario {
    string username;
    string password;
    string nombreCompleto;
    RolUsuario rol;
    string id_operador; // Vinculación con su unidad si es operador

    Usuario() : username(""), password(""), nombreCompleto(""), rol(ROL_OPERADOR), id_operador("") {}

    Usuario(string user, string pass, string nombre, RolUsuario r, string idOp = "")
        : username(user), password(pass), nombreCompleto(nombre), rol(r), id_operador(idOp) {}
};

// Declaración de funciones
void inicializarUsuarios();
bool registrarUsuario(string user, string pass, string nombre, RolUsuario rol, string idOp = "");
Usuario* autenticarUsuario(string user, string pass);
void cargarUsuariosDesdeArchivo();
void guardarUsuarioEnArchivo(const Usuario& u);
string rolToString(RolUsuario rol);
string generarSiguienteIdOperador();
Usuario* buscarOperadorPorId(const string& idOperador);
