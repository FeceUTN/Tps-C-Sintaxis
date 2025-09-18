#ifndef AUXILIAR_H_
#define AUXILIAR_H_

#include <stdio.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

int patronConRegex(const char *linea, const char *patron, int flags);
int contarApariciones(char *cadena, char *subcadena, int flags);
void reemplazarPuntos(char *linea, char origen, char destino);
char *procesarOracion(char *texto);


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