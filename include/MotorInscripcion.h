/**
 * @file MotorInscripcion.h
 * @brief Interfaz pública opaca del TAD MotorInscripcion (turnos FIFO, historial LIFO y Backtracking).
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
 * @brief Tipo opaco que gestiona el proceso de inscripción, deshacer y generación automática.
 */
typedef struct MotorInscripcion MotorInscripcion;

/**
 * @brief Crea e inicializa el motor de inscripción enlazado a un catálogo académico.
 * @param catalogo Puntero al CatalogoAcademico activo (el motor no toma propiedad de él).
 * @return Puntero al nuevo MotorInscripcion, o NULL si catalogo es NULL o falla malloc.
 */
MotorInscripcion* MotorInscripcion_New(CatalogoAcademico* catalogo);

/**
 * @brief Libera todos los recursos internos del motor (cola, pila y horario activo) y anula el puntero.
 * @param motor Doble puntero al MotorInscripcion a destruir.
 */
void MotorInscripcion_Delete(MotorInscripcion** motor);

/* =========================================================================
 * Gestión de Turnos de Inscripción (Cola FIFO)
 * ========================================================================= */

/**
 * @brief Forma a un nuevo estudiante al final de la cola de turnos de inscripción.
 * @param motor Puntero al MotorInscripcion.
 * @param nombre_alumno Nombre o alias del alumno que solicita turno.
 * @return true si se encoló correctamente; false si el nombre es inválido o falla malloc.
 */
bool MotorInscripcion_EncolarAlumno(MotorInscripcion* motor, const char* nombre_alumno);

/**
 * @brief Atiende al siguiente alumno al frente de la cola FIFO convirtiéndolo en el horario activo.
 *        Reinicia la pila de historial Deshacer para la nueva sesión.
 * @param motor Puntero al MotorInscripcion.
 * @return Puntero al HorarioAlumno activo recién atendido, o NULL si la cola está vacía.
 */
HorarioAlumno* MotorInscripcion_AtenderSiguienteAlumno(MotorInscripcion* motor);

/**
 * @brief Obtiene la cantidad de alumnos esperando en la cola de turnos.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Número de alumnos en espera.
 */
size_t MotorInscripcion_GetCantidadEnCola(const MotorInscripcion* motor);

/**
 * @brief Consulta el nombre del alumno que está al frente de la cola sin desencolarlo.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Nombre del siguiente alumno, o "" si la cola está vacía.
 */
const char* MotorInscripcion_PeekSiguienteAlumno(const MotorInscripcion* motor);

/**
 * @brief Obtiene el horario del alumno que está siendo atendido actualmente.
 * @param motor Puntero constante al MotorInscripcion.
 * @return Puntero al HorarioAlumno activo, o NULL si aún no se atiende a nadie.
 */
HorarioAlumno* MotorInscripcion_GetHorarioActivo(const MotorInscripcion* motor);

/* =========================================================================
 * Inscripción Manual, Restricciones Horarias e Historial Deshacer (Pila LIFO)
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
 * @brief Elimina todas las franjas horarias bloqueadas configuradas por el alumno.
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
 * @brief Inscribe un grupo en el horario activo validando cupo, traslapes y franjas bloqueadas,
 *        descontando un lugar del cupo y guardando la operación en la pila Deshacer.
 * @param motor Puntero al MotorInscripcion.
 * @param clave_materia Clave de la materia a inscribir.
 * @param numero_grupo Número de grupo elegido.
 * @return true si la inscripción fue exitosa; false si no hay horario activo, no hay cupo,
 *         hay traslape, choca con franja bloqueada o la materia ya está inscrita.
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
 * @brief Revierte la última inscripción o baja realizada en el horario activo (Pop de la pila).
 * @param motor Puntero al MotorInscripcion.
 * @return true si se deshizo la última acción; false si el historial está vacío.
 */
bool MotorInscripcion_Deshacer(MotorInscripcion* motor);

/**
 * @brief Indica si existen operaciones disponibles para revertir en la pila Deshacer.
 * @param motor Puntero constante al MotorInscripcion.
 * @return true si se puede deshacer; false en caso contrario.
 */
bool MotorInscripcion_PuedeDeshacer(const MotorInscripcion* motor);

/**
 * @brief Adopta una propuesta generada por Backtracking como el horario activo del alumno actual,
 *        actualizando los cupos correspondientes y limpiando el historial Deshacer.
 * @param motor Puntero al MotorInscripcion.
 * @param propuesta Puntero constante al HorarioAlumno elegido por el usuario.
 * @return true si se aplicó correctamente; false si no hay alumno activo o algún grupo perdió cupo.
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