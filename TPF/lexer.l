%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tabla_simbolos.h"
#include "parser.tab.h"


    /* Funcion aux para guardar string en heap */
void guardar_string() {
    yylval.str_val = strdup(yytext);
}
%}

    /* Que pare de leer al terminar archivo y contador de lineas para errores */
%option noyywrap
%option yylineno

%%

    /* Numeros constantes */
[0-9]+ {
    yylval.int_val = atoi(yytext);
    return CONSTANTE_NUM;
}

    /* Strings */
\"[^"\n]*\" {
    if(yyleng > 256){
        printf("Error léxico: String demasiado largo en línea %d\n", yylineno);
        exit(1);
    }

    /* Saco las comillas */
    yylval.str_val = malloc(yyleng - 1);
    strncpy(yylval.str_val, yytext + 1, yyleng - 2);
    yylval.str_val[yyleng - 2] = '\0';

    return CONSTANTE_STR;
}

    /* Reglas */
"inicio"    { return INICIO; }
"fin"       { return FIN; }
"leer"      { return LEER; }
"escribir"  { return ESCRIBIR; }
"const"     { return CONST; }
"int"       { return TIPO_INT; }
"string"    { return TIPO_STRING; }

    /* Identificadores */
[a-zA-Z_][a-zA-Z0-9_]* {
    guardar_string();
    return ID;
}

":="        { return ASIGNACION; }
"+"         { return SUMA; }
"-"         { return RESTA; }
"("         { return PARENIZQUIERDO; }
")"         { return PARENDERECHO; }
","         { return COMA; }
";"         { return PUNTOYCOMA; }


[ \t\r\n]+  { /* Ignorar espacios en blanco y saltos de línea */ }

.           { 
                printf("DEBUG: Carácter no reconocido: ASCII %d ('%s') en línea %d\n", yytext[0], yytext, yylineno);
                // La acción por defecto es un error o retornar el carácter, pero es mejor debuggear.
                exit(1); 
            }
%%