/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling system   ##
    ## packages                                         ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef PACKAGES
#define PACKAGES

#define PACKAGES_LEN        256
#define SQL_OK              0
#define SQL_OPEN_READONLY   0x00000001
#define SQL_OPEN_URI        0x00000040
#define SQL_ROW             100



char *getPackages(const char*);

#endif
