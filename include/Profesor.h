/**
 * @file Profesor.h
 * @brief Interfaz pública opaca del Tipo Abstracto de Datos Profesor.
 */

#ifndef PROFESOR_H
#define PROFESOR_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que representa a un docente de la Facultad de Ingeniería.
 */
typedef struct Profesor Profesor;

/**
 * @brief Crea una nueva instancia de Profesor en memoria dinámica.
 * @param nombre Nombre completo del profesor (identificador único en el catálogo).
 * @return Puntero al nuevo Profesor, o NULL si el nombre es inválido o falla malloc.
 */
Profesor* Profesor_New(const char* nombre);

/**
 * @brief Libera la memoria de un Profesor y anula su puntero.
 * @param prof Doble puntero al Profesor a destruir.
 */
void Profesor_Delete(Profesor** prof);

/**
 * @brief Función destructora compatible con DLL_DestroyFn para contenedores genéricos.
 * @param elem Puntero genérico (void*) a un Profesor.
 */
void Profesor_DestroyVoid(void* elem);

/**
 * @brief Obtiene el nombre completo del profesor.
 * @param prof Puntero constante al Profesor.
 * @return Cadena constante con el nombre, o "" si prof es NULL.
 */
const char* Profesor_GetNombre(const Profesor* prof);

/**
 * @brief Actualiza el nombre completo del profesor.
 * @param prof Puntero al Profesor.
 * @param nombre Nuevo nombre completo.
 * @return true si se actualizó correctamente; false si algún parámetro es inválido.
 */
bool Profesor_SetNombre(Profesor* prof, const char* nombre);

/**
 * @brief Compara dos profesores alfabéticamente por su nombre (para DLL_Sort).
 * @param a Puntero al primer Profesor.
 * @param b Puntero al segundo Profesor.
 * @return Valor negativo si a < b, 0 si son iguales, positivo si a > b.
 */
int Profesor_CmpByNombre(const void* a, const void* b);

/**
 * @brief Compara un Profesor contra un nombre en cadena (para DLL_Find).
 * @param elem Puntero al Profesor.
 * @param key_nombre Cadena constante (const char*) con el nombre buscado.
 * @return 0 si coinciden; distinto de 0 en caso contrario.
 */
int Profesor_MatchNombre(const void* elem, const void* key_nombre);

/**
 * @brief Serializa los datos del profesor en una línea formato CSV (nombre).
 * @param prof Puntero constante al Profesor.
 * @param buffer Búfer de destino donde se escribirá la línea CSV.
 * @param size Tamaño máximo del búfer.
 * @return true si se escribió correctamente; false en caso de error.
 */
bool Profesor_ToCSV(const Profesor* prof, char* buffer, size_t size);

/**
 * @brief Construye un Profesor a partir de una línea en formato CSV (nombre).
 * @param line Cadena con el registro CSV.
 * @return Puntero al nuevo Profesor, o NULL si el formato es inválido.
 */
Profesor* Profesor_FromCSV(const char* line);

#endif /* PROFESOR_H */