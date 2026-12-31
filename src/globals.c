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



#include "globals.h"
#include "conf.h"



Config CONFIG = {
    "",
    SE_NORMAL,
    1,
    9,
    1,
    '#',
    '*',
    ':',
    '.',
    '-',
    "bright_cyan",
    "cyan",
    "bright_cyan",
    "red",
    "green",
    "yellow",
    "grey",
    "off",
    0,
    DTFC_NOW,
    "%Y-%m-%d %H:%M:%S %Z",
    "log,---,date,host,os,age,krn,upt,pkgs,loc,scn,de,wm,trm,sh,cpu,gpu,ram,swap,dsk,root,bat,lip, ,clrs, ",
    'p',
    'y',
    VM_NORMAL,
    PT_NUM,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    0,
    0,
    1,
    0,
    0
};
char *HOME;
int WAYLAND_PRESENT;
int X11_PRESENT;
char *XDG_CURRENT_DESKTOP;
