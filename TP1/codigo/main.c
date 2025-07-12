#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "gramaticas.h"

int main(int args, char* argv[]) {
    gramatica* gram = crearGramatica();

    mallocCheck(gram);
    printGramatica(gram);

    // TODO: pruebas

    return 0;
}