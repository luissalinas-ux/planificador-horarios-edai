/**
 * @file main.c
 * @brief Programa de prueba unitaria para validar DLL, Stack y Queue genéricos.
 */

#include "DLL.h"
#include "Queue.h"
#include "Stack.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static int g_creados = 0;
static int g_liberados = 0;

static int* crear_entero(int valor) {
    int* p = (int*)malloc(sizeof(int));
    assert(p != NULL);
    *p = valor;
    g_creados++;
    return p;
}

static void destruir_entero(void* elem) {
    if (elem) {
        free(elem);
        g_liberados++;
    }
}

static int comparar_enteros(const void* a, const void* b) {
    int va = *(const int*)a;
    int vb = *(const int*)b;
    if (va < vb) return -1;
    if (va > vb) return 1;
    return 0;
}

static void imprimir_entero(void* elem, void* context) {
    (void)context;
    printf("%d ", *(const int*)elem);
}

static void probar_dll(void) {
    DLL* lista = DLL_New(destruir_entero);
    DLL* vista_temporal = DLL_New(NULL); /* No es duena de los datos */
    int clave = 20;
    int* encontrado = NULL;
    int* extraido = NULL;

    printf("[1/3] Probando DLL generica...\n");
    assert(lista != NULL);
    assert(DLL_IsEmpty(lista));

    /* Inserciones: quedara [5, 30, 10, 20] */
    assert(DLL_PushBack(lista, crear_entero(30)));
    assert(DLL_PushBack(lista, crear_entero(10)));
    assert(DLL_PushBack(lista, crear_entero(20)));
    assert(DLL_PushFront(lista, crear_entero(5)));
    assert(DLL_Size(lista) == 4);

    /* Guardamos una referencia en la lista sin dueno */
    assert(DLL_PushBack(vista_temporal, DLL_PeekFront(lista)));
    assert(DLL_Size(vista_temporal) == 1);

    /* Busqueda */
    encontrado = (int*)DLL_Find(lista, &clave, comparar_enteros);
    assert(encontrado != NULL && *encontrado == 20);
    assert(DLL_FindIndex(lista, &clave, comparar_enteros) == 3);

    /* Ordenamiento: debe quedar [5, 10, 20, 30] */
    DLL_Sort(lista, comparar_enteros);
    printf("   Ordenada: ");
    DLL_ForEach(lista, imprimir_entero, NULL);
    printf("\n");
    assert(*(int*)DLL_GetAt(lista, 0) == 5);
    assert(*(int*)DLL_GetAt(lista, 1) == 10);
    assert(*(int*)DLL_GetAt(lista, 2) == 20);
    assert(*(int*)DLL_GetAt(lista, 3) == 30);

    /* Extraccion manual (sin destruir) vs eliminacion automatica */
    extraido = (int*)DLL_ExtractAt(lista, 1); /* Saca el 10 */
    assert(extraido != NULL && *extraido == 10);
    destruir_entero(extraido); /* Lo liberamos manualmente */
    assert(DLL_Size(lista) == 3);

    assert(DLL_RemoveAt(lista, 0)); /* Elimina y libera el 5 */
    assert(DLL_Size(lista) == 2);

    /* Destruccion segura */
    DLL_Delete(&vista_temporal); /* Solo libera nodos, no los enteros */
    assert(vista_temporal == NULL);

    DLL_Delete(&lista); /* Libera los 2 enteros restantes (20 y 30) */
    assert(lista == NULL);
    printf("   OK: DLL paso todas las pruebas.\n\n");
}

static void probar_stack(void) {
    Stack* pila = Stack_New(destruir_entero);
    int* tope = NULL;

    printf("[2/3] Probando Stack (LIFO) sobre DLL...\n");
    assert(pila != NULL);
    assert(Stack_IsEmpty(pila));

    assert(Stack_Push(pila, crear_entero(100)));
    assert(Stack_Push(pila, crear_entero(200)));
    assert(Stack_Push(pila, crear_entero(300)));
    assert(Stack_Size(pila) == 3);

    /* El ultimo en entrar (300) debe ser el primero en salir */
    assert(*(int*)Stack_Peek(pila) == 300);
    tope = (int*)Stack_Pop(pila);
    assert(tope != NULL && *tope == 300);
    destruir_entero(tope);

    assert(Stack_Size(pila) == 2);
    assert(*(int*)Stack_Peek(pila) == 200);

    /* Al destruir la pila, debe liberar automaticamente 100 y 200 */
    Stack_Delete(&pila);
    assert(pila == NULL);
    printf("   OK: Stack paso todas las pruebas.\n\n");
}

static void probar_queue(void) {
    Queue* cola = Queue_New(destruir_entero);
    int* frente = NULL;

    printf("[3/3] Probando Queue (FIFO) sobre DLL...\n");
    assert(cola != NULL);
    assert(Queue_IsEmpty(cola));

    assert(Queue_Enqueue(cola, crear_entero(1)));
    assert(Queue_Enqueue(cola, crear_entero(2)));
    assert(Queue_Enqueue(cola, crear_entero(3)));
    assert(Queue_Size(cola) == 3);

    /* El primero en entrar (1) debe ser el primero en salir */
    assert(*(int*)Queue_Front(cola) == 1);
    assert(*(int*)Queue_Back(cola) == 3);

    frente = (int*)Queue_Dequeue(cola);
    assert(frente != NULL && *frente == 1);
    destruir_entero(frente);

    assert(Queue_Size(cola) == 2);
    assert(*(int*)Queue_Front(cola) == 2);

    /* Al destruir la cola, debe liberar automaticamente 2 y 3 */
    Queue_Delete(&cola);
    assert(cola == NULL);
    printf("   OK: Queue paso todas las pruebas.\n\n");
}

int main(void) {
    printf("=== INICIANDO PRUEBAS DE TADs BASE ===\n\n");

    probar_dll();
    probar_stack();
    probar_queue();

    printf("=== AUDITORIA DE MEMORIA ===\n");
    printf("Bloques reservados: %d | Bloques liberados: %d\n", g_creados, g_liberados);
    assert(g_creados == g_liberados);
    printf("EXITO TOTAL: 0 fugas de memoria y estructuras verificadas.\n");

    return 0;
}