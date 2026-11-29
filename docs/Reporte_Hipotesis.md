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

## 1. Marco Conceptual y Justificación del Proyecto

### 1.1 Conceptos fundamentales
* **Ingeniería:** Es la disciplina que aplica conocimientos científicos, matemáticos y metodológicos para diseñar, construir y optimizar soluciones prácticas a problemas reales de la sociedad bajo restricciones de tiempo, recursos y viabilidad.
* **Ingeniero:** Es el profesional capaz de analizar situaciones complejas, modelar sistemas abstractos y transformar requerimientos ambiguos en herramientas funcionales, eficientes y sostenibles.
* **Proyecto:** Es un esfuerzo temporal y planificado, con objetivos definidos, entregables concretos y recursos asignados, orientado a crear un producto o servicio único que resuelva una necesidad específica.

### 1.2 Planteamiento del problema y Justificación
En la Facultad de Ingeniería de la UNAM, cada inicio de semestre miles de estudiantes enfrentan un proceso complejo al conformar su carga académica. Actualmente, el alumnado consulta de manera manual la oferta de horarios publicada por la División de Servicios Escolares, anota en hojas de cálculo o cuadernos los grupos de su interés y verifica uno por uno que no existan traslapes entre sesiones teóricas y de laboratorio, que la suma de créditos respete los límites reglamentarios y que la distribución diaria resulte viable. Este método artesanal consume horas de trabajo, provoca errores humanos en la verificación de empalmes y obliga al estudiante a improvisar combinaciones subóptimas cuando el cupo de un grupo deseado se agota durante el turno de inscripción.

Ante esta problemática de carácter social dentro de nuestra comunidad universitaria, el equipo desarrollará un **Planificador Académico y Generador Inteligente de Horarios Universitarios** mediante una aplicación de consola modular. El propósito central consiste en sustituir la planeación manual por un sistema local capaz de administrar el catálogo semestral de asignaturas, grupos y docentes, permitir al estudiante construir o deshacer selecciones paso a paso y generar automáticamente todas las combinaciones válidas de horarios libres de traslapes según sus preferencias de créditos y disponibilidad horaria. Con ello, la comunidad estudiantil de la Facultad de Ingeniería obtendrá una herramienta gratuita, rápida y confiable que reduce el estrés previo a las inscripciones y optimiza el aprovechamiento de su tiempo académico.

El desarrollo del proyecto se llevará a cabo durante un periodo estimado de cuatro semanas dentro del semestre en curso, utilizando infraestructura tecnológica de costo cero basada en software libre y herramientas estándar de desarrollo en lenguaje C, control de versiones con Git y gestión colaborativa en la nube. Al tratarse de un proyecto de impacto social y académico orientado al bienestar estudiantil, no se persiguen ganancias comerciales directas ni cobros por licencia; su retorno de valor radica en el ahorro de tiempo para los alumnos y en su potencial adopción como herramienta de apoyo por consejeros académicos o agrupaciones estudiantiles. A lo largo de su construcción, los integrantes del equipo consolidarán un aprendizaje significativo al conectar los fundamentos teóricos de abstracción de datos, manejo dinámico de memoria, diseño modular y algoritmos de búsqueda exhaustiva con poda (Backtracking) en un producto de ingeniería funcional y verificable.

---

## 2. Hipótesis de Solución

Si se diseña e implementa un sistema modular basado en Tipos Abstractos de Datos (TAD) totalmente encapsulados y estructuras dinámicas doblemente enlazadas, acoplado a un motor de búsqueda por retroceso (*Backtracking*) con persistencia en archivos estructurados, entonces será posible administrar eficientemente la oferta académica de la Facultad de Ingeniería y generar de manera automática horarios libres de traslapes que cumplan las restricciones de créditos y disponibilidad del estudiante, eliminando los errores de planeación manual en tiempos de respuesta imperceptibles para el usuario.

### 2.1 Alcance del Producto Mínimo Viable (MVP)
* **Funcionalidades incluidas en el MVP:**
  1. Operaciones CRUD completas (Crear, Consultar, Actualizar y Eliminar) para el catálogo de asignaturas, grupos, docentes y horarios guardados.
  2. Gestión de solicitudes de inscripción mediante atención ordenada de turnos y capacidad de deshacer la última selección realizada por el alumno.
  3. Búsqueda de asignaturas/grupos por clave o nombre y ordenamiento del catálogo.
  4. Generación automática de combinaciones válidas de horario sin traslapes respetando un tope máximo de créditos y bloques de horas libres deseados.
  5. Persistencia automática de datos en archivos de texto estructurado (CSV) al iniciar el programa y tras cada modificación del catálogo.
* **Funcionalidades fuera del alcance de este MVP (futuras iteraciones):**
  1. Conexión directa en tiempo real con los servidores oficiales de inscripción de la UNAM (DGAE/SSA).
  2. Interfaz gráfica de usuario (GUI) o aplicación móvil.
  3. Gestión multiusuario concurrente en red o bases de datos distribuidas.

---

## 3. Vista de Usuario

### 3.1 Perfil del usuario y contexto de uso
El usuario promedio del sistema es un estudiante de licenciatura de la Facultad de Ingeniería de la UNAM (o un tutor académico) con conocimientos básicos de operación en computadora, que necesita organizar su carga semestral antes de su fecha y hora asignada de inscripción. El sistema se opera directamente desde una terminal de texto mediante menús numéricos claros y secuenciales, sin requerir conexión a internet.

### 3.2 Flujo de interacción (Entradas y Salidas)
1. **Inicio y carga de información:** Al abrir el programa, el sistema carga automáticamente la información académica previamente registrada (asignaturas, docentes y grupos disponibles con sus días, horarios, créditos y cupos).
2. **Administración del catálogo (Modo Gestión):** El usuario puede dar de alta nuevas materias, registrar profesores, abrir grupos con sus respectivos horarios o modificar y eliminar registros existentes. Cada cambio queda guardado automáticamente para futuras sesiones.
3. **Armado manual asistido:** El alumno selecciona una por una las asignaturas o grupos que desea cursar. El sistema valida al instante que el grupo tenga cupo, que no exista empalme con las materias ya elegidas y que no se exceda el límite de créditos. Si el alumno se equivoca o cambia de opinión, puede deshacer su última elección con una sola opción.
4. **Generación automática de horarios:** El alumno indica qué asignaturas desea inscribir en el semestre, su límite máximo de créditos y, opcionalmente, qué días o franjas horarias necesita mantener libres. El sistema procesa las combinaciones posibles y presenta en pantalla todas las opciones de horario válidas encontradas, permitiendo guardar la favorita en un archivo de reporte legible.

### 3.3 Boceto de la interfaz en consola

```text
====================================================================
   PLANIFICADOR ACADEMICO Y GENERADOR DE HORARIOS - FI UNAM
====================================================================
 Estado actual: 14 Materias | 32 Grupos | Turnos en espera: 3
--------------------------------------------------------------------
 1. Gestionar Catalogo Academico (Materias, Grupos, Profesores)
 2. Armar Horario Paso a Paso (Validacion en vivo y Deshacer)
 3. Generador Automatico de Horarios (Sin traslapes / Restricciones)
 4. Gestionar Fila de Turnos de Inscripcion
 5. Exportar Horario Seleccionado a Archivo
 0. Guardar y Salir
--------------------------------------------------------------------
 Seleccione una opcion: _
```

---

## 4. Vista Lógica o Abstracta

La arquitectura lógica del sistema separa estrictamente la interfaz de usuario (consola), los módulos de dominio y las estructuras de datos genéricas, garantizando encapsulamiento total (ocultamiento de información) y portabilidad.

### 4.1 Tipos Abstractos de Datos (TAD) de Entidad
Cada concepto fundamental del dominio se modela como un TAD independiente con estado privado y operaciones bien definidas:
* **TAD `Profesor`:** Encapsula el número de trabajador, nombre completo y grado académico del docente. Provee operaciones de creación, consulta, actualización, destrucción y serialización.
* **TAD `Materia`:** Encapsula la clave oficial de asignatura (ej. `1321`), nombre, semestre sugerido y número de créditos. Provee operaciones de consulta, validación y comparación.
* **TAD `Grupo`:** Encapsula el número de grupo, clave de la materia asociada, identificador del profesor titular, cupo disponible y una colección de bloques horarios (día de la semana, hora de inicio y hora de fin). Incluye operaciones para detectar traslapes directos contra otro grupo.
* **TAD `HorarioAlumno`:** Representa una propuesta de inscripción para un estudiante (número de cuenta, nombre, lista de grupos seleccionados y total de créditos acumulados). Permite agregar/retirar grupos, verificar compatibilidad horaria y formatear la tira de materias.

### 4.2 Estructuras de Datos Base (Implementadas sobre Listas Doblemente Enlazadas)
Para gestionar colecciones dinámicas de tamaño variable sin desperdicio de memoria, se emplean tres estructuras genéricas construidas todas sobre el mecanismo de **Lista Doblemente Enlazada**:
* **Lista Doblemente Enlazada (`DLL`):** Estructura lineal bidireccional genérica que permite inserción, eliminación, recorrido en ambos sentidos, búsqueda lineal y ordenamiento por criterios configurables (clave, créditos o número de grupo).
* **Pila (`Stack` sobre `DLL`):** Estructura LIFO (*Last-In, First-Out*) apoyada internamente en una lista doblemente enlazada. Se utiliza para almacenar el **historial de acciones del alumno**, permitiendo ejecutar la operación *Deshacer* (*Undo*) al retirar grupos recién agregados al horario.
* **Cola (`Queue` sobre `DLL`):** Estructura FIFO (*First-In, First-Out*) apoyada internamente en una lista doblemente enlazada. Se utiliza para administrar la **fila de turnos de inscripción** de los estudiantes que solicitan generación o validación de horario.

### 4.3 Tipos Abstractos de Datos (TAD) de Nivel Superior
El núcleo de la lógica de negocio reside en dos TADs orquestadores cuyas interfaces públicas cubren el 100 % de las operaciones requeridas por la aplicación cliente:
1. **TAD `CatalogoAcademico`:** Administra las colecciones maestras de materias, profesores y grupos mediante listas doblemente enlazadas. Centraliza las operaciones CRUD, los algoritmos de búsqueda y ordenamiento, la validación de integridad referencial (no eliminar una materia si tiene grupos activos) y la sincronización automática con los archivos de almacenamiento local.
2. **TAD `MotorInscripcion`:** Coordina el proceso de planeación del estudiante. Integra la cola de turnos de atención, el horario en construcción, la pila de historial para revertir decisiones y el motor algorítmico de generación automática de horarios.

### 4.4 Algoritmos Principales
* **Búsqueda Lineal Parametrizada:** Localiza materias por clave o nombre, profesores por identificador y grupos por clave de asignatura dentro de las listas doblemente enlazadas.
* **Ordenamiento por Inserción / Burbuja sobre LDE:** Mantiene ordenados los catálogos por clave de asignatura o número de grupo tras cada inserción o eliminación.
* **Backtracking (Búsqueda con Retroceso) para Generación de Horarios:** Dado un conjunto de $N$ materias objetivo, un límite máximo de créditos y una máscara de horas bloqueadas por el estudiante, el algoritmo construye recursivamente un árbol de decisiones nivel por nivel (una materia por nivel):
  1. Selecciona un grupo candidato de la materia actual.
  2. **Poda temprana:** Verifica si el grupo tiene cupo, si no se traslapa con ningún grupo ya incluido en la rama actual, si no invade horas bloqueadas por el usuario y si no rebasa el límite de créditos. Si falla alguna condición, descarta esa rama de inmediato.
  3. Si es válido, incorpora el grupo a la solución parcial y avanza recursivamente a la siguiente materia.
  4. Al asignar exitosamente las $N$ materias, registra una copia del `HorarioAlumno` válido en la lista de resultados y retrocede (*backtrack*) retirando el último grupo para explorar alternativas restantes.

### 4.5 Diagrama de Interacción y Flujo de Datos (E/S)

```text
+-------------------------------------------------------------------+
|               INTERFAZ DE CONSOLA (Entrada / Salida)              |
|        Lectura por teclado  <--->  Despliegue en pantalla         |
+---------------------------------+---------------------------------+
                                  |
                 Invoca APIs completas (opacas)
                                  v
+---------------------------------+---------------------------------+
|                     TADs DE NIVEL SUPERIOR                        |
|  +-----------------------------+  +----------------------------+  |
|  |     CatalogoAcademico       |  |      MotorInscripcion      |  |
|  | - CRUD Materias/Grupos/Prof |  | - Cola de turnos (Queue)   |  |
|  | - Busqueda y Ordenamiento   |  | - Pila Undo (Stack)        |  |
|  | - Persistencia CSV          |  | - Algoritmo Backtracking   |  |
|  +--------------+--------------+  +-------------+--------------+  |
+-----------------|-------------------------------|-----------------+
                  |                               |
                  +---------------+---------------+
                                  |
                                  v
+-------------------------------------------------------------------+
|            TADs DE ENTIDAD Y ESTRUCTURAS BASE (sobre LDE)         |
|  Entidades: [Materia]  [Grupo]  [Profesor]  [HorarioAlumno]       |
|  Estructuras: [DLL Genérica] <--- [Stack (LDE)] & [Queue (LDE)]   |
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
