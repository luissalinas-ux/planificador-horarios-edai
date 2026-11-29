/**
 * @file main.c
 * @brief Interfaz de consola (CLI) del Planificador Académico de Horarios FI-UNAM.
 */

#include "CatalogoAcademico.h"
#include "DLL.h"
#include "Grupo.h"
#include "HorarioAlumno.h"
#include "Materia.h"
#include "MotorInscripcion.h"
#include "Stack.h"
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RUTA_MATERIAS "data/materias.csv"
#define RUTA_PROFESORES "data/profesores.csv"
#define RUTA_GRUPOS "data/grupos.csv"
#define MAX_MATERIAS_BT 10
#define MAX_COLA_VIEW 32

typedef enum {
    PANTALLA_PRINCIPAL = 1,
    PANTALLA_CATALOGO = 2,
    PANTALLA_ADMIN_CATALOGO = 3,
    PANTALLA_INSCRIPCION = 4,
    PANTALLA_COLA_MATERIAS = 5,
    PANTALLA_OPTIMIZADOR = 6
} PantallaActual;

/* =========================================================================
 * Pila de navegacion (Stack LIFO para boton 0. Atras)
 * ========================================================================= */

static void destruir_pantalla_void(void* elem) {
    free(elem);
}

static bool nav_push(Stack* nav, PantallaActual pantalla) {
    PantallaActual* p = (PantallaActual*)malloc(sizeof(PantallaActual));
    if (!p) {
        return false;
    }
    *p = pantalla;
    if (!Stack_Push(nav, p)) {
        free(p);
        return false;
    }
    return true;
}

static void nav_pop(Stack* nav) {
    PantallaActual* top = (PantallaActual*)Stack_Pop(nav);
    free(top);
}

static PantallaActual nav_peek(const Stack* nav) {
    const PantallaActual* top = (const PantallaActual*)Stack_Peek(nav);
    return top ? *top : PANTALLA_PRINCIPAL;
}

/* =========================================================================
 * Utilidades seguras de entrada por consola (C99)
 * ========================================================================= */

static void limpiar_salto(char* str) {
    size_t len = 0;
    if (!str) return;
    len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

static void leer_linea(const char* prompt, char* buffer, size_t size) {
    if (prompt) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (!fgets(buffer, (int)size, stdin)) {
        buffer[0] = '\0';
        return;
    }
    limpiar_salto(buffer);
}

static bool es_cancelar(const char* texto) {
    return (texto && strcmp(texto, "0") == 0);
}

static int leer_entero(const char* prompt, int min_val, int max_val) {
    char buf[64];
    char* endptr = NULL;
    long val = 0;

    while (true) {
        leer_linea(prompt, buf, sizeof(buf));
        if (buf[0] == '\0') {
            printf("  [!] Entrada vacia. Intenta de nuevo.\n");
            continue;
        }
        errno = 0;
        val = strtol(buf, &endptr, 10);
        if (errno != 0 || endptr == buf || *endptr != '\0' || val < min_val || val > max_val) {
            printf("  [!] Ingresa un numero entero entre %d y %d.\n", min_val, max_val);
            continue;
        }
        return (int)val;
    }
}

static bool leer_hora_minuto(const char* prompt, int* hora, int* min, bool* cancelado) {
    char buf[32];
    int h = 0;
    int m = 0;

    if (cancelado) {
        *cancelado = false;
    }
    leer_linea(prompt, buf, sizeof(buf));
    if (es_cancelar(buf)) {
        if (cancelado) {
            *cancelado = true;
        }
        return false;
    }
    if (sscanf(buf, "%d:%d", &h, &m) != 2) {
        return false;
    }
    if (h < 0 || h > 23 || m < 0 || m > 59) {
        return false;
    }
    *hora = h;
    *min = m;
    return true;
}

static void pausar(void) {
    char tmp[16];
    leer_linea("\nPresiona ENTER para continuar...", tmp, sizeof(tmp));
}

/* =========================================================================
 * Funciones de visualizacion
 * ========================================================================= */

static void imprimir_bloques_grupo(const Grupo* g) {
    size_t nb = Grupo_GetCantidadBloques(g);
    size_t i = 0;

    if (nb == 0) {
        printf("Sin horario asignado");
        return;
    }

    for (i = 0; i < nb; ++i) {
        DiaSemana dia = DIA_LUNES;
        int hi = 0, mi = 0, hf = 0, mf = 0;
        if (Grupo_GetBloque(g, i, &dia, &hi, &mi, &hf, &mf)) {
            printf("%s%s %02d:%02d-%02d:%02d",
                   (i > 0) ? " | " : "",
                   Grupo_DiaToString(dia), hi, mi, hf, mf);
        }
    }
}

static void mostrar_tabla_asignaturas(const CatalogoAcademico* cat) {
    size_t n = CatalogoAcademico_GetCantidadMaterias(cat);
    size_t i = 0;

    printf("\n--- ASIGNATURAS DISPONIBLES (%zu) ---\n", n);
    if (n == 0) {
        printf("No hay asignaturas registradas.\n");
        return;
    }

    printf("  # | %-8s | %-42s | %s | %s\n", "CLAVE", "ASIGNATURA", "CREDITOS", "GRUPOS");
    printf("----+----------+--------------------------------------------+----------+--------\n");
    for (i = 0; i < n; ++i) {
        const Materia* m = CatalogoAcademico_GetMateriaAt(cat, i);
        DLL* grupos = CatalogoAcademico_ObtenerGruposDeMateria(cat, Materia_GetClave(m));
        size_t num_g = grupos ? DLL_Size(grupos) : 0;
        DLL_Delete(&grupos);

        printf(" %2zu | %-8s | %-42s | %-8d | %zu\n",
               i + 1, Materia_GetClave(m), Materia_GetNombre(m),
               Materia_GetCreditos(m), num_g);
    }
}

static void imprimir_separador_tabla(int first_hour, int last_hour) {
    int h = 0;
    printf("+-----");
    for (h = first_hour; h <= last_hour; h += 2) {
        printf("+----------");
    }
    printf("+\n");
}

static void mostrar_horario(const HorarioAlumno* horario, const char* etiqueta) {
    size_t n = 0;
    size_t i = 0;
    int min_ini = 24 * 60;
    int max_fin = 0;
    bool tiene_bloques = false;

    if (!horario) {
        return;
    }

    n = HorarioAlumno_GetCantidadGrupos(horario);
    printf("\n====================================================================\n");
    printf("%s: %s | Materias: %zu | Creditos totales: %d\n",
           etiqueta, HorarioAlumno_GetNombre(horario), n,
           HorarioAlumno_GetCreditosTotales(horario));
    printf("====================================================================\n");

    if (n == 0) {
        printf("  (Horario vacio - aun no hay grupos inscritos)\n");
        return;
    }

    /* Determinar la primera y ultima clase de la semana */
    for (i = 0; i < n; ++i) {
        const Grupo* g = HorarioAlumno_GetGrupoAt(horario, i);
        size_t nb = Grupo_GetCantidadBloques(g);
        size_t b = 0;
        for (b = 0; b < nb; ++b) {
            DiaSemana dia = DIA_LUNES;
            int hi = 0, mi = 0, hf = 0, mf = 0;
            if (Grupo_GetBloque(g, b, &dia, &hi, &mi, &hf, &mf)) {
                int ini = hi * 60 + mi;
                int fin = hf * 60 + mf;
                if (ini < min_ini) min_ini = ini;
                if (fin > max_fin) max_fin = fin;
                tiene_bloques = true;
            }
        }
    }

    if (tiene_bloques && min_ini < max_fin) {
        int first_hour = min_ini / 60;
        int end_hour = (max_fin - 1) / 60;
        int last_hour = 0;
        int d = 0;
        int h = 0;

        if ((first_hour % 2) == 0) first_hour--;
        if (first_hour < 7) first_hour = 7;

        last_hour = ((end_hour % 2) == 0) ? (end_hour - 1) : end_hour;
        if (last_hour < first_hour) last_hour = first_hour;
        if (last_hour > 19) last_hour = 19;

        imprimir_separador_tabla(first_hour, last_hour);
        printf("| Dia ");
        for (h = first_hour; h <= last_hour; h += 2) {
            printf("| %02dh-%02dh  ", h, h + 2);
        }
        printf("|\n");
        imprimir_separador_tabla(first_hour, last_hour);

        for (d = 0; d < (int)DIA_MAX; ++d) {
            printf("| %-3s ", Grupo_DiaToString((DiaSemana)d));
            for (h = first_hour; h <= last_hour; h += 2) {
                int slot_ini = h * 60;
                int slot_fin = (h + 2) * 60;
                char celda[16];
                bool ocupado = false;

                for (i = 0; i < n && !ocupado; ++i) {
                    const Grupo* g = HorarioAlumno_GetGrupoAt(horario, i);
                    size_t nb = Grupo_GetCantidadBloques(g);
                    size_t b = 0;
                    for (b = 0; b < nb; ++b) {
                        DiaSemana dia = DIA_LUNES;
                        int hi = 0, mi = 0, hf = 0, mf = 0;
                        if (Grupo_GetBloque(g, b, &dia, &hi, &mi, &hf, &mf) &&
                            (int)dia == d) {
                            int b_ini = hi * 60 + mi;
                            int b_fin = hf * 60 + mf;
                            if (b_ini < slot_fin && slot_ini < b_fin) {
                                snprintf(celda, sizeof(celda), "%.5s-%.3s",
                                         Grupo_GetClaveMateria(g),
                                         Grupo_GetNumero(g));
                                ocupado = true;
                                break;
                            }
                        }
                    }
                }

                if (ocupado) {
                    printf("| %-8s ", celda);
                } else {
                    printf("|    --    ");
                }
            }
            printf("|\n");
        }

        imprimir_separador_tabla(first_hour, last_hour);
    }

    printf("\nDetalle de asignaturas:\n");
    for (i = 0; i < n; ++i) {
        const Grupo* g = HorarioAlumno_GetGrupoAt(horario, i);
        printf("  %zu) [%s-%s] %s | Prof: %s\n",
               i + 1, Grupo_GetClaveMateria(g), Grupo_GetNumero(g),
               Grupo_GetNombreMateria(g), Grupo_GetProfesor(g));
        printf("     Horario: ");
        imprimir_bloques_grupo(g);
        printf("\n");
    }
}

static void mostrar_cola_materias(MotorInscripcion* motor, const CatalogoAcademico* cat) {
    const char* claves[MAX_COLA_VIEW];
    size_t n = MotorInscripcion_ObtenerColaMaterias(motor, claves, MAX_COLA_VIEW);
    size_t i = 0;

    printf("\n--- MI COLA DE MATERIAS POR PLANIFICAR (FIFO: %zu) ---\n", n);
    if (n == 0) {
        printf("  (Cola vacia - agrega asignaturas desde el Catalogo o aqui mismo)\n");
        return;
    }

    for (i = 0; i < n; ++i) {
        const Materia* m = CatalogoAcademico_BuscarMateriaPorClave(cat, claves[i]);
        printf("  %zu. [%s] %s (%d creditos)%s\n",
               i + 1,
               claves[i],
               m ? Materia_GetNombre(m) : "Desconocida",
               m ? Materia_GetCreditos(m) : 0,
               (i == 0) ? "  <-- Siguiente en turno" : "");
    }
}
/* =========================================================================
 * Vista jerarquica de una asignatura: Grupos + Profesor + Acciones directas
 * ========================================================================= */

static void inspeccionar_asignatura(CatalogoAcademico* cat, MotorInscripcion* motor,
                                    const Materia* mat) {
    const char* clave = NULL;
    int opcion = -1;

    if (!cat || !motor || !mat) {
        return;
    }

    clave = Materia_GetClave(mat);

    while (opcion != 0) {
        DLL* grupos = CatalogoAcademico_ObtenerGruposDeMateria(cat, clave);
        size_t ng = grupos ? DLL_Size(grupos) : 0;
        size_t i = 0;

        printf("\n====================================================================\n");
        printf(" ASIGNATURA: [%s] %s (%d creditos)\n",
               clave, Materia_GetNombre(mat), Materia_GetCreditos(mat));
        printf("====================================================================\n");

        if (ng == 0) {
            printf("  Esta asignatura aun no tiene grupos ofertados.\n");
        } else {
            for (i = 0; i < ng; ++i) {
                const Grupo* g = (const Grupo*)DLL_GetAt(grupos, i);
                printf("  %zu) Grupo %s | Profesor: %s | Cupo: %d\n",
                       i + 1, Grupo_GetNumero(g), Grupo_GetProfesor(g), Grupo_GetCupo(g));
                printf("     Horario: ");
                imprimir_bloques_grupo(g);
                printf("\n");
            }
        }

        printf("--------------------------------------------------------------------\n");
        printf("  1. Inscribir uno de estos grupos en mi horario\n");
        printf("  2. Agregar esta asignatura a mi cola por planificar (Queue)\n");
        printf("  0. Atras (volver a asignaturas)\n");
        opcion = leer_entero("Elige opcion: ", 0, 2);

        if (opcion == 1) {
            if (ng == 0) {
                printf("  [!] No hay grupos disponibles para inscribir.\n");
                pausar();
            } else {
                int sel = leer_entero("Numero de lista del grupo a inscribir (0 para cancelar): ",
                                       0, (int)ng);
                if (sel > 0) {
                    const Grupo* elegido = (const Grupo*)DLL_GetAt(grupos, (size_t)(sel - 1));
                    if (MotorInscripcion_InscribirGrupo(motor, clave, Grupo_GetNumero(elegido))) {
                        printf("  [OK] Inscrito en [%s - Gpo %s] con %s.\n",
                               clave, Grupo_GetNumero(elegido), Grupo_GetProfesor(elegido));
                        mostrar_horario(MotorInscripcion_GetHorarioActivo(motor), "MI HORARIO");
                    } else {
                        printf("  [ERROR] No se pudo inscribir (sin cupo, materia repetida, traslape\n"
                               "          o choque con una franja horaria bloqueada).\n");
                    }
                    pausar();
                }
            }
        } else if (opcion == 2) {
            if (MotorInscripcion_EncolarMateria(motor, clave)) {
                printf("  [OK] [%s] %s agregada a tu cola de planificacion (Posicion #%zu).\n",
                       clave, Materia_GetNombre(mat),
                       MotorInscripcion_GetCantidadMateriasEnCola(motor));
            } else {
                printf("  [!] No se pudo encolar (ya esta inscrita en tu horario o ya esta en la cola).\n");
            }
            pausar();
        }

        DLL_Delete(&grupos);
    }
}

/* =========================================================================
 * Acciones de Catalogo Academico
 * ========================================================================= */

static void flujo_explorar_asignaturas(CatalogoAcademico* cat, MotorInscripcion* motor) {
    size_t n = CatalogoAcademico_GetCantidadMaterias(cat);
    int sel = -1;

    while (sel != 0) {
        n = CatalogoAcademico_GetCantidadMaterias(cat);
        mostrar_tabla_asignaturas(cat);
        if (n == 0) {
            pausar();
            return;
        }
        printf("\nSelecciona el # de una asignatura para ver sus grupos y profesor (0 = Atras): ");
        sel = leer_entero("", 0, (int)n);
        if (sel > 0) {
            const Materia* m = CatalogoAcademico_GetMateriaAt(cat, (size_t)(sel - 1));
            inspeccionar_asignatura(cat, motor, m);
        }
    }
}

static void flujo_buscar_asignatura(CatalogoAcademico* cat, MotorInscripcion* motor) {
    char texto[80];
    DLL* resultados = NULL;
    size_t n = 0;
    size_t i = 0;
    int sel = 0;

    leer_linea("\nEscribe nombre parcial o clave de la asignatura (0 para cancelar): ",
               texto, sizeof(texto));
    if (es_cancelar(texto) || texto[0] == '\0') {
        printf("  [!] Busqueda cancelada.\n");
        return;
    }

    resultados = CatalogoAcademico_BuscarMateriasPorNombre(cat, texto);
    if (!resultados) {
        return;
    }

    /* Si no hubo coincidencia por nombre, probar por clave exacta */
    if (DLL_IsEmpty(resultados)) {
        const Materia* exacta = CatalogoAcademico_BuscarMateriaPorClave(cat, texto);
        if (exacta) {
            DLL_PushBack(resultados, (void*)exacta);
        }
    }

    n = DLL_Size(resultados);
    if (n == 0) {
        printf("  [!] No se encontraron asignaturas que coincidan con '%s'.\n", texto);
        DLL_Delete(&resultados);
        pausar();
        return;
    }

    printf("\n--- RESULTADOS DE BUSQUEDA (%zu) ---\n", n);
    for (i = 0; i < n; ++i) {
        const Materia* m = (const Materia*)DLL_GetAt(resultados, i);
        printf("  %zu) [%s] %s (%d creditos)\n",
               i + 1, Materia_GetClave(m), Materia_GetNombre(m), Materia_GetCreditos(m));
    }

    sel = leer_entero("Selecciona # para ver grupos y profesor (0 = Atras): ", 0, (int)n);
    if (sel > 0) {
        const Materia* elegida = (const Materia*)DLL_GetAt(resultados, (size_t)(sel - 1));
        inspeccionar_asignatura(cat, motor, elegida);
    }

    DLL_Delete(&resultados);
}

static void accion_alta_materia(CatalogoAcademico* cat) {
    char clave[16];
    char nombre[80];
    char cred_buf[16];
    int creditos = 0;

    printf("\n--- ALTA DE NUEVA ASIGNATURA (0 en cualquier campo para cancelar) ---\n");
    leer_linea("Clave oficial (ej. 1410): ", clave, sizeof(clave));
    if (es_cancelar(clave) || clave[0] == '\0') {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    leer_linea("Nombre completo (sin acentos): ", nombre, sizeof(nombre));
    if (es_cancelar(nombre) || nombre[0] == '\0') {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    leer_linea("Creditos (1 a 20, 0 para cancelar): ", cred_buf, sizeof(cred_buf));
    if (es_cancelar(cred_buf)) {
        printf("  [!] Operacion cancelada.\n");
        return;
    }
    creditos = (int)strtol(cred_buf, NULL, 10);
    if (creditos < 1 || creditos > 20) {
        printf("  [ERROR] Creditos invalidos.\n");
        return;
    }

    if (CatalogoAcademico_AgregarMateria(cat, clave, nombre, creditos)) {
        printf("  [OK] Asignatura [%s] %s registrada.\n", clave, nombre);
    } else {
        printf("  [ERROR] No se pudo registrar (clave duplicada o datos invalidos).\n");
    }
}

static void accion_alta_grupo(CatalogoAcademico* cat) {
    char clave[16];
    char num_grupo[16];
    char profesor[80];
    int cupo = 0;
    int num_bloques = 0;
    int i = 0;
    Grupo* g = NULL;
    DLL* existentes = NULL;

    printf("\n--- ALTA DE NUEVO GRUPO Y PROFESOR (0 para cancelar) ---\n");
    leer_linea("Clave de la materia existente: ", clave, sizeof(clave));
    if (es_cancelar(clave)) {
        printf("  [!] Operacion cancelada.\n");
        return;
    }
    if (!CatalogoAcademico_BuscarMateriaPorClave(cat, clave)) {
        printf("  [ERROR] La clave '%s' no existe en el catalogo. Da de alta la materia primero.\n",
               clave);
        return;
    }

    existentes = CatalogoAcademico_ObtenerGruposDeMateria(cat, clave);
    if (existentes && !DLL_IsEmpty(existentes)) {
        const Grupo* ref = (const Grupo*)DLL_GetAt(existentes, 0);
        size_t nb_ref = Grupo_GetCantidadBloques(ref);
        size_t dias_habiles = 0;
        size_t b = 0;
        for (b = 0; b < nb_ref; ++b) {
            DiaSemana d = DIA_LUNES;
            if (Grupo_GetBloque(ref, b, &d, NULL, NULL, NULL, NULL) &&
                d >= DIA_LUNES && d <= DIA_VIERNES) {
                dias_habiles++;
            }
        }
        printf("  [INFO] Esta materia ya tiene grupos de %zu dias (Lun-Vie). "
               "El nuevo grupo debe mantener esos mismos dias (Sabado opcional).\n",
               dias_habiles);
    }
    DLL_Delete(&existentes);

    leer_linea("Numero de grupo (ej. 04): ", num_grupo, sizeof(num_grupo));
    if (es_cancelar(num_grupo) || num_grupo[0] == '\0') {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    leer_linea("Nombre del profesor titular: ", profesor, sizeof(profesor));
    if (es_cancelar(profesor) || profesor[0] == '\0') {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    cupo = leer_entero("Cupo disponible (1 a 100, 0 para cancelar): ", 0, 100);
    if (cupo == 0) {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    num_bloques = leer_entero("Cuantos dias/bloques semanales tiene este grupo (1 a 6, 0 para cancelar)?: ",
                              0, 6);
    if (num_bloques == 0) {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    g = CatalogoAcademico_AgregarGrupo(cat, clave, num_grupo, profesor, cupo);
    if (!g) {
        printf("  [ERROR] No se pudo crear el grupo (posible grupo duplicado).\n");
        return;
    }

    for (i = 0; i < num_bloques; ++i) {
        int dia_int = 0;
        int bloque_op = 0;
        int hi = 0;

        printf("\n  Bloque #%d -> Dia (0=Lun, 1=Mar, 2=Mie, 3=Jue, 4=Vie, 5=Sab): ", i + 1);
        dia_int = leer_entero("", 0, 5);

        printf("  Horario FI-UNAM (bloques de 2h):\n");
        printf("    1) 07:00-09:00   2) 09:00-11:00   3) 11:00-13:00   4) 13:00-15:00\n");
        printf("    5) 15:00-17:00   6) 17:00-19:00   7) 19:00-21:00   0) Cancelar\n");
        bloque_op = leer_entero("  Selecciona bloque: ", 0, 7);
        if (bloque_op == 0) {
            CatalogoAcademico_EliminarGrupo(cat, clave, num_grupo);
            printf("  [!] Operacion cancelada. Grupo descartado.\n");
            return;
        }

        hi = 5 + (bloque_op * 2);
        if (!Grupo_AgregarBloque(g, (DiaSemana)dia_int, hi, 0, hi + 2, 0)) {
            printf("  [!] Ese dia ya tiene una clase asignada en este grupo. Elige otro dia.\n");
            i--;
        }
    }

    if (!CatalogoAcademico_ValidarConsistenciaDiasGrupo(cat, g)) {
        CatalogoAcademico_EliminarGrupo(cat, clave, num_grupo);
        printf("  [ERROR] Inconsistencia de dias: todos los grupos de [%s] deben tener la misma\n"
               "          cantidad de dias entre Lunes y Viernes (Sabado exento). Grupo descartado.\n",
               clave);
        return;
    }

    printf("  [OK] Grupo %s de [%s] con %s registrado correctamente.\n",
           num_grupo, clave, profesor);
}

static void accion_eliminar_catalogo(CatalogoAcademico* cat) {
    int op = 0;
    char clave[16];
    char num_grupo[16];

    printf("\n--- BAJAS DEL CATALOGO ---\n");
    printf("  1. Eliminar asignatura completa (y sus grupos)\n");
    printf("  2. Eliminar un grupo especifico\n");
    printf("  0. Cancelar\n");
    op = leer_entero("Elige opcion: ", 0, 2);

    if (op == 0) {
        return;
    }

    leer_linea("Clave de la asignatura (0 para cancelar): ", clave, sizeof(clave));
    if (es_cancelar(clave)) {
        return;
    }

    if (op == 1) {
        if (CatalogoAcademico_EliminarMateria(cat, clave)) {
            printf("  [OK] Asignatura [%s] eliminada del catalogo.\n", clave);
        } else {
            printf("  [ERROR] No se encontro la asignatura [%s].\n", clave);
        }
    } else {
        leer_linea("Numero de grupo a eliminar (0 para cancelar): ", num_grupo, sizeof(num_grupo));
        if (es_cancelar(num_grupo)) {
            return;
        }
        if (CatalogoAcademico_EliminarGrupo(cat, clave, num_grupo)) {
            printf("  [OK] Grupo %s de [%s] eliminado.\n", num_grupo, clave);
        } else {
            printf("  [ERROR] No se encontro ese grupo.\n");
        }
    }
}

static void accion_persistencia_csv(CatalogoAcademico* cat) {
    int op = 0;
    printf("\n--- ARCHIVOS CSV DEL CATALOGO ---\n");
    printf("  1. Guardar catalogo actual en carpeta data/\n");
    printf("  2. Cargar catalogo desde carpeta data/\n");
    printf("  3. Restaurar catalogo precargado FI-UNAM (Demo)\n");
    printf("  0. Atras\n");
    op = leer_entero("Elige opcion: ", 0, 3);

    if (op == 1) {
        if (CatalogoAcademico_GuardarCSV(cat, RUTA_MATERIAS, RUTA_PROFESORES, RUTA_GRUPOS)) {
            printf("  [OK] Archivos guardados en %s, %s y %s.\n",
                   RUTA_MATERIAS, RUTA_PROFESORES, RUTA_GRUPOS);
        } else {
            printf("  [ERROR] No se pudieron escribir los archivos CSV. Verifica que exista 'data/'.\n");
        }
    } else if (op == 2) {
        if (CatalogoAcademico_CargarCSV(cat, RUTA_MATERIAS, RUTA_PROFESORES, RUTA_GRUPOS)) {
            printf("  [OK] Catalogo cargado desde archivos CSV.\n");
        } else {
            printf("  [ERROR] No se encontraron los archivos CSV en 'data/'.\n");
        }
    } else if (op == 3) {
        if (CatalogoAcademico_CargarDatosDemo(cat)) {
            printf("  [OK] Catalogo precargado FI-UNAM restaurado.\n");
        }
    }
}

/* =========================================================================
 * Acciones de Inscripcion, Cola de Materias y Undo / Redo
 * ========================================================================= */

static void accion_planificar_siguiente_de_cola(CatalogoAcademico* cat, MotorInscripcion* motor) {
    char clave[16];
    const Materia* mat = NULL;

    if (!MotorInscripcion_DesencolarMateria(motor, clave, sizeof(clave))) {
        printf("\n  [!] Tu cola de materias por planificar esta vacia.\n");
        pausar();
        return;
    }

    mat = CatalogoAcademico_BuscarMateriaPorClave(cat, clave);
    if (!mat) {
        printf("\n  [!] La asignatura [%s] ya no existe en el catalogo.\n", clave);
        pausar();
        return;
    }

    printf("\n  [FIFO] Desencolando siguiente materia pendiente: [%s] %s\n",
           clave, Materia_GetNombre(mat));
    inspeccionar_asignatura(cat, motor, mat);
}

static void accion_inscribir_directo(CatalogoAcademico* cat, MotorInscripcion* motor) {
    char clave[16];
    const Materia* mat = NULL;

    leer_linea("\nClave de la asignatura a inscribir (0 para cancelar): ", clave, sizeof(clave));
    if (es_cancelar(clave) || clave[0] == '\0') {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    mat = CatalogoAcademico_BuscarMateriaPorClave(cat, clave);
    if (!mat) {
        printf("  [ERROR] No existe ninguna asignatura con clave '%s'.\n", clave);
        pausar();
        return;
    }

    inspeccionar_asignatura(cat, motor, mat);
}

static void accion_retirar_materia(MotorInscripcion* motor) {
    HorarioAlumno* h = MotorInscripcion_GetHorarioActivo(motor);
    size_t n = HorarioAlumno_GetCantidadGrupos(h);
    int sel = 0;

    if (n == 0) {
        printf("\n  [!] No tienes materias inscritas para dar de baja.\n");
        pausar();
        return;
    }

    mostrar_horario(h, "SELECCIONA MATERIA A DAR DE BAJA");
    sel = leer_entero("\nNumero de materia a dar de baja (0 para cancelar): ", 0, (int)n);
    if (sel == 0) {
        printf("  [!] Operacion cancelada.\n");
        return;
    }

    {
        const Grupo* g = HorarioAlumno_GetGrupoAt(h, (size_t)(sel - 1));
        const char* clave = Grupo_GetClaveMateria(g);
        if (MotorInscripcion_RetirarMateria(motor, clave)) {
            printf("  [OK] Baja aplicada: [%s] %s (Gpo %s). Cupo restaurado.\n",
                   clave, Grupo_GetNombreMateria(g), Grupo_GetNumero(g));
            mostrar_horario(h, "MI HORARIO ACTUALIZADO");
        } else {
            printf("  [ERROR] No se pudo dar de baja la materia.\n");
        }
    }
    pausar();
}

static void accion_deshacer(MotorInscripcion* motor) {
    char detalle[160];
    if (MotorInscripcion_Deshacer(motor, detalle, sizeof(detalle))) {
        printf("\n  [UNDO OK] Se revirtio: %s\n", detalle);
        mostrar_horario(MotorInscripcion_GetHorarioActivo(motor), "MI HORARIO ACTUALIZADO");
    } else {
        printf("\n  [!] No hay acciones recientes para deshacer.\n");
    }
    pausar();
}

static void accion_rehacer(MotorInscripcion* motor) {
    char detalle[160];
    if (MotorInscripcion_Rehacer(motor, detalle, sizeof(detalle))) {
        printf("\n  [REDO OK] Se reaplico: %s\n", detalle);
        mostrar_horario(MotorInscripcion_GetHorarioActivo(motor), "MI HORARIO ACTUALIZADO");
    } else {
        printf("\n  [!] No hay acciones deshechas para rehacer.\n");
    }
    pausar();
}

/* =========================================================================
 * Acciones de Optimizador (Franjas Bloqueadas y Backtracking)
 * ========================================================================= */

static void accion_gestionar_franjas(MotorInscripcion* motor) {
    int op = -1;

    while (op != 0) {
        size_t nf = MotorInscripcion_GetCantidadFranjasBloqueadas(motor);
        size_t i = 0;

        printf("\n--- FRANJAS HORARIAS NO DISPONIBLES (%zu) ---\n", nf);
        for (i = 0; i < nf; ++i) {
            DiaSemana dia = DIA_LUNES;
            int hi = 0, mi = 0, hf = 0, mf = 0;
            if (MotorInscripcion_GetFranjaBloqueada(motor, i, &dia, &hi, &mi, &hf, &mf)) {
                printf("  %zu) %s %02d:%02d - %02d:%02d\n",
                       i + 1, Grupo_DiaToString(dia), hi, mi, hf, mf);
            }
        }
        printf("--------------------------------------------------------------------\n");
        printf("  1. Agregar franja bloqueada (ej. comida o trabajo)\n");
        printf("  2. Limpiar todas las franjas bloqueadas\n");
        printf("  0. Atras\n");
        op = leer_entero("Elige opcion: ", 0, 2);

        if (op == 1) {
            int dia_int = leer_entero("Dia (0=Lun, 1=Mar, 2=Mie, 3=Jue, 4=Vie, 5=Sab): ", 0, 5);
            int hi = 0, mi = 0, hf = 0, mf = 0;
            bool cancelado = false;

            while (!leer_hora_minuto("Hora inicio bloqueo (HH:MM, 0 para cancelar): ",
                                     &hi, &mi, &cancelado)) {
                if (cancelado) {
                    printf("  [!] Operacion cancelada.\n");
                    break;
                }
                printf("  [!] Formato invalido.\n");
            }
            if (cancelado) continue;

            while (!leer_hora_minuto("Hora fin bloqueo    (HH:MM, 0 para cancelar): ",
                                     &hf, &mf, &cancelado)) {
                if (cancelado) {
                    printf("  [!] Operacion cancelada.\n");
                    break;
                }
                printf("  [!] Formato invalido.\n");
            }
            if (cancelado) continue;

            if (MotorInscripcion_AgregarFranjaBloqueada(motor, (DiaSemana)dia_int, hi, mi, hf, mf)) {
                printf("  [OK] Franja bloqueada registrada.\n");
            } else {
                printf("  [ERROR] Horario invalido.\n");
            }
        } else if (op == 2) {
            MotorInscripcion_LimpiarFranjasBloqueadas(motor);
            printf("  [OK] Todas las franjas bloqueadas fueron eliminadas.\n");
        }
    }
}

static void accion_backtracking(MotorInscripcion* motor, const CatalogoAcademico* cat) {
    char claves_buf[MAX_MATERIAS_BT][16];
    const char* claves_ptr[MAX_MATERIAS_BT];
    size_t num_materias = 0;
    size_t n_cola = MotorInscripcion_GetCantidadMateriasEnCola(motor);
    DLL* opciones = NULL;
    size_t total_opciones = 0;
    size_t i = 0;

    printf("\n--- GENERADOR AUTOMATICO DE HORARIOS (BACKTRACKING) ---\n");
    printf("Franjas bloqueadas activas: %zu | Materias en tu cola FIFO: %zu\n",
           MotorInscripcion_GetCantidadFranjasBloqueadas(motor), n_cola);

    if (n_cola > 0) {
        int fuente = 0;
        printf("  1. Usar las %zu materias de mi cola de planificacion (Queue FIFO)\n", n_cola);
        printf("  2. Ingresar claves manualmente\n");
        printf("  0. Cancelar\n");
        fuente = leer_entero("Elige opcion: ", 0, 2);
        if (fuente == 0) {
            return;
        }
        if (fuente == 1) {
            num_materias = MotorInscripcion_ObtenerColaMaterias(motor, claves_ptr, MAX_MATERIAS_BT);
        }
    }

    if (num_materias == 0) {
        int n_mat = leer_entero("Cuantas materias deseas combinar (1 a 10, 0 para cancelar)?: ",
                                0, MAX_MATERIAS_BT);
        int idx = 0;
        if (n_mat == 0) {
            return;
        }
        for (idx = 0; idx < n_mat; ++idx) {
            char prompt[64];
            snprintf(prompt, sizeof(prompt), "  Clave de la materia #%d (0 para cancelar): ", idx + 1);
            leer_linea(prompt, claves_buf[idx], sizeof(claves_buf[idx]));
            if (es_cancelar(claves_buf[idx])) {
                printf("  [!] Operacion cancelada.\n");
                return;
            }
            if (!CatalogoAcademico_BuscarMateriaPorClave(cat, claves_buf[idx])) {
                printf("  [!] La clave '%s' no existe en el catalogo. Intenta otra.\n",
                       claves_buf[idx]);
                idx--;
                continue;
            }
            claves_ptr[idx] = claves_buf[idx];
        }
        num_materias = (size_t)n_mat;
    }

    opciones = MotorInscripcion_GenerarHorariosBacktracking(motor, claves_ptr, num_materias, 25);
    if (!opciones) {
        printf("  [ERROR] Ocurrio un problema al generar combinaciones.\n");
        pausar();
        return;
    }

    total_opciones = DLL_Size(opciones);
    printf("\nSe encontraron %zu combinaciones validas sin traslapes:\n", total_opciones);

    if (total_opciones == 0) {
        printf("  No existe ninguna combinacion posible sin empalmes o fuera de tus franjas bloqueadas.\n");
        DLL_Delete(&opciones);
        pausar();
        return;
    }

    for (i = 0; i < total_opciones; ++i) {
        char titulo[48];
        const HorarioAlumno* prop = (const HorarioAlumno*)DLL_GetAt(opciones, i);
        snprintf(titulo, sizeof(titulo), "OPCION #%zu", i + 1);
        mostrar_horario(prop, titulo);
    }

    {
        int elegir = leer_entero("\nDeseas adoptar alguna opcion como tu horario? (0 = No, 1..N = Opcion): ",
                                 0, (int)total_opciones);
        if (elegir > 0) {
            const HorarioAlumno* seleccionada =
                (const HorarioAlumno*)DLL_GetAt(opciones, (size_t)(elegir - 1));
            if (MotorInscripcion_AplicarPropuesta(motor, seleccionada)) {
                printf("  [OK] Opcion #%d adoptada como tu horario activo.\n", elegir);
                mostrar_horario(MotorInscripcion_GetHorarioActivo(motor), "MI NUEVO HORARIO");
            } else {
                printf("  [ERROR] No se pudo aplicar la opcion seleccionada.\n");
            }
        }
    }

    DLL_Delete(&opciones);
    pausar();
}

/* =========================================================================
 * Encabezado de estado y bucle principal gobernado por Stack de navegacion
 * ========================================================================= */

static void imprimir_banner_estado(const CatalogoAcademico* cat, const MotorInscripcion* motor) {
    const HorarioAlumno* activo = MotorInscripcion_GetHorarioActivo(motor);
    size_t n_cola = MotorInscripcion_GetCantidadMateriasEnCola(motor);

    printf("\n+------------------------------------------------------------------+\n");
    printf("|         PLANIFICADOR ACADEMICO DE HORARIOS - FI-UNAM             |\n");
    printf("+------------------------------------------------------------------+\n");
    printf("  Estudiante: %s | Inscritas: %zu | Creditos: %d\n",
           HorarioAlumno_GetNombre(activo),
           HorarioAlumno_GetCantidadGrupos(activo),
           HorarioAlumno_GetCreditosTotales(activo));
    printf("  Catalogo: %zu asignaturas | Cola pendiente (FIFO): %zu",
           CatalogoAcademico_GetCantidadMaterias(cat), n_cola);
    if (n_cola > 0) {
        printf(" (Siguiente: %s)", MotorInscripcion_PeekSiguienteMateria(motor));
    }
    printf("\n--------------------------------------------------------------------\n");
}

int main(void) {
    CatalogoAcademico* catalogo = CatalogoAcademico_New();
    MotorInscripcion* motor = NULL;
    Stack* nav_stack = Stack_New(destruir_pantalla_void);

    if (!catalogo || !nav_stack) {
        CatalogoAcademico_Delete(&catalogo);
        Stack_Delete(&nav_stack);
        fprintf(stderr, "Error fatal: sin memoria para inicializar el sistema.\n");
        return EXIT_FAILURE;
    }

    CatalogoAcademico_CargarDatosDemo(catalogo);
    motor = MotorInscripcion_New(catalogo);
    if (!motor) {
        Stack_Delete(&nav_stack);
        CatalogoAcademico_Delete(&catalogo);
        fprintf(stderr, "Error fatal: sin memoria para inicializar el motor.\n");
        return EXIT_FAILURE;
    }

    nav_push(nav_stack, PANTALLA_PRINCIPAL);

    while (!Stack_IsEmpty(nav_stack)) {
        PantallaActual actual = nav_peek(nav_stack);
        imprimir_banner_estado(catalogo, motor);

        if (actual == PANTALLA_PRINCIPAL) {
            int op = 0;
            printf("  [MENU PRINCIPAL]\n");
            printf("   1. Catalogo Academico   (Ver asignaturas, grupos, profesores y CSV)\n");
            printf("   2. Mi Inscripcion       (Mi horario, cola FIFO, altas/bajas, Undo/Redo)\n");
            printf("   3. Optimizador          (Franjas bloqueadas y generador Backtracking)\n");
            printf("   0. Salir y liberar memoria\n");

            op = leer_entero("\nSelecciona una opcion: ", 0, 3);
            if (op == 0) {
                nav_pop(nav_stack);
            } else if (op == 1) {
                nav_push(nav_stack, PANTALLA_CATALOGO);
            } else if (op == 2) {
                nav_push(nav_stack, PANTALLA_INSCRIPCION);
            } else if (op == 3) {
                nav_push(nav_stack, PANTALLA_OPTIMIZADOR);
            }
        } else if (actual == PANTALLA_CATALOGO) {
            int op = 0;
            printf("  [1. CATALOGO ACADEMICO]\n");
            printf("   1. Explorar asignaturas (ver grupos y profesor asignado)\n");
            printf("   2. Buscar asignatura por nombre o clave\n");
            printf("   3. Administrar catalogo (Altas y bajas de asignaturas/grupos)\n");
            printf("   4. Guardar / Cargar catalogo CSV\n");
            printf("   0. Atras\n");

            op = leer_entero("\nSelecciona una opcion: ", 0, 4);
            if (op == 0) {
                nav_pop(nav_stack);
            } else if (op == 1) {
                flujo_explorar_asignaturas(catalogo, motor);
            } else if (op == 2) {
                flujo_buscar_asignatura(catalogo, motor);
            } else if (op == 3) {
                nav_push(nav_stack, PANTALLA_ADMIN_CATALOGO);
            } else if (op == 4) {
                accion_persistencia_csv(catalogo);
                pausar();
            }
        } else if (actual == PANTALLA_ADMIN_CATALOGO) {
            int op = 0;
            printf("  [1.3 ADMINISTRAR CATALOGO]\n");
            printf("   1. Dar de alta nueva asignatura\n");
            printf("   2. Dar de alta nuevo grupo (con profesor y horarios)\n");
            printf("   3. Eliminar asignatura o grupo\n");
            printf("   0. Atras\n");

            op = leer_entero("\nSelecciona una opcion: ", 0, 3);
            if (op == 0) {
                nav_pop(nav_stack);
            } else if (op == 1) {
                accion_alta_materia(catalogo);
                pausar();
            } else if (op == 2) {
                accion_alta_grupo(catalogo);
                pausar();
            } else if (op == 3) {
                accion_eliminar_catalogo(catalogo);
                pausar();
            }
        } else if (actual == PANTALLA_INSCRIPCION) {
            char desc_undo[128] = "Vacio";
            char desc_redo[128] = "Vacio";
            int op = 0;

            MotorInscripcion_PeekUndo(motor, desc_undo, sizeof(desc_undo));
            MotorInscripcion_PeekRedo(motor, desc_redo, sizeof(desc_redo));

            printf("  [2. MI INSCRIPCION]\n");
            printf("   1. Ver mi horario actual\n");
            printf("   2. Planificar siguiente materia de mi cola FIFO (%zu pendientes)\n",
                   MotorInscripcion_GetCantidadMateriasEnCola(motor));
            printf("   3. Inscribir asignatura por clave\n");
            printf("   4. Dar de baja una asignatura inscrita\n");
            printf("   5. Deshacer ultima accion  [Undo: %s]\n", desc_undo);
            printf("   6. Rehacer accion deshecha [Redo: %s]\n", desc_redo);
            printf("   7. Gestionar mi cola de materias por planificar (Queue FIFO)\n");
            printf("   8. Cambiar nombre del estudiante\n");
            printf("   0. Atras\n");

            op = leer_entero("\nSelecciona una opcion: ", 0, 8);
            if (op == 0) {
                nav_pop(nav_stack);
            } else if (op == 1) {
                mostrar_horario(MotorInscripcion_GetHorarioActivo(motor), "MI HORARIO ACTUAL");
                pausar();
            } else if (op == 2) {
                accion_planificar_siguiente_de_cola(catalogo, motor);
            } else if (op == 3) {
                accion_inscribir_directo(catalogo, motor);
            } else if (op == 4) {
                accion_retirar_materia(motor);
            } else if (op == 5) {
                accion_deshacer(motor);
            } else if (op == 6) {
                accion_rehacer(motor);
            } else if (op == 7) {
                nav_push(nav_stack, PANTALLA_COLA_MATERIAS);
            } else if (op == 8) {
                char nombre[80];
                leer_linea("\nNuevo nombre del estudiante (0 para cancelar): ",
                           nombre, sizeof(nombre));
                if (!es_cancelar(nombre) && MotorInscripcion_RenombrarAlumno(motor, nombre)) {
                    printf("  [OK] Nombre actualizado a '%s'.\n", nombre);
                } else if (!es_cancelar(nombre)) {
                    printf("  [ERROR] Nombre invalido.\n");
                }
                pausar();
            }
        } else if (actual == PANTALLA_COLA_MATERIAS) {
            int op = 0;
            mostrar_cola_materias(motor, catalogo);
            printf("\n  [2.7 COLA DE MATERIAS POR PLANIFICAR (FIFO)]\n");
            printf("   1. Encolar nueva asignatura por clave\n");
            printf("   2. Planificar ahora la siguiente materia al frente\n");
            printf("   3. Vaciar toda la cola\n");
            printf("   0. Atras\n");

            op = leer_entero("\nSelecciona una opcion: ", 0, 3);
            if (op == 0) {
                nav_pop(nav_stack);
            } else if (op == 1) {
                char clave[16];
                leer_linea("Clave de la asignatura a encolar (0 para cancelar): ",
                           clave, sizeof(clave));
                if (!es_cancelar(clave)) {
                    if (MotorInscripcion_EncolarMateria(motor, clave)) {
                        printf("  [OK] Asignatura [%s] agregada al final de la cola.\n", clave);
                    } else {
                        printf("  [ERROR] No se pudo encolar (no existe, ya esta inscrita o ya esta en cola).\n");
                    }
                    pausar();
                }
            } else if (op == 2) {
                accion_planificar_siguiente_de_cola(catalogo, motor);
            } else if (op == 3) {
                MotorInscripcion_LimpiarColaMaterias(motor);
                printf("  [OK] Cola de materias vaciada.\n");
                pausar();
            }
        } else if (actual == PANTALLA_OPTIMIZADOR) {
            int op = 0;
            printf("  [3. OPTIMIZADOR DE HORARIOS]\n");
            printf("   1. Configurar franjas horarias bloqueadas (%zu activas)\n",
                   MotorInscripcion_GetCantidadFranjasBloqueadas(motor));
            printf("   2. Generar horarios automaticos sin traslapes (Backtracking)\n");
            printf("   0. Atras\n");

            op = leer_entero("\nSelecciona una opcion: ", 0, 2);
            if (op == 0) {
                nav_pop(nav_stack);
            } else if (op == 1) {
                accion_gestionar_franjas(motor);
            } else if (op == 2) {
                accion_backtracking(motor, catalogo);
            }
        }
    }

    printf("\nLiberando estructuras dinamicas y cerrando sistema...\n");
    Stack_Delete(&nav_stack);
    MotorInscripcion_Delete(&motor);
    CatalogoAcademico_Delete(&catalogo);
    printf("Memoria liberada correctamente. Hasta luego!\n");

    return EXIT_SUCCESS;
}