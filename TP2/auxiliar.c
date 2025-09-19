#include "auxiliar.h"

const char *abrevs[] = {"Dr", "Sr", "Sra", "Ing", "Lic", "Prof", "Gral", "Dra", NULL};

void reemplazarPuntos(char *linea, char origen, char destino) {
    for (int i = 0; linea[i]; i++) {

        if (linea[i] == origen && i > 0 && isdigit(linea[i - 1]) && isdigit(linea[i + 1])) { // Busca numeros grandes. Ej: 200.000
            continue;
        }

        for (int j = 0; abrevs[j]; j++) { // Busca abreviaciones comunes, medio hardcodeado revisar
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
        reemplazarPuntos(texto, '.', ','); // Reemplaza por coma lo que no cuenta como oracion
        cursor = texto;              
    }

    if (cursor == NULL) return NULL;

    char *token = strtok(cursor, ".!?"); 
    if (token != NULL) {
        reemplazarPuntos(token, ',', '.'); // Devuelve a su estado normal para la lectura en consola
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

//---------------------PRINTS---------------------------

static Nodo *listas[6] = {NULL};

void agregarResultado(int inciso, const char *oracion) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    if (!nuevo) return;

    nuevo->texto = strdup(oracion);
    nuevo->sig = NULL;

    Nodo **lista = &listas[inciso];
    if (*lista == NULL) {
        *lista = nuevo;
    } else {
        Nodo *aux = *lista;
        while (aux->sig) aux = aux->sig;
        aux->sig = nuevo;
    }
}

void imprimirResultados() {
    const char *nombres[6] = {
        "Inciso B", "Inciso C", "Inciso D", "Inciso H", "Inciso I", "Inciso J"
    };

    for (int i = 0; i < 6; i++) {
        printf("\n--- %s ---\n", nombres[i]);
        Nodo *act = listas[i];
        if (!act) {
            printf("(sin resultados)\n");
            continue;
        }
        while (act) {
            printf("%s\n", act->texto);
            act = act->sig;
        }
    }
}
//---------------------INCISOS--------------------------

void inciso_b(char *oracion)
{
    if (patronConRegex(oracion, "independencia", REG_ICASE | REG_EXTENDED))
    {
        agregarResultado(B, oracion);
    }
}

void inciso_c(char *oracion)
{
    if (patronConRegex(oracion, "^ *El.*$", REG_EXTENDED))
    {
        agregarResultado(C, oracion);
    }
}

void inciso_d(char *oracion)
{
    if (patronConRegex(oracion, "Sarmiento", REG_EXTENDED))
    {
        agregarResultado(D, oracion);
    }
}

void inciso_e(char *oracion)
{
    if (patronConRegex(oracion, "(Sarmiento.*escuela|escuela.*Sarmiento)", REG_EXTENDED | REG_ICASE))
    {
        agregarResultado(D, oracion);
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
        agregarResultado(H, oracion);
    }
}

void inciso_i(char *oracion)
{
    if (patronConRegex(oracion, "Frondizi", REG_EXTENDED | REG_ICASE) && patronConRegex(oracion, "(195[0-9]|1960)", REG_EXTENDED))
    {
        agregarResultado(I, oracion);
    }
}

void inciso_j(char *oracion)
{
    if (patronConRegex(oracion, "(185[0-2])", REG_EXTENDED))
    {
        agregarResultado(J, oracion);
    }
}