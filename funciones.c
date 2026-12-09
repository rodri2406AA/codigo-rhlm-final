#include "funciones.h"

char *copiar_cadena(const char *origen)
{
    char *copia = (char *)malloc(strlen(origen) + 1);

    if (copia != NULL)
        strcpy(copia, origen);
    return copia;
}

void quitar_salto_linea(char *cadena)
{
    char *p = cadena;

    while (*p != '\0' && *p != '\n' && *p != '\r')
        p++;
    *p = '\0';
}

int convertir_a_entero(const char *texto, int *resultado)
{
    char *fin;
    long valor;

    valor = strtol(texto, &fin, 10);
    if (fin == texto)                       
        return 0;
    while (isspace((unsigned char)*fin))   
        fin++;
    if (*fin != '\0')                      
        return 0;
    if (valor > INT_MAX || valor < INT_MIN)
        return 0;

    *resultado = (int)valor;
    return 1;
}

void descartar_resto_linea()
{
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

void inicializar_aleatorio()
{
    srand((unsigned int)time(NULL));
}

Pregunta *reservar_preguntas(int cantidad)
{
    return (Pregunta *)calloc((size_t)cantidad, sizeof(Pregunta));
}

int parsear_pregunta(const char *linea, Pregunta *pregunta)
{
    const char *sep1 = strchr(linea, ';');
    const char *sep2;
    size_t largo_categoria;

    if (sep1 == NULL)
        return 0;
    sep2 = strchr(sep1 + 1, ';');
    if (sep2 == NULL)
        return 0;

    pregunta->id_pregunta = atoi(linea);

    largo_categoria = (size_t)(sep2 - (sep1 + 1));
    pregunta->categoria = (char *)malloc(largo_categoria + 1);
    if (pregunta->categoria == NULL)
        return 0;
    strncpy(pregunta->categoria, sep1 + 1, largo_categoria);
    *(pregunta->categoria + largo_categoria) = '\0';

    pregunta->enunciado = copiar_cadena(sep2 + 1);
    if (pregunta->enunciado == NULL) {
        free(pregunta->categoria);
        pregunta->categoria = NULL;
        return 0;
    }
    return 1;
}

int cargar_preguntas(const char *ruta, Pregunta *preguntas, int maximo)
{
    FILE *archivo = fopen(ruta, "r");
    char linea[TAM_LINEA];
    int cargadas = 0;

    if (archivo == NULL)
        return -1;

    while (cargadas < maximo && fgets(linea, TAM_LINEA, archivo) != NULL) {
        quitar_salto_linea(linea);
        if (*linea == '\0')             
            continue;
        if (parsear_pregunta(linea, preguntas + cargadas))
            cargadas++;
    }

    fclose(archivo);
    return cargadas;
}

void intercambiar_preguntas(Pregunta *a, Pregunta *b)
{
    Pregunta temporal = *a;

    *a = *b;
    *b = temporal;
}

void barajear_preguntas(Pregunta *preguntas, int cantidad)
{
    int i;

    for (i = cantidad - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        intercambiar_preguntas(preguntas + i, preguntas + j);
    }
}

int indice_categoria(const Pregunta *pregunta)
{
    int valor;

    if (pregunta->categoria == NULL)
        return -1;
    if (!convertir_a_entero(pregunta->categoria, &valor))
        return -1;
    if (valor < 0 || valor >= NUM_CATEGORIAS)
        return -1;
    return valor;
}

void liberar_preguntas(Pregunta *preguntas, int cantidad)
{
    Pregunta *p = preguntas;
    Pregunta *fin = preguntas + cantidad;

    if (preguntas == NULL)
        return;
    while (p < fin) {
        free(p->enunciado);
        free(p->categoria);
        p++;
    }
    free(preguntas);
}

int leer_linea(char *destino, int tam)
{
    if (fgets(destino, tam, stdin) == NULL)
        return 0;
    if (strchr(destino, '\n') == NULL && !feof(stdin))
        descartar_resto_linea();          
    quitar_salto_linea(destino);
    return 1;
}