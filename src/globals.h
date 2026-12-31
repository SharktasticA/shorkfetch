/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Global variables                                 ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef GLOBALS
#define GLOBALS

#include "conf.h"

#include <sys/ioctl.h>



#define MAX_LINES           (MAX_FIELDS * DISKS_FOUND_LEN)
#define LINE_LEN            256



extern Config CONFIG;
extern char *HOME;
extern int WAYLAND_PRESENT;
extern int X11_PRESENT;
extern char *XDG_CURRENT_DESKTOP;

#endif
