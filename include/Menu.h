#pragma once
#include "Usuarios.h"

// Menú principal del sistema
void mostrarMenuPrincipal();

// Menú de consulta rápida para clientes (sin login)
void menuRastrearCliente();

// Menús de la empresa según el rol.
// Se pasa const Usuario& (sobre una copia segura) para evitar que un registro nuevo
// mueva el vector en memoria e invalide un puntero (dangling pointer).
void menuAdmin(const Usuario& user);
void menuOperador(const Usuario& user);
