@'
# Planificador Académico y Generador Inteligente de Horarios (FI-UNAM)

Sistema modular de consola desarrollado en **C99** para la administración de oferta académica y generación automática de horarios libres de traslapes en la Facultad de Ingeniería de la UNAM.

* **Asignatura:** Estructura de Datos y Algoritmos I (EDAI) — Semestre 2027-1
* **Equipo:** Equipo alfa buena onda maravilla escuadrón lobo
* **Integrantes:**
  * Castillo Espinoza Anette Hasabneya
  * Salinas Camacho Luis Eduardo
* **Tablero Kanban:** [GitHub Projects](https://github.com/users/luissalinas-ux/projects/1)

---

## Características Principales

* **Arquitectura de TADs Opacos:** Ocultamiento total de información (`struct` definidos exclusivamente en los archivos `.c`) y compilación estricta sin advertencias (`-Wall -Wextra -Werror -std=c99`).
* **Estructuras de Datos Genéricas (`void*`):**
  * `DLL`: Lista doblemente enlazada con soporte para modo propietario (`DLL_DestroyFn`) y modo referencia, búsqueda lineal y ordenamiento.
  * `Stack`: Pila LIFO implementada sobre `DLL` para gestionar el historial **Deshacer** (*Undo*) en inscripciones y bajas.
  * `Queue`: Cola FIFO implementada sobre `DLL` para administrar la fila de turnos de atención de alumnos.
* **Generador Automático (*Backtracking*):** Algoritmo recursivo con pre-filtrado y poda temprana que encuentra todas las combinaciones de grupos sin traslapes horarios y respetando franjas horarias bloqueadas por el estudiante.
* **Persistencia en CSV:** Exportación e importación del catálogo de materias, profesores y grupos (`data/materias.csv`, `data/profesores.csv`, `data/grupos.csv`), además de un catálogo precargado con asignaturas de la FI-UNAM.

---

## Estructura del Repositorio

```text
PlanificadorHorarios/
├── include/                # Interfaces públicas (.h) de los TADs opacos
├── src/                    # Implementaciones privadas (.c) y CLI (main.c)
├── docs/                   # Reporte de Hipótesis, captura Kanban y salida Doxygen
├── data/                   # Archivos CSV de persistencia local
├── build/                  # Ejecutable compilado
└── Doxyfile                # Configuración de documentación automática