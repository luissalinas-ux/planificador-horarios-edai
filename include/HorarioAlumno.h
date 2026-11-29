/**
 * @file HorarioAlumno.h
 * @brief Interfaz pública opaca del Tipo Abstracto de Datos HorarioAlumno.
 */

#ifndef HORARIO_ALUMNO_H
#define HORARIO_ALUMNO_H

#include "Grupo.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que representa una propuesta de inscripción de un estudiante.
 */
typedef struct HorarioAlumno HorarioAlumno;

/**
 * @brief Crea un horario vacío para un alumno.
 * @param nombre_alumno Nombre o alias del estudiante propietario del horario.
 * @return Puntero al nuevo HorarioAlumno, o NULL si el nombre es inválido o falla malloc.
 */
HorarioAlumno* HorarioAlumno_New(const char* nombre_alumno);

/**
 * @brief Crea una copia independiente del horario (conservando las referencias a los mismos grupos).
 * @param origen Puntero constante al HorarioAlumno a clonar.
 * @return Puntero a la copia creada, o NULL en caso de error.
 */
HorarioAlumno* HorarioAlumno_Clone(const HorarioAlumno* origen);

/**
 * @brief Libera la memoria del HorarioAlumno (sin destruir los Grupos referenciados) y anula el puntero.
 * @param horario Doble puntero al HorarioAlumno a destruir.
 */
void HorarioAlumno_Delete(HorarioAlumno** horario);

/**
 * @brief Función destructora compatible con DLL_DestroyFn para contenedores genéricos.
 * @param elem Puntero genérico (void*) a un HorarioAlumno.
 */
void HorarioAlumno_DestroyVoid(void* elem);

/**
 * @brief Obtiene el nombre o alias del alumno propietario del horario.
 * @param horario Puntero constante al HorarioAlumno.
 * @return Cadena constante con el nombre del alumno, o "" si es NULL.
 */
const char* HorarioAlumno_GetNombre(const HorarioAlumno* horario);

/**
 * @brief Obtiene el total de créditos acumulados en el horario actual.
 * @param horario Puntero constante al HorarioAlumno.
 * @return Total de créditos acumulados, o 0 si es NULL.
 */
int HorarioAlumno_GetCreditosTotales(const HorarioAlumno* horario);

/**
 * @brief Obtiene la cantidad de grupos inscritos en el horario.
 * @param horario Puntero constante al HorarioAlumno.
 * @return Número de grupos inscritos.
 */
size_t HorarioAlumno_GetCantidadGrupos(const HorarioAlumno* horario);

/**
 * @brief Obtiene el puntero al grupo ubicado en una posición específica (base 0).
 * @param horario Puntero constante al HorarioAlumno.
 * @param index Índice del grupo dentro del horario.
 * @return Puntero constante al Grupo, o NULL si el índice está fuera de rango.
 */
const Grupo* HorarioAlumno_GetGrupoAt(const HorarioAlumno* horario, size_t index);

/**
 * @brief Verifica si la asignatura indicada ya tiene un grupo inscrito en este horario.
 * @param horario Puntero constante al HorarioAlumno.
 * @param clave_materia Clave de la asignatura a consultar.
 * @return true si la materia ya está inscrita; false en caso contrario.
 */
bool HorarioAlumno_ContieneMateria(const HorarioAlumno* horario, const char* clave_materia);

/**
 * @brief Verifica si un grupo candidato choca con alguno de los grupos ya inscritos.
 * @param horario Puntero constante al HorarioAlumno.
 * @param candidato Puntero constante al Grupo que se desea evaluar.
 * @return true si existe traslape horario; false si es compatible.
 */
bool HorarioAlumno_TieneTraslape(const HorarioAlumno* horario, const Grupo* candidato);

/**
 * @brief Inscribe un grupo al horario si no repite materia ni presenta traslapes horarios.
 * @param horario Puntero al HorarioAlumno.
 * @param grupo Puntero constante al Grupo a inscribir.
 * @param creditos_materia Créditos de la asignatura correspondiente (mayor a 0).
 * @return true si se inscribió exitosamente; false si hay duplicado, traslape o error.
 */
bool HorarioAlumno_AgregarGrupo(HorarioAlumno* horario, const Grupo* grupo, int creditos_materia);

/**
 * @brief Retira del horario el grupo correspondiente a la clave de materia indicada.
 * @param horario Puntero al HorarioAlumno.
 * @param clave_materia Clave de la asignatura a dar de baja.
 * @param creditos_materia Créditos de dicha asignatura para descontarlos del total.
 * @return Puntero al Grupo retirado, o NULL si no se encontraba inscrito.
 */
const Grupo* HorarioAlumno_QuitarGrupo(HorarioAlumno* horario, const char* clave_materia,
                                       int creditos_materia);

/**
 * @brief Retira el último grupo agregado al horario (operación de soporte para Deshacer).
 * @param horario Puntero al HorarioAlumno.
 * @param creditos_materia Créditos de esa última materia para descontarlos del total.
 * @return Puntero al Grupo retirado, o NULL si el horario está vacío.
 */
const Grupo* HorarioAlumno_QuitarUltimoGrupo(HorarioAlumno* horario, int creditos_materia);

/**
 * @brief Vacía todos los grupos inscritos en el horario reiniciando sus créditos a cero.
 * @param horario Puntero al HorarioAlumno.
 */
void HorarioAlumno_Limpiar(HorarioAlumno* horario);

#endif /* HORARIO_ALUMNO_H */