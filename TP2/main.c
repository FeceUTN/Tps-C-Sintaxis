#include <stdio.h>
#include "auxiliar.h"

int main(){
    FILE *f = fopen("breve_historia.txt","r");
    if(!f){
        printf("Error al leer el archivo");
        return -1;
    }

    char linea[1000];
    int cantidadOraciones=0;

    while(fgets(linea,1000,f)){
        linea[strcspn(linea,'\n')]; // reemplazo para no tener el salto de linea
        cantidadOraciones++;

        // Poner todas las funciones de los incisos aca, para que se lea una sola vez el archivo
    }

    fclose(f);

    printf("La cantidad de oraciones en el texto es: %d", cantidadOraciones); //Inciso a
    return 0;
}