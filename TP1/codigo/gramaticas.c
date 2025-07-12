#include "gramaticas.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

//--------------------------Punto 1--------------------------
gramatica* crearGramatica(){
    gramatica* g = malloc(sizeof(gramatica));
    mallocCheck(g);

    printf("Simbolos terminales\n");
    g->terminales = leerString(); // Se ingresa todo junto como string, ej: "STUV"
    printf("Simbolos no terminales\n");
    g->noTerminales = leerString(); // Idem
    printf("Axioma: ");
    g->axioma = getchar();
    limpiarBuffer();
    printf("Producciones\n");
    g->producciones = NULL;
    produccion* produc = malloc(sizeof(produccion));
    mallocCheck(produc);

    while((produc = crearProduccion()) != NULL){
        agregarProduccion(g, produc);
    }
    return g;

}

char* leerString(){
    char c;
    char* cadena = malloc(LEN);
    mallocCheck(cadena);
    int i = 0;

    printf("Ingrese caracter/es: ");
    while ((c= getchar()) != '\n' && c != EOF && i < LEN -1){
        cadena[i++] = c;
    }
    cadena[i] = '\0';

    printf("Se ingreso: %s \n", cadena);
    printf("\n");
    return cadena;
}

produccion* crearProduccion(){
    produccion* p = malloc(sizeof(produccion));
    mallocCheck(p);

    printf("Lado izquierdo (0 para terminar): "); //Si se les ocurre una manera mas elegante de hacer esto haganlo
    p->izq = getchar();
    limpiarBuffer();

    if(p->izq == '0'){
        free(p);
        printf("\n");
        return NULL;
    }

    printf("Lado derecho: \n");
    p->der = leerString();
    p->next = NULL;

    return p;
}
void agregarProduccion(gramatica* g, produccion* p){
    if(g->producciones == NULL){g->producciones = p;}
    else{
        produccion* actual = g->producciones;
        while(actual->next != NULL){
            actual = actual->next;
        }
        actual->next = p;
    }
}

void printGramatica(gramatica* g){
    printf("Gramatica: \n");
    printf("G = ({");
    printCharAChar(g->noTerminales);
    printf("}, {");
    printCharAChar(g->terminales);
    printf("}, {");
    printProducc(g->producciones);
    printf("}, ");
    printf("%c)", g->axioma);
}
void printCharAChar(char* string){
    for(int i = 0; string[i] != '\0'; i++){
        if(i > 0) printf(", ");
        printf("%c", string[i]);
    }
}

void printProducc(produccion* p){
    produccion* aux = p;
    int primero = 1;

    while(aux != NULL){
        if(!primero) printf(", ");
        primero = 0;

        printf("%c -> %s", aux->izq, aux->der);

        aux = aux->next;
    }
}

void mallocCheck(void* ptr){
    if(ptr == NULL){
        printf("Error: Malloc");
        abort();
    }
}
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//--------------------------Punto 2--------------------------

bool validarGramatica(gramatica* una_gramatica){ // Se valida si es una gramatica regular
    if(una_gramatica == NULL) return false; // Verifica si la 4-upla es nula
    
    produccion* producciones = una_gramatica->producciones;
    char producciones_epsilon[27];
    int i=0;

    while(producciones != NULL){
        if(!esProduccionRegular(producciones)){
            return false;
        }
        if(tieneEpsilon(producciones)){
            producciones_epsilon[i] = producciones->izq;
            i++;
        }
        producciones = producciones->next; 
    }
    producciones_epsilon[i] = '\0';

    produccion* producciones_seg = una_gramatica->producciones;
    while (producciones_seg != NULL) {
        char* ladoDer = producciones_seg->der;
            for (int j = 0; ladoDer[j] != '\0'; j++) {
                char c = ladoDer[j];
                if (esNoTerminal(c) && estaEnProduccionEpsilon(producciones_epsilon,c)) {
                    return false;
                }
            }
        producciones_seg = producciones_seg->next;
    }

    return true;
}

bool esProduccionRegular(produccion* produccion){

    if(produccion == NULL){ // no puede estar la 4-upla vacia
        return false;
    }

    char izq = produccion->izq; 
    char* der = produccion->der; 

    if(!esNoTerminal(izq)){ //Si el lado izquierdo no es un no-terminal, no es una produccion regular
        return false;
    }

    int longitudDerecha = strlen(der); // Para verificar que solo llegue a maximo 2 caracteres

    switch(longitudDerecha){
        case 0: //Palabra vacia
            return true;
        case 1:
            return esTerminal(der[0]); // Como es de un caracter, debe ser terminal
        case 2:
            return esTerminal(der[0]) && esNoTerminal(der[1]); //Como son 2, el primero debe ser noTerminal y el segundo terminal
        default: //el resto no cumple
            return false;
    }
}

bool esTerminal(char c){
    return islower(c);
}

bool esNoTerminal(char c){
    return isupper(c);
}

bool tieneEpsilon(produccion* produccion){
    if(produccion ==NULL) return false;
    char* ladoDer = produccion->der;
    return ladoDer[0]=='\0';
}

bool estaEnProduccionEpsilon(char* produccionesEpsilon,char noTerminal){
    for(int i=0;produccionesEpsilon[i]!='\0';i++){
        if(produccionesEpsilon[i] == noTerminal) return true;
    }
    return false;
}

//--------------------------Punto 3--------------------------

void generarPalabraAleatoria(gramatica* g) {
    char cadena[100] = {0};
    cadena[0] = g->axioma;
    cadena[1] = '\0';

    printf("Derivación: %s\n", cadena);

    srand(time(NULL)); // Para generar aleatoridad segun el tiempo

    while (1) {
        int modificada = 0;
        for (int i = 0; cadena[i] != '\0'; i++) {
            char simbolo = cadena[i];
            if (esNoTerminal(simbolo)) {
                // Buscar producciones
                produccion* posibles[20];
                int cantidad = 0;
                buscarProducciones(simbolo, g, posibles, &cantidad);

                if (cantidad == 0) {
                    printf("Error: no hay producción para %c\n", simbolo);
                    return;
                }

                int elegido = rand() % cantidad;
                reemplazarUnaVez(cadena, simbolo, posibles[elegido]->der);
                printf(" => %s\n", cadena);
                modificada = 1;
                break; // Solo se reemplaza un no terminal por paso
            }
        }
        if (!modificada) break; // No hay más no terminales
    }

    printf("Palabra generada: %s\n", cadena);
}

void buscarProducciones(char noTerminal, gramatica* g, produccion** lista[], int* cantidad) {
    *cantidad = 0;
    produccion* p = g->producciones;
    while (p != NULL) {
        if (p->izq == noTerminal) {
            (*lista)[*cantidad] = p;
            (*cantidad)++;
        }
        p = p->next;
    }
}

void reemplazarUnaVez(char* cadena, char noTerminal, char* reemplazo) {
    char nueva[100] = {0};
    int i = 0, j = 0;
    int reemplazado = 0;

    while (cadena[i] != '\0') {
        if (!reemplazado && cadena[i] == noTerminal) {
            for (int k = 0; reemplazo[k] != '\0'; k++) {
                nueva[j++] = reemplazo[k];
            }
            reemplazado = 1;
        } else {
            nueva[j++] = cadena[i];
        }
        i++;
    }
    nueva[j] = '\0';
    strcpy(cadena, nueva);
}