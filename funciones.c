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

void mostrar_instrucciones()
{
    printf("\n===== TEST DE PERSONALIDAD =====\n");
    printf("Responde cada afirmación con un número del %d al %d:\n",
           LIKERT_MIN, LIKERT_MAX);
    printf("  1: Totalmente en desacuerdo\n");
    printf("  2: En desacuerdo\n");
    printf("  3: Neutral\n");
    printf("  4: De acuerdo\n");
    printf("  5: Totalmente de acuerdo\n");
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

void leer_linea_obligatoria(char *destino, int tam)
{
    if (!leer_linea(destino, tam)) {
        printf("\nSe terminó la entrada de datos. El programa de autodestruira en.\n");
        printf("ahora mismo");  // esto hace que si se acaba la entrada, el programa termine correcto
        exit(EXIT_FAILURE);     // no muy necesario, pero por si acaso
    }
}

int leer_entero_en_rango(const char *mensaje, int minimo, int maximo)
{
    char linea[TAM_LINEA];
    int valor;

    while (1) 
    {
        printf("%s", mensaje);
        leer_linea_obligatoria(linea, TAM_LINEA);
        if (convertir_a_entero(linea, &valor) && valor >= minimo && valor <= maximo)
            return valor;
        printf("\nERROR: Entrada invalida\n");
        printf("\nEscribe un número entero entre %d y %d.\n", minimo, maximo);
    }
}

int es_nombre_valido(const char *nombre)
{
    const char *p = nombre;

    if (strchr(nombre, ';') != NULL)
        return 0;
    while (isspace((unsigned char)*p))
        p++;
    return *p != '\0';
}

char *leer_nombre()
{
    char linea[TAM_LINEA];

    while (1) {
        printf("Nombre: ");
        leer_linea_obligatoria(linea, TAM_LINEA);
        if (es_nombre_valido(linea))
            return copiar_cadena(linea);
        printf("Nombre inválido: no puede estar vacío ni contener ';'.\n");
    }
}

int id_existe_en_historial(const char *ruta, int id)
{
    FILE *archivo = fopen(ruta, "r");
    char linea[TAM_LINEA];
    int existe = 0;

    if (archivo == NULL)
        return 0;
    while (!existe && fgets(linea, TAM_LINEA, archivo) != NULL) {
        if (atoi(linea) == id)               /* el atoi se para en el primer ';' wey*/
            existe = 1;
    }
    fclose(archivo);
    return existe;
}

int leer_id_unico(const char *ruta_historial)
{
    int id;

    while (1) {
        id = leer_entero_en_rango("ID de usuario (número): ", ID_MIN, ID_MAX);
        if (!id_existe_en_historial(ruta_historial, id))
            return id;
        printf("Ese ID ya está registrado. Elige otro.\n");
    }
}

void inicializar_usuario(Usuario *usuario)
{
    int *p = usuario->puntajes_categorias;
    int *fin = p + NUM_PUNTAJES;

    usuario->nombre = NULL;
    usuario->edad = 0;
    usuario->id_usuario = 0;
    usuario->perfil_final = NULL;
    while (p < fin) {
        *p = 0;
        p++;
    }
}

int registrar_usuario(Usuario *usuario, const char *ruta_historial)
{
    printf("\n--- Registro de usuario ---\n");
    usuario->nombre = leer_nombre();
    if (usuario->nombre == NULL)
        return 0;
    usuario->edad = leer_entero_en_rango("Edad: ", EDAD_MIN, EDAD_MAX);
    usuario->id_usuario = leer_id_unico(ruta_historial);
    return 1;
}

int capturar_respuesta(const Pregunta *pregunta, int numero, int total)
{
    printf("\nPregunta %d de %d\n%s\n", numero, total, pregunta->enunciado);
    return leer_entero_en_rango("Tu respuesta (1-5): ", LIKERT_MIN, LIKERT_MAX);
}

void aplicar_test(const Pregunta *preguntas, int cantidad, int *respuestas)
{
    int i;

    for (i = 0; i < cantidad; i++)
        *(respuestas + i) = capturar_respuesta(preguntas + i, i + 1, cantidad);
}

void liberar_usuario(Usuario *usuario)
{
    free(usuario->nombre);
    free(usuario->perfil_final);
    usuario->nombre = NULL;
    usuario->perfil_final = NULL;
}