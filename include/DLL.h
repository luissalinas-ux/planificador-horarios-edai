/**
 * @file DLL.h
 * @brief Interfaz pública del Tipo Abstracto de Datos Lista Doblemente Enlazada (DLL) genérica.
 */

#ifndef DLL_H
#define DLL_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que representa una Lista Doblemente Enlazada.
 */
typedef struct DLL DLL;

/**
 * @brief Puntero a función para liberar la memoria de un elemento almacenado.
 * @param elem Puntero al dato que será destruido.
 */
typedef void (*DLL_DestroyFn)(void* elem);

/**
 * @brief Puntero a función de comparación entre dos elementos o entre elemento y clave.
 * @param a Primer elemento a comparar.
 * @param b Segundo elemento o clave de búsqueda.
 * @return Valor negativo si a < b, 0 si a == b, positivo si a > b.
 */
typedef int (*DLL_CompareFn)(const void* a, const void* b);

/**
 * @brief Puntero a función visitante para recorrer los elementos de la lista.
 * @param elem Elemento actual de la lista.
 * @param context Puntero opcional con datos auxiliares del llamador.
 */
typedef void (*DLL_ActionFn)(void* elem, void* context);

/**
 * @brief Crea e inicializa una nueva lista doblemente enlazada vacía.
 * @param destroy_fn Función para liberar cada elemento al destruirse (puede ser NULL).
 * @return Puntero a la nueva lista, o NULL si falla la asignación de memoria.
 */
DLL* DLL_New(DLL_DestroyFn destroy_fn);

/**
 * @brief Libera todos los nodos de la lista y la estructura misma, anulando el puntero.
 * @param list Doble puntero a la lista a destruir.
 */
void DLL_Delete(DLL** list);

/**
 * @brief Elimina todos los nodos de la lista dejándola vacía sin destruir el contenedor.
 * @param list Puntero a la lista.
 */
void DLL_Clear(DLL* list);

/**
 * @brief Obtiene la cantidad actual de elementos en la lista.
 * @param list Puntero constante a la lista.
 * @return Número de elementos almacenados.
 */
size_t DLL_Size(const DLL* list);

/**
 * @brief Indica si la lista no contiene elementos.
 * @param list Puntero constante a la lista.
 * @return true si está vacía o es NULL; false en caso contrario.
 */
bool DLL_IsEmpty(const DLL* list);

/**
 * @brief Inserta un elemento al inicio de la lista.
 * @param list Puntero a la lista.
 * @param data Puntero al dato a almacenar.
 * @return true si la inserción fue exitosa; false en caso de error.
 */
bool DLL_PushFront(DLL* list, void* data);

/**
 * @brief Inserta un elemento al final de la lista.
 * @param list Puntero a la lista.
 * @param data Puntero al dato a almacenar.
 * @return true si la inserción fue exitosa; false en caso de error.
 */
bool DLL_PushBack(DLL* list, void* data);

/**
 * @brief Extrae y devuelve el primer elemento de la lista sin invocar su destructor.
 * @param list Puntero a la lista.
 * @return Puntero al dato extraído, o NULL si la lista está vacía.
 */
void* DLL_PopFront(DLL* list);

/**
 * @brief Extrae y devuelve el último elemento de la lista sin invocar su destructor.
 * @param list Puntero a la lista.
 * @return Puntero al dato extraído, o NULL si la lista está vacía.
 */
void* DLL_PopBack(DLL* list);

/**
 * @brief Consulta el primer elemento de la lista sin extraerlo.
 * @param list Puntero constante a la lista.
 * @return Puntero al primer dato, o NULL si está vacía.
 */
void* DLL_PeekFront(const DLL* list);

/**
 * @brief Consulta el último elemento de la lista sin extraerlo.
 * @param list Puntero constante a la lista.
 * @return Puntero al último dato, o NULL si está vacía.
 */
void* DLL_PeekBack(const DLL* list);

/**
 * @brief Obtiene el elemento ubicado en una posición específica (base 0).
 * @param list Puntero constante a la lista.
 * @param index Índice del elemento deseado.
 * @return Puntero al dato en dicha posición, o NULL si el índice está fuera de rango.
 */
void* DLL_GetAt(const DLL* list, size_t index);

/**
 * @brief Extrae y devuelve el elemento en una posición específica sin destruirlo.
 * @param list Puntero a la lista.
 * @param index Índice del elemento a extraer.
 * @return Puntero al dato extraído, o NULL si el índice es inválido.
 */
void* DLL_ExtractAt(DLL* list, size_t index);

/**
 * @brief Elimina el nodo en una posición específica e invoca el destructor si existe.
 * @param list Puntero a la lista.
 * @param index Índice del elemento a eliminar.
 * @return true si se eliminó correctamente; false si el índice es inválido.
 */
bool DLL_RemoveAt(DLL* list, size_t index);

/**
 * @brief Realiza una búsqueda lineal en la lista usando una función de comparación.
 * @param list Puntero constante a la lista.
 * @param key Clave o valor de referencia a buscar.
 * @param cmp_fn Función que retorna 0 cuando el elemento coincide con la clave.
 * @return Puntero al primer elemento coincidente, o NULL si no se encuentra.
 */
void* DLL_Find(const DLL* list, const void* key, DLL_CompareFn cmp_fn);

/**
 * @brief Busca la posición (base 0) del primer elemento que coincida con la clave.
 * @param list Puntero constante a la lista.
 * @param key Clave o valor de referencia a buscar.
 * @param cmp_fn Función que retorna 0 cuando el elemento coincide con la clave.
 * @return Índice del elemento (>= 0) si se encuentra, o -1 si no existe.
 */
int DLL_FindIndex(const DLL* list, const void* key, DLL_CompareFn cmp_fn);

/**
 * @brief Ordena los elementos de la lista en orden ascendente según el comparador.
 * @param list Puntero a la lista.
 * @param cmp_fn Función de comparación entre dos elementos de la lista.
 */
void DLL_Sort(DLL* list, DLL_CompareFn cmp_fn);

/**
 * @brief Aplica una función a cada elemento de la lista desde el inicio hasta el final.
 * @param list Puntero constante a la lista.
 * @param action_fn Función a ejecutar por cada elemento.
 * @param context Puntero opcional de contexto pasado a action_fn.
 */
void DLL_ForEach(const DLL* list, DLL_ActionFn action_fn, void* context);

#endif /* DLL_H */