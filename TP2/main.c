#include <stdio.h>
#include <string.h>
#include "auxiliar.h"

int main(){
    FILE *f = fopen("breve_historia.txt","r");
    if(!f){
        printf("Error al leer el archivo");
        return -1;
    }

    char oracion[4096];
    int cantidadOraciones=0;

    while(fgets(oracion,sizeof(oracion),f)){

        char * oraciones_parrafos = strtok(oracion, ".!?");
        
        while(oraciones_parrafos!=NULL){
            if(strlen(oraciones_parrafos)>0){
                cantidadOraciones++;
                 // Poner todas las funciones de los incisos aca, para que se lea una sola vez el archivo
                // Inciso b
                if(patronConRegex(oraciones_parrafos, "independencia",REG_ICASE|REG_EXTENDED)){
                    printf("independencia: %s. \n", oraciones_parrafos);
                }

                // Inciso c
                if (patronConRegex(oraciones_parrafos, "^ *El.*$", REG_EXTENDED)) {
                    printf("Empieza con El: %s.\n", oraciones_parrafos);
                }   
    
                // Inciso d
                if(patronConRegex(oraciones_parrafos, "Sarmiento", REG_EXTENDED)){
                    printf("Sarmiento: %s. \n", oraciones_parrafos);
                }

                // Inciso e
                if(patronConRegex(oraciones_parrafos, "(Sarmiento.*escuela|escuela.*Sarmiento)", REG_EXTENDED|REG_ICASE)){
                    printf("Sarmiento + escuela: %s.\n", oraciones_parrafos);
                }    
            }
            oraciones_parrafos=strtok(NULL,".");
        }
    }

    fclose(f);

    printf("La cantidad de oraciones en el texto es: %d", cantidadOraciones); //Inciso a
    return 0;
}