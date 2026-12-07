#include "funciones.h"

#define TMP_ENTRADA   "entrada_prueba.tmp"
#define TMP_PREGUNTAS "preguntas_prueba.tmp"
#define TMP_HISTORIAL "historial_prueba.tmp"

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

static void prueba_copiar_cadena()
{
    char *copia = copiar_cadena("hola");

    printf("\n[copiar_cadena]\n");
    printf("  copiar_cadena(\"hola\")  esperado: [hola] | obtenido: [%s]\n", copia);
    free(copia);
}

static void prueba_quitar_salto_linea()
{
    char texto[16];

    printf("\n[quitar_salto_linea]\n");

    strcpy(texto, "hola\n");
    quitar_salto_linea(texto);
    printf("  \"hola\\n\"    esperado: [hola] | obtenido: [%s]\n", texto);

    strcpy(texto, "hola\r\n");
    quitar_salto_linea(texto);
    printf("  \"hola\\r\\n\"  esperado: [hola] | obtenido: [%s]\n", texto);

    strcpy(texto, "hola");
    quitar_salto_linea(texto);
    printf("  \"hola\"      esperado: [hola] | obtenido: [%s]\n", texto);
}
// ---------------------- main prueba -----------------//
int main()
{
    //prueba_copiar_cadena();
    prueba_quitar_salto_linea();
}
