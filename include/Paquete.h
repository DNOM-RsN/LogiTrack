#pragma once
#include <iostream>
#include <string>

using namespace std;

// 1. Estados posibles del paquete
enum EstadoPaquete {
  REGISTRADO,  // En bodega
  EN_TRANSITO, // Con el operador en ruta
  ENTREGADO    // Entregado al destinatario
};

// 2. Estructura del Operador Logístico / Conductor
struct Operador {
  string id_operador;    // Ej: "OP-101"
  string nombre;         // Nombre del conductor
  string telefono;       // Teléfono de contacto
  string placa_vehiculo; // Placa del camión o unidad
  string ruta_asignada;  // Ciudad origen -> Ciudad destino
  bool en_servicio;

  Operador()
      : id_operador("OP-000"), nombre("Sin Asignar"), telefono(""),
        placa_vehiculo("N/A"), ruta_asignada("N/A"), en_servicio(false) {}
  Operador(string id, string nom, string tel, string placa, string ruta)
      : id_operador(id), nombre(nom), telefono(tel), placa_vehiculo(placa),
        ruta_asignada(ruta), en_servicio(true) {}
};

// 3. Estructura del Cliente (Remitente y Receptor)
struct Cliente {
  string id_cliente; // Teléfono o cédula (clave para Tabla Hash del Int. 5)
  string nombre;
  string direccion;
  string ciudad;
  string cedula;
  string telefono;

  Cliente()
      : id_cliente(""), nombre(""), direccion(""), ciudad(""), cedula(""),
        telefono("") {}
  Cliente(string id, string nom, string dir, string ciu, string ced, string tel)
      : id_cliente(id), nombre(nom), direccion(dir), ciudad(ciu), cedula(ced),
        telefono(tel) {}
};

// 4. Estructura Principal del Paquete
struct Paquete {
  string id_seguimiento; // Código único de paquete
  double peso;           // Peso en kg
  string contenido;      // Qué incluye el paquete
  int prioridad;         // 1: Alta, 2: Media, 3: Baja
  string fecha_envio;   // Formato: AAAA-MM-DD
  EstadoPaquete estado; // REGISTRADO, EN_TRANSITO, ENTREGADO
  Cliente remitente;    // Datos del cliente remitente
  Cliente destinatario; // Datos del receptor

  string ciudad_origen;  // Ciudad de salida (Grafo Int. 3)
  string ciudad_destino; // Ciudad de entrega (Grafo Int. 3)
  string punto_entrega;  // Dirección o sucursal de entrega

  Operador operador; // Operador logístico asignado a la ruta

  Paquete() : id_seguimiento(""), peso(0.0), prioridad(2), estado(REGISTRADO) {}
};

// Prototipos de funciones auxiliares
void mostrarInfoPaquete(const Paquete &p);
void mostrarInfoOperador(const Operador &op);
string estadoToString(EstadoPaquete estado);
string prioridadToString(int prioridad);
