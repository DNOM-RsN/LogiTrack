#pragma once
#include "Usuarios.h"

// Menú principal del sistema
void mostrarMenuPrincipal();

// Menú de consulta rápida para clientes
void menuRastrearCliente();

// Menús de la empresa según el rol
void menuAdmin(Usuario *user);
void menuOperador(Usuario *user);
