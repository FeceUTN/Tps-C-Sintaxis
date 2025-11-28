#include "tabla_simbolos.h"

Simbolo *tabla = NULL; 

Simbolo* buscar_simbolo(const char *nombre) {
    Simbolo *actual = tabla;
    while (actual != NULL) {
        if (strcmp(actual->nombre, nombre) == 0) {
            return actual;
        }
        actual = actual->siguiente;
    }
    return NULL;
}

void insertar_simbolo(const char *nombre, TipoDato tipo) {
    if (buscar_simbolo(nombre) != NULL) {
        fprintf(stderr, "Error Semántico: La variable '%s' ya fue declarada previamente.\n", nombre);
        exit(1);
    }

    Simbolo *nuevo = (Simbolo *)malloc(sizeof(Simbolo));
    if (!nuevo) {
        fprintf(stderr, "Error fatal: Sin memoria.\n");
        exit(1);
    }

    nuevo->nombre = strdup(nombre);
    nuevo->tipo = tipo;
    nuevo->valor_str = NULL;
    nuevo->valor_int = 0;
    
    nuevo->siguiente = tabla;
    tabla = nuevo;
}

TipoDato obtener_tipo(const char *nombre) {
    Simbolo *s = buscar_simbolo(nombre);
    if (s == NULL) {
        fprintf(stderr, "Error Semántico: Uso de variable no declarada '%s'.\n", nombre);
        exit(1);
    }
    return s->tipo;
}

void actualizar_valor(const char *nombre, int val_i, char *val_s) {
    Simbolo *s = buscar_simbolo(nombre);
    if (s == NULL) {
        fprintf(stderr, "Error Semántico: Uso de variable no declarada '%s'.\n", nombre);
        exit(1);
    }
    if (s->tipo == T_INT) {
        s->valor_int = val_i;
    } else if (s->tipo == T_STRING) {
        if (s->valor_str != NULL) free(s->valor_str);
        if(val_s != NULL) {
            s->valor_str = strdup(val_s);
        } else {
            s->valor_str = NULL;
        }
    }
}

void liberar_tabla() {
    Simbolo *actual = tabla;
    while (actual != NULL) {
        Simbolo *temp = actual;
        actual = actual->siguiente;
        
        free(temp->nombre);
        if (temp->valor_str != NULL) free(temp->valor_str);
        
        free(temp);
    }
    tabla = NULL;
}