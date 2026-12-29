/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling the      ##
    ## user's username                                  ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "username.h"

#include <stdlib.h>
#include <string.h>



/**
 * @return Heap-allocated String containing the current username; "unknown"
 *         if undetermined/error
 */
char *getUsername(void)
{
    const char *username = getenv("USER");
    if (!username || username[0] == '\0')
        username = getenv("LOGNAME");
    if (!username || username[0] == '\0')
        username = "unknown";
    return strdup(username);
}
