#include "auxiliar.h"

const char *abrevs[] = {"Dr", "Sr", "Sra", "Ing", "Lic", "Prof", "Gral", "Dra", NULL};

void reemplazarPuntos(char *linea, char origen, char destino) {
    for (int i = 0; linea[i]; i++) {

        if (linea[i] == origen && i > 0 && isdigit(linea[i - 1]) && isdigit(linea[i + 1])) {
            continue;
        }

        for (int j = 0; abrevs[j]; j++) {
            int len = strlen(abrevs[j]);
            if (i >= len && strncmp(&linea[i - len], abrevs[j], len) == 0 && linea[i] == origen) {
                goto siguiente;
            }
        }

        if (linea[i] == origen) linea[i] = destino;

    siguiente:;
    }
}

char *procesarOracion(char *texto) {
    static char *cursor = NULL;      
    static char buffer[4096];       

    if (texto != NULL) {
        reemplazarPuntos(texto, '.', ',');
        cursor = texto;              
    }

    if (cursor == NULL) return NULL;

    char *token = strtok(cursor, ".!?"); 
    if (token != NULL) {
        reemplazarPuntos(token, ',', '.');
        cursor = NULL;                     
    }

    return token;
}

int patronConRegex(const char *linea, const char *patron, int flags)
{
    regex_t regex;
    int ret;

    ret = regcomp(&regex, patron, flags);

    ret = regexec(&regex, linea, 0, NULL, 0);

    regfree(&regex);

    return ret == 0;
}

int contarApariciones(char *cadena, char *subcadena, int flags)
{
    regex_t regex;
    regmatch_t match;
    int count = 0;
    char *p = cadena;

    if (regcomp(&regex, subcadena, flags) != 0)
        return 0;

    while (regexec(&regex, p, 1, &match, 0) == 0)
    {
        count++;
        p += match.rm_eo;
    }

    regfree(&regex);
    return count;
}

//---------------------INCISOS--------------------------

void inciso_b(char *oracion)
{
    if (patronConRegex(oracion, "independencia", REG_ICASE | REG_EXTENDED))
    {
        printf("independencia: %s. \n", oracion);
    }
}

void inciso_c(char *oracion)
{
    if (patronConRegex(oracion, "^ *El.*$", REG_EXTENDED))
    {
        printf("Empieza con El: %s.\n", oracion);
    }
}

void inciso_d(char *oracion)
{
    if (patronConRegex(oracion, "Sarmiento", REG_EXTENDED))
    {
        printf("Sarmiento: %s. \n", oracion);
    }
}

void inciso_e(char *oracion)
{
    if (patronConRegex(oracion, "(Sarmiento.*escuela|escuela.*Sarmiento)", REG_EXTENDED | REG_ICASE))
    {
        printf("Sarmiento + escuela: %s.\n", oracion);
    }
}

void inciso_f(char *oracion, int *contador_oracion, int *contador_total)
{

    if (patronConRegex(oracion, "\\bperonismo\\b", REG_EXTENDED | REG_ICASE))
    {
        (*contador_oracion)++;
    }
    (*contador_total) += contarApariciones(oracion, "\\bperonismo\\b", REG_EXTENDED | REG_ICASE);
} // se puede hacer como la version de abajo tambien

void inciso_g(char *oracion, int *contador_oracion, int *contador_total)
{

    int aparicionesTotales = contarApariciones(oracion, "\\bradicalismo\\b", REG_EXTENDED | REG_ICASE);

    if (aparicionesTotales > 0)
    {
        (*contador_oracion)++;
        (*contador_total) += aparicionesTotales;
    }
} // es mejor esta opcion

void inciso_h(char *oracion)
{
    if (patronConRegex(oracion, "(18[0-9][1-9]|1900)", REG_EXTENDED))
    {
        printf("Contiene una fecha referida al siglo XIX: %s.\n", oracion);
    }
}

void inciso_i(char *oracion)
{
    if (patronConRegex(oracion, "Frondizi", REG_EXTENDED | REG_ICASE) && patronConRegex(oracion, "(195[0-9]|1960)", REG_EXTENDED))
    {
        printf("Contiene la palabra 'Frondizi' y un año comprendido entre 1950 y 1960: %s.\n", oracion);
    }
}

void inciso_j(char *oracion)
{
    if (patronConRegex(oracion, "(185[0-2])", REG_EXTENDED))
    {
        printf("Contiene hechos ocurridos en 1850, 1851 y 1852: %s.\n", oracion);
    }
}