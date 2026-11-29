/**
 * @file CatalogoAcademico.c
 * @brief Implementación privada del TAD CatalogoAcademico.
 */

#include "CatalogoAcademico.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct CatalogoAcademico {
    DLL* materias;   /* Propietaria de Materia* */
    DLL* profesores; /* Propietaria de Profesor* */
    DLL* grupos;     /* Propietaria de Grupo* */
};

static bool contiene_subcadena_ci(const char* texto, const char* subcadena) {
    size_t len_t = 0;
    size_t len_s = 0;
    size_t i = 0;
    size_t j = 0;

    if (!texto || !subcadena) {
        return false;
    }
    if (subcadena[0] == '\0') {
        return true;
    }

    len_t = strlen(texto);
    len_s = strlen(subcadena);
    if (len_s > len_t) {
        return false;
    }

    for (i = 0; i <= len_t - len_s; ++i) {
        bool coincide = true;
        for (j = 0; j < len_s; ++j) {
            unsigned char c1 = (unsigned char)texto[i + j];
            unsigned char c2 = (unsigned char)subcadena[j];
            if (tolower(c1) != tolower(c2)) {
                coincide = false;
                break;
            }
        }
        if (coincide) {
            return true;
        }
    }
    return false;
}

CatalogoAcademico* CatalogoAcademico_New(void) {
    CatalogoAcademico* cat = (CatalogoAcademico*)malloc(sizeof(CatalogoAcademico));
    if (!cat) {
        return NULL;
    }

    cat->materias = DLL_New(Materia_DestroyVoid);
    cat->profesores = DLL_New(Profesor_DestroyVoid);
    cat->grupos = DLL_New(Grupo_DestroyVoid);

    if (!cat->materias || !cat->profesores || !cat->grupos) {
        CatalogoAcademico_Delete(&cat);
        return NULL;
    }

    return cat;
}

void CatalogoAcademico_Delete(CatalogoAcademico** cat) {
    if (!cat || !*cat) {
        return;
    }
    DLL_Delete(&((*cat)->materias));
    DLL_Delete(&((*cat)->profesores));
    DLL_Delete(&((*cat)->grupos));
    free(*cat);
    *cat = NULL;
}

void CatalogoAcademico_Limpiar(CatalogoAcademico* cat) {
    if (!cat) {
        return;
    }
    DLL_Clear(cat->materias);
    DLL_Clear(cat->profesores);
    DLL_Clear(cat->grupos);
}

bool CatalogoAcademico_AgregarMateria(CatalogoAcademico* cat, const char* clave,
                                      const char* nombre, int creditos) {
    Materia* mat = NULL;

    if (!cat || !clave || clave[0] == '\0') {
        return false;
    }
    if (CatalogoAcademico_BuscarMateriaPorClave(cat, clave) != NULL) {
        return false;
    }

    mat = Materia_New(clave, nombre, creditos);
    if (!mat) {
        return false;
    }

    if (!DLL_PushBack(cat->materias, mat)) {
        Materia_Delete(&mat);
        return false;
    }

    DLL_Sort(cat->materias, Materia_CmpByClave);
    return true;
}

const Materia* CatalogoAcademico_BuscarMateriaPorClave(const CatalogoAcademico* cat,
                                                       const char* clave) {
    if (!cat || !clave || clave[0] == '\0') {
        return NULL;
    }
    return (const Materia*)DLL_Find(cat->materias, clave, Materia_MatchClave);
}

DLL* CatalogoAcademico_BuscarMateriasPorNombre(const CatalogoAcademico* cat,
                                               const char* subcadena) {
    DLL* resultados = NULL;
    size_t n = 0;
    size_t i = 0;

    if (!cat || !subcadena) {
        return NULL;
    }

    resultados = DLL_New(NULL);
    if (!resultados) {
        return NULL;
    }

    n = DLL_Size(cat->materias);
    for (i = 0; i < n; ++i) {
        Materia* m = (Materia*)DLL_GetAt(cat->materias, i);
        if (contiene_subcadena_ci(Materia_GetNombre(m), subcadena)) {
            if (!DLL_PushBack(resultados, m)) {
                DLL_Delete(&resultados);
                return NULL;
            }
        }
    }

    return resultados;
}

bool CatalogoAcademico_EliminarMateria(CatalogoAcademico* cat, const char* clave) {
    int idx = -1;
    size_t i = 0;

    if (!cat || !clave || clave[0] == '\0') {
        return false;
    }

    idx = DLL_FindIndex(cat->materias, clave, Materia_MatchClave);
    if (idx < 0) {
        return false;
    }

    /* Eliminar en cascada todos los grupos asociados a esa materia */
    i = 0;
    while (i < DLL_Size(cat->grupos)) {
        const Grupo* g = (const Grupo*)DLL_GetAt(cat->grupos, i);
        if (strcmp(Grupo_GetClaveMateria(g), clave) == 0) {
            DLL_RemoveAt(cat->grupos, i);
        } else {
            i++;
        }
    }

    return DLL_RemoveAt(cat->materias, (size_t)idx);
}

size_t CatalogoAcademico_GetCantidadMaterias(const CatalogoAcademico* cat) {
    return cat ? DLL_Size(cat->materias) : 0;
}

const Materia* CatalogoAcademico_GetMateriaAt(const CatalogoAcademico* cat, size_t index) {
    return cat ? (const Materia*)DLL_GetAt(cat->materias, index) : NULL;
}

bool CatalogoAcademico_AgregarProfesor(CatalogoAcademico* cat, const char* nombre) {
    Profesor* prof = NULL;

    if (!cat || !nombre || nombre[0] == '\0') {
        return false;
    }
    if (CatalogoAcademico_BuscarProfesor(cat, nombre) != NULL) {
        return false;
    }

    prof = Profesor_New(nombre);
    if (!prof) {
        return false;
    }

    if (!DLL_PushBack(cat->profesores, prof)) {
        Profesor_Delete(&prof);
        return false;
    }

    DLL_Sort(cat->profesores, Profesor_CmpByNombre);
    return true;
}

const Profesor* CatalogoAcademico_BuscarProfesor(const CatalogoAcademico* cat,
                                                 const char* nombre) {
    if (!cat || !nombre || nombre[0] == '\0') {
        return NULL;
    }
    return (const Profesor*)DLL_Find(cat->profesores, nombre, Profesor_MatchNombre);
}

size_t CatalogoAcademico_GetCantidadProfesores(const CatalogoAcademico* cat) {
    return cat ? DLL_Size(cat->profesores) : 0;
}

const Profesor* CatalogoAcademico_GetProfesorAt(const CatalogoAcademico* cat, size_t index) {
    return cat ? (const Profesor*)DLL_GetAt(cat->profesores, index) : NULL;
}

Grupo* CatalogoAcademico_AgregarGrupo(CatalogoAcademico* cat, const char* clave_materia,
                                      const char* numero_grupo, const char* profesor_nombre,
                                      int cupo) {
    const Materia* mat = NULL;
    Grupo* grupo = NULL;

    if (!cat || !clave_materia || !numero_grupo || !profesor_nombre) {
        return NULL;
    }

    mat = CatalogoAcademico_BuscarMateriaPorClave(cat, clave_materia);
    if (!mat) {
        return NULL;
    }

    if (CatalogoAcademico_BuscarGrupo(cat, clave_materia, numero_grupo) != NULL) {
        return NULL;
    }

    /* Registra automáticamente al profesor si aún no está en el catálogo */
    if (CatalogoAcademico_BuscarProfesor(cat, profesor_nombre) == NULL) {
        CatalogoAcademico_AgregarProfesor(cat, profesor_nombre);
    }

    grupo = Grupo_New(clave_materia, Materia_GetNombre(mat),
                      numero_grupo, profesor_nombre, cupo);
    if (!grupo) {
        return NULL;
    }

    if (!DLL_PushBack(cat->grupos, grupo)) {
        Grupo_Delete(&grupo);
        return NULL;
    }

    DLL_Sort(cat->grupos, Grupo_CmpByMateriaYNumero);
    return grupo;
}

static size_t contar_dias_habiles_grupo(const Grupo* grupo) {
    size_t nb = Grupo_GetCantidadBloques(grupo);
    size_t i = 0;
    size_t count = 0;

    for (i = 0; i < nb; ++i) {
        DiaSemana dia = DIA_LUNES;
        if (Grupo_GetBloque(grupo, i, &dia, NULL, NULL, NULL, NULL)) {
            if (dia >= DIA_LUNES && dia <= DIA_VIERNES) {
                count++;
            }
        }
    }
    return count;
}

bool CatalogoAcademico_ValidarConsistenciaDiasGrupo(const CatalogoAcademico* cat,
                                                    const Grupo* grupo) {
    size_t n = 0;
    size_t i = 0;
    size_t dias_nuevo = 0;
    const char* clave = NULL;

    if (!cat || !grupo || Grupo_GetCantidadBloques(grupo) == 0) {
        return false;
    }

    clave = Grupo_GetClaveMateria(grupo);
    dias_nuevo = contar_dias_habiles_grupo(grupo);
    n = DLL_Size(cat->grupos);

    for (i = 0; i < n; ++i) {
        const Grupo* existente = (const Grupo*)DLL_GetAt(cat->grupos, i);
        if (existente != grupo &&
            strcmp(Grupo_GetClaveMateria(existente), clave) == 0 &&
            Grupo_GetCantidadBloques(existente) > 0) {
            size_t dias_existente = contar_dias_habiles_grupo(existente);
            return (dias_nuevo == dias_existente);
        }
    }

    return true;
}

Grupo* CatalogoAcademico_BuscarGrupo(CatalogoAcademico* cat, const char* clave_materia,
                                     const char* numero_grupo) {
    size_t n = 0;
    size_t i = 0;

    if (!cat || !clave_materia || !numero_grupo) {
        return NULL;
    }

    n = DLL_Size(cat->grupos);
    for (i = 0; i < n; ++i) {
        Grupo* g = (Grupo*)DLL_GetAt(cat->grupos, i);
        if (strcmp(Grupo_GetClaveMateria(g), clave_materia) == 0 &&
            strcmp(Grupo_GetNumero(g), numero_grupo) == 0) {
            return g;
        }
    }
    return NULL;
}

DLL* CatalogoAcademico_ObtenerGruposDeMateria(const CatalogoAcademico* cat,
                                              const char* clave_materia) {
    DLL* lista = NULL;
    size_t n = 0;
    size_t i = 0;

    if (!cat || !clave_materia) {
        return NULL;
    }

    lista = DLL_New(NULL);
    if (!lista) {
        return NULL;
    }

    n = DLL_Size(cat->grupos);
    for (i = 0; i < n; ++i) {
        Grupo* g = (Grupo*)DLL_GetAt(cat->grupos, i);
        if (strcmp(Grupo_GetClaveMateria(g), clave_materia) == 0) {
            if (!DLL_PushBack(lista, g)) {
                DLL_Delete(&lista);
                return NULL;
            }
        }
    }

    return lista;
}

DLL* CatalogoAcademico_BuscarGruposPorNombreMateria(const CatalogoAcademico* cat,
                                                    const char* subcadena) {
    DLL* lista = NULL;
    size_t n = 0;
    size_t i = 0;

    if (!cat || !subcadena) {
        return NULL;
    }

    lista = DLL_New(NULL);
    if (!lista) {
        return NULL;
    }

    n = DLL_Size(cat->grupos);
    for (i = 0; i < n; ++i) {
        Grupo* g = (Grupo*)DLL_GetAt(cat->grupos, i);
        if (contiene_subcadena_ci(Grupo_GetNombreMateria(g), subcadena)) {
            if (!DLL_PushBack(lista, g)) {
                DLL_Delete(&lista);
                return NULL;
            }
        }
    }

    return lista;
}

bool CatalogoAcademico_EliminarGrupo(CatalogoAcademico* cat, const char* clave_materia,
                                     const char* numero_grupo) {
    size_t n = 0;
    size_t i = 0;

    if (!cat || !clave_materia || !numero_grupo) {
        return false;
    }

    n = DLL_Size(cat->grupos);
    for (i = 0; i < n; ++i) {
        const Grupo* g = (const Grupo*)DLL_GetAt(cat->grupos, i);
        if (strcmp(Grupo_GetClaveMateria(g), clave_materia) == 0 &&
            strcmp(Grupo_GetNumero(g), numero_grupo) == 0) {
            return DLL_RemoveAt(cat->grupos, i);
        }
    }
    return false;
}

size_t CatalogoAcademico_GetCantidadGrupos(const CatalogoAcademico* cat) {
    return cat ? DLL_Size(cat->grupos) : 0;
}

const Grupo* CatalogoAcademico_GetGrupoAt(const CatalogoAcademico* cat, size_t index) {
    return cat ? (const Grupo*)DLL_GetAt(cat->grupos, index) : NULL;
}

bool CatalogoAcademico_GuardarCSV(const CatalogoAcademico* cat, const char* ruta_materias,
                                  const char* ruta_profesores, const char* ruta_grupos) {
    FILE* fm = NULL;
    FILE* fp = NULL;
    FILE* fg = NULL;
    char line[512];
    size_t i = 0;

    if (!cat || !ruta_materias || !ruta_profesores || !ruta_grupos) {
        return false;
    }

    fm = fopen(ruta_materias, "w");
    fp = fopen(ruta_profesores, "w");
    fg = fopen(ruta_grupos, "w");
    if (!fm || !fp || !fg) {
        if (fm) fclose(fm);
        if (fp) fclose(fp);
        if (fg) fclose(fg);
        return false;
    }

    for (i = 0; i < DLL_Size(cat->materias); ++i) {
        const Materia* m = (const Materia*)DLL_GetAt(cat->materias, i);
        if (Materia_ToCSV(m, line, sizeof(line))) {
            fprintf(fm, "%s\n", line);
        }
    }

    for (i = 0; i < DLL_Size(cat->profesores); ++i) {
        const Profesor* p = (const Profesor*)DLL_GetAt(cat->profesores, i);
        if (Profesor_ToCSV(p, line, sizeof(line))) {
            fprintf(fp, "%s\n", line);
        }
    }

    for (i = 0; i < DLL_Size(cat->grupos); ++i) {
        const Grupo* g = (const Grupo*)DLL_GetAt(cat->grupos, i);
        if (Grupo_ToCSV(g, line, sizeof(line))) {
            fprintf(fg, "%s\n", line);
        }
    }

    fclose(fm);
    fclose(fp);
    fclose(fg);
    return true;
}

bool CatalogoAcademico_CargarCSV(CatalogoAcademico* cat, const char* ruta_materias,
                                 const char* ruta_profesores, const char* ruta_grupos) {
    FILE* fm = NULL;
    FILE* fp = NULL;
    FILE* fg = NULL;
    char line[512];

    if (!cat || !ruta_materias || !ruta_profesores || !ruta_grupos) {
        return false;
    }

    fm = fopen(ruta_materias, "r");
    fp = fopen(ruta_profesores, "r");
    fg = fopen(ruta_grupos, "r");
    if (!fm || !fp || !fg) {
        if (fm) fclose(fm);
        if (fp) fclose(fp);
        if (fg) fclose(fg);
        return false;
    }

    CatalogoAcademico_Limpiar(cat);

    while (fgets(line, sizeof(line), fm)) {
        Materia* m = Materia_FromCSV(line);
        if (m) {
            if (CatalogoAcademico_BuscarMateriaPorClave(cat, Materia_GetClave(m)) == NULL) {
                DLL_PushBack(cat->materias, m);
            } else {
                Materia_Delete(&m);
            }
        }
    }

    while (fgets(line, sizeof(line), fp)) {
        Profesor* p = Profesor_FromCSV(line);
        if (p) {
            if (CatalogoAcademico_BuscarProfesor(cat, Profesor_GetNombre(p)) == NULL) {
                DLL_PushBack(cat->profesores, p);
            } else {
                Profesor_Delete(&p);
            }
        }
    }

    while (fgets(line, sizeof(line), fg)) {
        Grupo* g = Grupo_FromCSV(line);
        if (g) {
            if (CatalogoAcademico_BuscarMateriaPorClave(cat, Grupo_GetClaveMateria(g)) != NULL &&
                CatalogoAcademico_BuscarGrupo(cat, Grupo_GetClaveMateria(g),
                                              Grupo_GetNumero(g)) == NULL &&
                CatalogoAcademico_ValidarConsistenciaDiasGrupo(cat, g)) {
                if (CatalogoAcademico_BuscarProfesor(cat, Grupo_GetProfesor(g)) == NULL) {
                    CatalogoAcademico_AgregarProfesor(cat, Grupo_GetProfesor(g));
                }
                DLL_PushBack(cat->grupos, g);
            } else {
                Grupo_Delete(&g);
            }
        }
    }

    DLL_Sort(cat->materias, Materia_CmpByClave);
    DLL_Sort(cat->profesores, Profesor_CmpByNombre);
    DLL_Sort(cat->grupos, Grupo_CmpByMateriaYNumero);

    fclose(fm);
    fclose(fp);
    fclose(fg);
    return true;
}

bool CatalogoAcademico_CargarDatosDemo(CatalogoAcademico* cat) {
    Grupo* g = NULL;

    if (!cat) {
        return false;
    }

    CatalogoAcademico_Limpiar(cat);

    if (!CatalogoAcademico_AgregarMateria(cat, "1321", "Estructura de Datos y Algoritmos I", 10) ||
        !CatalogoAcademico_AgregarMateria(cat, "1322", "Calculo Vectorial", 10) ||
        !CatalogoAcademico_AgregarMateria(cat, "1323", "Ecuaciones Diferenciales", 8) ||
        !CatalogoAcademico_AgregarMateria(cat, "1324", "Programacion Orientada a Objetos", 10) ||
        !CatalogoAcademico_AgregarMateria(cat, "1325", "Algebra Lineal", 8)) {
        return false;
    }

    /* Grupos de Estructura de Datos y Algoritmos I (1321) -> 2 dias (Lun-Vie) */
    g = CatalogoAcademico_AgregarGrupo(cat, "1321", "01", "M.I. Laura Mendoza Ruiz", 15);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 7, 0, 9, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 7, 0, 9, 0);

    g = CatalogoAcademico_AgregarGrupo(cat, "1321", "02", "Ing. Carlos Hernandez Soto", 12);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_MARTES, 9, 0, 11, 0);
    Grupo_AgregarBloque(g, DIA_JUEVES, 9, 0, 11, 0);

    g = CatalogoAcademico_AgregarGrupo(cat, "1321", "03", "Dr. Roberto Salinas Vega", 10);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 11, 0, 13, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 11, 0, 13, 0);

    /* Grupos de Calculo Vectorial (1322) -> 3 dias (Lun-Mie-Vie) en todos sus grupos */
    g = CatalogoAcademico_AgregarGrupo(cat, "1322", "01", "Dr. Alejandro Torres Nava", 20);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 9, 0, 11, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 9, 0, 11, 0);
    Grupo_AgregarBloque(g, DIA_VIERNES, 9, 0, 11, 0);

    g = CatalogoAcademico_AgregarGrupo(cat, "1322", "02", "M.C. Sofia Paredes Cruz", 18);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 13, 0, 15, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 13, 0, 15, 0);
    Grupo_AgregarBloque(g, DIA_VIERNES, 13, 0, 15, 0);

    /* Grupos de Ecuaciones Diferenciales (1323) -> 2 dias (Lun-Vie) */
    g = CatalogoAcademico_AgregarGrupo(cat, "1323", "01", "Ing. Fernando Ortiz Luna", 14);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_MARTES, 11, 0, 13, 0);
    Grupo_AgregarBloque(g, DIA_JUEVES, 11, 0, 13, 0);

    g = CatalogoAcademico_AgregarGrupo(cat, "1323", "02", "Dra. Mariana Campos Leon", 16);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 9, 0, 11, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 9, 0, 11, 0);

    /* Grupos de Programacion Orientada a Objetos (1324) -> 2 dias (Lun-Vie) */
    g = CatalogoAcademico_AgregarGrupo(cat, "1324", "01", "M.I. Jorge Navarro Diaz", 15);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 13, 0, 15, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 13, 0, 15, 0);

    g = CatalogoAcademico_AgregarGrupo(cat, "1324", "02", "Ing. Patricia Gomez Gil", 10);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_MARTES, 13, 0, 15, 0);
    Grupo_AgregarBloque(g, DIA_JUEVES, 13, 0, 15, 0);

    /* Grupos de Algebra Lineal (1325) -> 2 dias (Lun-Vie) */
    g = CatalogoAcademico_AgregarGrupo(cat, "1325", "01", "Dr. Hector Rios Morales", 18);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_MARTES, 7, 0, 9, 0);
    Grupo_AgregarBloque(g, DIA_JUEVES, 7, 0, 9, 0);

    g = CatalogoAcademico_AgregarGrupo(cat, "1325", "02", "M.I. Daniela Cruz Reyes", 16);
    if (!g) return false;
    Grupo_AgregarBloque(g, DIA_LUNES, 15, 0, 17, 0);
    Grupo_AgregarBloque(g, DIA_MIERCOLES, 15, 0, 17, 0);

    return true;
}