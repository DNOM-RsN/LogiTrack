#pragma once
#include "Usuarios.h"

// Pantalla principal de acceso
void mostrarPantallaLogin();

// Procesos de acceso
void procesarLoginPersonal();
void rastrearPaqueteCliente(); // El cliente solo ingresa su ID_Seguimiento

// Menús de la empresa según el rol
void menuAdmin(Usuario* user);
void menuOperador(Usuario* user);

// Función administrativa para crear nuevos usuarios
void subMenuCrearUsuario();
