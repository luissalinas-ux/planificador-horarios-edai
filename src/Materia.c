/**
 * @file Materia.c
 * @brief Implementación privada del Tipo Abstracto de Datos Materia.
 */

#include "Materia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAT_CLAVE_MAX 16
#define MAT_NOMBRE_MAX 80

struct Materia {
    char clave[MAT_CLAVE_MAX];
    char nombre[MAT_NOMBRE_MAX];
    int creditos;
};

static void copy_safe(char* dest, size_t dest_size, const char* src) {
    if (dest && dest_size > 0) {
        snprintf(dest, dest_size, "%s", src ? src : "");
    }
}

Materia* Materia_New(const char* clave, const char* nombre, int creditos) {
    Materia* mat = NULL;

    if (!clave || clave[0] == '\0' || !nombre || nombre[0] == '\0' || creditos <= 0) {
        return NULL;
    }

    mat = (Materia*)malloc(sizeof(Materia));
    if (!mat) {
        return NULL;
    }

    copy_safe(mat->clave, MAT_CLAVE_MAX, clave);
    copy_safe(mat->nombre, MAT_NOMBRE_MAX, nombre);
    mat->creditos = creditos;

    return mat;
}

void Materia_Delete(Materia** mat) {
    if (!mat || !*mat) {
        return;
    }
    free(*mat);
    *mat = NULL;
}

void Materia_DestroyVoid(void* elem) {
    Materia* mat = (Materia*)elem;
    Materia_Delete(&mat);
}

const char* Materia_GetClave(const Materia* mat) {
    return mat ? mat->clave : "";
}

const char* Materia_GetNombre(const Materia* mat) {
    return mat ? mat->nombre : "";
}

int Materia_GetCreditos(const Materia* mat) {
    return mat ? mat->creditos : -1;
}

bool Materia_SetNombre(Materia* mat, const char* nombre) {
    if (!mat || !nombre || nombre[0] == '\0') {
        return false;
    }
    copy_safe(mat->nombre, MAT_NOMBRE_MAX, nombre);
    return true;
}

bool Materia_SetCreditos(Materia* mat, int creditos) {
    if (!mat || creditos <= 0) {
        return false;
    }
    mat->creditos = creditos;
    return true;
}

int Materia_CmpByClave(const void* a, const void* b) {
    const Materia* ma = (const Materia*)a;
    const Materia* mb = (const Materia*)b;
    if (!ma || !mb) {
        return 0;
    }
    return strcmp(ma->clave, mb->clave);
}

int Materia_MatchClave(const void* elem, const void* key_clave) {
    const Materia* mat = (const Materia*)elem;
    const char* clave = (const char*)key_clave;
    if (!mat || !clave) {
        return -1;
    }
    return strcmp(mat->clave, clave);
}

bool Materia_ToCSV(const Materia* mat, char* buffer, size_t size) {
    int written = 0;
    if (!mat || !buffer || size == 0) {
        return false;
    }
    written = snprintf(buffer, size, "%s,%s,%d", mat->clave, mat->nombre, mat->creditos);
    return (written > 0 && (size_t)written < size);
}

Materia* Materia_FromCSV(const char* line) {
    char clave[MAT_CLAVE_MAX] = {0};
    char nombre[MAT_NOMBRE_MAX] = {0};
    int creditos = 0;

    if (!line || line[0] == '\0') {
        return NULL;
    }

    if (sscanf(line, "%15[^,\r\n],%79[^,\r\n],%d", clave, nombre, &creditos) != 3) {
        return NULL;
    }

    return Materia_New(clave, nombre, creditos);
}