/**
 * @file HorarioAlumno.c
 * @brief Implementación privada del Tipo Abstracto de Datos HorarioAlumno.
 */

#include "HorarioAlumno.h"
#include "DLL.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALUMNO_NOMBRE_MAX 80

struct HorarioAlumno {
    char nombre_alumno[ALUMNO_NOMBRE_MAX];
    DLL* grupos; /* Lista no propietaria (destroy_fn = NULL) de const Grupo* */
    int creditos_totales;
};

static void copy_safe(char* dest, size_t dest_size, const char* src) {
    if (dest && dest_size > 0) {
        snprintf(dest, dest_size, "%s", src ? src : "");
    }
}

HorarioAlumno* HorarioAlumno_New(const char* nombre_alumno) {
    HorarioAlumno* horario = NULL;

    if (!nombre_alumno || nombre_alumno[0] == '\0') {
        return NULL;
    }

    horario = (HorarioAlumno*)malloc(sizeof(HorarioAlumno));
    if (!horario) {
        return NULL;
    }

    horario->grupos = DLL_New(NULL);
    if (!horario->grupos) {
        free(horario);
        return NULL;
    }

    copy_safe(horario->nombre_alumno, ALUMNO_NOMBRE_MAX, nombre_alumno);
    horario->creditos_totales = 0;

    return horario;
}

HorarioAlumno* HorarioAlumno_Clone(const HorarioAlumno* origen) {
    HorarioAlumno* copia = NULL;
    size_t n = 0;
    size_t i = 0;

    if (!origen) {
        return NULL;
    }

    copia = HorarioAlumno_New(origen->nombre_alumno);
    if (!copia) {
        return NULL;
    }

    n = DLL_Size(origen->grupos);
    for (i = 0; i < n; ++i) {
        void* g = DLL_GetAt(origen->grupos, i);
        if (!DLL_PushBack(copia->grupos, g)) {
            HorarioAlumno_Delete(&copia);
            return NULL;
        }
    }

    copia->creditos_totales = origen->creditos_totales;
    return copia;
}

void HorarioAlumno_Delete(HorarioAlumno** horario) {
    if (!horario || !*horario) {
        return;
    }
    DLL_Delete(&((*horario)->grupos));
    free(*horario);
    *horario = NULL;
}

void HorarioAlumno_DestroyVoid(void* elem) {
    HorarioAlumno* horario = (HorarioAlumno*)elem;
    HorarioAlumno_Delete(&horario);
}

const char* HorarioAlumno_GetNombre(const HorarioAlumno* horario) {
    return horario ? horario->nombre_alumno : "";
}

int HorarioAlumno_GetCreditosTotales(const HorarioAlumno* horario) {
    return horario ? horario->creditos_totales : 0;
}

size_t HorarioAlumno_GetCantidadGrupos(const HorarioAlumno* horario) {
    return horario ? DLL_Size(horario->grupos) : 0;
}

const Grupo* HorarioAlumno_GetGrupoAt(const HorarioAlumno* horario, size_t index) {
    if (!horario) {
        return NULL;
    }
    return (const Grupo*)DLL_GetAt(horario->grupos, index);
}

bool HorarioAlumno_ContieneMateria(const HorarioAlumno* horario, const char* clave_materia) {
    size_t n = 0;
    size_t i = 0;

    if (!horario || !clave_materia || clave_materia[0] == '\0') {
        return false;
    }

    n = DLL_Size(horario->grupos);
    for (i = 0; i < n; ++i) {
        const Grupo* g = (const Grupo*)DLL_GetAt(horario->grupos, i);
        if (strcmp(Grupo_GetClaveMateria(g), clave_materia) == 0) {
            return true;
        }
    }
    return false;
}

bool HorarioAlumno_TieneTraslape(const HorarioAlumno* horario, const Grupo* candidato) {
    size_t n = 0;
    size_t i = 0;

    if (!horario || !candidato) {
        return false;
    }

    n = DLL_Size(horario->grupos);
    for (i = 0; i < n; ++i) {
        const Grupo* g = (const Grupo*)DLL_GetAt(horario->grupos, i);
        if (Grupo_HayTraslape(g, candidato)) {
            return true;
        }
    }
    return false;
}

bool HorarioAlumno_AgregarGrupo(HorarioAlumno* horario, const Grupo* grupo, int creditos_materia) {
    if (!horario || !grupo || creditos_materia <= 0) {
        return false;
    }

    if (HorarioAlumno_ContieneMateria(horario, Grupo_GetClaveMateria(grupo))) {
        return false;
    }

    if (HorarioAlumno_TieneTraslape(horario, grupo)) {
        return false;
    }

    if (!DLL_PushBack(horario->grupos, (void*)grupo)) {
        return false;
    }

    horario->creditos_totales += creditos_materia;
    return true;
}

const Grupo* HorarioAlumno_QuitarGrupo(HorarioAlumno* horario, const char* clave_materia,
                                       int creditos_materia) {
    size_t n = 0;
    size_t i = 0;

    if (!horario || !clave_materia || clave_materia[0] == '\0') {
        return NULL;
    }

    n = DLL_Size(horario->grupos);
    for (i = 0; i < n; ++i) {
        const Grupo* g = (const Grupo*)DLL_GetAt(horario->grupos, i);
        if (strcmp(Grupo_GetClaveMateria(g), clave_materia) == 0) {
            const Grupo* extraido = (const Grupo*)DLL_ExtractAt(horario->grupos, i);
            if (extraido && creditos_materia > 0) {
                horario->creditos_totales -= creditos_materia;
                if (horario->creditos_totales < 0) {
                    horario->creditos_totales = 0;
                }
            }
            return extraido;
        }
    }

    return NULL;
}

const Grupo* HorarioAlumno_QuitarUltimoGrupo(HorarioAlumno* horario, int creditos_materia) {
    const Grupo* extraido = NULL;

    if (!horario || DLL_IsEmpty(horario->grupos)) {
        return NULL;
    }

    extraido = (const Grupo*)DLL_PopBack(horario->grupos);
    if (extraido && creditos_materia > 0) {
        horario->creditos_totales -= creditos_materia;
        if (horario->creditos_totales < 0) {
            horario->creditos_totales = 0;
        }
    }
    return extraido;
}

void HorarioAlumno_Limpiar(HorarioAlumno* horario) {
    if (!horario) {
        return;
    }
    DLL_Clear(horario->grupos);
    horario->creditos_totales = 0;
}