%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Se vincula al parser una vez compilado
#include "parser.tab.h"

//Funcion aux para guardar string en heap
void guardar_string() {
    yylval.str_val = strdup(yytext);
}
%}

//Que pare de leer al terminar archivo y contador de lineas para errores
%option noyywrap
%option yylineno 

%%

//Numeros constantes
[0-9]+ { 
    yylval.int_val = atoi(yytext); 
    return CONSTANTE_NUM; 
}

//Identificadores
[a-zA-Z_][a-zA-Z0-9_]* { 
    guardar_string(); 
    return ID; 
}

//Strings
\"[^"\n]*\" { 
    if(yyleng > 255){
        printf("Error léxico: String demasiado largo en línea %d\n", yylineno);
        exit(1);
    }
    guardar_string();
    return CONSTANTE_STR; 
}

//Reglas
"inicio"    { return INICIO; }
"fin"       { return FIN; }
"leer"      { return LEER; }
"escribir"  { return ESCRIBIR; }
"const"     { return CONST; } 
"int"       { return TIPO_INT; }
"string"    { return TIPO_STRING; }

":="        { return ASIGNACION; }
"+"         { return SUMA; }
"-"         { return RESTA; }
"("         { return PARENIZQUIERDO; }
")"         { return PARENDERECHO; }
","         { return COMA; }
";"         { return PUNTOYCOMA; }


[ \t\r\n]+  { /* Ignorar espacios en blanco y saltos de línea */ }

.           { printf("Error léxico: Carácter desconocido '%s' en línea %d\n", yytext, yylineno); }

%%