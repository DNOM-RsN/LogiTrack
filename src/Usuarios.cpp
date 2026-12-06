#include "../include/Usuarios.h"
#include <fstream>
#include <iomanip>
#include <sstream>

// Lista en memoria de usuarios registrados
vector<Usuario> listaUsuarios;
const string RUTA_USUARIOS = "data/usuarios.txt";

string rolToString(RolUsuario rol) {
    return (rol == ROL_ADMIN) ? "ADMIN" : "OPERADOR";
}

// Busca el ID de operador más alto ("OP-XXX") y devuelve el siguiente disponible
string generarSiguienteIdOperador() {
    int numeroMayor = 100;
    const string prefijo = "OP-";

    for (const Usuario& usuario : listaUsuarios) {
        if (usuario.id_operador.compare(0, prefijo.size(), prefijo) == 0) {
            try {
                int numero = stoi(usuario.id_operador.substr(prefijo.size()));
                if (numero > numeroMayor) {
                    numeroMayor = numero;
                }
            } catch (...) {
                // Ignora IDs con formato numérico inválido
            }
        }
    }

    ostringstream idNuevo;
    idNuevo << "OP-" << setw(3) << setfill('0') << (numeroMayor + 1);
    return idNuevo.str();
}

// Busca un operador registrado por su ID de unidad (ej: "OP-101")
Usuario* buscarOperadorPorId(const string& idOperador) {
    for (auto& u : listaUsuarios) {
        if (u.rol == ROL_OPERADOR && u.id_operador == idOperador) {
            return &u;
        }
    }
    return nullptr;
}

// Carga usuarios desde disco o precarga cuentas iniciales
void inicializarUsuarios() {
    cargarUsuariosDesdeArchivo();

    // Cuentas por defecto si el archivo está vacío (admin / admin)
    if (listaUsuarios.empty()) {
        registrarUsuario("admin", "admin", "Administrador Principal", ROL_ADMIN);
        registrarUsuario("carlos", "1234", "Carlos Lopez (Conductor)", ROL_OPERADOR, "OP-101");
        registrarUsuario("mario", "1234", "Mario Gomez (Conductor)", ROL_OPERADOR, "OP-102");
    }
}

// Carga desde archivo de texto plano
void cargarUsuariosDesdeArchivo() {
    listaUsuarios.clear();
    ifstream archivo(RUTA_USUARIOS);
    if (!archivo.is_open()) return;

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string user, pass, nombre, rolStr, idOp;

        getline(ss, user, ',');
        getline(ss, pass, ',');
        getline(ss, nombre, ',');
        getline(ss, rolStr, ',');
        getline(ss, idOp, ',');

        RolUsuario rol = (rolStr == "ADMIN") ? ROL_ADMIN : ROL_OPERADOR;
        listaUsuarios.push_back(Usuario(user, pass, nombre, rol, idOp));
    }
    archivo.close();
}

// Guarda un usuario nuevo al final del archivo
void guardarUsuarioEnArchivo(const Usuario& u) {
    ofstream archivo(RUTA_USUARIOS, ios::app);
    if (archivo.is_open()) {
        archivo << u.username << ","
                << u.password << ","
                << u.nombreCompleto << ","
                << rolToString(u.rol) << ","
                << u.id_operador << "\n";
        archivo.close();
    }
}

// Registra un nuevo usuario verificando que no esté repetido
bool registrarUsuario(string user, string pass, string nombre, RolUsuario rol, string idOp) {
    for (const auto& u : listaUsuarios) {
        if (u.username == user) {
            return false; // El nombre de usuario ya existe
        }
    }

    // Si es operador y no se especificó ID manual, se genera automáticamente
    if (rol == ROL_OPERADOR) {
        if (idOp.empty()) {
            idOp = generarSiguienteIdOperador();
        }
    } else {
        idOp = "";
    }

    Usuario nuevo(user, pass, nombre, rol, idOp);
    listaUsuarios.push_back(nuevo);
    guardarUsuarioEnArchivo(nuevo);
    return true;
}

// Busca y valida las credenciales; retorna el puntero al usuario si es correcto
Usuario* autenticarUsuario(string user, string pass) {
    for (auto& u : listaUsuarios) {
        if (u.username == user && u.password == pass) {
            return &u;
        }
    }
    return nullptr; // Credenciales incorrectas
}
