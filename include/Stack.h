/**
 * @file Stack.h
 * @brief Interfaz pública del Tipo Abstracto de Datos Pila (Stack) genérica sobre DLL.
 */

#ifndef STACK_H
#define STACK_H

#include "DLL.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que representa una Pila (LIFO).
 */
typedef struct Stack Stack;

/**
 * @brief Crea e inicializa una nueva pila vacía respaldada por una DLL.
 * @param destroy_fn Función para liberar cada elemento al destruirse (puede ser NULL).
 * @return Puntero a la nueva pila, o NULL si falla la asignación de memoria.
 */
Stack* Stack_New(DLL_DestroyFn destroy_fn);

/**
 * @brief Libera todos los elementos de la pila y la estructura misma, anulando el puntero.
 * @param stack Doble puntero a la pila a destruir.
 */
void Stack_Delete(Stack** stack);

/**
 * @brief Vacía la pila invocando el destructor de sus elementos si fue configurado.
 * @param stack Puntero a la pila.
 */
void Stack_Clear(Stack* stack);

/**
 * @brief Obtiene la cantidad de elementos almacenados en la pila.
 * @param stack Puntero constante a la pila.
 * @return Número de elementos en la pila.
 */
size_t Stack_Size(const Stack* stack);

/**
 * @brief Indica si la pila está vacía.
 * @param stack Puntero constante a la pila.
 * @return true si no tiene elementos o es NULL; false en caso contrario.
 */
bool Stack_IsEmpty(const Stack* stack);

/**
 * @brief Apila un elemento en el tope (operación Push).
 * @param stack Puntero a la pila.
 * @param data Puntero al dato a apilar.
 * @return true si se apiló correctamente; false en caso de error.
 */
bool Stack_Push(Stack* stack, void* data);

/**
 * @brief Desapila y devuelve el elemento del tope sin destruirlo (operación Pop).
 * @param stack Puntero a la pila.
 * @return Puntero al dato extraído, o NULL si la pila está vacía.
 */
void* Stack_Pop(Stack* stack);

/**
 * @brief Consulta el elemento en el tope de la pila sin extraerlo (operación Peek).
 * @param stack Puntero constante a la pila.
 * @return Puntero al dato en el tope, o NULL si la pila está vacía.
 */
void* Stack_Peek(const Stack* stack);

#endif /* STACK_H */