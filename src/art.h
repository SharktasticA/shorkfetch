/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## The SHORK ASCII art                              ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef ART
#define ART

#include "conf.h"



#define SHORK_COMP_WIDTH    16
#define SHORK_COMP_HEIGHT   9

const char SHORK_COMP[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __o,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

#ifndef SHORK_DISKETTE
const char SHORK_COMP_ALERT[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __!,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_AMAZED[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __*,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_ANGRY[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ _o\\,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_CRYING[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\    *sobs*  ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __T,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_DRUNK[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\     *hic*  ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __@,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_GREEDY[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __$,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_HAPPY[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __^,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_PENSIVE[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __v,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_TIRED[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\     *Zzz*  ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __-,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char SHORK_COMP_WIRED[SHORK_COMP_HEIGHT][SHORK_COMP_WIDTH+1] = {
    "                ",
    "^`.             ",
    "\\  \\            ",
    "/   `~--__      ",
    "          `~-_  ",
    "      \\\\\\ __O,) ",
    "~;   ,~~-`      ",
    "'._.'           "
};

const char *const SHORKS_COMP[SE_COUNT] = {
    &SHORK_COMP[0][0],
    &SHORK_COMP_ALERT[0][0],
    &SHORK_COMP_AMAZED[0][0],
    &SHORK_COMP_ANGRY[0][0],
    &SHORK_COMP_CRYING[0][0],
    &SHORK_COMP_DRUNK[0][0],
    &SHORK_COMP_GREEDY[0][0],
    &SHORK_COMP_HAPPY[0][0],
    &SHORK_COMP_PENSIVE[0][0],
    &SHORK_COMP_TIRED[0][0],
    &SHORK_COMP_WIRED[0][0]
};
#else
const char *const SHORKS_COMP[SE_COUNT] = {
    &SHORK_COMP[0][0]
};
#endif



#define SHORK_NORM_WIDTH    19
#define SHORK_NORM_HEIGHT   10

const char SHORK_NORM[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  o `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

#ifndef SHORK_DISKETTE
const char SHORK_NORM_ALERT[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  ! `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_AMAZED[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  * `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_ANGRY[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  o\\`.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_CRYING[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\      *sobs*   ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  T `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_DRUNK[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\       *hic*   ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  @ `.  ",
    "  ,    ,    ~~,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_GREEDY[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  $ `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_HAPPY[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  ^ `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_PENSIVE[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  v `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_TIRED[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\       *Zzz*   ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  - `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char SHORK_NORM_WIRED[SHORK_NORM_HEIGHT][SHORK_NORM_WIDTH+1] = {
    "                   ",
    "^`.                ",
    "\\  \\               ",
    "/   `~~-__         ",
    "          `~~-_    ",
    "        \\\\\\  O `.  ",
    "  ,    ,    __,,,) ",
    "~;   ,-~~--`       ",
    "'._.'              "
};

const char *const SHORKS_NORM[SE_COUNT] = {
    &SHORK_NORM[0][0],
    &SHORK_NORM_ALERT[0][0],
    &SHORK_NORM_AMAZED[0][0],
    &SHORK_NORM_ANGRY[0][0],
    &SHORK_NORM_CRYING[0][0],
    &SHORK_NORM_DRUNK[0][0],
    &SHORK_NORM_GREEDY[0][0],
    &SHORK_NORM_HAPPY[0][0],
    &SHORK_NORM_PENSIVE[0][0],
    &SHORK_NORM_TIRED[0][0],
    &SHORK_NORM_WIRED[0][0]
};
#else
const char *const SHORKS_NORM[SE_COUNT] = {
    &SHORK_NORM[0][0]
};
#endif

#endif
