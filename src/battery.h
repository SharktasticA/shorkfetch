/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling          ##
    ## batteries                                        ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef BATTERY
#define BATTERY

#define BATTERY_LEN         300
#define BATTERY_VAL_LEN     128
#define MAX_BATTERIES       4



typedef struct {
    // Battery's charge percentage (-1 if error)
    int charge;
    // Battery's manufacturer+model name or sysfs nomenclature (BATn)
    char name[BATTERY_VAL_LEN];
    // Battery's current status
    char status[BATTERY_VAL_LEN];
} Battery;



Battery *getBatteries(int*);
char *interpretBattery(const Battery*, char*, char*, char*, const char*);

#endif
