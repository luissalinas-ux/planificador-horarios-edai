# Planificador Académico y Generador Inteligente de Horarios (FI-UNAM)

Sistema de consola desarrollado en **C99** bajo el paradigma de **Tipos Abstractos de Datos (TADs) opacos** para la asignatura **Estructura de Datos y Algoritmos I (EDAI)** de la Facultad de Ingeniería, UNAM.

## Equipo de Desarrollo
* **Equipo:** Equipo alfa buena onda maravilla escuadrón lobo
* **Integrantes:**
  * Castillo Espinoza Anette Hasabneya
  * Salinas Camacho Luis Eduardo
* **Tablero Kanban de Seguimiento:** [Ver proyecto en GitHub Projects](https://github.com/users/luissalinas-ux/projects/1)

## Características Principales
* **Interfaz Intuitiva en 3 Módulos:**
  1. **Catálogo Académico:** Exploración jerárquica (`Asignaturas -> Grupos, Profesor y Horarios`), búsqueda por clave o nombre, gestión CRUD con validación de integridad horaria y persistencia en CSV.
  2. **Mi Inscripción:** Horario semanal en formato de tabla matricial (`Lun`–`Sab` por bloques de 2 horas impares de `07:00` a `21:00`), inscripción/baja con control de cupos, cola FIFO de asignaturas pendientes por planificar e historial completo de **Deshacer (`Undo`)** y **Rehacer (`Redo`)**.
  3. **Optimizador de Horarios:** Configuración de franjas horarias no disponibles y generación automática de combinaciones libres de traslapes mediante **Backtracking recursivo con poda temprana**.
* **Navegación con Pila (`Stack`):** Control de historial de pantallas para regresar con `0. Atrás` y cancelación segura en cualquier formulario.
* **Validación Académica:** Verificación estricta de sesiones de 2 horas en horarios impares (`07:00`–`21:00`) y consistencia en los días hábiles (`Lun`–`Vie`, con sábado opcional) entre los grupos de una misma asignatura.

## Estructura del Proyecto

```text
planificador-horarios-edai/
├── include/          # Interfaces públicas opacas (.h) documentadas con Doxygen
├── src/              # Implementaciones privadas (.c) y cliente CLI (main.c)
├── data/             # Archivos CSV de persistencia (materias, profesores, grupos)
├── docs/             # Reporte técnico (Reporte_Hipotesis.md) y manual Doxygen
├── build/            # Directorio de salida para el binario compilado
├── Doxyfile          # Configuración para generación de documentación HTML
└── README.md
```

## Compilación y Ejecución (Linux / macOS / Windows MinGW)

```bash
mkdir -p build data
gcc -Wall -Wextra -Werror -std=c99 -Iinclude src/*.c -o build/planificador
./build/planificador
```

## Generación de Documentación Técnica (Doxygen)

```bash
doxygen Doxyfile
```