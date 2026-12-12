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

void calcular_puntajes(const Pregunta *preguntas, const int *respuestas, int cantidad, int *puntajes)
{
    int i;

    for (i = 0; i < NUM_CATEGORIAS; i++)
        *(puntajes + i) = 0;

    for (i = 0; i < cantidad; i++) 
    {
        int categoria = indice_categoria(preguntas + i);
        if (categoria >= 0)
            *(puntajes + categoria) += *(respuestas + i);
    }
}

void calcular_total(int *puntajes)
{
    int i;
    int suma = 0;

    for (i = 0; i < NUM_CATEGORIAS; i++)
        suma += *(puntajes + i);
    *(puntajes + NUM_CATEGORIAS) = suma;
}

int obtener_maximo(const int *puntajes, int cantidad)
{
    const int *p = puntajes + 1, *fin = puntajes + cantidad;
    int maximo = *puntajes;

    while (p < fin) 
    {
        if (*p > maximo)
            maximo = *p;
        p++;
    }
    return maximo;
}

int contar_categoria_ganadora(const int *puntajes, int cantidad, int maximo)
{
    const int *p = puntajes, *fin = puntajes + cantidad;
    int ganador = 0;

    while (p < fin)
    {
        if (*p == maximo)
            ganador++;
        p++;
    }
    return ganador;
}

const char *nombre_categoria(int indice)
{
    switch (indice) 
    {
        case 0:  return "El Estratega (Analítico)";
        case 1:  return "El Comandante (Líder)";
        case 2:  return "El Comunicador (Social)";
        case 3:  return "El Mediador (Paciente)";
        default: return "Algo salio mal. Contacta al que te hizo la prueba";
    }
}

const char *descripcion_categoria(int indice)
{
    switch (indice) 
    {
        case 0:
            return "Eres una persona lógica, organizada y perfeccionista. "
                   "Te basas en hechos y datos reales.";
        case 1:
            return "Eres decidido, competitivo y directo. Te enfocas en "
                   "objetivos y no temes tomar el mando.";
        case 2:
            return "Eres optimista, expresivo y sociable. Tu energía motiva "
                   "a los demás y disfrutas trabajar en equipo.";
        case 3:
            return "Eres tranquilo, leal y empático. Valoras la estabilidad "
                   "y sabes escuchar a las personas.";
        default:
            return "Algo salio mal. Contacta al que te hizo la prueba"; 
    }
}

char *construir_perfil_mixto(const int *puntajes, int maximo)
{
    char texto[TAM_PERFIL];
    int primero = 1;
    int i;

    strcpy(texto, "Perfil Mixto: ");
    for (i = 0; i < NUM_CATEGORIAS; i++) 
    {
        if (*(puntajes + i) == maximo) {
            if (!primero)
                strcat(texto, " y ");
            strcat(texto, nombre_categoria(i));
            primero = 0;
        }
    }
    return copiar_cadena(texto);
}

char *asignar_perfil(const int *puntajes)
{
    int maximo = obtener_maximo(puntajes, NUM_CATEGORIAS);
    int ganadoras = contar_categoria_ganadora(puntajes, NUM_CATEGORIAS, maximo);
    int i;

    if (ganadoras > 1)
        return construir_perfil_mixto(puntajes, maximo);

    for (i = 0; i < NUM_CATEGORIAS; i++) 
    {
        if (*(puntajes + i) == maximo)
            return copiar_cadena(nombre_categoria(i));
    }
    return NULL;
}

void mostrar_resultado(const Usuario *usuario)
{
    const int *p = usuario->puntajes_categorias;
    int i;

    printf("\n----- RESULTADOS DE %s (ID %d) -----\n",
           usuario->nombre, usuario->id_usuario);
    for (i = 0; i < NUM_CATEGORIAS; i++)
        printf("  %s: %d / %d\n", nombre_categoria(i), *(p + i),
               PUNTAJE_MAX_CATEGORIA);
    printf("  Puntaje total: %d\n", *(p + NUM_CATEGORIAS));
    printf("\nPerfil resultante: %s\n", usuario->perfil_final);
}

void mostrar_descripcion_perfil(const Usuario *usuario)
{
    const int *p = usuario->puntajes_categorias;
    int maximo = obtener_maximo(p, NUM_CATEGORIAS);
    int i;

    for (i = 0; i < NUM_CATEGORIAS; i++) {
        if (*(p + i) == maximo)
            printf("\n%s\n%s\n", nombre_categoria(i), descripcion_categoria(i));
    }
}

int guardar_resultado(const char *ruta, const Usuario *usuario)
{
    FILE *archivo = fopen(ruta, "a");
    const int *p = usuario->puntajes_categorias;

    if (archivo == NULL)
        return 0;
    fprintf(archivo, "%d;%s;%d;%d;%d;%d;%s\n",
            usuario->id_usuario, usuario->nombre,
            *p, *(p + 1), *(p + 2), *(p + 3),
            usuario->perfil_final);
    fclose(archivo);
    return 1;
}

void liberar_usuario(Usuario *usuario)
{
    free(usuario->nombre);
    free(usuario->perfil_final);
    usuario->nombre = NULL;
    usuario->perfil_final = NULL;
}