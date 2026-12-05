#include "funciones.h"

#define TMP_ENTRADA   "entrada_prueba.tmp"
#define TMP_PREGUNTAS "preguntas_prueba.tmp"
#define TMP_HISTORIAL "historial_prueba.tmp"

static int pruebas_ejecutadas = 0;
static int pruebas_fallidas = 0;

static void verificar(int condicion, const char *descripcion)
{
    pruebas_ejecutadas++;
    if (condicion) {
        printf("  [OK]    %s\n", descripcion);
    } else {
        printf("  [FALLO] %s\n", descripcion);
        pruebas_fallidas++;
    }
}

static void simular_entrada(const char *texto)
{
    FILE *archivo = fopen(TMP_ENTRADA, "w");

    if (archivo != NULL) {
        fputs(texto, archivo);
        fclose(archivo);
    }
    freopen(TMP_ENTRADA, "r", stdin);
}

static void escribir_archivo(const char *ruta, const char *texto)
{
    FILE *archivo = fopen(ruta, "w");

    if (archivo != NULL) {
        fputs(texto, archivo);
        fclose(archivo);
    }
}

static void llenar_pregunta(Pregunta *p, int id, const char *categoria,
                            const char *enunciado)
{
    p->id_pregunta = id;
    p->categoria = copiar_cadena(categoria);
    p->enunciado = copiar_cadena(enunciado);
}

static void llenar_puntajes(int *p, int a, int b, int c, int d)
{
    *p = a;
    *(p + 1) = b;
    *(p + 2) = c;
    *(p + 3) = d;
    *(p + 4) = 0;
}

static void limpiar_archivos_temporales(void)
{
    fclose(stdin);
    remove(TMP_ENTRADA);
    remove(TMP_PREGUNTAS);
    remove(TMP_HISTORIAL);
}

// ----------------PRUEBAS----------------- //

static void prueba_copiar_cadena(void)
{
    char *copia;

    printf("\n[copiar_cadena]\n");
    copia = copiar_cadena("hola");
    verificar(copia != NULL && strcmp(copia, "hola") == 0, "copia el contenido");
    free(copia);
}

// main prueba //
int main()
{
    prueba_copiar_cadena();
}
