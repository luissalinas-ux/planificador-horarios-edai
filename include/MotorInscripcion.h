/**
 * @file MotorInscripcion.h
 * @brief Interfaz pública opaca del TAD MotorInscripcion (cola de materias FIFO,
 *        historial Undo/Redo LIFO y generación automática por Backtracking).
 */

#ifndef MOTOR_INSCRIPCION_H
#define MOTOR_INSCRIPCION_H

#include "CatalogoAcademico.h"
#include "DLL.h"
#include "Grupo.h"
#include "HorarioAlumno.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que gestiona el horario del estudiante, su cola de materias
 *        pendientes, el historial Deshacer/Rehacer y el optimizador Backtracking.
 */
typedef struct MotorInscripcion MotorInscripcion;

/**
 * @brief Crea e inicializa el motor de inscripción enlazado a un catálogo académico.
 * @param catalogo Puntero al CatalogoAcademico activo (el motor no toma propiedad de él).
 * @return Puntero al nuevo MotorInscripcion, o NULL si catalogo es NULL o falla malloc.
 */
MotorInscripcion* MotorInscripcion_New(CatalogoAcademico* catalogo);

/**
 * @brief Libera todos los recursos internos del motor (cola, pilas y horario) y anula el puntero.
 * @param motor Doble puntero al MotorInscripcion a destruir.
 */
void MotorInscripcion_Delete(MotorInscripcion** motor);

/**
 * @brief Obtiene el horario activo del estudiante.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Puntero al HorarioAlumno activo, o NULL si motor es NULL.
 */
HorarioAlumno* MotorInscripcion_GetHorarioActivo(const MotorInscripcion* motor);

/**
 * @brief Actualiza el nombre del estudiante propietario del horario activo.
 * @param motor Puntero al MotorInscripcion.
 * @param nuevo_nombre Nuevo nombre o alias del estudiante.
 * @return true si se actualizó correctamente; false si el nombre es inválido o falla malloc.
 */
bool MotorInscripcion_RenombrarAlumno(MotorInscripcion* motor, const char* nuevo_nombre);

/* =========================================================================
 * Cola de Materias por Planificar (Cola FIFO)
 * ========================================================================= */

/**
 * @brief Agrega la clave de una asignatura al final de la cola de planificación del estudiante.
 *        Evita duplicados en la cola y materias que ya estén inscritas en el horario activo.
 * @param motor Puntero al MotorInscripcion.
 * @param clave_materia Clave oficial de la asignatura existente en el catálogo.
 * @return true si se encoló correctamente; false si no existe, ya está inscrita o ya está en cola.
 */
bool MotorInscripcion_EncolarMateria(MotorInscripcion* motor, const char* clave_materia);

/**
 * @brief Extrae la primera asignatura al frente de la cola FIFO para planificarla.
 * @param motor Puntero al MotorInscripcion.
 * @param clave_out Búfer opcional donde se copia la clave extraída (puede ser NULL).
 * @param size Tamaño del búfer clave_out.
 * @return true si se desencoló una asignatura; false si la cola estaba vacía.
 */
bool MotorInscripcion_DesencolarMateria(MotorInscripcion* motor, char* clave_out, size_t size);

/**
 * @brief Elimina una clave específica de la cola de materias sin alterar el orden relativo del resto.
 * @param motor Puntero al MotorInscripcion.
 * @param clave_materia Clave de la asignatura a retirar de la cola.
 * @return true si se encontró y eliminó; false en caso contrario.
 */
bool MotorInscripcion_QuitarMateriaDeCola(MotorInscripcion* motor, const char* clave_materia);

/**
 * @brief Vacía todas las asignaturas pendientes en la cola de planificación.
 * @param motor Puntero al MotorInscripcion.
 */
void MotorInscripcion_LimpiarColaMaterias(MotorInscripcion* motor);

/**
 * @brief Obtiene la cantidad de asignaturas pendientes en la cola FIFO.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Número de materias en cola.
 */
size_t MotorInscripcion_GetCantidadMateriasEnCola(const MotorInscripcion* motor);

/**
 * @brief Consulta la clave de la asignatura ubicada al frente de la cola sin extraerla.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Cadena constante con la clave al frente, o "" si la cola está vacía.
 */
const char* MotorInscripcion_PeekSiguienteMateria(const MotorInscripcion* motor);

/**
 * @brief Copia en un arreglo las claves almacenadas en la cola respetando su orden FIFO.
 * @param motor Puntero al MotorInscripcion.
 * @param claves_out Arreglo de salida de punteros constantes a las claves.
 * @param max_items Capacidad máxima del arreglo claves_out.
 * @return Cantidad de claves copiadas al arreglo.
 */
size_t MotorInscripcion_ObtenerColaMaterias(MotorInscripcion* motor,
                                            const char** claves_out,
                                            size_t max_items);

/* =========================================================================
 * Restricciones Horarias (Franjas Bloqueadas)
 * ========================================================================= */

/**
 * @brief Registra una franja horaria no disponible (ej. trabajo, traslado o comida) para filtrar grupos.
 * @param motor Puntero al MotorInscripcion.
 * @param dia Día de la semana a bloquear.
 * @param hora_ini Hora de inicio (0 a 23).
 * @param min_ini Minuto de inicio (0 a 59).
 * @param hora_fin Hora de término (0 a 23).
 * @param min_fin Minuto de término (0 a 59).
 * @return true si la franja es válida y se registró; false en caso de error.
 */
bool MotorInscripcion_AgregarFranjaBloqueada(MotorInscripcion* motor, DiaSemana dia,
                                             int hora_ini, int min_ini,
                                             int hora_fin, int min_fin);

/**
 * @brief Elimina todas las franjas horarias bloqueadas configuradas por el estudiante.
 * @param motor Puntero al MotorInscripcion.
 */
void MotorInscripcion_LimpiarFranjasBloqueadas(MotorInscripcion* motor);

/**
 * @brief Obtiene la cantidad de franjas horarias bloqueadas configuradas.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Número de restricciones horarias activas.
 */
size_t MotorInscripcion_GetCantidadFranjasBloqueadas(const MotorInscripcion* motor);

/**
 * @brief Consulta los datos de una franja horaria bloqueada por índice (base 0).
 * @param motor Puntero constante al MotorInscripcion.
 * @param index Índice de la franja bloqueada.
 * @param dia Puntero de salida para el día (puede ser NULL).
 * @param hora_ini Puntero de salida para hora de inicio (puede ser NULL).
 * @param min_ini Puntero de salida para minuto de inicio (puede ser NULL).
 * @param hora_fin Puntero de salida para hora de término (puede ser NULL).
 * @param min_fin Puntero de salida para minuto de término (puede ser NULL).
 * @return true si el índice es válido; false en caso contrario.
 */
bool MotorInscripcion_GetFranjaBloqueada(const MotorInscripcion* motor, size_t index,
                                         DiaSemana* dia, int* hora_ini, int* min_ini,
                                         int* hora_fin, int* min_fin);

/* =========================================================================
 * Inscripción Manual e Historial Deshacer / Rehacer (Pilas LIFO)
 * ========================================================================= */

/**
 * @brief Inscribe un grupo en el horario activo validando cupo, traslapes y franjas bloqueadas,
 *        descontando un lugar del cupo, retirando la materia de la cola pendiente si estaba allí
 *        y registrando la operación en la pila Deshacer.
 * @param motor Puntero al MotorInscripcion.
 * @param clave_materia Clave de la materia a inscribir.
 * @param numero_grupo Número de grupo elegido.
 * @return true si la inscripción fue exitosa; false si no hay cupo, hay traslape,
 *         choca con franja bloqueada o la materia ya está inscrita.
 */
bool MotorInscripcion_InscribirGrupo(MotorInscripcion* motor, const char* clave_materia,
                                     const char* numero_grupo);

/**
 * @brief Da de baja una materia inscrita en el horario activo, restaura su cupo en +1
 *        y registra la acción en la pila Deshacer.
 * @param motor Puntero al MotorInscripcion.
 * @param clave_materia Clave de la asignatura a retirar.
 * @return true si se retiró correctamente; false si no estaba inscrita.
 */
bool MotorInscripcion_RetirarMateria(MotorInscripcion* motor, const char* clave_materia);

/**
 * @brief Revierte la última inscripción o baja realizada (Pop de historial_undo y Push a historial_redo).
 * @param motor Puntero al MotorInscripcion.
 * @param descripcion_out Búfer opcional para describir la acción revertida (puede ser NULL).
 * @param size Tamaño del búfer descripcion_out.
 * @return true si se deshizo la última acción; false si el historial está vacío.
 */
bool MotorInscripcion_Deshacer(MotorInscripcion* motor, char* descripcion_out, size_t size);

/**
 * @brief Reaplica la última acción deshecha (Pop de historial_redo y Push a historial_undo).
 * @param motor Puntero al MotorInscripcion.
 * @param descripcion_out Búfer opcional para describir la acción reaplicada (puede ser NULL).
 * @param size Tamaño del búfer descripcion_out.
 * @return true si se rehízo la operación; false si no hay acciones por rehacer o perdió cupo.
 */
bool MotorInscripcion_Rehacer(MotorInscripcion* motor, char* descripcion_out, size_t size);

/**
 * @brief Indica si existen operaciones disponibles para revertir en la pila Deshacer.
 * @param motor Puntero constante al MotorInscripcion.
 * @return true si se puede deshacer; false en caso contrario.
 */
bool MotorInscripcion_PuedeDeshacer(const MotorInscripcion* motor);

/**
 * @brief Indica si existen operaciones disponibles para reaplicar en la pila Rehacer.
 * @param motor Puntero constante al MotorInscripcion.
 * @return true si se puede rehacer; false en caso contrario.
 */
bool MotorInscripcion_PuedeRehacer(const MotorInscripcion* motor);

/**
 * @brief Obtiene una descripción breve de la próxima acción que se revertirá con Deshacer.
 * @param motor Puntero constante al MotorInscripcion.
 * @param buffer Búfer de destino.
 * @param size Tamaño máximo del búfer.
 * @return true si existe una acción en el tope de Undo; false si está vacío.
 */
bool MotorInscripcion_PeekUndo(const MotorInscripcion* motor, char* buffer, size_t size);

/**
 * @brief Obtiene una descripción breve de la próxima acción que se reaplicará con Rehacer.
 * @param motor Puntero constante al MotorInscripcion.
 * @param buffer Búfer de destino.
 * @param size Tamaño máximo del búfer.
 * @return true si existe una acción en el tope de Redo; false si está vacío.
 */
bool MotorInscripcion_PeekRedo(const MotorInscripcion* motor, char* buffer, size_t size);

/**
 * @brief Adopta una propuesta generada por Backtracking como el horario activo del estudiante,
 *        actualizando los cupos correspondientes y limpiando los historiales Undo/Redo.
 * @param motor Puntero al MotorInscripcion.
 * @param propuesta Puntero constante al HorarioAlumno elegido por el usuario.
 * @return true si se aplicó correctamente; false si algún grupo perdió cupo.
 */
bool MotorInscripcion_AplicarPropuesta(MotorInscripcion* motor, const HorarioAlumno* propuesta);

/* =========================================================================
 * Algoritmo de Backtracking (Generación Automática de Horarios)
 * ========================================================================= */

/**
 * @brief Genera todas las combinaciones válidas de horarios sin traslapes ni choque con franjas
 *        bloqueadas para un conjunto de claves de materias mediante Backtracking recursivo.
 * @param motor Puntero constante al MotorInscripcion.
 * @param claves_materias Arreglo con las claves de las asignaturas deseadas.
 * @param num_materias Cantidad de claves en el arreglo.
 * @param max_resultados Límite máximo de combinaciones a generar (0 para obtener todas).
 * @return Nueva DLL propietaria (con HorarioAlumno_DestroyVoid) que contiene los horarios válidos.
 *         El llamador debe liberar la lista resultante con DLL_Delete().
 */
DLL* MotorInscripcion_GenerarHorariosBacktracking(const MotorInscripcion* motor,
                                                  const char* const* claves_materias,
                                                  size_t num_materias,
                                                  size_t max_resultados);

#endif /* MOTOR_INSCRIPCION_H */