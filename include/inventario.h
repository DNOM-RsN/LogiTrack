#pragma once
#include "Paquete.h"
#include <vector>

// Nodo del arbol binario para guardar paquetes
struct Nodo {
    Paquete dato;
    Nodo* izquierda;
    Nodo* derecha;
};

// Raiz del arbol de inventario
extern Nodo* arbolPaquetes;

// Funciones basicas del arbol
// Se usa referencia constante (const &) para no duplicar objetos grandes en memoria
Nodo* crearNodo(const Paquete& p);
Nodo* insertar(Nodo* raiz, const Paquete& p);
Nodo* buscar(Nodo* raiz, const string& id);
Nodo* encontrarMinimo(Nodo* raiz);
Nodo* eliminar(Nodo* raiz, const string& id);

// Calculo de cobro
double calcularCobro(const Paquete& p);

// Impresion en ficha, tabla y recorridos
void imprimirPaquete(const Paquete& p);
void imprimirEncabezadoTabla();
void imprimirFilaTabla(const Paquete& p);
void imprimirPieTabla();
void mostrarInorden(Nodo* raiz);
void mostrarPreorden(Nodo* raiz);
void mostrarPostorden(Nodo* raiz);

// Carga inicial, persistencia en .txt y filtros de paquetes
void cargarPaquetesPrueba();
void cargarInventarioDesdeArchivo();
void guardarInventarioEnArchivo();
string generarSiguienteIdPaquete();
void recolectarInorden(Nodo* raiz, vector<Paquete>& lista);
vector<Paquete> filtrarPorEstado(Nodo* raiz, EstadoPaquete estado);
vector<Paquete> filtrarPorFecha(Nodo* raiz, const string& fechaInicio, const string& fechaFin);
vector<Paquete> filtrarPorOperador(Nodo* raiz, const string& idOperador);

// Conteo, altura y limpieza de memoria
int contarNodos(Nodo* raiz);
int contarHojas(Nodo* raiz);
int calcularAltura(Nodo* raiz);
void liberarArbol(Nodo* raiz);

// Funciones usadas desde el menu
void mostrarInorden();
void menuInsertarPaquete();
void menuBuscarPaquete();
void menuEliminarPaquete();
void menuReportesArbol();

extern bool inventarioCargado;
bool guardarInventarioEnArchivo();