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
