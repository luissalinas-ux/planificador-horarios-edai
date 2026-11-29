/**
 * @file Profesor.c
 * @brief Implementación privada del Tipo Abstracto de Datos Profesor.
 */

#include "Profesor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROF_NOMBRE_MAX 80

struct Profesor {
    char nombre[PROF_NOMBRE_MAX];
};

static void copy_safe(char* dest, size_t dest_size, const char* src) {
    if (dest && dest_size > 0) {
        snprintf(dest, dest_size, "%s", src ? src : "");
    }
}

Profesor* Profesor_New(const char* nombre) {
    Profesor* prof = NULL;

    if (!nombre || nombre[0] == '\0') {
        return NULL;
    }

    prof = (Profesor*)malloc(sizeof(Profesor));
    if (!prof) {
        return NULL;
    }

    copy_safe(prof->nombre, PROF_NOMBRE_MAX, nombre);
    return prof;
}

void Profesor_Delete(Profesor** prof) {
    if (!prof || !*prof) {
        return;
    }
    free(*prof);
    *prof = NULL;
}

void Profesor_DestroyVoid(void* elem) {
    Profesor* prof = (Profesor*)elem;
    Profesor_Delete(&prof);
}

const char* Profesor_GetNombre(const Profesor* prof) {
    return prof ? prof->nombre : "";
}

bool Profesor_SetNombre(Profesor* prof, const char* nombre) {
    if (!prof || !nombre || nombre[0] == '\0') {
        return false;
    }
    copy_safe(prof->nombre, PROF_NOMBRE_MAX, nombre);
    return true;
}

int Profesor_CmpByNombre(const void* a, const void* b) {
    const Profesor* pa = (const Profesor*)a;
    const Profesor* pb = (const Profesor*)b;
    if (!pa || !pb) {
        return 0;
    }
    return strcmp(pa->nombre, pb->nombre);
}

int Profesor_MatchNombre(const void* elem, const void* key_nombre) {
    const Profesor* prof = (const Profesor*)elem;
    const char* nombre = (const char*)key_nombre;
    if (!prof || !nombre) {
        return -1;
    }
    return strcmp(prof->nombre, nombre);
}

bool Profesor_ToCSV(const Profesor* prof, char* buffer, size_t size) {
    int written = 0;
    if (!prof || !buffer || size == 0) {
        return false;
    }
    written = snprintf(buffer, size, "%s", prof->nombre);
    return (written > 0 && (size_t)written < size);
}

Profesor* Profesor_FromCSV(const char* line) {
    char nombre[PROF_NOMBRE_MAX] = {0};

    if (!line || line[0] == '\0') {
        return NULL;
    }

    if (sscanf(line, "%79[^\r\n]", nombre) != 1 || nombre[0] == '\0') {
        return NULL;
    }

    return Profesor_New(nombre);
}