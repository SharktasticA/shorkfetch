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

#define BATTERY_LEN         480
#define BATTERY_VAL_LEN     128
#define MAX_BATTERIES       4



// Maps a battery status string from the kernel to a string SHORKFETCH would
// use in its place and its accent colour
typedef struct {
    // Battery status as per the kernel
    char *kernel;
    // SHORKFETCH's battery status in normal mode
    char *normal;
    // SHORKFETCH's battery status in compact mode
    char *compact;
    // SHORKFETCH's battery status colour-coding
    char *colour;
} BatteryStatus;

typedef struct {
    // Battery's charge percentage (-1 if error)
    int charge;
    // Battery's manufacturer+model name or sysfs nomenclature (BATn)
    char name[BATTERY_VAL_LEN];
    // Battery's current status
    BatteryStatus status;
} Battery;



Battery *getBatteries(int*);
char *interpretBattery(const Battery*, char*, char*, char*, char*,
    const char*);

#endif
