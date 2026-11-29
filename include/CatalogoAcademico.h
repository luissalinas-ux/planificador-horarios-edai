/**
 * @file CatalogoAcademico.h
 * @brief Interfaz pública opaca del TAD CatalogoAcademico (gestor maestro de oferta académica).
 */

#ifndef CATALOGO_ACADEMICO_H
#define CATALOGO_ACADEMICO_H

#include "DLL.h"
#include "Grupo.h"
#include "Materia.h"
#include "Profesor.h"
#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Tipo opaco que centraliza materias, profesores y grupos ofertados.
 */
typedef struct CatalogoAcademico CatalogoAcademico;

/**
 * @brief Crea e inicializa un catálogo académico vacío.
 * @return Puntero al nuevo CatalogoAcademico, o NULL si falla la asignación de memoria.
 */
CatalogoAcademico* CatalogoAcademico_New(void);

/**
 * @brief Libera toda la memoria del catálogo (materias, profesores y grupos) y anula el puntero.
 * @param cat Doble puntero al CatalogoAcademico a destruir.
 */
void CatalogoAcademico_Delete(CatalogoAcademico** cat);

/**
 * @brief Vacía todos los registros del catálogo sin destruir la estructura principal.
 * @param cat Puntero al CatalogoAcademico.
 */
void CatalogoAcademico_Limpiar(CatalogoAcademico* cat);

/* =========================================================================
 * Gestión de Materias
 * ========================================================================= */

/**
 * @brief Registra una nueva asignatura en el catálogo evitando claves duplicadas.
 * @param cat Puntero al CatalogoAcademico.
 * @param clave Clave oficial de la materia (ej. "1321").
 * @param nombre Nombre completo de la asignatura.
 * @param creditos Créditos de la asignatura (mayor a 0).
 * @return true si se registró correctamente; false si la clave ya existe o hay datos inválidos.
 */
bool CatalogoAcademico_AgregarMateria(CatalogoAcademico* cat, const char* clave,
                                      const char* nombre, int creditos);

/**
 * @brief Busca una asignatura por su clave exacta.
 * @param cat Puntero constante al CatalogoAcademico.
 * @param clave Clave de la materia buscada.
 * @return Puntero constante a la Materia, o NULL si no existe.
 */
const Materia* CatalogoAcademico_BuscarMateriaPorClave(const CatalogoAcademico* cat,
                                                       const char* clave);

/**
 * @brief Busca asignaturas cuyo nombre contenga la subcadena indicada (insensible a mayúsculas).
 * @param cat Puntero constante al CatalogoAcademico.
 * @param subcadena Texto parcial del nombre a buscar.
 * @return Nueva DLL no propietaria (destroy_fn = NULL) con los punteros Materia* coincidentes.
 *         El llamador debe liberar la lista resultante con DLL_Delete().
 */
DLL* CatalogoAcademico_BuscarMateriasPorNombre(const CatalogoAcademico* cat,
                                               const char* subcadena);

/**
 * @brief Elimina una materia por clave junto con todos sus grupos asociados en el catálogo.
 * @param cat Puntero al CatalogoAcademico.
 * @param clave Clave de la asignatura a eliminar.
 * @return true si se eliminó; false si no se encontró.
 */
bool CatalogoAcademico_EliminarMateria(CatalogoAcademico* cat, const char* clave);

/**
 * @brief Obtiene el total de materias registradas en el catálogo.
 * @param cat Puntero constante al CatalogoAcademico.
 * @return Cantidad de materias.
 */
size_t CatalogoAcademico_GetCantidadMaterias(const CatalogoAcademico* cat);

/**
 * @brief Obtiene la materia ubicada en una posición específica (base 0).
 * @param cat Puntero constante al CatalogoAcademico.
 * @param index Índice de la materia.
 * @return Puntero constante a la Materia, o NULL si el índice es inválido.
 */
const Materia* CatalogoAcademico_GetMateriaAt(const CatalogoAcademico* cat, size_t index);

/* =========================================================================
 * Gestión de Profesores
 * ========================================================================= */

/**
 * @brief Registra un profesor en el catálogo evitando nombres duplicados.
 * @param cat Puntero al CatalogoAcademico.
 * @param nombre Nombre completo del docente.
 * @return true si se registró; false si ya existía o el nombre es inválido.
 */
bool CatalogoAcademico_AgregarProfesor(CatalogoAcademico* cat, const char* nombre);

/**
 * @brief Busca un profesor por su nombre exacto.
 * @param cat Puntero constante al CatalogoAcademico.
 * @param nombre Nombre del docente buscado.
 * @return Puntero constante al Profesor, o NULL si no existe.
 */
const Profesor* CatalogoAcademico_BuscarProfesor(const CatalogoAcademico* cat,
                                                 const char* nombre);

/**
 * @brief Obtiene el total de profesores registrados en el catálogo.
 * @param cat Puntero constante al CatalogoAcademico.
 * @return Cantidad de profesores.
 */
size_t CatalogoAcademico_GetCantidadProfesores(const CatalogoAcademico* cat);

/**
 * @brief Obtiene el profesor ubicado en una posición específica (base 0).
 * @param cat Puntero constante al CatalogoAcademico.
 * @param index Índice del profesor.
 * @return Puntero constante al Profesor, o NULL si el índice es inválido.
 */
const Profesor* CatalogoAcademico_GetProfesorAt(const CatalogoAcademico* cat, size_t index);

/* =========================================================================
 * Gestión de Grupos
 * ========================================================================= */

/**
 * @brief Crea y registra un nuevo grupo vinculado a una materia existente del catálogo.
 *        Si el profesor aún no existe en el catálogo, lo registra automáticamente.
 * @param cat Puntero al CatalogoAcademico.
 * @param clave_materia Clave de la materia previamente dada de alta.
 * @param numero_grupo Identificador del grupo (ej. "01").
 * @param profesor_nombre Nombre del docente titular.
 * @param cupo Cupo disponible inicial (mayor o igual a 0).
 * @return Puntero mutable al Grupo recién creado (para agregarle sus bloques horarios),
 *         o NULL si la materia no existe, el grupo está duplicado o hay error.
 */
Grupo* CatalogoAcademico_AgregarGrupo(CatalogoAcademico* cat, const char* clave_materia,
                                      const char* numero_grupo, const char* profesor_nombre,
                                      int cupo);

/**
 * @brief Valida que un grupo tenga la misma cantidad de dias de clase (Lun-Vie)
 *        que los demas grupos registrados de la misma asignatura (Sabado exento).
 * @param cat Puntero constante al CatalogoAcademico.
 * @param grupo Puntero constante al Grupo ya con sus bloques asignados.
 * @return true si es consistente con la asignatura; false si difiere el numero de dias.
 */
bool CatalogoAcademico_ValidarConsistenciaDiasGrupo(const CatalogoAcademico* cat,
                                                    const Grupo* grupo);
/**
 * @brief Busca un grupo específico por clave de materia y número de grupo.
 * @param cat Puntero al CatalogoAcademico.
 * @param clave_materia Clave de la asignatura.
 * @param numero_grupo Identificador del grupo.
 * @return Puntero al Grupo encontrado, o NULL si no existe.
 */
Grupo* CatalogoAcademico_BuscarGrupo(CatalogoAcademico* cat, const char* clave_materia,
                                     const char* numero_grupo);

/**
 * @brief Obtiene todos los grupos ofertados para una clave de materia específica.
 * @param cat Puntero constante al CatalogoAcademico.
 * @param clave_materia Clave de la asignatura.
 * @return Nueva DLL no propietaria (destroy_fn = NULL) con los Grupo* correspondientes.
 *         El llamador debe liberar la lista con DLL_Delete().
 */
DLL* CatalogoAcademico_ObtenerGruposDeMateria(const CatalogoAcademico* cat,
                                              const char* clave_materia);

/**
 * @brief Busca grupos cuyo nombre de materia coincida parcialmente con el texto indicado.
 * @param cat Puntero constante al CatalogoAcademico.
 * @param subcadena Texto parcial del nombre de la materia.
 * @return Nueva DLL no propietaria (destroy_fn = NULL) con los Grupo* coincidentes.
 *         El llamador debe liberar la lista con DLL_Delete().
 */
DLL* CatalogoAcademico_BuscarGruposPorNombreMateria(const CatalogoAcademico* cat,
                                                    const char* subcadena);

/**
 * @brief Elimina un grupo específico del catálogo.
 * @param cat Puntero al CatalogoAcademico.
 * @param clave_materia Clave de la materia.
 * @param numero_grupo Número del grupo a eliminar.
 * @return true si se eliminó; false si no existía.
 */
bool CatalogoAcademico_EliminarGrupo(CatalogoAcademico* cat, const char* clave_materia,
                                     const char* numero_grupo);

/**
 * @brief Obtiene el total de grupos ofertados en el catálogo.
 * @param cat Puntero constante al CatalogoAcademico.
 * @return Cantidad de grupos.
 */
size_t CatalogoAcademico_GetCantidadGrupos(const CatalogoAcademico* cat);

/**
 * @brief Obtiene el grupo ubicado en una posición específica (base 0).
 * @param cat Puntero constante al CatalogoAcademico.
 * @param index Índice del grupo.
 * @return Puntero constante al Grupo, o NULL si el índice es inválido.
 */
const Grupo* CatalogoAcademico_GetGrupoAt(const CatalogoAcademico* cat, size_t index);

/* =========================================================================
 * Persistencia CSV y Datos de Demostración
 * ========================================================================= */

/**
 * @brief Guarda materias, profesores y grupos del catálogo en tres archivos CSV.
 * @param cat Puntero constante al CatalogoAcademico.
 * @param ruta_materias Ruta del archivo CSV de materias.
 * @param ruta_profesores Ruta del archivo CSV de profesores.
 * @param ruta_grupos Ruta del archivo CSV de grupos.
 * @return true si los tres archivos se escribieron sin errores; false en caso contrario.
 */
bool CatalogoAcademico_GuardarCSV(const CatalogoAcademico* cat, const char* ruta_materias,
                                  const char* ruta_profesores, const char* ruta_grupos);

/**
 * @brief Carga materias, profesores y grupos desde archivos CSV reemplazando el contenido actual.
 * @param cat Puntero al CatalogoAcademico.
 * @param ruta_materias Ruta del archivo CSV de materias.
 * @param ruta_profesores Ruta del archivo CSV de profesores.
 * @param ruta_grupos Ruta del archivo CSV de grupos.
 * @return true si la carga fue exitosa; false si no se pudieron abrir los archivos.
 */
bool CatalogoAcademico_CargarCSV(CatalogoAcademico* cat, const char* ruta_materias,
                                 const char* ruta_profesores, const char* ruta_grupos);

/**
 * @brief Precarga un conjunto de asignaturas y grupos representativos de la FI-UNAM.
 * @param cat Puntero al CatalogoAcademico.
 * @return true si los datos de demostración se cargaron correctamente; false en caso de error.
 */
bool CatalogoAcademico_CargarDatosDemo(CatalogoAcademico* cat);

#endif /* CATALOGO_ACADEMICO_H */