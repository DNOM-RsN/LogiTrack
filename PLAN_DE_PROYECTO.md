# Plan de Proyecto Oficial: LogiTrack C++
**Sistema Inteligente de Logística y Rutas**  
*Universidad Tecnológica de Honduras (UTH) • Asignatura: Estructura de Datos*  
*Catedrático: MSC Fausto Iscoa • Período: Tercer Parcial • Modalidad: 5 Integrantes*

---

## 1. Contexto Académico y Origen del Proyecto

### 1.1 Conexión con los Códigos de Clase (`tercerparcial` y `HolaMundo`)
A lo largo del curso (primer y segundo parcial), se construyeron los fundamentos en arreglos multidimensionales, recursividad, pilas y colas (`queue`, `stack`). 

En el inicio del **Tercer Parcial** (`tercerparcial/ArbolesBinarios.cpp` y `HolaMundo/ArbolesBinariosParte2.cpp`), el catedrático **MSC Fausto Iscoa** introdujo el **Árbol Binario de Búsqueda (ABB / BST)** con:
- Estructura con punteros `Nodo* izquierda` y `Nodo* derecha`.
- Inserción y búsqueda recursiva con complejidad promedio $\mathcal{O}(\log n)$.
- Recorridos en profundidad (DFS): Preorden, Inorden y Postorden.
- Métricas del árbol: altura, conteo de nodos, nodos hoja, valores mínimos y máximos.
- Liberación recursiva obligatoria de memoria dinámica (`liberarArbol`).

### 1.2 El Salto al Proyecto Integrador (LogiTrack C++)
El proyecto **LogiTrack C++** toma esta base y la escala a un entorno empresarial real:
1. **De `int valor` a entidad `Paquete`:** El árbol ya no almacena enteros simples, sino registros completos de paquetería indexados por `ID_Seguimiento`.
2. **De estructuras lineales a no lineales:** Erradicar la degradación a $\mathcal{O}(n)$ de listas enlazadas en búsquedas de miles de envíos.
3. **Incorporación de Grafos Ponderados:** Modelado de la red de carreteras y ciudades con BFS, DFS y el algoritmo de Dijkstra para calcular distancias mínimas y costos.
4. **Procesamiento Masivo y Benchmarking:** Comparativa empírica real con `<chrono>` entre $\mathcal{O}(n^2)$ (Burbuja/Inserción) vs $\mathcal{O}(n \log n)$ (QuickSort) con lotes de 100, 1,000 y 10,000 registros, más ordenamiento externo por bloques (*runs*) ante límites de RAM.
5. **Acceso Inmediato en $\mathcal{O}(1)$:** Implementación de Tabla Hash propia para resolver consultas de clientes por cédula/teléfono sin demoras.

---

## 2. Organización del Equipo y Distribución de Roles (5 Integrantes)

La guía oficial estipula 5 áreas troncales directas. Con 5 integrantes, cada persona asume la titularidad completa de un módulo independiente:

| Integrante | Módulo Asignado | Archivos a su Cargo | Rol y Tareas Concretas |
| :--- | :--- | :--- | :--- |
| **Integrante 1** | **Arquitectura, E/S & Login** | `include/Paquete.h`<br>`src/Paquete.cpp`<br>`include/Login.h`<br>`src/Login.cpp`<br>`main.cpp`<br>`data/*.csv` | • **Cimiento del proyecto:** Structs `Cliente` y `Paquete`.<br>• Carga de archivos CSV (100, 1k, 10k).<br>• Interfaz de consola con Login y menús (Empresa y Cliente).<br>• Integración de módulos en `main.cpp`. |
| **Integrante 2** | **Módulo 1: Inventario (Árboles)** | `include/ArbolInventario.h`<br>`src/ArbolInventario.cpp` | • **Evolución del ABB de clase:** Adaptar el código de `tercerparcial/ArbolesBinarios.cpp` a objetos `Paquete`.<br>• Inserción por `ID_Seguimiento`, búsqueda rápida y baja de entregados.<br>• Recorridos In-Orden (reporte ordenado), Pre-Orden y Post-Orden.<br>• Función `liberarArbol()` para evitar memory leaks. |
| **Integrante 3** | **Módulo 2: Red y Rutas (Grafos)** | `include/GrafoRutas.h`<br>`src/GrafoRutas.cpp`<br>`data/red_ciudades.txt` | • Grafo ponderado de ciudades y distancias (Lista de adyacencia).<br>• Recorrido BFS (ciudades alcanzables en $N$ saltos usando `<queue>`).<br>• Recorrido DFS (conectividad de sucursales).<br>• Algoritmo de Dijkstra para la ruta óptima de distribución. |
| **Integrante 4** | **Módulo 3: Historiales (Ordenación)** | `include/Ordenamiento.h`<br>`src/Ordenamiento.cpp` | • Algoritmos internos: QuickSort vs Burbuja.<br>• Medición empírica con `<chrono>` sobre 10,000 registros.<br>• Mezcla Externa (runs en archivos temporales) simulando memoria RAM limitada. |
| **Integrante 5** | **Módulo 4: Clientes (Búsqueda & Hash)** | `include/TablaHash.h`<br>`src/TablaHash.cpp` | • Búsqueda binaria recursiva/iterativa $\mathcal{O}(\log n)$.<br>• Tabla Hash propia con función de dispersión matemática y colisiones por encadenamiento $\mathcal{O}(1)$.<br>• Destructor para liberar listas dinámicas. |

---

## 3. Matriz de Dependencias y Ruta Crítica (¿Quién necesita de quién?)

```mermaid
flowchart TD
    subgraph F0["FASE 0: Bloqueante Crítico (Día 1)"]
        INT1_P["Integrante 1:\ninclude/Paquete.h\n(Define structs Paquete y Cliente)"]
    end

    subgraph F1["FASE 1: Desarrollo en Paralelo"]
        INT1_CSV1["Int 1: data/envios_100.csv"]
        INT2_TREE["Integrante 2:\nArbolInventario (ABB/AVL)\n(Adaptación del código de clase)"]
        INT3_GRAPH["Integrante 3:\nGrafoRutas & red_ciudades.txt"]
    end

    subgraph F2["FASE 2: Procesamiento Masivo y Búsqueda"]
        INT1_CSV2["Int 1: data/envios_10000.csv"]
        INT4_SORT["Integrante 4:\nQuickSort vs Burbuja (<chrono>)"]
        INT5_HASH["Integrante 5:\nTabla Hash O(1)"]
        INT5_BIN["Integrante 5:\nBúsqueda Binaria O(log n)"]
    end

    subgraph F3["FASE 3: Integración en Consola"]
        INT1_MAIN["Integrante 1:\nLogin.cpp y main.cpp"]
    end

    INT1_P -->|Bloqueante: obligatorio para compilar| INT2_TREE
    INT1_P -->|Bloqueante: obligatorio para compilar| INT3_GRAPH
    INT1_P -->|Bloqueante: obligatorio para compilar| INT4_SORT
    INT1_P -->|Bloqueante: obligatorio para compilar| INT5_HASH

    INT1_CSV1 -->|Población de datos Hito 1| INT2_TREE
    INT1_CSV2 -->|Benchmark de 10k registros| INT4_SORT

    INT4_SORT -->|Entrega arreglo ordenado| INT5_BIN

    INT2_TREE -->|Funciones inventario| INT1_MAIN
    INT3_GRAPH -->|Función Dijkstra| INT1_MAIN
    INT4_SORT -->|Ordenamiento y Mezcla Externa| INT1_MAIN
    INT5_HASH -->|Búsqueda rápida clientes| INT1_MAIN
```

### Reglas de Operación del Equipo:
1. **Regla de Oro en Git:** Cada integrante trabaja exclusivamente en sus archivos asignados (`Modulo.h` y `Modulo.cpp`). Nadie edita los archivos de los demás, garantizando cero conflictos de merge.
2. **Prioridad Absoluta (Día 1):** El Integrante 1 debe subir `include/Paquete.h` de inmediato. Hasta que no exista, nadie puede compilar porque los demás módulos usan el tipo `Paquete`.
3. **Independencia en Hitos 1 y 2:** El Integrante 2 (Árboles) y el Integrante 3 (Grafos) pueden programar y probar al 100% sus módulos por separado.
4. **Cadena en Hito 3:** El Integrante 5 necesita que el Integrante 4 le proporcione el arreglo ordenado para verificar la **Búsqueda Binaria**.

---

## 4. Hoja de Ruta Paso a Paso por Archivo

### Integrante 1: `Paquete.h`, `Login.h`, `main.cpp`, `data/*.csv`
1. **`include/Paquete.h`:** Declarar struct `Cliente` (cédula, nombre, teléfono, dirección) y struct `Paquete` (id_seguimiento, peso, contenido, prioridad, fecha, estado, cliente remitente/receptor, ciudades origen/destino, operador).
2. **`data/`:** Generar archivos `envios_100.csv`, `envios_1000.csv` y `envios_10000.csv`. Programar `cargarDesdeCSV()` con `ifstream`.
3. **`include/Login.h` y `src/Login.cpp`:** Implementar el menú de autenticación y los menús interactivos de **Empresa** y **Cliente** según el diagrama de flujo.
4. **`main.cpp`:** Corregir `#include <iostream>`, inicializar estructuras dinámicas, precargar datos y ejecutar el bucle principal.

### Integrante 2: `include/ArbolInventario.h` y `src/ArbolInventario.cpp`
1. **Adaptar el código de clase:** Tomar la estructura de `tercerparcial/ArbolesBinarios.cpp`:
   ```cpp
   struct NodoArbol {
       Paquete paquete;
       NodoArbol* izquierda;
       NodoArbol* derecha;
       NodoArbol(Paquete p) : paquete(p), izquierda(nullptr), derecha(nullptr) {}
   };
   ```
2. **Inserción y Búsqueda:** `insertar(NodoArbol*& raiz, Paquete p)` comparando `p.id_seguimiento`. `buscar(NodoArbol* raiz, string id)`.
3. **Eliminación:** Implementar baja física de paquetes entregados considerando los 3 casos (hoja, 1 hijo, 2 hijos con reemplazo por sucesor inorden).
4. **Recorridos:** `recorrerInorden()` (reporte ordenado por ID), `recorrerPreorden()` y `recorrerPostorden()`.
5. **Memoria:** Adaptar `liberarArbol()` para destruir todos los nodos al salir.

### Integrante 3: `include/GrafoRutas.h` y `src/GrafoRutas.cpp`
1. **Estructura:** Lista de Adyacencia (`std::vector<std::vector<Arista>>`) y mapa de nombres de ciudades.
2. **Carga:** Leer `data/red_ciudades.txt` (`CiudadA CiudadB DistanciaKm Costo`).
3. **BFS:** Recorrido por niveles usando `std::queue` para identificar destinos en $N$ saltos.
4. **DFS:** Recorrido en profundidad recursivo para verificar conectividad.
5. **Dijkstra:** Calcular la ruta más corta y económica usando `std::priority_queue`.

### Integrante 4: `include/Ordenamiento.h` y `src/Ordenamiento.cpp`
1. **Ordenación Interna:** Implementar `quickSort()` $\mathcal{O}(n \log n)$ y `burbuja()` o `insercion()` $\mathcal{O}(n^2)$ por peso o fecha.
2. **Benchmark:** Función con `<chrono>` para medir y tabular tiempos con 100, 1,000 y 10,000 registros (15% rúbrica).
3. **Mezcla Externa:** Simular memoria fija (ej. 500 paquetes), dividir el archivo en bloques (*runs*) y fusionar mediante Mezcla Directa.

### Integrante 5: `include/TablaHash.h` y `src/TablaHash.cpp`
1. **Función Hash Propia:** Dispersión matemática de strings (método polinomial con módulo primo).
2. **Resolución de Colisiones:** Encadenamiento mediante listas enlazadas en cada índice para consultas directas en $\mathcal{O}(1)$ promedio.
3. **Búsqueda Binaria:** Algoritmo $\mathcal{O}(\log n)$ sobre el arreglo ordenado de clientes.
4. **Destructor:** Liberar todos los nodos de las listas de colisiones.

---

## 5. Cronograma por Hitos Académicos

| Hito | Momento | Entregable en VS Code | Criterios de Aprobación |
| :--- | :--- | :--- | :--- |
| **Hito 1** | **Semana actual (Árboles)** | • Estructura de carpetas modular.<br>• `Paquete.h` y carga de `envios_100.csv`.<br>• Módulo 1 (Árboles) operativo. | ABB funcional adaptado del código de clase de UTH, inserción por ID y reporte In-Orden visible en consola. |
| **Hito 2** | **1 semana antes de Grafos** | • `data/red_ciudades.txt`.<br>• Estructura del Grafo Ponderado con BFS, DFS y Dijkstra. | Red geográfica modelada y cálculo verificado de la ruta más corta entre dos sucursales. |
| **Hito 3** | **Ordenación y Búsqueda** | • Módulos 3 y 4 integrados.<br>• Benchmark empírico de `<chrono>` con 10,000 datos.<br>• Tabla Hash en $\mathcal{O}(1)$ y Mezcla Externa. | Demostración empírica de la brecha entre $\mathcal{O}(n^2)$ vs $\mathcal{O}(n \log n)$ y resolución de colisiones hash. |
| **Final** | **Cierre de Curso** | • Sistema integral completo.<br>• Menú interactivo con Login (Empresa y Cliente).<br>• 0 memory leaks y Defensa Oral (15-20 min). | Demostración fluida (7 min), arquitectura y punteros (5 min) y dominio individual de los 5 integrantes (5-8 min). |

---

## 6. Rúbrica Oficial de Evaluación (100%)

1. **Implementación de Estructuras y Algoritmos (35%):** Árboles (10%), Grafos (10%), Ordenación Interna/Externa (10%), Métodos de Búsqueda (5%).
2. **Defensa Individual del Código Fuente (25%):** Capacidad de cada estudiante para responder preguntas técnicas sobre cualquier archivo del proyecto.
3. **Análisis Empírico de Rendimiento (15%):** Medición real de tiempos con `<chrono>` con lotes de 100, 1k y 10k registros.
4. **Demostración en Vivo y Dominio Técnico (15%):** Fluidez durante la ejecución en consola y resolución de casos de prueba en tiempo real.
5. **Arquitectura y Gestión de Memoria en C++ (10%):** Modularización (`.h` y `.cpp`), uso correcto de punteros y memoria dinámica sin fugas.
