    #include "../include/Paquete.h"
    #include <iomanip>

    using namespace std;

    string estadoToString(EstadoPaquete estado) {
        if (estado == REGISTRADO) {
            return "Registrado";
        }
        if (estado == EN_TRANSITO) {
            return "En tránsito";
        }
        if (estado == ENTREGADO) {
            return "Entregado";
        }
        return "Desconocido";
    }

<<<<<<< HEAD
    void mostrarInfoOperador(const Operador& op) {
        cout << "Operador: " << op.nombre << "\n";
        cout << "ID operador: " << op.id_operador << "\n";
        cout << "ID vehículo: " << op.id_vehiculo << "\n";
        cout << "Placa: " << op.placa_vehiculo << "\n";
        cout << "Ruta: " << op.ruta_asignada << "\n";
    }

    void mostrarInfoPaquete(const Paquete& p) {
        cout << "\n============================================================\n";
        cout << " DETALLE DEL PAQUETE " << p.id_seguimiento << "\n";
        cout << "============================================================\n";

        cout << "Contenido: " << p.contenido << "\n";
        cout << "Peso: " << fixed << setprecision(2) << p.peso << " kg\n";
        cout << "Prioridad: " << p.prioridad << "\n";
        cout << "Fecha de envío: " << p.fecha_envio << "\n";
        cout << "Estado: " << estadoToString(p.estado) << "\n";

        cout << "------------------------------------------------------------\n";
        cout << "Operador asignado:\n";
        cout << "  ID: " << p.operador.id_operador << "\n";
        cout << "  Nombre: " << p.operador.nombre << "\n";
        cout << "  Vehículo: " << p.operador.id_vehiculo << "\n";
        cout << "  Placa: " << p.operador.placa_vehiculo << "\n";

        cout << "------------------------------------------------------------\n";
        cout << "Remitente:\n";
        cout << "  ID: " << p.remitente.id_cliente << "\n";
        cout << "  Nombre: " << p.remitente.nombre << "\n";
        cout << "  Teléfono: " << p.remitente.telefono << "\n";
        cout << "  Dirección: " << p.remitente.direccion << "\n";
        cout << "  Ciudad: " << p.remitente.ciudad << "\n";

        cout << "Destinatario:\n";
        cout << "  ID: " << p.destinatario.id_cliente << "\n";
        cout << "  Nombre: " << p.destinatario.nombre << "\n";
        cout << "  Teléfono: " << p.destinatario.telefono << "\n";
        cout << "  Dirección: " << p.destinatario.direccion << "\n";
        cout << "  Ciudad: " << p.destinatario.ciudad << "\n";

        cout << "------------------------------------------------------------\n";
        cout << "Ruta: " << p.ciudad_origen << " -> " << p.ciudad_destino << "\n";
        cout << "Punto de entrega: " << p.punto_entrega << "\n";
        cout << "Distancia: " << p.distancia << " km\n";
        cout << "Costo: L " << p.costo << "\n";
        cout << "============================================================\n";
    }
=======
string prioridadToString(int prioridad) {
    switch (prioridad) {
        case 1:  return "Alta";
        case 2:  return "Media";
        case 3:  return "Baja";
        default: return "Desconocida";
    }
}

void mostrarInfoOperador(const Operador& op) {
    cout << " [Operador: " << op.nombre << " | ID: " << op.id_operador 
         << " | Placa: " << op.placa_vehiculo << " | Ruta: " << op.ruta_asignada << "]\n";
}

void mostrarInfoPaquete(const Paquete& p) {
    cout << "\n============================================================\n";
    cout << "             DETALLE DEL PAQUETE #" << p.id_seguimiento << "\n";
    cout << "============================================================\n";
    cout << " Contenido:         " << p.contenido << "\n";
    cout << " Peso:              " << fixed << setprecision(2) << p.peso << " kg\n";
    cout << " Prioridad:         " << prioridadToString(p.prioridad) << " (" << p.prioridad << ")\n";
    cout << " Fecha de Envio:    " << p.fecha_envio << "\n";
    cout << " Estado Actual:     " << estadoToString(p.estado) << "\n";
    cout << "------------------------------------------------------------\n";
    cout << " OPERADOR ASIGNADO: " << p.operador.nombre << " (" << p.operador.id_operador << ")\n";
    cout << " Vehiculo Placa:    " << p.operador.placa_vehiculo << "\n";
    cout << " Ruta del Operador: " << p.operador.ruta_asignada << "\n";
    cout << "------------------------------------------------------------\n";
    cout << " Remitente:         " << p.remitente.nombre
         << " [ID: " << p.remitente.cedula << " | Tel: " << p.remitente.telefono << "]\n";
    cout << " Origen:            " << p.ciudad_origen << "\n";
    cout << " Receptor:          " << p.destinatario.nombre
         << " [ID: " << p.destinatario.cedula << " | Tel: " << p.destinatario.telefono << "]\n";
    cout << " Destino:           " << p.ciudad_destino << " - " << p.punto_entrega << "\n";
    cout << "============================================================\n";
}
>>>>>>> be847529caa733177cf3a40df206007d8b35f5e7
