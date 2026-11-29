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
#include "Profesor.h"
#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RUTA_MATERIAS "data/materias.csv"
#define RUTA_PROFESORES "data/profesores.csv"
#define RUTA_GRUPOS "data/grupos.csv"
#define MAX_MATERIAS_BT 10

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

static bool leer_hora_minuto(const char* prompt, int* hora, int* min) {
    char buf[32];
    int h = 0;
    int m = 0;

    leer_linea(prompt, buf, sizeof(buf));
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

static void mostrar_materias(const CatalogoAcademico* cat) {
    size_t n = CatalogoAcademico_GetCantidadMaterias(cat);
    size_t i = 0;

    printf("\n--- CATALOGO DE ASIGNATURAS (%zu) ---\n", n);
    if (n == 0) {
        printf("No hay materias registradas.\n");
        return;
    }

    printf("%-8s | %-42s | %s\n", "CLAVE", "ASIGNATURA", "CREDITOS");
    printf("---------+--------------------------------------------+---------\n");
    for (i = 0; i < n; ++i) {
        const Materia* m = CatalogoAcademico_GetMateriaAt(cat, i);
        printf("%-8s | %-42s | %d\n",
               Materia_GetClave(m), Materia_GetNombre(m), Materia_GetCreditos(m));
    }
}

static void mostrar_profesores(const CatalogoAcademico* cat) {
    size_t n = CatalogoAcademico_GetCantidadProfesores(cat);
    size_t i = 0;

    printf("\n--- PROFESORES REGISTRADOS (%zu) ---\n", n);
    if (n == 0) {
        printf("No hay profesores registrados.\n");
        return;
    }

    for (i = 0; i < n; ++i) {
        const Profesor* p = CatalogoAcademico_GetProfesorAt(cat, i);
        printf("  %2zu. %s\n", i + 1, Profesor_GetNombre(p));
    }
}

static void mostrar_lista_grupos(const DLL* lista_grupos, const char* titulo) {
    size_t n = DLL_Size(lista_grupos);
    size_t i = 0;

    printf("\n--- %s (%zu) ---\n", titulo, n);
    if (n == 0) {
        printf("No se encontraron grupos.\n");
        return;
    }

    for (i = 0; i < n; ++i) {
        const Grupo* g = (const Grupo*)DLL_GetAt(lista_grupos, i);
        printf("[%s - Gpo %s] %s | Prof: %s | Cupo: %d\n",
               Grupo_GetClaveMateria(g), Grupo_GetNumero(g),
               Grupo_GetNombreMateria(g), Grupo_GetProfesor(g), Grupo_GetCupo(g));
        printf("    Horario: ");
        imprimir_bloques_grupo(g);
        printf("\n");
    }
}

static void mostrar_todos_los_grupos(const CatalogoAcademico* cat) {
    size_t n = CatalogoAcademico_GetCantidadGrupos(cat);
    size_t i = 0;

    printf("\n--- OFERTA DE GRUPOS (%zu) ---\n", n);
    if (n == 0) {
        printf("No hay grupos registrados.\n");
        return;
    }

    for (i = 0; i < n; ++i) {
        const Grupo* g = CatalogoAcademico_GetGrupoAt(cat, i);
        printf("[%s - Gpo %s] %s | Prof: %s | Cupo: %d\n",
               Grupo_GetClaveMateria(g), Grupo_GetNumero(g),
               Grupo_GetNombreMateria(g), Grupo_GetProfesor(g), Grupo_GetCupo(g));
        printf("    Horario: ");
        imprimir_bloques_grupo(g);
        printf("\n");
    }
}

static void mostrar_horario(const HorarioAlumno* horario, const char* etiqueta) {
    size_t n = 0;
    size_t i = 0;

    if (!horario) {
        printf("\n[!] No hay ningun alumno activo en atencion.\n");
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

    for (i = 0; i < n; ++i) {
        const Grupo* g = HorarioAlumno_GetGrupoAt(horario, i);
        printf("  %zu) [%s - Gpo %s] %s\n",
               i + 1, Grupo_GetClaveMateria(g), Grupo_GetNumero(g),
               Grupo_GetNombreMateria(g));
        printf("     Profesor: %s | Sesiones: ", Grupo_GetProfesor(g));
        imprimir_bloques_grupo(g);
        printf("\n");
    }
}

/* =========================================================================
 * Acciones del menu principal
 * ========================================================================= */

static void accion_buscar_grupos(const CatalogoAcademico* cat) {
    int modo = 0;
    char texto[80];
    DLL* resultados = NULL;

    printf("\nBuscar grupos por:\n");
    printf("  1. Nombre de materia (coincidencia parcial, ej. \"Calculo\" o \"Datos\")\n");
    printf("  2. Clave de materia (exacta, ej. \"1321\")\n");
    modo = leer_entero("Elige opcion: ", 1, 2);

    if (modo == 1) {
        leer_linea("Escribe parte del nombre de la materia: ", texto, sizeof(texto));
        resultados = CatalogoAcademico_BuscarGruposPorNombreMateria(cat, texto);
    } else {
        leer_linea("Escribe la clave de la materia: ", texto, sizeof(texto));
        resultados = CatalogoAcademico_ObtenerGruposDeMateria(cat, texto);
    }

    if (resultados) {
        mostrar_lista_grupos(resultados, "RESULTADOS DE BUSQUEDA");
        DLL_Delete(&resultados);
    }
}

static void accion_alta_materia(CatalogoAcademico* cat) {
    char clave[16];
    char nombre[80];
    int creditos = 0;

    printf("\n--- ALTA DE NUEVA ASIGNATURA ---\n");
    leer_linea("Clave oficial (ej. 1410): ", clave, sizeof(clave));
    leer_linea("Nombre completo (sin acentos): ", nombre, sizeof(nombre));
    creditos = leer_entero("Creditos (1 a 20): ", 1, 20);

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

    printf("\n--- ALTA DE NUEVO GRUPO ---\n");
    leer_linea("Clave de la materia existente: ", clave, sizeof(clave));
    if (!CatalogoAcademico_BuscarMateriaPorClave(cat, clave)) {
        printf("  [ERROR] La clave '%s' no existe en el catalogo. Da de alta la materia primero.\n",
               clave);
        return;
    }

    leer_linea("Numero de grupo (ej. 05): ", num_grupo, sizeof(num_grupo));
    leer_linea("Nombre del profesor titular: ", profesor, sizeof(profesor));
    cupo = leer_entero("Cupo disponible (0 a 100): ", 0, 100);

    g = CatalogoAcademico_AgregarGrupo(cat, clave, num_grupo, profesor, cupo);
    if (!g) {
        printf("  [ERROR] No se pudo crear el grupo (posible grupo duplicado).\n");
        return;
    }

    num_bloques = leer_entero("Cuantos bloques horarios semanales tiene este grupo (1 a 6)?: ", 1, 6);
    for (i = 0; i < num_bloques; ++i) {
        int dia_int = 0;
        int hi = 0, mi = 0, hf = 0, mf = 0;

        printf("  Bloque #%d -> Dia (0=Lun, 1=Mar, 2=Mie, 3=Jue, 4=Vie, 5=Sab): ", i + 1);
        dia_int = leer_entero("", 0, 5);

        while (!leer_hora_minuto("  Hora inicio (HH:MM en 24h, ej. 09:00): ", &hi, &mi)) {
            printf("  [!] Formato invalido. Usa HH:MM.\n");
        }
        while (!leer_hora_minuto("  Hora fin    (HH:MM en 24h, ej. 11:00): ", &hf, &mf)) {
            printf("  [!] Formato invalido. Usa HH:MM.\n");
        }

        if (!Grupo_AgregarBloque(g, (DiaSemana)dia_int, hi, mi, hf, mf)) {
            printf("  [!] Bloque invalido o empalmado con otro bloque del mismo grupo. Reintenta.\n");
            i--;
        }
    }

    printf("  [OK] Grupo %s de [%s] registrado con %d sesiones.\n", num_grupo, clave, num_bloques);
}

static void accion_encolar_alumno(MotorInscripcion* motor) {
    char nombre[80];
    leer_linea("\nNombre o alias del alumno a formar en la cola de turnos: ", nombre, sizeof(nombre));
    if (MotorInscripcion_EncolarAlumno(motor, nombre)) {
        printf("  [OK] '%s' formado en la cola. Alumnos en espera: %zu.\n",
               nombre, MotorInscripcion_GetCantidadEnCola(motor));
    } else {
        printf("  [ERROR] Nombre invalido.\n");
    }
}

static void accion_atender_siguiente(MotorInscripcion* motor) {
    HorarioAlumno* activo = MotorInscripcion_AtenderSiguienteAlumno(motor);
    if (activo) {
        printf("\n  [OK] Atendiendo ahora a: %s (Restantes en cola: %zu)\n",
               HorarioAlumno_GetNombre(activo), MotorInscripcion_GetCantidadEnCola(motor));
    } else {
        printf("\n  [!] La cola de turnos esta vacia. Forma un alumno primero.\n");
    }
}

static void accion_inscribir_manual(MotorInscripcion* motor) {
    char clave[16];
    char num_grupo[16];

    if (!MotorInscripcion_GetHorarioActivo(motor)) {
        printf("\n  [!] Atiende primero a un alumno desde la cola de turnos.\n");
        return;
    }

    leer_linea("\nClave de la materia a inscribir: ", clave, sizeof(clave));
    leer_linea("Numero de grupo: ", num_grupo, sizeof(num_grupo));

    if (MotorInscripcion_InscribirGrupo(motor, clave, num_grupo)) {
        printf("  [OK] Grupo %s de [%s] inscrito correctamente.\n", num_grupo, clave);
    } else {
        printf("  [ERROR] No se pudo inscribir. Verifica que exista, tenga cupo,\n"
               "          no repitas materia, no haya traslape ni choque con franjas bloqueadas.\n");
    }
}

static void accion_retirar_materia(MotorInscripcion* motor) {
    char clave[16];

    if (!MotorInscripcion_GetHorarioActivo(motor)) {
        printf("\n  [!] No hay alumno activo.\n");
        return;
    }

    leer_linea("\nClave de la materia a dar de baja: ", clave, sizeof(clave));
    if (MotorInscripcion_RetirarMateria(motor, clave)) {
        printf("  [OK] Materia [%s] retirada y cupo restaurado.\n", clave);
    } else {
        printf("  [ERROR] Esa materia no estaba inscrita en el horario activo.\n");
    }
}

static void accion_deshacer(MotorInscripcion* motor) {
    if (MotorInscripcion_Deshacer(motor)) {
        printf("\n  [OK] Ultima operacion revertida mediante la Pila (Stack LIFO).\n");
    } else {
        printf("\n  [!] No hay operaciones recientes para deshacer.\n");
    }
}

static void accion_gestionar_franjas(MotorInscripcion* motor) {
    int op = 0;
    printf("\n--- FRANJAS HORARIAS BLOQUEADAS (Actuales: %zu) ---\n",
           MotorInscripcion_GetCantidadFranjasBloqueadas(motor));
    printf("  1. Agregar franja no disponible (ej. comida o trabajo)\n");
    printf("  2. Limpiar todas las franjas bloqueadas\n");
    printf("  0. Volver\n");
    op = leer_entero("Elige opcion: ", 0, 2);

    if (op == 1) {
        int dia_int = leer_entero("Dia (0=Lun, 1=Mar, 2=Mie, 3=Jue, 4=Vie, 5=Sab): ", 0, 5);
        int hi = 0, mi = 0, hf = 0, mf = 0;

        while (!leer_hora_minuto("Hora inicio bloqueo (HH:MM): ", &hi, &mi)) {
            printf("  [!] Formato invalido.\n");
        }
        while (!leer_hora_minuto("Hora fin bloqueo    (HH:MM): ", &hf, &mf)) {
            printf("  [!] Formato invalido.\n");
        }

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

static void accion_backtracking(MotorInscripcion* motor, const CatalogoAcademico* cat) {
    int n_mat = 0;
    int i = 0;
    char claves_buf[MAX_MATERIAS_BT][16];
    const char* claves_ptr[MAX_MATERIAS_BT];
    DLL* opciones = NULL;
    size_t total_opciones = 0;

    printf("\n--- GENERADOR AUTOMATICO DE HORARIOS (BACKTRACKING) ---\n");
    printf("Franjas bloqueadas activas: %zu\n",
           MotorInscripcion_GetCantidadFranjasBloqueadas(motor));
    n_mat = leer_entero("Cuantas materias deseas combinar (1 a 10)?: ", 1, MAX_MATERIAS_BT);

    for (i = 0; i < n_mat; ++i) {
        char prompt[64];
        snprintf(prompt, sizeof(prompt), "  Clave de la materia #%d: ", i + 1);
        leer_linea(prompt, claves_buf[i], sizeof(claves_buf[i]));
        if (!CatalogoAcademico_BuscarMateriaPorClave(cat, claves_buf[i])) {
            printf("  [!] La clave '%s' no existe en el catalogo. Intenta otra.\n", claves_buf[i]);
            i--;
            continue;
        }
        claves_ptr[i] = claves_buf[i];
    }

    opciones = MotorInscripcion_GenerarHorariosBacktracking(motor, claves_ptr, (size_t)n_mat, 25);
    if (!opciones) {
        printf("  [ERROR] Ocurrio un problema al generar combinaciones.\n");
        return;
    }

    total_opciones = DLL_Size(opciones);
    printf("\nSe encontraron %zu combinaciones validas sin traslapes:\n", total_opciones);

    if (total_opciones == 0) {
        printf("  No existe ninguna combinacion posible sin empalmes o fuera de tus franjas bloqueadas.\n");
        DLL_Delete(&opciones);
        return;
    }

    for (i = 0; (size_t)i < total_opciones; ++i) {
        char titulo[48];
        const HorarioAlumno* prop = (const HorarioAlumno*)DLL_GetAt(opciones, (size_t)i);
        snprintf(titulo, sizeof(titulo), "OPCION #%d", i + 1);
        mostrar_horario(prop, titulo);
    }

    if (MotorInscripcion_GetHorarioActivo(motor)) {
        int elegir = leer_entero("\nDeseas aplicar alguna opcion al alumno activo? (0 = No, 1..N = Opcion): ",
                                 0, (int)total_opciones);
        if (elegir > 0) {
            const HorarioAlumno* seleccionada =
                (const HorarioAlumno*)DLL_GetAt(opciones, (size_t)(elegir - 1));
            if (MotorInscripcion_AplicarPropuesta(motor, seleccionada)) {
                printf("  [OK] Opcion #%d aplicada exitosamente al horario del alumno activo.\n", elegir);
            } else {
                printf("  [ERROR] No se pudo aplicar la opcion seleccionada.\n");
            }
        }
    } else {
        printf("\n(Nota: Si atiendes a un alumno desde la cola de turnos, podras aplicar una opcion directamente).\n");
    }

    DLL_Delete(&opciones);
}

static void accion_persistencia_csv(CatalogoAcademico* cat) {
    int op = 0;
    printf("\n--- PERSISTENCIA EN ARCHIVOS CSV ---\n");
    printf("  1. Guardar catalogo actual en carpeta data/\n");
    printf("  2. Cargar catalogo desde carpeta data/\n");
    printf("  3. Restaurar catalogo precargado FI-UNAM (Demo)\n");
    printf("  0. Volver\n");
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

static void imprimir_banner_estado(const CatalogoAcademico* cat, const MotorInscripcion* motor) {
    const HorarioAlumno* activo = MotorInscripcion_GetHorarioActivo(motor);
    printf("\n+------------------------------------------------------------------+\n");
    printf("|         PLANIFICADOR ACADEMICO DE HORARIOS - FI-UNAM             |\n");
    printf("+------------------------------------------------------------------+\n");
    printf("  Catalogo: %zu materias | %zu profesores | %zu grupos\n",
           CatalogoAcademico_GetCantidadMaterias(cat),
           CatalogoAcademico_GetCantidadProfesores(cat),
           CatalogoAcademico_GetCantidadGrupos(cat));
    printf("  Cola de turnos (FIFO): %zu en espera", MotorInscripcion_GetCantidadEnCola(motor));
    if (MotorInscripcion_GetCantidadEnCola(motor) > 0) {
        printf(" (Siguiente: %s)", MotorInscripcion_PeekSiguienteAlumno(motor));
    }
    printf("\n");
    if (activo) {
        printf("  Alumno activo: %s | Inscritas: %zu | Creditos: %d | Undo: %s\n",
               HorarioAlumno_GetNombre(activo),
               HorarioAlumno_GetCantidadGrupos(activo),
               HorarioAlumno_GetCreditosTotales(activo),
               MotorInscripcion_PuedeDeshacer(motor) ? "Disponible" : "Vacio");
    } else {
        printf("  Alumno activo: Ninguno (Encola y atiende un alumno para inscribir)\n");
    }
    printf("--------------------------------------------------------------------\n");
}

int main(void) {
    CatalogoAcademico* catalogo = CatalogoAcademico_New();
    MotorInscripcion* motor = NULL;
    int opcion = -1;

    if (!catalogo) {
        fprintf(stderr, "Error fatal: sin memoria para inicializar el catalogo.\n");
        return EXIT_FAILURE;
    }

    CatalogoAcademico_CargarDatosDemo(catalogo);
    motor = MotorInscripcion_New(catalogo);
    if (!motor) {
        CatalogoAcademico_Delete(&catalogo);
        fprintf(stderr, "Error fatal: sin memoria para inicializar el motor.\n");
        return EXIT_FAILURE;
    }

    /* Dejamos un alumno listo en cola para agilizar pruebas inmediatas */
    MotorInscripcion_EncolarAlumno(motor, "Alumno FI-UNAM");

    while (opcion != 0) {
        imprimir_banner_estado(catalogo, motor);
        printf("  [CATALOGO ACADEMICO]\n");
        printf("   1. Ver asignaturas y profesores\n");
        printf("   2. Ver todos los grupos ofertados\n");
        printf("   3. Buscar grupos por nombre o clave de materia\n");
        printf("   4. Dar de alta nueva asignatura\n");
        printf("   5. Dar de alta nuevo grupo con horarios\n");
        printf("  [INSCRIPCION Y TURNOS]\n");
        printf("   6. Formar alumno en cola de turnos (Queue FIFO)\n");
        printf("   7. Atender siguiente alumno en turno\n");
        printf("   8. Inscribir grupo al alumno activo\n");
        printf("   9. Dar de baja materia del alumno activo\n");
        printf("  10. Deshacer ultima accion (Stack LIFO)\n");
        printf("  11. Ver horario actual del alumno activo\n");
        printf("  [OPTIMIZADOR Y ARCHIVOS]\n");
        printf("  12. Configurar franjas horarias bloqueadas\n");
        printf("  13. Generar horarios automaticos sin traslapes (Backtracking)\n");
        printf("  14. Guardar / Cargar catalogo CSV\n");
        printf("   0. Salir y liberar memoria\n");

        opcion = leer_entero("\nSelecciona una opcion: ", 0, 14);

        switch (opcion) {
            case 1:
                mostrar_materias(catalogo);
                mostrar_profesores(catalogo);
                pausar();
                break;
            case 2:
                mostrar_todos_los_grupos(catalogo);
                pausar();
                break;
            case 3:
                accion_buscar_grupos(catalogo);
                pausar();
                break;
            case 4:
                accion_alta_materia(catalogo);
                pausar();
                break;
            case 5:
                accion_alta_grupo(catalogo);
                pausar();
                break;
            case 6:
                accion_encolar_alumno(motor);
                pausar();
                break;
            case 7:
                accion_atender_siguiente(motor);
                pausar();
                break;
            case 8:
                accion_inscribir_manual(motor);
                pausar();
                break;
            case 9:
                accion_retirar_materia(motor);
                pausar();
                break;
            case 10:
                accion_deshacer(motor);
                pausar();
                break;
            case 11:
                mostrar_horario(MotorInscripcion_GetHorarioActivo(motor), "HORARIO INSCRITO");
                pausar();
                break;
            case 12:
                accion_gestionar_franjas(motor);
                pausar();
                break;
            case 13:
                accion_backtracking(motor, catalogo);
                pausar();
                break;
            case 14:
                accion_persistencia_csv(catalogo);
                pausar();
                break;
            case 0:
                printf("\nLiberando estructuras dinamicas y cerrando sistema...\n");
                break;
            default:
                break;
        }
    }

    MotorInscripcion_Delete(&motor);
    CatalogoAcademico_Delete(&catalogo);
    printf("Memoria liberada correctamente. Hasta luego!\n");

    return EXIT_SUCCESS;
}