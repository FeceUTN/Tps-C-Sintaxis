#ifndef GRAMATICAS_H_
#define GRAMATICAS_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define LEN 25

typedef struct produccion
{
    char izq;
    char* der;
    struct produccion* next;
} produccion;

typedef struct gramatica
{
    char* terminales;
    char* noTerminales;
    produccion* producciones;
    char axioma;
} gramatica;


gramatica* crearGramatica();
char* leerString();
produccion* crearProduccion();
void agregarProduccion(gramatica* g, produccion* p);
void printGramatica(gramatica* g);
void printCharAChar(char* string);
void printProducc(produccion* p);
void limpiarBuffer();
void mallocCheck(void* ptr);

bool validarGramatica(gramatica* una_gramatica);
bool esProduccionRegular(produccion* produccion);
bool esTerminal(char c);
bool esNoTerminal(char c);
bool tieneEpsilon(produccion* produccion);
bool estaEnProduccionEpsilon(char* produccionesEpsilon,char noTerminal);

void generarPalabraAleatoria(gramatica* g);
void buscarProducciones(char noTerminal, gramatica* g, produccion** lista[], int* cantidad);
void reemplazarUnaVez(char* cadena, char noTerminal, char* reemplazo);

#endif