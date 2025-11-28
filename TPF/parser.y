%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabla_simbolos.h"

int yylex();
void yyerror(const char *s);
extern int yylineno;
extern char *yytext;

/* Estructura para paso de valores en operaciones */
typedef struct {
    TipoDato tipo;
    int val_int;
    char *val_str;
} Registro;

%}

%union {
    int int_val;      
    char *str_val;    
    Registro reg;     
}

%token INICIO FIN LEER ESCRIBIR CONST
%token TIPO_INT TIPO_STRING
%token ASIGNACION PUNTOYCOMA COMA
%token PARENIZQUIERDO PARENDERECHO
%token SUMA RESTA

%token <str_val> ID CONSTANTE_STR
%token <int_val> CONSTANTE_NUM

%type <reg> tipo expresion primaria 
%type <int_val> tipo_declaracion 

%start objetivo

%%

objetivo: programa 
        { printf("\n--- Ejecución Finalizada ---\n"); }
        ;

programa: INICIO listaSentencias FIN
        ;

listaSentencias: sentencia
               | listaSentencias sentencia
               ;

sentencia: 
      /* Asignación */
      ID ASIGNACION expresion PUNTOYCOMA 
      { 
          TipoDato tipoVar = obtener_tipo($1); 
          
          if (tipoVar != $3.tipo) {
              fprintf(stderr, "Error Semántico (Línea %d): Tipo incompatible en asignación a '%s'.\n", yylineno, $1);
              exit(1);
          }
          actualizar_valor($1, $3.val_int, $3.val_str);
      }

    /* Lectura */
    | LEER PARENIZQUIERDO listaIdentificadoresLeer PARENDERECHO PUNTOYCOMA

    /* Escritura */
    | ESCRIBIR PARENIZQUIERDO listaExpresionesEscribir PARENDERECHO PUNTOYCOMA
      { printf("\n"); }

    /* Declaración */
    | tipo_declaracion ID PUNTOYCOMA
      { 
          TipoDato t = ($1 == 1) ? T_INT : T_STRING; 
          insertar_simbolo($2, t);
      }

    /* Definición de Constante */
    | CONST tipo_declaracion ID ASIGNACION expresion PUNTOYCOMA
      { 
          TipoDato t = ($2 == 1) ? T_INT : T_STRING;
          if (t != $5.tipo) {
             fprintf(stderr, "Error Semántico: Tipo de constante incorrecto.\n");
             exit(1);
          }
          insertar_simbolo($3, t);
          actualizar_valor($3, $5.val_int, $5.val_str);
      }
    ;

tipo_declaracion: TIPO_INT { $$ = 1; }
                | TIPO_STRING { $$ = 2; }
                ;

/* Reglas auxiliares para LEER */
listaIdentificadoresLeer: ID
    {
        TipoDato t = obtener_tipo($1);
        printf("Ingrese valor para '%s': ", $1);
        if (t == T_INT) {
            int val;
            if(scanf("%d", &val) != 1) { fprintf(stderr, "Error: Se esperaba entero.\n"); exit(1); }
            actualizar_valor($1, val, NULL);
        } else {
            char buffer[256];
            scanf("%255s", buffer);
            actualizar_valor($1, 0, buffer);
        }
    }
    | listaIdentificadoresLeer COMA ID
    {
        TipoDato t = obtener_tipo($3);
        printf("Ingrese valor para '%s': ", $3);
        if (t == T_INT) {
            int val;
            if(scanf("%d", &val) != 1) { fprintf(stderr, "Error: Se esperaba entero.\n"); exit(1); }
            actualizar_valor($3, val, NULL);
        } else {
            char buffer[256];
            scanf("%255s", buffer);
            actualizar_valor($3, 0, buffer);
        }
    }
    ;

/* Reglas auxiliares para ESCRIBIR */
listaExpresionesEscribir: expresion
    {
        if ($1.tipo == T_INT) printf("%d ", $1.val_int);
        else printf("%s ", $1.val_str);
    }
    | listaExpresionesEscribir COMA expresion
    {
        if ($3.tipo == T_INT) printf("%d ", $3.val_int);
        else printf("%s ", $3.val_str);
    }
    ;

expresion: primaria { $$ = $1; }
         | expresion SUMA primaria 
           { 
               if ($1.tipo != T_INT || $3.tipo != T_INT) {
                   fprintf(stderr, "Error: Suma invalida (requiere enteros).\n");
                   exit(1);
               }
               $$.tipo = T_INT;
               $$.val_int = $1.val_int + $3.val_int;
               $$.val_str = NULL;
           }
         | expresion RESTA primaria
           {
               if ($1.tipo != T_INT || $3.tipo != T_INT) {
                   fprintf(stderr, "Error: Resta invalida (requiere enteros).\n");
                   exit(1);
               }
               $$.tipo = T_INT;
               $$.val_int = $1.val_int - $3.val_int;
               $$.val_str = NULL;
           }
         ;

primaria: ID 
          { 
              Simbolo *s = buscar_simbolo($1);
              if (!s) { fprintf(stderr, "Error: Variable '%s' no declarada.\n", $1); exit(1); }
              
              $$.tipo = s->tipo;
              $$.val_int = s->valor_int;
              $$.val_str = s->valor_str ? strdup(s->valor_str) : NULL;
          }
        | CONSTANTE_NUM 
          { 
              $$.tipo = T_INT; 
              $$.val_int = $1; 
              $$.val_str = NULL; 
          }
        | CONSTANTE_STR 
          { 
              $$.tipo = T_STRING; 
              $$.val_int = 0; 
              $$.val_str = $1; 
          }
        | PARENIZQUIERDO expresion PARENDERECHO 
          { $$ = $2; }
        ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error de sintaxis en linea %d: %s\n", yylineno, s);
    exit(1);
}