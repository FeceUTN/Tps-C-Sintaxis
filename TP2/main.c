#include <stdio.h>
#include <string.h>
#include "auxiliar.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    FILE *archivo = fopen("breve_historia.txt", "r");

    if (!archivo)
    {
        printf("Error al leer el archivo");
        return -1;
    }   

    char oracion[4096];
    int cantidadOraciones = 0;

    int cantidadOraciones_peronismo = 0;
    int total_peronismo = 0;

    int cantidadOraciones_radicalismi = 0;
    int total_radicalismo = 0;

    while (fgets(oracion, sizeof(oracion), archivo))
    {
        char *oraciones_parrafos = strtok(oracion, ".!?");
        // char *oraciones_parrafos = procesarOracion(oracion);
        while (oraciones_parrafos != NULL)
        {
            if (strlen(oraciones_parrafos) > 0)
            {
                cantidadOraciones++;

                inciso_b(oraciones_parrafos);

                inciso_c(oraciones_parrafos);

                inciso_d(oraciones_parrafos);

                inciso_e(oraciones_parrafos);

                inciso_f(oraciones_parrafos, &cantidadOraciones_peronismo, &total_peronismo);

                inciso_g(oraciones_parrafos, &cantidadOraciones_radicalismi, &total_radicalismo);

                inciso_h(oraciones_parrafos);

                inciso_i(oraciones_parrafos);

                inciso_j(oraciones_parrafos);
            }

            oraciones_parrafos = strtok(NULL, ".!?");
        }
    }

    fclose(archivo);

    printf("La cantidad de oraciones en el texto es: %d\n", cantidadOraciones); // Inciso a
    printf("La cantidad de oraciones que contienen la palabra 'Peronismo' es: %d\n", cantidadOraciones_peronismo); // Inciso f
    printf("El total de veces que aparece la palabra 'Peronismo' es: %d\n", total_peronismo); // Inciso g
    printf("La cantidad de oraciones que contienen la palabra 'Radicalismo' es: %d\n", cantidadOraciones_radicalismi); // Inciso h
    printf("El total de veces que aparece la palabra 'Radicalismo' es: %d\n", total_radicalismo); // Inciso i

    imprimirResultados();

    return 0;
}