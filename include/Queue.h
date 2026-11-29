/**
 * @file Queue.h
 * @brief Interfaz pública del Tipo Abstracto de Datos Cola (Queue) genérica sobre DLL.
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "DLL.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que representa una Cola (FIFO).
 */
typedef struct Queue Queue;

/**
 * @brief Crea e inicializa una nueva cola vacía respaldada por una DLL.
 * @param destroy_fn Función para liberar cada elemento al destruirse (puede ser NULL).
 * @return Puntero a la nueva cola, o NULL si falla la asignación de memoria.
 */
Queue* Queue_New(DLL_DestroyFn destroy_fn);

/**
 * @brief Libera todos los elementos de la cola y la estructura misma, anulando el puntero.
 * @param queue Doble puntero a la cola a destruir.
 */
void Queue_Delete(Queue** queue);

/**
 * @brief Vacía la cola invocando el destructor de sus elementos si fue configurado.
 * @param queue Puntero a la cola.
 */
void Queue_Clear(Queue* queue);

/**
 * @brief Obtiene la cantidad de elementos almacenados en la cola.
 * @param queue Puntero constante a la cola.
 * @return Número de elementos en la cola.
 */
size_t Queue_Size(const Queue* queue);

/**
 * @brief Indica si la cola está vacía.
 * @param queue Puntero constante a la cola.
 * @return true si no tiene elementos o es NULL; false en caso contrario.
 */
bool Queue_IsEmpty(const Queue* queue);

/**
 * @brief Inserta un elemento al final de la cola (operación Enqueue).
 * @param queue Puntero a la cola.
 * @param data Puntero al dato a encolar.
 * @return true si se encoló correctamente; false en caso de error.
 */
bool Queue_Enqueue(Queue* queue, void* data);

/**
 * @brief Extrae y devuelve el elemento al frente de la cola sin destruirlo (operación Dequeue).
 * @param queue Puntero a la cola.
 * @return Puntero al dato extraído, o NULL si la cola está vacía.
 */
void* Queue_Dequeue(Queue* queue);

/**
 * @brief Consulta el elemento ubicado al frente de la cola sin extraerlo.
 * @param queue Puntero constante a la cola.
 * @return Puntero al primer dato, o NULL si la cola está vacía.
 */
void* Queue_Front(const Queue* queue);

/**
 * @brief Consulta el elemento ubicado al final de la cola sin extraerlo.
 * @param queue Puntero constante a la cola.
 * @return Puntero al último dato, o NULL si la cola está vacía.
 */
void* Queue_Back(const Queue* queue);

#endif /* QUEUE_H */