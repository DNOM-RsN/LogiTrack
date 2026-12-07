#include "../include/Paquete.h"
#include <iomanip>

string estadoToString(EstadoPaquete estado) {
    switch (estado) {
        case REGISTRADO:   return "En Bodega (Registrado)";
        case EN_TRANSITO:  return "En Transito con Operador";
        case ENTREGADO:    return "Entregado con Exito";
        default:           return "Desconocido";
    }
}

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
