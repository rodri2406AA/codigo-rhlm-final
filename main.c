#include "funciones.h"

int main(void)
{
    Pregunta *preguntas = reservar_preguntas(NUM_PREGUNTAS);
    int *respuestas = (int *)malloc(NUM_PREGUNTAS * sizeof(int));
    Usuario usuario;
    int cargadas, estado = 1;                          

    inicializar_usuario(&usuario);
    inicializar_aleatorio();

    {
        cargadas = cargar_preguntas(ARCHIVO_PREGUNTAS, preguntas, NUM_PREGUNTAS);

        if (cargadas != NUM_PREGUNTAS) 
        {
            printf("Error: se esperaban %d preguntas en '%s' y se cargaron %d.\n",
                   NUM_PREGUNTAS, ARCHIVO_PREGUNTAS, cargadas);
        } 
        else if (registrar_usuario(&usuario, ARCHIVO_RESULTADOS)) 
        {
            barajear_preguntas(preguntas, cargadas);
            mostrar_instrucciones();
            aplicar_test(preguntas, cargadas, respuestas);

            calcular_puntajes(preguntas, respuestas, cargadas, usuario.puntajes_categorias);
            calcular_total(usuario.puntajes_categorias);
            usuario.perfil_final = asignar_perfil(usuario.puntajes_categorias);

            mostrar_resultado(&usuario);
            mostrar_descripcion_perfil(&usuario);

            if (guardar_resultado(ARCHIVO_RESULTADOS, &usuario)) 
            {
                printf("\nResultado guardado en '%s'.\n", ARCHIVO_RESULTADOS);
                estado = 0;
            } 
            else 
                printf("\nError: no se pudo guardar en '%s'.\n", ARCHIVO_RESULTADOS);
        }
    }

    liberar_usuario(&usuario);
    liberar_preguntas(preguntas, NUM_PREGUNTAS);
    free(respuestas);
    return estado;
}