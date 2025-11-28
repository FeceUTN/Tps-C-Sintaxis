#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_RESET   "\x1b[0m"

void correr_test(const char *nombre_test, const char *input_simulado, int debe_fallar) {
    char comando[1024];
    
    printf("Ejecutando: %-30s ... ", nombre_test);
    fflush(stdout);

    sprintf(comando, "printf \"%s\" | ./TPF > /dev/null 2>&1", input_simulado);
    
    int resultado = system(comando);

    if (debe_fallar) {
        if (resultado == 0) {
            printf(ANSI_COLOR_RED "FALLO\n" ANSI_COLOR_RESET);
            exit(1);
        }
    } else {
        if (resultado != 0) {
            printf(ANSI_COLOR_RED "FALLO\n" ANSI_COLOR_RESET);
            exit(1);
        }
    }

    printf(ANSI_COLOR_GREEN "PASADO\n" ANSI_COLOR_RESET);
}

int main() {
    printf("=== SUITE DE TESTS ===\n\n");

    correr_test("testOk.txt", "2\ntests/testOk.txt\n", 0);
    correr_test("testErrorLexico.txt", "2\ntests/testErrorLexico.txt\n", 1);
    correr_test("testErrorSintactico.txt", "2\ntests/testErrorSintactico.txt\n", 1);
    correr_test("testErrorSemantico.txt", "2\ntests/testErrorSemantico.txt\n", 1);
    correr_test("testErrorStringLargo.txt", "2\ntests/testErrorStringLargo.txt\n", 1);

    char *codigo_ok = "1\ninicio int a; a:=10; escribir(a); fin\n";
    correr_test("Consola OK", codigo_ok, 0);

    char *codigo_error = "1\ninicio int a a:=10 fin\n";
    correr_test("Consola Error Sintaxis", codigo_error, 1);

    printf("\n=== TODOS LOS TESTS PASARON ===\n");
    return 0;
}