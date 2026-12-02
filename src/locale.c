/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling system   ##
    ## locale                                           ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "locale.h"

#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



/**
 * Gets the system locale(s).
 * @return LOCALES pointer containing the locales and locale count; NULL if
 *         no locales found or invalid
 */
Locales *getLocales(void)
{
    Locales *result = malloc(sizeof(Locales));
    if (!result)
        return NULL;
    result->found = NULL;
    result->count = 0;

    // Get raw locales value from setlocale
    setlocale(LC_ALL, "");
    const char *slRet = setlocale(LC_ALL, NULL);
    if (!slRet)
    {
        free(result);
        return NULL;
    }
    char *localesRaw = strdup(slRet);
    if (!localesRaw)
    {
        free(result);
        return NULL;
    }

    // If localesRaw contains '=' or ';', it likely contains multiple
    // locales
    if (strpbrk(localesRaw, "=;") != NULL)
    {
        result->found = calloc(1, LOCALES_FOUND_LEN);
        if (!result->found)
        {
            free(localesRaw);
            return NULL;
        }

        char *prevPos;
        char *semiTok = strtok_r(localesRaw, ";", &prevPos);
        while (semiTok)
        {
            char *equalsTok = strchr(semiTok, '=');
            if (equalsTok)
            {
                const char *val = equalsTok + 1;
                if (strcmp(val, "C") != 0)
                {
                    char needle[128];
                    snprintf(needle, sizeof(needle), "%s, ", val);
                    if (strstr(result->found, needle) == NULL)
                    {
                        strcat(result->found, needle);
                        result->count++;
                    }
                }
            }
            semiTok = strtok_r(NULL, ";", &prevPos);
        }

        size_t len = strlen(result->found);
        if (len >= 2)
            result->found[len - 2] = '\0';

        free(localesRaw);
    }
    // ...if not, it should only contain one locale
    else
    {
        if (strcmp(localesRaw, "C") != 0)
        {
            result->found = localesRaw;
            result->count = 1;
        }
        else
            free(localesRaw);
    }

    if (result->count == 0)
    {
        free(result->found);
        free(result);
        return NULL;
    }
    return result;
}
