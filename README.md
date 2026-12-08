# LogiTrack C++
**Sistema Inteligente de Logística y Rutas**  
*Universidad Tecnológica de Honduras (UTH) • Asignatura: Estructura de Datos*  
*Catedrático: MSC Fausto Iscoa • Período: Tercer Parcial • Modalidad: 5 Integrantes*

---
## 🗺️ Diagrama de Flujo del Sistema (Consola Interactiva)

<img width="2862" height="1702" alt="CPP drawio" src="https://github.com/user-attachments/assets/d6e8b3d3-e0f2-44e7-b819-33811e06149d" />

---
## 📌 Documentación y Plan de Trabajo

El plan de trabajo completo, la distribución de módulos, la matriz de dependencias y la guía paso a paso están disponibles en:

- 📄 **Plan de Proyecto en Markdown:** [PLAN_DE_PROYECTO.md](file:///c:/Users/Usuario/Documents/Github/LogiTrack/PLAN_DE_PROYECTO.md)
- 🌐 **Dashboard Interactivo en HTML:** [plan_de_proyecto.html](file:///c:/Users/Usuario/Documents/Github/LogiTrack/plan_de_proyecto.html) *(Ábrelo con doble clic en tu navegador)*

---

## 👥 Equipo — GRUPO 7 (Desarrolladores)

| Integrante | Cuenta | Rol y Módulos |
| :--- | :---: | :--- |
| **Darwin Noe Ordonez Martinez** | `202210120262` | **Integrante 1 (Arquitectura, E/S & Login):** `Paquete.h`, `Login.h`, `Registro.h`, `Menu.h`, `main.cpp`, `data/usuarios.txt`, `data/paquetes.txt`. |
| **Alejandro Roman Dominguez Alfaro** | `202610010190` | **Integrante 2 (Módulo 1: Árboles - Inventario):** `inventario.h`, `inventario.cpp`. |
| **Diego Samuel Rodas Merlo** | `202610120287` | **Integrante 3 (Módulo 2: Grafos - Red y Rutas):** `GrafoRutas.h`, `GrafoRutas.cpp`, `data/red_ciudades.txt`. |
| **Jose Alexander Romero Pineda** | `202610050067` | **Integrante 4 (Módulo 3: Historiales - Ordenación Masiva):** `Ordenamiento.h`, `Ordenamiento.cpp`, `data/paquetes_100/1000/10000.csv`. |
| **Nuriz Alejandra Velasquez Padilla** | `202420020004` | **Integrante 5 (Módulo 4: Clientes - Búsqueda & Hash):** `TablaHash.h`, `TablaHash.cpp`, `data/clientes.txt`. |

---

## 📁 Estructura del Repositorio

```
LogiTrack/
├── data/              # Datasets de prueba (.csv / .txt) con 100, 1,000 y 10,000 registros
├── include/           # Cabeceras (.h) con declaraciones y structs
├── src/               # Implementaciones (.cpp) de cada módulo
├── main.cpp           # Menú interactivo, integración y benchmark con <chrono>
├── PLAN_DE_PROYECTO.md # Plan de trabajo detallado
└── plan_de_proyecto.html # Dashboard web interactivo del proyecto
```

---

## 🚀 Compilación y Ejecución

Para compilar el proyecto en Visual Studio Code con `g++`:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp src/*.cpp -Iinclude -o LogiTrack.exe
./LogiTrack.exe
```
