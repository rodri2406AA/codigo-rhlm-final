#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

// #define 
#define NUM_PREGUNTAS 12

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

