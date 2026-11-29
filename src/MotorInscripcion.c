/**
 * @file MotorInscripcion.c
 * @brief Implementación privada del TAD MotorInscripcion y el algoritmo de Backtracking.
 */

#include "MotorInscripcion.h"
#include "Queue.h"
#include "Stack.h"
#include <stdlib.h>
#include <string.h>

#define MAX_FRANJAS_BLOQUEADAS 24

typedef enum {
    ACCION_INSCRIBIR = 1,
    ACCION_RETIRAR = 2
} TipoAccion;

typedef struct {
    TipoAccion tipo;
    Grupo* grupo;
    int creditos;
} AccionHistorial;

typedef struct {
    DiaSemana dia;
    int hora_ini;
    int min_ini;
    int hora_fin;
    int min_fin;
} FranjaBloqueada;

typedef struct {
    const CatalogoAcademico* catalogo;
    const DLL* listas_candidatos;
    size_t num_materias;
    size_t max_resultados;
    HorarioAlumno* actual;
    DLL* resultados;
} ContextoBacktracking;

struct MotorInscripcion {
    CatalogoAcademico* catalogo; /* Referencia no propietaria */
    Queue* cola_turnos;          /* Propietaria de HorarioAlumno* */
    HorarioAlumno* horario_activo;
    Stack* historial_undo;       /* Propietaria de AccionHistorial* */
    FranjaBloqueada franjas[MAX_FRANJAS_BLOQUEADAS];
    size_t num_franjas;
};

static void destruir_accion_void(void* elem) {
    free(elem);
}

static AccionHistorial* crear_accion(TipoAccion tipo, Grupo* grupo, int creditos) {
    AccionHistorial* acc = (AccionHistorial*)malloc(sizeof(AccionHistorial));
    if (!acc) {
        return NULL;
    }
    acc->tipo = tipo;
    acc->grupo = grupo;
    acc->creditos = creditos;
    return acc;
}

static bool grupo_choca_franjas(const MotorInscripcion* motor, const Grupo* grupo) {
    size_t i = 0;
    if (!motor || !grupo) {
        return false;
    }
    for (i = 0; i < motor->num_franjas; ++i) {
        const FranjaBloqueada* f = &motor->franjas[i];
        if (Grupo_ChocaConFranja(grupo, f->dia, f->hora_ini, f->min_ini,
                                 f->hora_fin, f->min_fin)) {
            return true;
        }
    }
    return false;
}

static void liberar_matriz_candidatos(DLL* matriz) {
    size_t n = 0;
    size_t i = 0;
    if (!matriz) {
        return;
    }
    n = DLL_Size(matriz);
    for (i = 0; i < n; ++i) {
        DLL* sublista = (DLL*)DLL_GetAt(matriz, i);
        DLL_Delete(&sublista);
    }
    DLL_Delete(&matriz);
}

/* Núcleo recursivo de Backtracking con poda temprana de traslapes */
static void backtrack_horarios(ContextoBacktracking* ctx, size_t nivel) {
    const DLL* candidatos = NULL;
    size_t total_candidatos = 0;
    size_t i = 0;

    if (ctx->max_resultados > 0 && DLL_Size(ctx->resultados) >= ctx->max_resultados) {
        return;
    }

    /* Caso base: todas las materias solicitadas fueron asignadas sin conflictos */
    if (nivel == ctx->num_materias) {
        HorarioAlumno* clon = HorarioAlumno_Clone(ctx->actual);
        if (clon) {
            if (!DLL_PushBack(ctx->resultados, clon)) {
                HorarioAlumno_Delete(&clon);
            }
        }
        return;
    }

    candidatos = (const DLL*)DLL_GetAt(ctx->listas_candidatos, nivel);
    total_candidatos = DLL_Size(candidatos);

    for (i = 0; i < total_candidatos; ++i) {
        const Grupo* candidato = (const Grupo*)DLL_GetAt(candidatos, i);
        const Materia* mat = CatalogoAcademico_BuscarMateriaPorClave(
            ctx->catalogo, Grupo_GetClaveMateria(candidato));
        int creditos = mat ? Materia_GetCreditos(mat) : 1;

        if (ctx->max_resultados > 0 && DLL_Size(ctx->resultados) >= ctx->max_resultados) {
            break;
        }

        /* Poda: HorarioAlumno_AgregarGrupo rechaza inmediatamente cualquier traslape o duplicado */
        if (HorarioAlumno_AgregarGrupo(ctx->actual, candidato, creditos)) {
            backtrack_horarios(ctx, nivel + 1);
            /* Retroceso (Backtrack): deshacer elección para explorar la siguiente rama */
            HorarioAlumno_QuitarUltimoGrupo(ctx->actual, creditos);
        }
    }
}

MotorInscripcion* MotorInscripcion_New(CatalogoAcademico* catalogo) {
    MotorInscripcion* motor = NULL;

    if (!catalogo) {
        return NULL;
    }

    motor = (MotorInscripcion*)malloc(sizeof(MotorInscripcion));
    if (!motor) {
        return NULL;
    }

    motor->catalogo = catalogo;
    motor->cola_turnos = Queue_New(HorarioAlumno_DestroyVoid);
    motor->historial_undo = Stack_New(destruir_accion_void);
    motor->horario_activo = NULL;
    motor->num_franjas = 0;

    if (!motor->cola_turnos || !motor->historial_undo) {
        MotorInscripcion_Delete(&motor);
        return NULL;
    }

    return motor;
}

void MotorInscripcion_Delete(MotorInscripcion** motor) {
    if (!motor || !*motor) {
        return;
    }
    HorarioAlumno_Delete(&((*motor)->horario_activo));
    Stack_Delete(&((*motor)->historial_undo));
    Queue_Delete(&((*motor)->cola_turnos));
    free(*motor);
    *motor = NULL;
}

bool MotorInscripcion_EncolarAlumno(MotorInscripcion* motor, const char* nombre_alumno) {
    HorarioAlumno* nuevo = NULL;

    if (!motor || !nombre_alumno || nombre_alumno[0] == '\0') {
        return false;
    }

    nuevo = HorarioAlumno_New(nombre_alumno);
    if (!nuevo) {
        return false;
    }

    if (!Queue_Enqueue(motor->cola_turnos, nuevo)) {
        HorarioAlumno_Delete(&nuevo);
        return false;
    }

    return true;
}

HorarioAlumno* MotorInscripcion_AtenderSiguienteAlumno(MotorInscripcion* motor) {
    HorarioAlumno* siguiente = NULL;

    if (!motor || Queue_IsEmpty(motor->cola_turnos)) {
        return NULL;
    }

    siguiente = (HorarioAlumno*)Queue_Dequeue(motor->cola_turnos);
    if (!siguiente) {
        return NULL;
    }

    HorarioAlumno_Delete(&(motor->horario_activo));
    Stack_Clear(motor->historial_undo);
    motor->horario_activo = siguiente;

    return motor->horario_activo;
}

size_t MotorInscripcion_GetCantidadEnCola(const MotorInscripcion* motor) {
    return motor ? Queue_Size(motor->cola_turnos) : 0;
}

const char* MotorInscripcion_PeekSiguienteAlumno(const MotorInscripcion* motor) {
    const HorarioAlumno* frente = NULL;
    if (!motor) {
        return "";
    }
    frente = (const HorarioAlumno*)Queue_Front(motor->cola_turnos);
    return frente ? HorarioAlumno_GetNombre(frente) : "";
}

HorarioAlumno* MotorInscripcion_GetHorarioActivo(const MotorInscripcion* motor) {
    return motor ? motor->horario_activo : NULL;
}

bool MotorInscripcion_AgregarFranjaBloqueada(MotorInscripcion* motor, DiaSemana dia,
                                             int hora_ini, int min_ini,
                                             int hora_fin, int min_fin) {
    int ini = 0;
    int fin = 0;

    if (!motor || dia < DIA_LUNES || dia >= DIA_MAX) {
        return false;
    }
    if (hora_ini < 0 || hora_ini > 23 || min_ini < 0 || min_ini > 59 ||
        hora_fin < 0 || hora_fin > 23 || min_fin < 0 || min_fin > 59) {
        return false;
    }

    ini = hora_ini * 60 + min_ini;
    fin = hora_fin * 60 + min_fin;
    if (ini >= fin || motor->num_franjas >= MAX_FRANJAS_BLOQUEADAS) {
        return false;
    }

    motor->franjas[motor->num_franjas].dia = dia;
    motor->franjas[motor->num_franjas].hora_ini = hora_ini;
    motor->franjas[motor->num_franjas].min_ini = min_ini;
    motor->franjas[motor->num_franjas].hora_fin = hora_fin;
    motor->franjas[motor->num_franjas].min_fin = min_fin;
    motor->num_franjas++;
    return true;
}

void MotorInscripcion_LimpiarFranjasBloqueadas(MotorInscripcion* motor) {
    if (motor) {
        motor->num_franjas = 0;
    }
}

size_t MotorInscripcion_GetCantidadFranjasBloqueadas(const MotorInscripcion* motor) {
    return motor ? motor->num_franjas : 0;
}

bool MotorInscripcion_InscribirGrupo(MotorInscripcion* motor, const char* clave_materia,
                                     const char* numero_grupo) {
    const Materia* mat = NULL;
    Grupo* grupo = NULL;
    AccionHistorial* acc = NULL;
    int creditos = 0;

    if (!motor || !motor->horario_activo || !clave_materia || !numero_grupo) {
        return false;
    }

    mat = CatalogoAcademico_BuscarMateriaPorClave(motor->catalogo, clave_materia);
    grupo = CatalogoAcademico_BuscarGrupo(motor->catalogo, clave_materia, numero_grupo);
    if (!mat || !grupo || Grupo_GetCupo(grupo) <= 0) {
        return false;
    }

    if (grupo_choca_franjas(motor, grupo)) {
        return false;
    }

    creditos = Materia_GetCreditos(mat);
    if (!HorarioAlumno_AgregarGrupo(motor->horario_activo, grupo, creditos)) {
        return false;
    }

    acc = crear_accion(ACCION_INSCRIBIR, grupo, creditos);
    if (!acc || !Stack_Push(motor->historial_undo, acc)) {
        free(acc);
        HorarioAlumno_QuitarGrupo(motor->horario_activo, clave_materia, creditos);
        return false;
    }

    Grupo_SetCupo(grupo, Grupo_GetCupo(grupo) - 1);
    return true;
}

bool MotorInscripcion_RetirarMateria(MotorInscripcion* motor, const char* clave_materia) {
    const Materia* mat = NULL;
    const Grupo* retirado = NULL;
    Grupo* grupo_mutable = NULL;
    AccionHistorial* acc = NULL;
    int creditos = 0;

    if (!motor || !motor->horario_activo || !clave_materia) {
        return false;
    }

    mat = CatalogoAcademico_BuscarMateriaPorClave(motor->catalogo, clave_materia);
    if (!mat) {
        return false;
    }

    creditos = Materia_GetCreditos(mat);
    retirado = HorarioAlumno_QuitarGrupo(motor->horario_activo, clave_materia, creditos);
    if (!retirado) {
        return false;
    }

    grupo_mutable = CatalogoAcademico_BuscarGrupo(motor->catalogo, clave_materia,
                                                  Grupo_GetNumero(retirado));
    if (!grupo_mutable) {
        return false;
    }

    acc = crear_accion(ACCION_RETIRAR, grupo_mutable, creditos);
    if (!acc || !Stack_Push(motor->historial_undo, acc)) {
        free(acc);
        HorarioAlumno_AgregarGrupo(motor->horario_activo, grupo_mutable, creditos);
        return false;
    }

    Grupo_SetCupo(grupo_mutable, Grupo_GetCupo(grupo_mutable) + 1);
    return true;
}

bool MotorInscripcion_Deshacer(MotorInscripcion* motor) {
    AccionHistorial* acc = NULL;
    bool ok = false;

    if (!motor || !motor->horario_activo || Stack_IsEmpty(motor->historial_undo)) {
        return false;
    }

    acc = (AccionHistorial*)Stack_Pop(motor->historial_undo);
    if (!acc) {
        return false;
    }

    if (acc->tipo == ACCION_INSCRIBIR) {
        if (HorarioAlumno_QuitarGrupo(motor->horario_activo,
                                      Grupo_GetClaveMateria(acc->grupo),
                                      acc->creditos) != NULL) {
            Grupo_SetCupo(acc->grupo, Grupo_GetCupo(acc->grupo) + 1);
            ok = true;
        }
    } else if (acc->tipo == ACCION_RETIRAR) {
        if (Grupo_GetCupo(acc->grupo) > 0 &&
            HorarioAlumno_AgregarGrupo(motor->horario_activo, acc->grupo, acc->creditos)) {
            Grupo_SetCupo(acc->grupo, Grupo_GetCupo(acc->grupo) - 1);
            ok = true;
        }
    }

    free(acc);
    return ok;
}

bool MotorInscripcion_PuedeDeshacer(const MotorInscripcion* motor) {
    return motor && motor->horario_activo && !Stack_IsEmpty(motor->historial_undo);
}

bool MotorInscripcion_AplicarPropuesta(MotorInscripcion* motor, const HorarioAlumno* propuesta) {
    size_t n = 0;
    size_t i = 0;

    if (!motor || !motor->horario_activo || !propuesta) {
        return false;
    }

    n = HorarioAlumno_GetCantidadGrupos(propuesta);

    /* Verificar primero que todos los grupos de la propuesta sigan teniendo cupo */
    for (i = 0; i < n; ++i) {
        const Grupo* g_prop = HorarioAlumno_GetGrupoAt(propuesta, i);
        Grupo* g_cat = CatalogoAcademico_BuscarGrupo(motor->catalogo,
                                                     Grupo_GetClaveMateria(g_prop),
                                                     Grupo_GetNumero(g_prop));
        if (!g_cat || Grupo_GetCupo(g_cat) <= 0) {
            return false;
        }
    }

    /* Devolver cupos del horario activo anterior si tenía materias inscritas */
    while (HorarioAlumno_GetCantidadGrupos(motor->horario_activo) > 0) {
        const Grupo* g_old = HorarioAlumno_GetGrupoAt(motor->horario_activo, 0);
        const Materia* m_old = CatalogoAcademico_BuscarMateriaPorClave(
            motor->catalogo, Grupo_GetClaveMateria(g_old));
        Grupo* g_cat = CatalogoAcademico_BuscarGrupo(motor->catalogo,
                                                     Grupo_GetClaveMateria(g_old),
                                                     Grupo_GetNumero(g_old));
        HorarioAlumno_QuitarGrupo(motor->horario_activo, Grupo_GetClaveMateria(g_old),
                                  m_old ? Materia_GetCreditos(m_old) : 0);
        if (g_cat) {
            Grupo_SetCupo(g_cat, Grupo_GetCupo(g_cat) + 1);
        }
    }

    Stack_Clear(motor->historial_undo);

    /* Inscribir cada grupo de la propuesta elegida */
    for (i = 0; i < n; ++i) {
        const Grupo* g_prop = HorarioAlumno_GetGrupoAt(propuesta, i);
        const Materia* mat = CatalogoAcademico_BuscarMateriaPorClave(
            motor->catalogo, Grupo_GetClaveMateria(g_prop));
        Grupo* g_cat = CatalogoAcademico_BuscarGrupo(motor->catalogo,
                                                     Grupo_GetClaveMateria(g_prop),
                                                     Grupo_GetNumero(g_prop));
        int cred = mat ? Materia_GetCreditos(mat) : 1;
        if (HorarioAlumno_AgregarGrupo(motor->horario_activo, g_cat, cred)) {
            Grupo_SetCupo(g_cat, Grupo_GetCupo(g_cat) - 1);
        }
    }

    return true;
}

DLL* MotorInscripcion_GenerarHorariosBacktracking(const MotorInscripcion* motor,
                                                  const char* const* claves_materias,
                                                  size_t num_materias,
                                                  size_t max_resultados) {
    DLL* resultados = NULL;
    DLL* listas_candidatos = NULL;
    HorarioAlumno* trabajo = NULL;
    ContextoBacktracking ctx;
    size_t i = 0;

    if (!motor || !claves_materias || num_materias == 0) {
        return NULL;
    }

    resultados = DLL_New(HorarioAlumno_DestroyVoid);
    if (!resultados) {
        return NULL;
    }

    listas_candidatos = DLL_New(NULL);
    if (!listas_candidatos) {
        DLL_Delete(&resultados);
        return NULL;
    }

    /* Fase 1: Recopilar y pre-filtrar grupos válidos (con cupo y sin choque con franjas bloqueadas) */
    for (i = 0; i < num_materias; ++i) {
        DLL* todos = CatalogoAcademico_ObtenerGruposDeMateria(motor->catalogo, claves_materias[i]);
        DLL* filtrados = DLL_New(NULL);
        size_t n_todos = 0;
        size_t j = 0;

        if (!todos || !filtrados) {
            DLL_Delete(&todos);
            DLL_Delete(&filtrados);
            liberar_matriz_candidatos(listas_candidatos);
            DLL_Delete(&resultados);
            return NULL;
        }

        n_todos = DLL_Size(todos);
        for (j = 0; j < n_todos; ++j) {
            Grupo* g = (Grupo*)DLL_GetAt(todos, j);
            if (Grupo_GetCupo(g) > 0 && !grupo_choca_franjas(motor, g)) {
                DLL_PushBack(filtrados, g);
            }
        }
        DLL_Delete(&todos);

        if (!DLL_PushBack(listas_candidatos, filtrados)) {
            DLL_Delete(&filtrados);
            liberar_matriz_candidatos(listas_candidatos);
            DLL_Delete(&resultados);
            return NULL;
        }

        /* Si alguna materia no tiene ningún grupo viable, no existe solución posible */
        if (DLL_IsEmpty(filtrados)) {
            liberar_matriz_candidatos(listas_candidatos);
            return resultados;
        }
    }

    trabajo = HorarioAlumno_New("Propuesta");
    if (!trabajo) {
        liberar_matriz_candidatos(listas_candidatos);
        DLL_Delete(&resultados);
        return NULL;
    }

    ctx.catalogo = motor->catalogo;
    ctx.listas_candidatos = listas_candidatos;
    ctx.num_materias = num_materias;
    ctx.max_resultados = max_resultados;
    ctx.actual = trabajo;
    ctx.resultados = resultados;

    /* Fase 2: Búsqueda combinatoria con poda por traslape */
    backtrack_horarios(&ctx, 0);

    HorarioAlumno_Delete(&trabajo);
    liberar_matriz_candidatos(listas_candidatos);
    return resultados;
}