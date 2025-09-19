#ifndef AUXILIAR_H_
#define AUXILIAR_H_

#include <stdio.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

typedef struct Nodo {
    char *texto;
    struct Nodo *sig;
} Nodo;

typedef enum{
    B = 0,
    C = 1,
    D = 2,
    H = 3,
    I = 4,
    J = 5,
} Incisos;

int patronConRegex(const char *linea, const char *patron, int flags);
int contarApariciones(char *cadena, char *subcadena, int flags);
void reemplazarPuntos(char *linea, char origen, char destino);
char *procesarOracion(char *texto);

void agregarResultado(int inciso, const char *oracion);
void imprimirResultados();

void inciso_b(char *oracion);
void inciso_c(char *oracion);
void inciso_d(char *oracion);
void inciso_e(char *oracion);
void inciso_f(char *oracion, int *contador_oracion, int *contador_total);
void inciso_g(char *oracion, int *contador_oracion, int *contador_total);
void inciso_h(char *oracion);
void inciso_i(char *oracion);
void inciso_j(char *oracion);

#endif