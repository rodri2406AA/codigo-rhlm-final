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

    errno = 0;
    valor = strtol(texto, &fin, 10);
    if (fin == texto)                        /* no había dígitos */
        return 0;
    while (isspace((unsigned char)*fin))     /* se permiten espacios al final */
        fin++;
    if (*fin != '\0')                        /* sobraron caracteres: "12abc" */
        return 0;
    if (errno == ERANGE || valor > INT_MAX || valor < INT_MIN)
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
