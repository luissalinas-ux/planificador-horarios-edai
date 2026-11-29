/**
 * @file Grupo.c
 * @brief Implementación privada del Tipo Abstracto de Datos Grupo.
 */

#include "Grupo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRUPO_CLAVE_MAX 16
#define GRUPO_NOMBRE_MAT_MAX 80
#define GRUPO_NUM_MAX 16
#define GRUPO_PROF_MAX 80
#define GRUPO_MAX_BLOQUES 6

typedef struct {
    DiaSemana dia;
    int inicio_min; /* Minutos transcurridos desde las 00:00 */
    int fin_min;    /* Minutos transcurridos desde las 00:00 */
} BloqueHorario;

struct Grupo {
    char clave_materia[GRUPO_CLAVE_MAX];
    char nombre_materia[GRUPO_NOMBRE_MAT_MAX];
    char numero_grupo[GRUPO_NUM_MAX];
    char profesor_nombre[GRUPO_PROF_MAX];
    int cupo;
    BloqueHorario bloques[GRUPO_MAX_BLOQUES];
    size_t num_bloques;
};

static void copy_safe(char* dest, size_t dest_size, const char* src) {
    if (dest && dest_size > 0) {
        snprintf(dest, dest_size, "%s", src ? src : "");
    }
}

static bool validar_hora(int hora, int min) {
    return (hora >= 0 && hora <= 23 && min >= 0 && min <= 59);
}

static bool intervalos_se_traslapan(int ini_a, int fin_a, int ini_b, int fin_b) {
    return (ini_a < fin_b) && (ini_b < fin_a);
}

Grupo* Grupo_New(const char* clave_materia, const char* nombre_materia,
                 const char* numero_grupo, const char* profesor_nombre, int cupo) {
    Grupo* grupo = NULL;

    if (!clave_materia || clave_materia[0] == '\0' ||
        !nombre_materia || nombre_materia[0] == '\0' ||
        !numero_grupo || numero_grupo[0] == '\0' ||
        !profesor_nombre || profesor_nombre[0] == '\0' ||
        cupo < 0) {
        return NULL;
    }

    grupo = (Grupo*)malloc(sizeof(Grupo));
    if (!grupo) {
        return NULL;
    }

    copy_safe(grupo->clave_materia, GRUPO_CLAVE_MAX, clave_materia);
    copy_safe(grupo->nombre_materia, GRUPO_NOMBRE_MAT_MAX, nombre_materia);
    copy_safe(grupo->numero_grupo, GRUPO_NUM_MAX, numero_grupo);
    copy_safe(grupo->profesor_nombre, GRUPO_PROF_MAX, profesor_nombre);
    grupo->cupo = cupo;
    grupo->num_bloques = 0;

    return grupo;
}

void Grupo_Delete(Grupo** grupo) {
    if (!grupo || !*grupo) {
        return;
    }
    free(*grupo);
    *grupo = NULL;
}

void Grupo_DestroyVoid(void* elem) {
    Grupo* grupo = (Grupo*)elem;
    Grupo_Delete(&grupo);
}


bool Grupo_AgregarBloque(Grupo* grupo, DiaSemana dia,
                         int hora_ini, int min_ini,
                         int hora_fin, int min_fin) {
    int ini = 0;
    int fin = 0;
    size_t i = 0;

    if (!grupo || dia < DIA_LUNES || dia >= DIA_MAX) {
        return false;
    }
    if (!validar_hora(hora_ini, min_ini) || !validar_hora(hora_fin, min_fin)) {
        return false;
    }

    /* Regla FI-UNAM: bloques exactos de 2 horas iniciando y terminando en hora impar (7 a 21) */
    if (min_ini != 0 || min_fin != 0 ||
        hora_ini < 7 || hora_fin > 21 ||
        (hora_ini % 2) == 0 || hora_fin != hora_ini + 2) {
        return false;
    }

    ini = hora_ini * 60;
    fin = hora_fin * 60;

    if (grupo->num_bloques >= GRUPO_MAX_BLOQUES) {
        return false;
    }


    for (i = 0; i < grupo->num_bloques; ++i) {
        if (grupo->bloques[i].dia == dia) {
            return false;
        }
    }

    grupo->bloques[grupo->num_bloques].dia = dia;
    grupo->bloques[grupo->num_bloques].inicio_min = ini;
    grupo->bloques[grupo->num_bloques].fin_min = fin;
    grupo->num_bloques++;
    return true;
}

void Grupo_LimpiarBloques(Grupo* grupo) {
    if (grupo) {
        grupo->num_bloques = 0;
    }
}

const char* Grupo_GetClaveMateria(const Grupo* grupo) {
    return grupo ? grupo->clave_materia : "";
}

const char* Grupo_GetNombreMateria(const Grupo* grupo) {
    return grupo ? grupo->nombre_materia : "";
}

const char* Grupo_GetNumero(const Grupo* grupo) {
    return grupo ? grupo->numero_grupo : "";
}

const char* Grupo_GetProfesor(const Grupo* grupo) {
    return grupo ? grupo->profesor_nombre : "";
}

int Grupo_GetCupo(const Grupo* grupo) {
    return grupo ? grupo->cupo : -1;
}

size_t Grupo_GetCantidadBloques(const Grupo* grupo) {
    return grupo ? grupo->num_bloques : 0;
}

bool Grupo_GetBloque(const Grupo* grupo, size_t index, DiaSemana* dia,
                     int* hora_ini, int* min_ini, int* hora_fin, int* min_fin) {
    const BloqueHorario* b = NULL;

    if (!grupo || index >= grupo->num_bloques) {
        return false;
    }

    b = &grupo->bloques[index];
    if (dia) *dia = b->dia;
    if (hora_ini) *hora_ini = b->inicio_min / 60;
    if (min_ini) *min_ini = b->inicio_min % 60;
    if (hora_fin) *hora_fin = b->fin_min / 60;
    if (min_fin) *min_fin = b->fin_min % 60;
    return true;
}

bool Grupo_SetNombreMateria(Grupo* grupo, const char* nombre_materia) {
    if (!grupo || !nombre_materia || nombre_materia[0] == '\0') {
        return false;
    }
    copy_safe(grupo->nombre_materia, GRUPO_NOMBRE_MAT_MAX, nombre_materia);
    return true;
}

bool Grupo_SetProfesor(Grupo* grupo, const char* profesor_nombre) {
    if (!grupo || !profesor_nombre || profesor_nombre[0] == '\0') {
        return false;
    }
    copy_safe(grupo->profesor_nombre, GRUPO_PROF_MAX, profesor_nombre);
    return true;
}

bool Grupo_SetCupo(Grupo* grupo, int cupo) {
    if (!grupo || cupo < 0) {
        return false;
    }
    grupo->cupo = cupo;
    return true;
}

bool Grupo_HayTraslape(const Grupo* a, const Grupo* b) {
    size_t i = 0;
    size_t j = 0;

    if (!a || !b) {
        return false;
    }

    for (i = 0; i < a->num_bloques; ++i) {
        for (j = 0; j < b->num_bloques; ++j) {
            if (a->bloques[i].dia == b->bloques[j].dia &&
                intervalos_se_traslapan(a->bloques[i].inicio_min, a->bloques[i].fin_min,
                                        b->bloques[j].inicio_min, b->bloques[j].fin_min)) {
                return true;
            }
        }
    }
    return false;
}

bool Grupo_ChocaConFranja(const Grupo* grupo, DiaSemana dia,
                          int hora_ini, int min_ini, int hora_fin, int min_fin) {
    int ini = 0;
    int fin = 0;
    size_t i = 0;

    if (!grupo || dia < DIA_LUNES || dia >= DIA_MAX) {
        return false;
    }
    if (!validar_hora(hora_ini, min_ini) || !validar_hora(hora_fin, min_fin)) {
        return false;
    }

    ini = hora_ini * 60 + min_ini;
    fin = hora_fin * 60 + min_fin;
    if (ini >= fin) {
        return false;
    }

    for (i = 0; i < grupo->num_bloques; ++i) {
        if (grupo->bloques[i].dia == dia &&
            intervalos_se_traslapan(grupo->bloques[i].inicio_min,
                                    grupo->bloques[i].fin_min, ini, fin)) {
            return true;
        }
    }
    return false;
}

const char* Grupo_DiaToString(DiaSemana dia) {
    switch (dia) {
        case DIA_LUNES:     return "Lun";
        case DIA_MARTES:    return "Mar";
        case DIA_MIERCOLES: return "Mie";
        case DIA_JUEVES:    return "Jue";
        case DIA_VIERNES:   return "Vie";
        case DIA_SABADO:    return "Sab";
        default:            return "---";
    }
}

int Grupo_CmpByMateriaYNumero(const void* a, const void* b) {
    const Grupo* ga = (const Grupo*)a;
    const Grupo* gb = (const Grupo*)b;
    int cmp = 0;

    if (!ga || !gb) {
        return 0;
    }
    cmp = strcmp(ga->clave_materia, gb->clave_materia);
    if (cmp != 0) {
        return cmp;
    }
    return strcmp(ga->numero_grupo, gb->numero_grupo);
}

bool Grupo_ToCSV(const Grupo* grupo, char* buffer, size_t size) {
    int pos = 0;
    size_t i = 0;

    if (!grupo || !buffer || size == 0) {
        return false;
    }

    pos = snprintf(buffer, size, "%s,%s,%s,%s,%d,%zu,",
                   grupo->clave_materia, grupo->nombre_materia,
                   grupo->numero_grupo, grupo->profesor_nombre,
                   grupo->cupo, grupo->num_bloques);
    if (pos < 0 || (size_t)pos >= size) {
        return false;
    }

    if (grupo->num_bloques == 0) {
        int w = snprintf(buffer + pos, size - (size_t)pos, "-");
        return (w > 0 && (size_t)(pos + w) < size);
    }

    for (i = 0; i < grupo->num_bloques; ++i) {
        const BloqueHorario* b = &grupo->bloques[i];
        int w = snprintf(buffer + pos, size - (size_t)pos, "%s%d-%02d:%02d-%02d:%02d",
                         (i > 0) ? ";" : "",
                         (int)b->dia,
                         b->inicio_min / 60, b->inicio_min % 60,
                         b->fin_min / 60, b->fin_min % 60);
        if (w < 0 || (size_t)(pos + w) >= size) {
            return false;
        }
        pos += w;
    }

    return true;
}

Grupo* Grupo_FromCSV(const char* line) {
    char clave[GRUPO_CLAVE_MAX] = {0};
    char nombre_mat[GRUPO_NOMBRE_MAT_MAX] = {0};
    char num[GRUPO_NUM_MAX] = {0};
    char prof[GRUPO_PROF_MAX] = {0};
    char bloques_str[256] = {0};
    int cupo = 0;
    int n_bloques = 0;
    Grupo* grupo = NULL;
    const char* p = NULL;
    int count = 0;

    if (!line || line[0] == '\0') {
        return NULL;
    }

    if (sscanf(line, "%15[^,\r\n],%79[^,\r\n],%15[^,\r\n],%79[^,\r\n],%d,%d,%255[^\r\n]",
               clave, nombre_mat, num, prof, &cupo, &n_bloques, bloques_str) != 7) {
        return NULL;
    }

    if (n_bloques < 0 || n_bloques > GRUPO_MAX_BLOQUES) {
        return NULL;
    }

    grupo = Grupo_New(clave, nombre_mat, num, prof, cupo);
    if (!grupo) {
        return NULL;
    }

    if (n_bloques == 0) {
        return grupo;
    }

    p = bloques_str;
    while (p && *p != '\0' && count < n_bloques) {
        int dia_int = 0;
        int hi = 0;
        int mi = 0;
        int hf = 0;
        int mf = 0;
        const char* sep = strchr(p, ';');

        if (sscanf(p, "%d-%d:%d-%d:%d", &dia_int, &hi, &mi, &hf, &mf) != 5 ||
            !Grupo_AgregarBloque(grupo, (DiaSemana)dia_int, hi, mi, hf, mf)) {
            Grupo_Delete(&grupo);
            return NULL;
        }

        count++;
        p = sep ? (sep + 1) : NULL;
    }

    if (count != n_bloques) {
        Grupo_Delete(&grupo);
        return NULL;
    }

    return grupo;
}