%{
#include <stdio.h>
#include <stdlib.h>

int yylex();
void yyerror(const char *s);
extern int yylineno;
extern char *yytext;
%}

%union {
    int int_val;    
    char *str_val;  
}

%token INICIO FIN LEER ESCRIBIR CONST
%token TIPO_INT TIPO_STRING
%token ASIGNACION PUNTOYCOMA COMA
%token PARENIZQUIERDO PARENDERECHO
%token SUMA RESTA

%token <str_val> ID CONSTANTE_STR
%token <int_val> CONSTANTE_NUM

%start objetivo

%%

objetivo: programa 
        { printf("--- Compilación Exitosa ---\n"); }
        ;

programa: INICIO listaSentencias FIN
        ;

//Recursividad x izq
listaSentencias: sentencia
               | listaSentencias sentencia
               ;
sentencia: 

      ID ASIGNACION expresion PUNTOYCOMA 
      { printf("Sentencia: Asignación a %s\n", $1); }

    | LEER PARENIZQUIERDO listaIdentificadores PARENDERECHO PUNTOYCOMA
      { printf("Sentencia: Leer\n"); }

    | ESCRIBIR PARENIZQUIERDO listaExpresiones PARENDERECHO PUNTOYCOMA
      { printf("Sentencia: Escribir\n"); }

    | tipo ID PUNTOYCOMA
      { printf("Sentencia: Declaración de variable %s\n", $2); }

    | CONST tipo ID ASIGNACION expresion PUNTOYCOMA
      { printf("Sentencia: Definición de constante %s\n", $3); }
    ;

tipo: TIPO_INT | TIPO_STRING;

listaIdentificadores: ID
                    | listaIdentificadores COMA ID
                    ;

listaExpresiones: expresion
                | listaExpresiones COMA expresion
                ;

expresion: primaria
         | expresion operadorAditivo primaria
         ;

primaria: ID
        | CONSTANTE_NUM
        | CONSTANTE_STR
        | PARENIZQUIERDO expresion PARENDERECHO
        ;

operadorAditivo: SUMA | RESTA;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error de sintaxis en línea %d: %s cerca de '%s'\n", yylineno, s, yytext);
}