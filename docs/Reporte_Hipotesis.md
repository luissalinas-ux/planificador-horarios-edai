# Reporte de Proyecto: Hipótesis

**Universidad Nacional Autónoma de México**  
**Facultad de Ingeniería**  
**Asignatura:** Estructura de Datos y Algoritmos I (EDAI)  
**Semestre:** 2027-1  

* **Nombre del proyecto:** Planificador Académico y Generador Inteligente de Horarios Universitarios (FI-UNAM)
* **Equipo:** Equipo alfa buena onda maravilla escuadrón lobo
* **Integrantes:**
  1. Castillo Espinoza Anette Hasabneya
  2. Salinas Camacho Luis Eduardo
* **Repositorio de código:** https://github.com/luissalinas-ux/planificador-horarios-edai.git
* **Tablero de planificación:** https://github.com/users/luissalinas-ux/projects/1

---

### 1 Planteamiento del problema y Justificación
En la Facultad de Ingeniería de la UNAM, cada inicio de semestre miles de estudiantes enfrentan un proceso complejo al conformar su carga académica. Actualmente, el alumnado consulta de manera manual la oferta de horarios publicada por la División de Servicios Escolares, anota en hojas de cálculo o cuadernos los grupos de su interés y verifica uno por uno que no existan traslapes entre sesiones teóricas y de laboratorio, que la suma de créditos respete los límites reglamentarios y que la distribución diaria resulte viable. Este método artesanal consume horas de trabajo, provoca errores humanos en la verificación de empalmes y obliga al estudiante a improvisar combinaciones subóptimas cuando el cupo de un grupo deseado se agota durante el turno de inscripción.

Ante esta problemática de carácter social dentro de nuestra comunidad universitaria, el equipo desarrollará un **Planificador Académico y Generador Inteligente de Horarios Universitarios** mediante una aplicación de consola modular. El propósito central consiste en sustituir la planeación manual por un sistema local capaz de administrar el catálogo semestral de asignaturas, grupos y docentes con validación automática de compatibilidad horaria, permitir al estudiante construir, deshacer o rehacer selecciones paso a paso y generar automáticamente todas las combinaciones válidas de horarios libres de traslapes según sus preferencias y disponibilidad. Con ello, la comunidad estudiantil de la Facultad de Ingeniería obtendrá una herramienta gratuita, rápida y confiable que reduce el estrés previo a las inscripciones y optimiza el aprovechamiento de su tiempo académico.

El desarrollo del proyecto se llevará a cabo el semestre en curso, utilizando infraestructura tecnológica de costo cero basada en software libre y herramientas estándar de desarrollo en lenguaje C99, control de versiones con Git y gestión colaborativa en la nube. Al tratarse de un proyecto de impacto social y académico orientado al bienestar estudiantil, no se persiguen ganancias comerciales directas ni cobros por licencia; su retorno de valor radica en el ahorro de tiempo para los alumnos y en su potencial adopción como herramienta de apoyo por consejeros académicos o agrupaciones estudiantiles. A lo largo de su construcción, los integrantes del equipo consolidarán un aprendizaje significativo al conectar los fundamentos teóricos de abstracción de datos, manejo dinámico de memoria, diseño modular y algoritmos de búsqueda exhaustiva con poda (*Backtracking*) en un producto de ingeniería funcional y verificable.

---

## 2. Hipótesis de Solución

Si se diseña e implementa un sistema modular basado en Tipos Abstractos de Datos (TAD) totalmente encapsulados y estructuras dinámicas doblemente enlazadas (`DLL`, `Stack` y `Queue`), acoplado a un motor de búsqueda por retroceso (*Backtracking*) con validación integral de compatibilidad horaria y persistencia en archivos estructurados, entonces será posible administrar eficientemente la oferta académica de la Facultad y generar de manera automática horarios libres de traslapes que cumplan las restricciones de disponibilidad del estudiante, eliminando los errores de planeación manual en tiempos de respuesta imperceptibles para el usuario.

### 2.1 Alcance del Producto Mínimo Viable (MVP)
* **Funcionalidades incluidas en el MVP:**
  1. **Catálogo Académico Jerárquico y CRUD:** Consulta de asignaturas con despliegue jerárquico de sus grupos ofertados y profesor titular asignado, búsqueda por clave o nombre, y altas/bajas con validación de integridad (sesiones de 2 horas en bloques impares de `07:00` a `21:00` y consistencia en los días de clase de lunes a viernes entre grupos de una misma materia, con sábado exento).
  2. **Planificación FIFO e Inscripción Interactiva:** Cola de materias pendientes por planificar (`Queue` FIFO) para organizar las asignaturas deseadas, inscripción y baja de grupos con validación instantánea de cupo y traslapes, e historial completo de **Deshacer (`Undo`)** y **Rehacer (`Redo`)** respaldado por pilas (`Stack` LIFO).
  3. **Interfaz Intuitiva en 3 Módulos y Navegación con Pila:** Menú principal estructurado en *Catálogo Académico*, *Mi Inscripción* y *Optimizador*, con historial de pantallas gobernado por una pila (`Stack`) para regresar con `0. Atrás` y cancelar cualquier captura intermedia.
  4. **Visualización Matricial del Horario:** Despliegue tabular semanal (`Lun` a `Sab` en filas y bloques de 2 horas impares desde la primera hasta la última clase de la semana en columnas), acompañado del detalle de profesores y créditos acumulados.
  5. **Generación Automática por Backtracking:** Combinación automática de horarios sin traslapes respetando franjas horarias bloqueadas por el alumno, tomando directamente las materias de su cola FIFO o claves ingresadas manualmente.
  6. **Persistencia en CSV:** Guardado y carga del catálogo de materias, profesores y grupos en archivos de texto estructurado (`data/*.csv`).
* **Funcionalidades fuera del alcance de este MVP (futuras iteraciones):**
  1. Conexión directa en tiempo real con los servidores oficiales de inscripción de la UNAM (DGAE/SSA).
  2. Interfaz gráfica de usuario (GUI) o aplicación móvil.
  3. Gestión multiusuario concurrente en red o bases de datos distribuidas.

---

## 3. Vista de Usuario

### 3.1 Perfil del usuario y contexto de uso
El usuario objetivo del sistema es un estudiante de licenciatura de la Facultad de Ingeniería de la UNAM con conocimientos básicos de operación en computadora, que necesita planificar y validar su carga semestral antes de su fecha y hora asignada de inscripción. El sistema se opera directamente desde una terminal de texto mediante tres módulos principales claros y secuenciales, sin requerir conexión a internet.

### 3.2 Flujo de interacción (Entradas y Salidas)
1. **Inicio y carga de información:** Al abrir el programa, el sistema precarga un catálogo representativo de asignaturas y grupos (o carga los archivos CSV guardados en `data/`) e inicializa la sesión activa del estudiante junto con la pila de navegación.
2. **Catálogo Académico (Módulo 1):** El estudiante explora la tabla limpia de asignaturas (`Clave`, `Asignatura`, `Créditos`, `Grupos`). Al seleccionar una materia, el sistema despliega todos sus grupos con el profesor asignado, cupo y bloques horarios, permitiendo inscribir un grupo o encolar la asignatura directamente. También permite buscar materias, dar de alta/baja asignaturas o grupos verificando su consistencia horaria y sincronizar archivos CSV.
3. **Mi Inscripción (Módulo 2):** El alumno consulta su horario semanal en formato de tabla matricial, despacha en orden FIFO la siguiente asignatura de su cola de materias por planificar, inscribe o da de baja grupos y utiliza **Deshacer (`Undo`)** o **Rehacer (`Redo`)** viendo en tiempo real qué movimiento será revertido o reaplicado.
4. **Optimizador de Horarios (Módulo 3):** El alumno configura franjas horarias no disponibles (por trabajo, traslado o comida) y ejecuta el generador automático (*Backtracking*) sobre las materias acumuladas en su cola FIFO o sobre claves específicas. El sistema muestra todas las combinaciones válidas en formato tabular y permite adoptar la opción elegida directamente como horario activo.

### 3.3 Boceto de la interfaz en consola y tabla de horario

```text
+------------------------------------------------------------------+
|         PLANIFICADOR ACADEMICO DE HORARIOS - FI-UNAM             |
+------------------------------------------------------------------+
  Estudiante: Estudiante FI-UNAM | Inscritas: 3 | Creditos: 28
  Catalogo: 5 asignaturas | Cola pendiente (FIFO): 1 (Siguiente: 1324)
--------------------------------------------------------------------
  [MENU PRINCIPAL]
   1. Catalogo Academico   (Ver asignaturas, grupos, profesores y CSV)
   2. Mi Inscripcion       (Mi horario, cola FIFO, altas/bajas, Undo/Redo)
   3. Optimizador          (Franjas bloqueadas y generador Backtracking)
   0. Salir y liberar memoria

Selecciona una opcion: _
```

Al consultar **Mi Horario Actual** o evaluar las propuestas del **Optimizador**, el sistema renderiza dinámicamente la matriz semanal ajustada entre la primera y la última clase de la semana:

```text
====================================================================
MI HORARIO ACTUAL: Estudiante FI-UNAM | Materias: 3 | Creditos totales: 28
====================================================================
+-----+----------+----------+----------+
| Dia | 07h-09h  | 09h-11h  | 11h-13h  |
+-----+----------+----------+----------+
| Lun | 1321-01  | 1322-01  |    --    |
| Mar |    --    |    --    | 1323-01  |
| Mie | 1321-01  | 1322-01  |    --    |
| Jue |    --    |    --    | 1323-01  |
| Vie |    --    | 1322-01  |    --    |
| Sab |    --    |    --    |    --    |
+-----+----------+----------+----------+
```

---

## 4. Vista Lógica o Abstracta

La arquitectura lógica del sistema separa estrictamente la interfaz de usuario (consola), los módulos de dominio y las estructuras de datos genéricas, garantizando encapsulamiento total (ocultamiento de información mediante punteros opacos) y portabilidad en estándar C99.

### 4.1 Tipos Abstractos de Datos (TAD) de Entidad
Cada concepto fundamental del dominio se modela como un TAD independiente con estado privado y operaciones bien definidas:
* **TAD `Profesor`:** Encapsula el nombre completo del docente. Provee operaciones de creación, consulta, actualización, destrucción y serialización CSV.
* **TAD `Materia`:** Encapsula la clave oficial de asignatura (ej. `1321`), nombre y número de créditos. Provee operaciones de consulta, validación y comparación.
* **TAD `Grupo`:** Encapsula el número de grupo, clave y nombre de la materia asociada, profesor titular, cupo disponible y una colección de bloques horarios. Valida estrictamente que cada sesión dure 2 horas exactas iniciando y terminando en hora impar dentro del rango `07:00`–`21:00`, sin duplicar sesiones en el mismo día, e incluye detección de traslapes contra otros grupos o franjas bloqueadas.
* **TAD `HorarioAlumno`:** Representa una propuesta o inscripción activa de un estudiante (nombre, lista no propietaria de grupos seleccionados y total de créditos acumulados). Permite agregar/retirar grupos verificando duplicidad de asignaturas y compatibilidad horaria.

### 4.2 Estructuras de Datos Base (Implementadas sobre Listas Doblemente Enlazadas)
Para gestionar colecciones dinámicas de tamaño variable sin desperdicio de memoria, se emplean tres estructuras genéricas construidas todas sobre el mecanismo de **Lista Doblemente Enlazada**:
* **Lista Doblemente Enlazada (`DLL`):** Estructura lineal bidireccional genérica (`void*`) con inserción/extracción en extremos $O(1)$, recorrido en ambos sentidos, búsqueda lineal, ordenamiento por inserción y gestión automática de memoria mediante punteros a función (`DLL_DestroyFn`).
* **Pila (`Stack` sobre `DLL`):** Estructura LIFO (*Last-In, First-Out*) apoyada internamente en una lista doblemente enlazada. Se emplea en tres puntos clave del sistema:
  1. `historial_undo`: Almacena las inscripciones y bajas ejecutadas para revertirlas con **Deshacer (`Undo`)**.
  2. `historial_redo`: Almacena las acciones revertidas para reaplicarlas con **Rehacer (`Redo`)**.
  3. `nav_stack`: Controla el historial de pantallas en la interfaz de consola para retroceder mediante la opción `0. Atrás`.
* **Cola (`Queue` sobre `DLL`):** Estructura FIFO (*First-In, First-Out*) apoyada internamente en una lista doblemente enlazada. Administra la **Cola de Materias por Planificar (`cola_materias`)**, permitiendo al estudiante encolar las claves de las asignaturas que desea cursar y despacharlas en orden de llegada tanto en el flujo de inscripción manual como en el optimizador automático.

### 4.3 Tipos Abstractos de Datos (TAD) de Nivel Superior
El núcleo de la lógica de negocio reside en dos TADs orquestadores cuyas interfaces públicas cubren el 100 % de las operaciones requeridas por la aplicación cliente:
1. **TAD `CatalogoAcademico`:** Administra las colecciones maestras propietarias de materias, profesores y grupos mediante listas doblemente enlazadas. Centraliza las operaciones CRUD, el borrado en cascada de grupos al eliminar una asignatura, la validación de consistencia de días hábiles (`Lun`–`Vie`, con sábado exento) entre grupos de una misma materia y la sincronización con archivos CSV.
2. **TAD `MotorInscripcion`:** Coordina el proceso de planeación del estudiante. Integra el horario activo (`HorarioAlumno`), la cola FIFO de materias pendientes (`Queue`), las pilas LIFO de historial (`historial_undo` e `historial_redo`), el registro de franjas horarias bloqueadas y el motor algorítmico de generación automática de horarios.

### 4.4 Algoritmos Principales
* **Búsqueda Lineal Parametrizada:** Localiza materias por clave exacta o coincidencia parcial de nombre (insensible a mayúsculas/minúsculas), profesores por nombre y grupos asociados a una asignatura dentro de las listas doblemente enlazadas.
* **Ordenamiento por Inserción sobre DLL:** Mantiene ordenados alfabéticamente los catálogos de materias, profesores y grupos tras cada inserción o carga desde CSV.
* **Backtracking (Búsqueda con Retroceso) para Generación de Horarios:** Dado un conjunto de $N$ materias objetivo (provenientes de la cola FIFO o ingresadas manualmente) y las franjas horarias bloqueadas por el estudiante, el algoritmo construye recursivamente un árbol de decisiones nivel por nivel (una materia por nivel):
  1. **Pre-filtrado:** Antes de iniciar la recursión, descarta los grupos sin cupo (`cupo == 0`) o que invadan alguna franja bloqueada por el usuario.
  2. **Poda temprana:** En cada nivel $i$, verifica mediante `HorarioAlumno_AgregarGrupo` si el grupo candidato se traslapa con alguno de los grupos ya elegidos en la rama actual. Si existe conflicto, descarta esa rama de inmediato sin explorar niveles inferiores.
  3. **Registro y retroceso:** Al asignar exitosamente las $N$ materias sin conflictos, clona el `HorarioAlumno` válido en la lista de resultados y retrocede (*backtrack*) retirando el último grupo para explorar el resto de combinaciones.

### 4.5 Diagrama de Interacción y Flujo de Datos (E/S)

```text
+-------------------------------------------------------------------+
|        INTERFAZ DE CONSOLA (3 Modulos + Pila Navegacion Stack)    |
|   [1. Catalogo]   [2. Mi Inscripcion]   [3. Optimizador]  [0.Atras] |
+---------------------------------+---------------------------------+
                                  |
                 Invoca APIs completas (opacas)
                                  v
+---------------------------------+---------------------------------+
|                     TADs DE NIVEL SUPERIOR                        |
|  +-----------------------------+  +----------------------------+  |
|  |     CatalogoAcademico       |  |      MotorInscripcion      |  |
|  | - CRUD Materias/Grupos/Prof |  | - Cola Materias (Queue)    |  |
|  | - Validacion bloques/dias   |  | - Pilas Undo/Redo (Stack)  |  |
|  | - Persistencia CSV          |  | - Algoritmo Backtracking   |  |
|  +--------------+--------------+  +-------------+--------------+  |
+-----------------|-------------------------------|-----------------+
                  |                               |
                  +---------------+---------------+
                                  |
                                  v
+-------------------------------------------------------------------+
|            TADs DE ENTIDAD Y ESTRUCTURAS BASE (sobre DLL)         |
|  Entidades: [Materia]  [Grupo]  [Profesor]  [HorarioAlumno]       |
|  Estructuras: [DLL Genérica] <--- [Stack (DLL)] & [Queue (DLL)]   |
+---------------------------------+---------------------------------+
                                  |
                      Lectura / Escritura local
                                  v
+-------------------------------------------------------------------+
|                 PERSISTENCIA EN ARCHIVOS (CSV)                    |
|     data/materias.csv  |  data/profesores.csv  |  data/grupos.csv |
+-------------------------------------------------------------------+
```

---

## 5. Metodología de Desarrollo de Software

Para garantizar la trazabilidad, el trabajo colaborativo y la calidad del código fuente a lo largo del semestre, el equipo emplea las siguientes herramientas de ingeniería de software:

1. **Control de versiones distribuido (Git / GitHub):** Todo el código fuente, encabezados, archivos de prueba y documentación se gestionan en un repositorio remoto con historial incremental de *commits* por módulo desarrollado.
2. **Planificación ágil tipo Kanban (GitHub Projects):** Las actividades del proyecto se dividen en entregables verificables organizados en las columnas *Todo* (Por hacer), *In Progress* (En progreso) y *Done* (Terminado).

### Evidencia del tablero de planificación
![Tablero Kanban en GitHub Projects](tablero_kanban.png)