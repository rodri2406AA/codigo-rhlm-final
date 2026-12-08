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

    printf("\n---Copiar_cadena---\n");
    printf("Salida: [%s]\n", copia);
    free(copia);
}

static void prueba_quitar_salto_linea()
{
    char texto[16];

    printf("\n---Quitar_salto_linea---\n");

    strcpy(texto, "hola\n");
    quitar_salto_linea(texto);
    printf("  \"hola\\n\"    Salida esperada: [hola] | Salida: [%s]\n", texto);

    strcpy(texto, "hola\r\n");
    quitar_salto_linea(texto);
    printf("  \"hola\\r\\n\"  Salida esperada: [hola] | Salida: [%s]\n", texto);

    strcpy(texto, "hola");
    quitar_salto_linea(texto);
    printf("  \"hola\"      Salida esperada: [hola] | Salida: [%s]\n", texto);
}

static void mostrar_conversion(const char *texto, int esperado)
{
    int valor = -1;
    int obtenido = convertir_a_entero(texto, &valor);

    printf("(\"%s\")  Salida esperadada: %d | Salida: %d (valor: %d)\n",
           texto, esperado, obtenido, valor);
}

static void prueba_convertir_a_entero(void)
{
    printf("\n---convertir_a_entero---  pd:1 = entero válido, 0 = rechazado\n");
    mostrar_conversion("42", 1);
    mostrar_conversion("  7 ", 1);
    mostrar_conversion("abc", 0);
    mostrar_conversion("12abc", 0);
    mostrar_conversion("3.5", 0);
    mostrar_conversion("", 0);
    mostrar_conversion("99999999999999999999", 0);
}

static void prueba_descartar_resto_linea(void)
{
    int siguiente;

    printf("\n---descartar_resto_linea---\n");
    simular_entrada("resto de la linea\nX\n");
    descartar_resto_linea();
    siguiente = getchar();
    printf(" Salida esperada: X | Salida: %c\n", siguiente);
}

static void prueba_inicializar_aleatorio(void)
{
    printf("\n---inicializar_aleatorio---\n");
    inicializar_aleatorio();
    printf("  rand()  Salida esperada un número mayor o igual a 0 | Salida: %d\n", rand());
}


// ---------------------- main prueba -----------------//
int main()
{
    prueba_copiar_cadena();
    prueba_quitar_salto_linea();
    prueba_convertir_a_entero();
    prueba_descartar_resto_linea();
    prueba_inicializar_aleatorio();
    
    return 0;
}
