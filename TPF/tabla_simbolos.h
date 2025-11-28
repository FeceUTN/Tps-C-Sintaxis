#ifndef TABLA_SIMBOLOS_H
#define TABLA_SIMBOLOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    TIPO_DESCONOCIDO = 0,
    T_INT,
    T_STRING
} TipoDato;

typedef struct Simbolo {
    char *nombre;
    TipoDato tipo;
    int valor_int;    
    char *valor_str;   
    struct Simbolo *siguiente;
} Simbolo;

typedef struct {
    TipoDato tipo;
    int val_int;
    char *val_str;
} Registro;

Simbolo* buscar_simbolo(const char *nombre);
void insertar_simbolo(const char *nombre, TipoDato tipo);
TipoDato obtener_tipo(const char *nombre);
void actualizar_valor(const char *nombre, int val_i, char *val_s);
void liberar_tabla();

#endif // TABLA_SIMBOLOS_H