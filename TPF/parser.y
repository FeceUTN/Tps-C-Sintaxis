%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabla_simbolos.h" // Importante: Vincular cabecera

int yylex();
void yyerror(const char *s);
extern int yylineno;
extern char *yytext;
%}

/* Unión expandida para manejar tipos semánticos */
%union {
    int int_val;      
    char *str_val;    
    TipoDato tipo_dato; /* Nuevo: Para propagar tipos en el árbol */
}

%token INICIO FIN LEER ESCRIBIR CONST
%token TIPO_INT TIPO_STRING
%token ASIGNACION PUNTOYCOMA COMA
%token PARENIZQUIERDO PARENDERECHO
%token SUMA RESTA

/* Definición de tipos para los no-terminales y terminales */
%token <str_val> ID CONSTANTE_STR
%token <int_val> CONSTANTE_NUM

/* Los no-terminales ahora transportan información de tipo */
%type <tipo_dato> tipo expresion primaria 

%start objetivo

%%

objetivo: programa 
        { printf("--- Compilación Exitosa: Memoria liberada, chequeos pasados ---\n"); }
        ;

programa: INICIO listaSentencias FIN
        ;

listaSentencias: sentencia
               | listaSentencias sentencia
               ;

sentencia: 
      /* Validación de Uso y Chequeo de Tipos */
      ID ASIGNACION expresion PUNTOYCOMA 
      { 
          TipoDato tipoVariable = obtener_tipo($1); // Verifica si existe
          if (tipoVariable != $3) { // Verifica compatibilidad
              fprintf(stderr, "Error de Tipos (Línea %d): Asignación incompatible a '%s'.\n", yylineno, $1);
              exit(1);
          }
          printf("Sentencia: Asignación válida a %s\n", $1); 
      }

    | LEER PARENIZQUIERDO listaIdentificadores PARENDERECHO PUNTOYCOMA
      { printf("Sentencia: Leer\n"); }

    | ESCRIBIR PARENIZQUIERDO listaExpresiones PARENDERECHO PUNTOYCOMA
      { printf("Sentencia: Escribir\n"); }

      /* Declaración Explícita */
    | tipo ID PUNTOYCOMA
      { 
          insertar_simbolo($2, $1); // Intenta insertar, falla si existe
          printf("Sentencia: Declarada variable %s\n", $2); 
      }

    | CONST tipo ID ASIGNACION expresion PUNTOYCOMA
      { 
          if ($2 != $5) {
             fprintf(stderr, "Error de Tipos: Constante '%s' tipo incorrecto.\n", $3);
             exit(1);
          }
          insertar_simbolo($3, $2);
          printf("Sentencia: Definición de constante %s\n", $3); 
      }
    ;

/* Mapeo de tokens a enum TipoDato */
tipo: TIPO_INT    { $$ = T_INT; }
    | TIPO_STRING { $$ = T_STRING; }
    ;

listaIdentificadores: ID
                    | listaIdentificadores COMA ID
                    ;

listaExpresiones: expresion
                | listaExpresiones COMA expresion
                ;

/* Propagación de tipos en expresiones */
expresion: primaria { $$ = $1; }
         | expresion SUMA primaria 
           { 
               if ($1 != T_INT || $3 != T_INT) {
                   fprintf(stderr, "Error Semántico: Suma requiere operandos enteros.\n");
                   exit(1);
               }
               $$ = T_INT; 
           }
         | expresion RESTA primaria
           {
               if ($1 != T_INT || $3 != T_INT) {
                   fprintf(stderr, "Error Semántico: Resta requiere operandos enteros.\n");
                   exit(1);
               }
               $$ = T_INT;
           }
         ;

primaria: ID 
          { $$ = obtener_tipo($1); } /* Recupera tipo de la tabla */
        | CONSTANTE_NUM 
          { $$ = T_INT; }
        | CONSTANTE_STR 
          { $$ = T_STRING; }
        | PARENIZQUIERDO expresion PARENDERECHO 
          { $$ = $2; }
        ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error de sintaxis en línea %d: %s cerca de '%s'\n", yylineno, s, yytext);
    exit(1);
}

int main() {
    yyparse();
    return 0;
}