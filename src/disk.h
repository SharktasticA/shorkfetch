/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling disk and ##
    ## partition sizes                                  ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef DISK
#define DISK

#define DISK_LEN            259
#define DISKS_FOUND_LEN     10
#define ROOT_LEN            128



typedef struct {
    char found[DISKS_FOUND_LEN][DISK_LEN];
    int count;
} Disks;



Disks *getDisks(void);
char *getRoot(char*, char*, char*, char *, const char*);

#endif
