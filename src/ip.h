/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling IP       ##
    ## addresses                                        ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef IP
#define IP

#define REQ_TIMEOUT     1000



char *getExternalIP(void);
char *getLocalIP(void);

#endif
