#include <stdio.h>
#include <stdlib.h>
#include <string.h>        //strtol(cadena, puntero_final, base);
#include <time.h>
#include <ctype.h>
#include <limits.h>

// #define 
#define NUM_PREGUNTAS 12
#define NUM_CATEGORIAS 4
#define PREGUNTAS_POR_CATEGORIA 3
#define NUM_PUNTAJES 5
   
#define TAM_LINEA 512 // 2^9
#define TAM_PERFIL 256 // 2^8

#define LIKERT_MIN 1
#define LIKERT_MAX 5
#define PUNTAJE_MAX_CATEGORIA (PREGUNTAS_POR_CATEGORIA * LIKERT_MAX)

#define EDAD_MIN 1
#define EDAD_MAX 77
#define ID_MIN 1
#define ID_MAX 777

#define ARCHIVO_PREGUNTAS        "preguntas.txt"
#define ARCHIVO_RESULTADOS       "resultados.txt"

// Estructura para almacenar cada pregunta del archivo
typedef struct {
    int id_pregunta;
    char *enunciado;   // Memoria dinámica para el texto de la pregunta
    char *categoria;   // Rasgo de personalidad que evalúa
} Pregunta;

// Estructura para almacenar los datos y resultados del usuario
typedef struct {
    char *nombre;
    int edad;
    int id_usuario;
    int puntajes_categorias[5];   // Resultados desglosados
    char *perfil_final;           // Diagnóstico de la personalidad
} Usuario;

/* Funciones para la entrada */
char *copiar_cadena(const char *origen);
void quitar_salto_linea(char *cadena);
int convertir_a_entero(const char *texto, int *resultado);
void descartar_resto_linea();
void inicializar_aleatorio();

/* Funciones para las preguntas*/
Pregunta *reservar_preguntas(int cantidad);
int parsear_pregunta(const char *linea, Pregunta *pregunta);
int cargar_preguntas(const char *ruta, Pregunta *preguntas, int maximo);
void intercambiar_preguntas(Pregunta *a, Pregunta *b);
void barajear_preguntas(Pregunta *preguntas, int cantidad);
int indice_categoria(const Pregunta *pregunta);
void liberar_preguntas(Pregunta *preguntas, int cantidad);

/* Funciones para aplicar el test*/
int leer_linea(char *destino, int tam);
void leer_linea_obligatoria(char *destino, int tam);
int leer_entero_en_rango(const char *mensaje, int minimo, int maximo);
int es_nombre_valido(const char *nombre);
char *leer_nombre();
int id_existe_en_historial(const char *ruta, int id);
int leer_id_unico(const char *ruta_historial);
void inicializar_usuario(Usuario *usuario);
int registrar_usuario(Usuario *usuario, const char *ruta_historial);
void mostrar_instrucciones();
int capturar_respuesta(const Pregunta *pregunta, int numero, int total);
void aplicar_test(const Pregunta *preguntas, int cantidad, int *respuestas);

/* Funciones para los resultados */
void calcular_puntajes(const Pregunta *preguntas, const int *respuestas, int cantidad, int *puntajes);
void calcular_total(int *puntajes);
int obtener_maximo(const int *puntajes, int cantidad);
int contar_categoria_ganadora(const int *puntajes, int cantidad, int maximo);
const char *nombre_categoria(int indice);
const char *descripcion_categoria(int indice);
char *construir_perfil_mixto(const int *puntajes, int maximo);
char *asignar_perfil(const int *puntajes);

/* Funciones para historial y almacenamiento */
void mostrar_resultado(const Usuario *usuario);
void mostrar_descripcion_perfil(const Usuario *usuario);
int guardar_resultado(const char *ruta, const Usuario *usuario);
void liberar_usuario(Usuario *usuario);