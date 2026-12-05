#include "funciones.h"

char *copiar_cadena(const char *origen)
{
    char *copia = (char *)malloc(strlen(origen) + 1);

    if (copia != NULL)
        strcpy(copia, origen);
    return copia;
}
