#pragma once

// Entrada y salida por consola: cout, cin
#include <iostream>

// Manejo de texto: string
#include <string>

using namespace std;

// Estados posibles de un paquete
enum EstadoPaquete {
    REGISTRADO,
    EN_TRANSITO,
    ENTREGADO
};

// Datos de una persona que maneja logística
struct Operador {
    string id_operador;
    string nombre;
    string telefono;
    string id_vehiculo;
    string placa_vehiculo;
    string ruta_asignada;
    bool en_servicio;

    Operador()
        : id_operador(""), nombre("Sin Asignar"), telefono(""),
          id_vehiculo(""), placa_vehiculo(""),
          ruta_asignada(""), en_servicio(false) {}

    Operador(string id, string nom, string tel,
             string idVehiculo, string placa, string ruta)
        : id_operador(id), nombre(nom), telefono(tel),
          id_vehiculo(idVehiculo), placa_vehiculo(placa),
          ruta_asignada(ruta), en_servicio(true) {}
};

// Datos del remitente o destinatario
struct Cliente {
    string id_cliente;
    string nombre;
    string direccion;
    string ciudad;
    string cedula;
    string telefono;

    Cliente()
        : id_cliente(""), nombre(""), direccion(""),
          ciudad(""), cedula(""), telefono("") {}

    Cliente(string id, string nom, string dir, string ciu,
            string ced, string tel)
        : id_cliente(id), nombre(nom), direccion(dir),
          ciudad(ciu), cedula(ced), telefono(tel) {}
};

// Datos principales del paquete
struct Paquete {
    string id_seguimiento;
    double peso;
    string contenido;
    int prioridad;
    string fecha_envio;
    EstadoPaquete estado;

    Cliente remitente;
    Cliente destinatario;

    string ciudad_origen;
    string ciudad_destino;
    string punto_entrega;

    double distancia;
    double costo;

    Operador operador;

    Paquete()
        : id_seguimiento(""), peso(0.0), contenido(""),
          prioridad(2), fecha_envio(""), estado(REGISTRADO),
          ciudad_origen(""), ciudad_destino(""),
          punto_entrega(""), distancia(0.0), costo(0.0) {}
};

// Convierte un estado numérico a texto
string estadoToString(EstadoPaquete estado);
<<<<<<< HEAD

// Muestra la ficha completa de un paquete
void mostrarInfoPaquete(const Paquete& p);

// Muestra la información de un operador
void mostrarInfoOperador(const Operador& op);
=======
string prioridadToString(int prioridad);
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
