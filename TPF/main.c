#include <stdio.h>
#include <stdlib.h>

/* Declaraciones externas de Flex/Bison */
extern int yyparse();
extern FILE *yyin;

int main(int argc, char *argv[]) {
    int opcion = 0;
    char nombreArchivo[100];

    printf("----COMPILADOR LENGUAJE MICRO----\n");
    printf("1. Ingresar código por teclado (Consola)\n");
    printf("2. Cargar código desde archivo\n");
    printf("Seleccione una opción: ");
    
    if (scanf("%d", &opcion) != 1) {
        fprintf(stderr, "Error: Opción inválida.\n");
        return 1;
    }

    if (opcion == 2) {
        printf("Ingrese ruta del archivo (ej: prueba.txt): ");
        scanf("%99s", nombreArchivo);
        
        FILE *archivo = fopen(nombreArchivo, "r");
        if (!archivo) {
            perror("Error al abrir el archivo");
            return 1;
        }
        yyin = archivo;
        printf("\n--- Procesando archivo: %s ---\n", nombreArchivo);

    } else if (opcion == 1) {
        printf("\n--- MODO CONSOLA ---\n");
        printf("Escriba su programa. Para finalizar:\n");
        printf(" -> En Linux/Mac: Presione Ctrl + D\n");
        printf(" -> En Windows:   Presione Ctrl + Z y luego Enter\n");
        printf("-----------------------------------------\n");
        
        yyin = stdin;
    } else {
        fprintf(stderr, "Opción no reconocida.\n");
        return 1;
    }

    /* Llamada al parser */
    yyparse();

    return 0;
}