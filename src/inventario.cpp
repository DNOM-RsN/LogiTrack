#include "../include/inventario.h"
#include "../include/Paquete.h"

#include <iostream>
#include <string>

using namespace std;

// 4. Nodo del Árbol Binario
struct Nodo {
    Paquete dato;
    Nodo* izquierda;
    Nodo* derecha;
};

// Raíz global del árbol de inventario de paquetes
Nodo* arbolPaquetes = nullptr;

// Crear un nodo nuevo
Nodo* crearNodo(Paquete p) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = p;
    nuevo->izquierda = nullptr;
    nuevo->derecha = nullptr;
    return nuevo;
}

// Insertar un paquete en el árbol comparando id_seguimiento
Nodo* insertar(Nodo* raiz, Paquete p) {
    if (raiz == nullptr) {
        return crearNodo(p);
    }

    if (p.id_seguimiento < raiz->dato.id_seguimiento) {
        raiz->izquierda = insertar(raiz->izquierda, p);
    } else if (p.id_seguimiento > raiz->dato.id_seguimiento) {
        raiz->derecha = insertar(raiz->derecha, p);
    } else {
        // A diferencia del inventario (que sumaba stock), aquí no permitimos IDs duplicados
        cout << "Aviso: Ya existe un paquete con el ID " << p.id_seguimiento << endl;
    }

    return raiz;
}

// Buscar un paquete por su id_seguimiento
Nodo* buscar(Nodo* raiz, string id) {
    if (raiz == nullptr || raiz->dato.id_seguimiento == id) {
        return raiz;
    }

    if (id < raiz->dato.id_seguimiento) {
        return buscar(raiz->izquierda, id);
    } else {
        return buscar(raiz->derecha, id);
    }
}

// Imprimir un paquete en detalle
void imprimirPaquete(Paquete p) {
    cout << "----------------------------------------\n";
    cout << "ID:           " << p.id_seguimiento << "\n";
    cout << "Contenido:    " << p.contenido << " (" << p.peso << " kg)\n";
    cout << "Prioridad:    " << p.prioridad << "\n";
    cout << "Fecha envio:  " << p.fecha_envio << "\n";
    cout << "Estado:       " << estadoToString(p.estado) << "\n";
    cout << "Remitente:    " << p.remitente.nombre << " (" << p.remitente.direccion << ")\n";
    cout << "Destinatario: " << p.destinatario.nombre << " (" << p.destinatario.direccion << ")\n";
}

// Recorrido Inorden: muestra todos los paquetes ordenados alfabéticamente por ID
void mostrarInorden(Nodo* raiz) {
    if (raiz == nullptr) return;
    mostrarInorden(raiz->izquierda);
    imprimirPaquete(raiz->dato);
    mostrarInorden(raiz->derecha);
    
}
void mostrarInorden() {
    if (arbolPaquetes == nullptr) {
        cout << "No hay paquetes en el inventario.\n";
        return;
    }
    mostrarInorden(arbolPaquetes);
}

// Liberar memoria al finalizar
void liberarArbol(Nodo* raiz) {
    if (raiz == nullptr) return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    delete raiz;
}


       
    

    

    