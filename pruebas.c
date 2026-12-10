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

static void llenar_pregunta(Pregunta *p, int id, const char *categoria, const char *enunciado)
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

static void prueba_descartar_resto_linea()
{
    int siguiente;

    printf("\n---descartar_resto_linea---\n");
    simular_entrada("resto de la linea\nX\n");
    descartar_resto_linea();
    siguiente = getchar();
    printf(" Salida esperada: X | Salida: %c\n", siguiente);
}

static void prueba_inicializar_aleatorio()
{
    printf("\n---inicializar_aleatorio---\n");
    inicializar_aleatorio();
    printf("  rand()  Salida esperada un número mayor o igual a 0 | Salida: %d\n", rand());
}

static void prueba_reservar_preguntas()
{
    Pregunta *p = reservar_preguntas(3);

    printf("\n---reservar_preguntas---\n");
    printf("  puntero es NULL?      Salida esperada: 0 | Salida: %d\n", p == NULL);
    printf("  enunciado es NULL?    Salida esperada: 1 | Salida: %d\n",
           (p + 2)->enunciado == NULL);
    printf("  categoria es NULL?    Salida esperada: 1 | Saliad: %d\n",
           (p + 2)->categoria == NULL);
    free(p);
}

static void prueba_parsear_pregunta()
{
    Pregunta p;
    int resultado;

    printf("\n---parsear_pregunta----\n");

    resultado = parsear_pregunta("7;2;Disfruto conocer gente", &p);
    printf("  \"7;2;Disfruto conocer gente\"\n");
    printf("    retorno    esperado: 1 | obtenido: %d\n", resultado);
    printf("    id         esperado: 7 | obtenido: %d\n", p.id_pregunta);
    printf("    categoria  esperado: [2] | obtenido: [%s]\n", p.categoria);
    printf("    enunciado  esperado: [Disfruto conocer gente] | obtenido: [%s]\n",
           p.enunciado);
    free(p.categoria);
    free(p.enunciado);

    resultado = parsear_pregunta("1;0;a; b", &p);
    printf("  \"1;0;a; b\" (el enunciado trae un ';')\n");
    printf("    retorno    esperado: 1 | Salida: %d\n", resultado);
    printf("    enunciado  esperado: [a; b] | Salida: [%s]\n", p.enunciado);
    free(p.categoria);
    free(p.enunciado);

    resultado = parsear_pregunta("sin separadores", &p);
    printf("  \"sin separadores\"  retorno esperado: 0 | Salida: %d\n", resultado);

    resultado = parsear_pregunta("1;solo un separador", &p);
    printf("  \"1;solo un separador\"  retorno esperado: 0 | Salida: %d\n", resultado);
}

static void prueba_cargar_preguntas()
{
    Pregunta *p = reservar_preguntas(5);
    int cargadas;

    printf("\n---cargar_preguntas---\n");
    escribir_archivo(TMP_PREGUNTAS,
                     "1;0;Analizo datos\n2;1;Tomo el control\n\n3;3;Soy buen oyente\n");

    cargadas = cargar_preguntas(TMP_PREGUNTAS, p, 5);
    printf("  preguntas cargadas (hay una línea vacía)  esperado: 3 | obtenido: %d\n",
           cargadas);
    printf("  tercera pregunta, id         esperado: 3 | obtenido: %d\n",
           (p + 2)->id_pregunta);
    printf("  tercera pregunta, categoria  esperado: [3] | obtenido: [%s]\n",
           (p + 2)->categoria);
    printf("  tercera pregunta, enunciado  esperado: [Soy buen oyente] | obtenido: [%s]\n",
           (p + 2)->enunciado);

    cargadas = cargar_preguntas("no_existe.tmp", p, 5);
    printf("  archivo que no existe        esperado: -1 | obtenido: %d\n", cargadas);
    liberar_preguntas(p, 5);
}

static void prueba_intercambiar_preguntas()
{
    Pregunta a;
    Pregunta b;

    printf("\n[intercambiar_preguntas]\n");
    llenar_pregunta(&a, 1, "0", "uno");
    llenar_pregunta(&b, 2, "1", "dos");
    intercambiar_preguntas(&a, &b);
    printf("  a.id         esperado: 2 | obtenido: %d\n", a.id_pregunta);
    printf("  a.enunciado  esperado: [dos] | obtenido: [%s]\n", a.enunciado);
    printf("  b.id         esperado: 1 | obtenido: %d\n", b.id_pregunta);
    printf("  b.enunciado  esperado: [uno] | obtenido: [%s]\n", b.enunciado);
    free(a.categoria);
    free(a.enunciado);
    free(b.categoria);
    free(b.enunciado);
}

static void prueba_barajear_preguntas()
{
    Pregunta *p = reservar_preguntas(NUM_PREGUNTAS);
    int i;

    printf("\n---barajear_preguntas---\n");
    for (i = 0; i < NUM_PREGUNTAS; i++)
        llenar_pregunta(p + i, i + 1, "0", "x");

    inicializar_aleatorio();
    barajear_preguntas(p, NUM_PREGUNTAS);

    printf("  esperado: los números del 1 al 12, sin repetir y en desorden\n");
    printf("  obtenido: ");
    for (i = 0; i < NUM_PREGUNTAS; i++)
        printf("%d ", (p + i)->id_pregunta);
    printf("\n");
    liberar_preguntas(p, NUM_PREGUNTAS);
}

static void prueba_indice_categoria()
{
    Pregunta p;

    printf("\n---indice_categoria---\n");
    llenar_pregunta(&p, 1, "2", "x");
    printf("  categoria \"2\"    esperado: 2 | obtenido: %d\n", indice_categoria(&p));
    free(p.categoria);

    p.categoria = copiar_cadena("9");
    printf("  categoria \"9\"    esperado: -1 | obtenido: %d\n", indice_categoria(&p));
    free(p.categoria);

    p.categoria = copiar_cadena("abc");
    printf("  categoria \"abc\"  esperado: -1 | obtenido: %d\n", indice_categoria(&p));
    free(p.categoria);
    free(p.enunciado);
}

static void prueba_liberar_preguntas()
{
    Pregunta *p = reservar_preguntas(2);

    printf("\n---liberar_preguntas---\n");
    llenar_pregunta(p, 1, "0", "x");
    llenar_pregunta(p + 1, 2, "1", "y");
    printf("  esperado: termina sin errores\n");
    liberar_preguntas(p, 2);
    liberar_preguntas(NULL, 0);
    printf("  obtenido: terminó sin errores (también con NULL)\n");
}

static void prueba_leer_linea()
{
    char linea[TAM_LINEA];
    int resultado;

    printf("\n---leer_linea---\n");
    simular_entrada("hola mundo\n");

    resultado = leer_linea(linea, TAM_LINEA);
    printf("  retorno  esperado: 1 | Salida: %d\n", resultado);
    printf("  texto    esperado: [hola mundo] | Salida: [%s]\n", linea);

    resultado = leer_linea(linea, TAM_LINEA);
    printf("  sin más entrada, retorno  esperado: 0 | Salida: %d\n", resultado);
}

static void prueba_leer_linea_obligatoria()
{
    char linea[TAM_LINEA];

    printf("\n---leer_linea_obligatoria---\n");
    simular_entrada("dato\n");
    leer_linea_obligatoria(linea, TAM_LINEA);
    printf("  texto  esperado: [dato] | Salida: [%s]\n", linea);
}

static void prueba_leer_entero_en_rango()
{
    int valor;

    printf("\n---leer_entero_en_rango---\n");

    printf("  entrada: abc, 0, 6, 3  (rango 1-5)\n");
    simular_entrada("abc\n0\n6\n3\n");
    valor = leer_entero_en_rango("    Valor: ", 1, 5);
    printf("  esperado: 3 | Salida: %d\n", valor);

    printf("  entrada: 1  (límite inferior)\n");
    simular_entrada("1\n");
    valor = leer_entero_en_rango("    Valor: ", 1, 5);
    printf("  esperado: 1 | Salida: %d\n", valor);

    printf("  entrada: 5  (límite superior)\n");
    simular_entrada("5\n");
    valor = leer_entero_en_rango("    Valor: ", 1, 5);
    printf("  esperado: 5 | Salida: %d\n", valor);
}

static void prueba_es_nombre_valido()
{
    printf("\n---es_nombre_valido---  PD: (1 = válido, 0 = inválido)\n");
    printf("  \"Rodrigo\"  esperado: 1 | Salida: %d\n", es_nombre_valido("Rodrigo"));
    printf("  \"\"         esperado: 0 | Salida: %d\n", es_nombre_valido(""));
    printf("  \"   \"      esperado: 0 | Salida: %d\n", es_nombre_valido("   "));
    printf("  \"a;b\"      esperado: 0 | Salida: %d\n", es_nombre_valido("a;b"));
}

static void prueba_leer_nombre()
{
    char *nombre;

    printf("\n---leer_nombre---\n");
    printf("  entrada: (espacios), a;b, Byron\n");
    simular_entrada("   \na;b\nByron\n");
    nombre = leer_nombre();
    printf("  esperado: [Byron] | Salida: [%s]\n", nombre);
    free(nombre);
}

static void prueba_id_existe_en_historial()
{
    printf("\n---id_existe_en_historial---  PD: (el archivo con los IDs 5 y 15)\n");
    escribir_archivo(TMP_HISTORIAL, "5;Ana;1;2;3;4;X\n15;Luis;1;2;3;4;Y\n");
    printf("  ID 5                esperado: 1 | Salida: %d\n",
           id_existe_en_historial(TMP_HISTORIAL, 5));
    printf("  ID 15               esperado: 1 | Salida: %d\n",
           id_existe_en_historial(TMP_HISTORIAL, 15));
    printf("  ID 1 (no es el 15)  esperado: 0 | Salida: %d\n",
           id_existe_en_historial(TMP_HISTORIAL, 1));
    printf("  archivo inexistente esperado: 0 | Salida: %d\n",
           id_existe_en_historial("no_existe.tmp", 5));
}

static void prueba_leer_id_unico()
{
    int id;

    printf("\n---leer_id_unico----  (el ID 5 ya existe)\n");
    escribir_archivo(TMP_HISTORIAL, "5;Ana;1;2;3;4;X\n");
    printf("  entrada: 5, 8\n");
    simular_entrada("5\n8\n");
    id = leer_id_unico(TMP_HISTORIAL);
    printf("  esperado: 8 | obtenido: %d\n", id);
}

static void prueba_inicializar_usuario()
{
    Usuario u;
    const int *p;
    int i;

    printf("\n---inicializar_usuario---  PD-(antes esta con basura)\n");
    u.edad = 99;
    u.id_usuario = 99;
    llenar_puntajes(u.puntajes_categorias, 9, 9, 9, 9);
    *(u.puntajes_categorias + 4) = 9;
    inicializar_usuario(&u);

    printf("  nombre es NULL?        esperado: 1 | Salida: %d\n", u.nombre == NULL);
    printf("  perfil_final es NULL?  esperado: 1 | Salida: %d\n", u.perfil_final == NULL);
    printf("  edad                   esperado: 0 | Salida: %d\n", u.edad);
    printf("  id_usuario             esperado: 0 | Salida: %d\n", u.id_usuario);
    printf("  puntajes  esperado: 0 0 0 0 0 | Salida: ");
    p = u.puntajes_categorias;
    for (i = 0; i < NUM_PUNTAJES; i++)
        printf("%d ", *(p + i));
    printf("\n");
}

static void prueba_registrar_usuario()
{
    Usuario u;
    int resultado;

    printf("\n---registrar_usuario---  (el ID 5 ya esta)\n");
    escribir_archivo(TMP_HISTORIAL, "5;Ana;1;2;3;4;X\n");
    printf("  entrada: Ana, 20, 5, 9\n");
    simular_entrada("Ana\n20\n5\n9\n");
    inicializar_usuario(&u);
    resultado = registrar_usuario(&u, TMP_HISTORIAL);

    printf("  retorno  esperado: 1 | Salida: %d\n", resultado);
    printf("  nombre   esperado: [Ana] | Salida: [%s]\n", u.nombre);
    printf("  edad     esperado: 20 | Salida: %d\n", u.edad);
    printf("  id       esperado: 9 | Salida: %d\n", u.id_usuario);
    liberar_usuario(&u);
}

static void prueba_mostrar_instrucciones()
{
    printf("\n---mostrar_instrucciones---\n");
    printf("  esperado: título y la escala del 1 al 5\n");
    printf("  Salida:\n");
    mostrar_instrucciones();
}

static void prueba_capturar_respuesta()
{
    Pregunta p;
    int respuesta;

    printf("\n----capturar_respuesta---\n");
    llenar_pregunta(&p, 1, "0", "Pregunta de prueba");
    printf("  entrada: 9, abc, 4\n");
    simular_entrada("9\nabc\n4\n");
    respuesta = capturar_respuesta(&p, 1, 12);
    printf("  esperado: 4 | Salida: %d\n", respuesta);
    free(p.categoria);
    free(p.enunciado);
}

static void prueba_aplicar_test()
{
    Pregunta *p = reservar_preguntas(3);
    int *respuestas = (int *)malloc(3 * sizeof(int));

    printf("\n[aplicar_test]\n");
    llenar_pregunta(p, 1, "0", "a");
    llenar_pregunta(p + 1, 2, "1", "b");
    llenar_pregunta(p + 2, 3, "2", "c");
    printf("  entrada: 1, 2, 3\n");
    simular_entrada("1\n2\n3\n");
    aplicar_test(p, 3, respuestas);
    printf("  respuestas  esperado: 1 2 3 | Salida: %d %d %d\n",
           *respuestas, *(respuestas + 1), *(respuestas + 2));
    free(respuestas);
    liberar_preguntas(p, 3);
}

// ---------------------- main prueba -----------------//
int main()
{
    /*prueba_copiar_cadena();
    prueba_quitar_salto_linea();
    prueba_convertir_a_entero();
    prueba_descartar_resto_linea();
    prueba_inicializar_aleatorio();*/
    
    /*prueba_reservar_preguntas();
    prueba_parsear_pregunta();
    prueba_cargar_preguntas();
    prueba_intercambiar_preguntas();
    prueba_barajear_preguntas();
    prueba_indice_categoria();
    prueba_liberar_preguntas();*/
    
    /*prueba_leer_linea();
    prueba_leer_linea_obligatoria();
    prueba_leer_entero_en_rango();
    prueba_es_nombre_valido();
    prueba_leer_nombre();
    prueba_id_existe_en_historial();
    prueba_leer_id_unico();
    prueba_inicializar_usuario();
    prueba_registrar_usuario();
    prueba_mostrar_instrucciones();
    prueba_capturar_respuesta();
    prueba_aplicar_test();*/
    return 0;
}
