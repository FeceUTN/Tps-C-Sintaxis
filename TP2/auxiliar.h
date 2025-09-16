#ifndef AUXILIAR_H_
#define AUXILIAR_H_

#include<stdio.h>
#include<regex.h>

int cantidadOraciones(FILE* f);
int patronConRegex(const char *linea, const char *patron, int flags); 

#endif