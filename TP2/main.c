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

    int cantidadOraciones_peronismo=0;
    int total_peronismo=0;

    int cantidadOraciones_radicalismi=0;
    int total_radicalismo=0;

    while(fgets(oracion,sizeof(oracion),f)){

        char * oraciones_parrafos = strtok(oracion, ".!?");
        
        while(oraciones_parrafos!=NULL){
            if(strlen(oraciones_parrafos)>0){
                cantidadOraciones++;
            // Poner todas las funciones de los incisos aca, para que se lea una sola vez el archivo
                inciso_b(oraciones_parrafos);

                inciso_c(oraciones_parrafos);   
    
                inciso_d(oraciones_parrafos);

                inciso_e(oraciones_parrafos); 
                
                inciso_f(oraciones_parrafos,&cantidadOraciones_peronismo,&total_peronismo);

                }
            }
            oraciones_parrafos=strtok(NULL,".");
        }

    fclose(f);

    printf("La cantidad de oraciones en el texto es: %d", cantidadOraciones); //Inciso a
    return 0;
}