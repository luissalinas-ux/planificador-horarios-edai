/**
 * @file Grupo.h
 * @brief Interfaz pública opaca del Tipo Abstracto de Datos Grupo y sus bloques horarios.
 */

#ifndef GRUPO_H
#define GRUPO_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Días hábiles de clase en la Facultad de Ingeniería.
 */
typedef enum {
    DIA_LUNES = 0,
    DIA_MARTES = 1,
    DIA_MIERCOLES = 2,
    DIA_JUEVES = 3,
    DIA_VIERNES = 4,
    DIA_SABADO = 5,
    DIA_MAX = 6
} DiaSemana;

/**
 * @brief Tipo opaco que representa un grupo ofertado para una asignatura.
 */
typedef struct Grupo Grupo;

/**
 * @brief Crea una nueva instancia de Grupo sin bloques horarios asignados aún.
 * @param clave_materia Clave oficial de la asignatura asociada (ej. "1321").
 * @param nombre_materia Nombre completo de la asignatura asociada.
 * @param numero_grupo Identificador del grupo (ej. "01", "14").
 * @param profesor_nombre Nombre del profesor titular del grupo.
 * @param cupo Cantidad de lugares disponibles (mayor o igual a 0).
 * @return Puntero al nuevo Grupo, o NULL si los datos son inválidos o falla malloc.
 */
Grupo* Grupo_New(const char* clave_materia, const char* nombre_materia,
                 const char* numero_grupo, const char* profesor_nombre, int cupo);

/**
 * @brief Libera la memoria de un Grupo y anula su puntero.
 * @param grupo Doble puntero al Grupo a destruir.
 */
void Grupo_Delete(Grupo** grupo);

/**
 * @brief Función destructora compatible con DLL_DestroyFn para contenedores genéricos.
 * @param elem Puntero genérico (void*) a un Grupo.
 */
void Grupo_DestroyVoid(void* elem);

/**
 * @brief Agrega una sesión semanal al horario del grupo validando que no se traslape consigo mismo.
 * @param grupo Puntero al Grupo.
 * @param dia Día de la semana (DIA_LUNES a DIA_SABADO).
 * @param hora_ini Hora de inicio en formato 24h (0 a 23).
 * @param min_ini Minuto de inicio (0 a 59).
 * @param hora_fin Hora de término en formato 24h (0 a 23).
 * @param min_fin Minuto de término (0 a 59).
 * @return true si el bloque es válido y se agregó; false si hay error, empalme interno o límite lleno.
 */
bool Grupo_AgregarBloque(Grupo* grupo, DiaSemana dia,
                         int hora_ini, int min_ini,
                         int hora_fin, int min_fin);

/**
 * @brief Elimina todos los bloques horarios asignados al grupo.
 * @param grupo Puntero al Grupo.
 */
void Grupo_LimpiarBloques(Grupo* grupo);

/**
 * @brief Obtiene la clave de la materia asociada al grupo.
 * @param grupo Puntero constante al Grupo.
 * @return Cadena constante con la clave de materia, o "" si grupo es NULL.
 */
const char* Grupo_GetClaveMateria(const Grupo* grupo);

/**
 * @brief Obtiene el nombre de la materia asociada al grupo.
 * @param grupo Puntero constante al Grupo.
 * @return Cadena constante con el nombre de la materia, o "" si grupo es NULL.
 */
const char* Grupo_GetNombreMateria(const Grupo* grupo);

/**
 * @brief Obtiene el número o identificador del grupo.
 * @param grupo Puntero constante al Grupo.
 * @return Cadena constante con el número de grupo, o "" si grupo es NULL.
 */
const char* Grupo_GetNumero(const Grupo* grupo);

/**
 * @brief Obtiene el nombre del profesor titular del grupo.
 * @param grupo Puntero constante al Grupo.
 * @return Cadena constante con el nombre del docente, o "" si grupo es NULL.
 */
const char* Grupo_GetProfesor(const Grupo* grupo);

/**
 * @brief Obtiene el cupo disponible actual del grupo.
 * @param grupo Puntero constante al Grupo.
 * @return Número de lugares disponibles, o -1 si grupo es NULL.
 */
int Grupo_GetCupo(const Grupo* grupo);

/**
 * @brief Obtiene la cantidad de sesiones semanales registradas en el grupo.
 * @param grupo Puntero constante al Grupo.
 * @return Cantidad de bloques horarios.
 */
size_t Grupo_GetCantidadBloques(const Grupo* grupo);

/**
 * @brief Consulta los datos de un bloque horario específico del grupo (base 0).
 * @param grupo Puntero constante al Grupo.
 * @param index Índice del bloque deseado.
 * @param dia Puntero de salida para el día de la semana (puede ser NULL).
 * @param hora_ini Puntero de salida para la hora de inicio (puede ser NULL).
 * @param min_ini Puntero de salida para el minuto de inicio (puede ser NULL).
 * @param hora_fin Puntero de salida para la hora de fin (puede ser NULL).
 * @param min_fin Puntero de salida para el minuto de fin (puede ser NULL).
 * @return true si el índice es válido; false en caso contrario.
 */
bool Grupo_GetBloque(const Grupo* grupo, size_t index, DiaSemana* dia,
                     int* hora_ini, int* min_ini, int* hora_fin, int* min_fin);

/**
 * @brief Actualiza el nombre de la materia asociada al grupo.
 * @param grupo Puntero al Grupo.
 * @param nombre_materia Nuevo nombre de la asignatura.
 * @return true si se actualizó correctamente; false si algún parámetro es inválido.
 */
bool Grupo_SetNombreMateria(Grupo* grupo, const char* nombre_materia);

/**
 * @brief Actualiza el profesor titular del grupo.
 * @param grupo Puntero al Grupo.
 * @param profesor_nombre Nuevo nombre del docente.
 * @return true si se actualizó correctamente; false si algún parámetro es inválido.
 */
bool Grupo_SetProfesor(Grupo* grupo, const char* profesor_nombre);

/**
 * @brief Actualiza el cupo disponible del grupo.
 * @param grupo Puntero al Grupo.
 * @param cupo Nuevo cupo (mayor o igual a 0).
 * @return true si se actualizó correctamente; false si el valor es inválido.
 */
bool Grupo_SetCupo(Grupo* grupo, int cupo);

/**
 * @brief Verifica si existe traslape horario entre dos grupos en cualquiera de sus sesiones.
 * @param a Puntero constante al primer Grupo.
 * @param b Puntero constante al segundo Grupo.
 * @return true si al menos un bloque de A se empalma con uno de B; false si son compatibles.
 */
bool Grupo_HayTraslape(const Grupo* a, const Grupo* b);

/**
 * @brief Verifica si algún bloque del grupo invade una franja horaria bloqueada por el alumno.
 * @param grupo Puntero constante al Grupo.
 * @param dia Día bloqueado.
 * @param hora_ini Hora de inicio del bloqueo (0 a 23).
 * @param min_ini Minuto de inicio del bloqueo (0 a 59).
 * @param hora_fin Hora de fin del bloqueo (0 a 23).
 * @param min_fin Minuto de fin del bloqueo (0 a 59).
 * @return true si el grupo choca con la franja restringida; false si está libre.
 */
bool Grupo_ChocaConFranja(const Grupo* grupo, DiaSemana dia,
                          int hora_ini, int min_ini, int hora_fin, int min_fin);

/**
 * @brief Convierte un valor DiaSemana a su abreviatura legible ("Lun", "Mar", etc.).
 * @param dia Día de la semana.
 * @return Cadena constante con el nombre corto del día.
 */
const char* Grupo_DiaToString(DiaSemana dia);

/**
 * @brief Compara dos grupos primero por clave de materia y luego por número de grupo.
 * @param a Puntero al primer Grupo.
 * @param b Puntero al segundo Grupo.
 * @return Valor negativo si a < b, 0 si son iguales, positivo si a > b.
 */
int Grupo_CmpByMateriaYNumero(const void* a, const void* b);

/**
 * @brief Serializa el grupo y todos sus bloques horarios en una línea CSV.
 * @param grupo Puntero constante al Grupo.
 * @param buffer Búfer de destino.
 * @param size Tamaño máximo del búfer.
 * @return true si se serializó correctamente; false en caso de error.
 */
bool Grupo_ToCSV(const Grupo* grupo, char* buffer, size_t size);

/**
 * @brief Construye un Grupo completo con sus bloques a partir de una línea CSV.
 * @param line Cadena con el registro CSV.
 * @return Puntero al nuevo Grupo, o NULL si el formato es inválido.
 */
Grupo* Grupo_FromCSV(const char* line);

#endif /* GRUPO_H */