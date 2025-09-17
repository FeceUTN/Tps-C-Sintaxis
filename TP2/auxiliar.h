#ifndef AUXILIAR_H_
#define AUXILIAR_H_

#include<stdio.h>
#include<regex.h>

int cantidadOraciones(FILE* f);
int patronConRegex(const char *linea, const char *patron, int flags); 
int contarApariciones(char *cadena,char *subcadena, int flags);

void inciso_b(char* oracion);
void inciso_c(char* oracion);
void inciso_d(char* oracion);
void inciso_e(char* oracion);
void inciso_f(char*oracion,int *contador_oracion, int *contador_total);
void inciso_g(char*oracion,int *contador_oracion, int *contador_total);

#endif