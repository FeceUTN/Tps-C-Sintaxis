#include "auxiliar.h"
#include <regex.h>
#include <stdio.h>

int patronConRegex(const char *linea, const char *patron, int flags) {
    regex_t regex;
    int ret;

    ret = regcomp(&regex, patron, flags);

    ret = regexec(&regex, linea, 0, NULL, 0);

    regfree(&regex);

    return ret == 0;
}


