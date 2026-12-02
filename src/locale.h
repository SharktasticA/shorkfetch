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



#ifndef LOCALE
#define LOCALE

#define LOCALES_FOUND_LEN   128



typedef struct
{
    char *found;
    int count;
} Locales;



Locales *getLocales(void);

#endif
