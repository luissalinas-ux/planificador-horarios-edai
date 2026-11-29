/**
 * @file Materia.h
 * @brief Interfaz pública opaca del Tipo Abstracto de Datos Materia.
 */

#ifndef MATERIA_H
#define MATERIA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que representa una asignatura de la Facultad de Ingeniería.
 */
typedef struct Materia Materia;

/**
 * @brief Crea una nueva instancia de Materia en memoria dinámica.
 * @param clave Clave oficial de la asignatura (ej. "1321").
 * @param nombre Nombre completo de la asignatura.
 * @param creditos Valor en créditos de la asignatura (mayor a 0).
 * @return Puntero a la nueva Materia, o NULL si los datos son inválidos o falla malloc.
 */
Materia* Materia_New(const char* clave, const char* nombre, int creditos);

/**
 * @brief Libera la memoria de una Materia y anula su puntero.
 * @param mat Doble puntero a la Materia a destruir.
 */
void Materia_Delete(Materia** mat);

/**
 * @brief Función destructora compatible con DLL_DestroyFn para contenedores genéricos.
 * @param elem Puntero genérico (void*) a una Materia.
 */
void Materia_DestroyVoid(void* elem);

/**
 * @brief Obtiene la clave oficial de la materia.
 * @param mat Puntero constante a la Materia.
 * @return Cadena constante con la clave, o "" si mat es NULL.
 */
const char* Materia_GetClave(const Materia* mat);

/**
 * @brief Obtiene el nombre completo de la materia.
 * @param mat Puntero constante a la Materia.
 * @return Cadena constante con el nombre, o "" si mat es NULL.
 */
const char* Materia_GetNombre(const Materia* mat);

/**
 * @brief Obtiene los créditos de la materia.
 * @param mat Puntero constante a la Materia.
 * @return Cantidad de créditos, o -1 si mat es NULL.
 */
int Materia_GetCreditos(const Materia* mat);

/**
 * @brief Actualiza el nombre de la materia.
 * @param mat Puntero a la Materia.
 * @param nombre Nuevo nombre de la asignatura.
 * @return true si se actualizó correctamente; false en caso de error.
 */
bool Materia_SetNombre(Materia* mat, const char* nombre);

/**
 * @brief Actualiza los créditos de la materia.
 * @param mat Puntero a la Materia.
 * @param creditos Nueva cantidad de créditos (mayor a 0).
 * @return true si se actualizó correctamente; false si el valor es inválido.
 */
bool Materia_SetCreditos(Materia* mat, int creditos);

/**
 * @brief Compara dos materias alfabéticamente por su clave (para DLL_Sort).
 * @param a Puntero a la primera Materia.
 * @param b Puntero a la segunda Materia.
 * @return Valor negativo si a < b, 0 si son iguales, positivo si a > b.
 */
int Materia_CmpByClave(const void* a, const void* b);

/**
 * @brief Compara una Materia contra una clave en cadena (para DLL_Find).
 * @param elem Puntero a la Materia.
 * @param key_clave Cadena constante (const char*) con la clave buscada.
 * @return 0 si coinciden; distinto de 0 en caso contrario.
 */
int Materia_MatchClave(const void* elem, const void* key_clave);

/**
 * @brief Serializa la materia en una línea CSV (clave,nombre,creditos).
 * @param mat Puntero constante a la Materia.
 * @param buffer Búfer de destino.
 * @param size Tamaño máximo del búfer.
 * @return true si se serializó correctamente; false en caso de error.
 */
bool Materia_ToCSV(const Materia* mat, char* buffer, size_t size);

/**
 * @brief Construye una Materia a partir de una línea CSV (clave,nombre,creditos).
 * @param line Cadena con el registro CSV.
 * @return Puntero a la nueva Materia, o NULL si el formato es inválido.
 */
Materia* Materia_FromCSV(const char* line);

#endif /* MATERIA_H */