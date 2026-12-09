#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

// #define 
#define NUM_PREGUNTAS 12
#define NUM_CATEGORIAS 4
#define PREGUNTAS_POR_CATEGORIA 3
#define NUM_PUNTAJES 5
   
#define TAM_LINEA 500
#define TAM_PERFIL 200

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

char *copiar_cadena(const char *origen);
void quitar_salto_linea(char *cadena);
int convertir_a_entero(const char *texto, int *resultado);
void descartar_resto_linea();
void inicializar_aleatorio();

Pregunta *reservar_preguntas(int cantidad);
int parsear_pregunta(const char *linea, Pregunta *pregunta);
int cargar_preguntas(const char *ruta, Pregunta *preguntas, int maximo);
void intercambiar_preguntas(Pregunta *a, Pregunta *b);
void barajar_preguntas(Pregunta *preguntas, int cantidad);
int indice_categoria(const Pregunta *pregunta);
void liberar_preguntas(Pregunta *preguntas, int cantidad);
