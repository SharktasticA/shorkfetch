/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling the      ##
    ## computer's (host) name                           ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef HOST
#define HOST

#define DMI_VAL_LEN     128
#define HOST_LEN        128



#ifndef NO_STR_CLEANING
typedef enum 
{
    PF_THINKPAD
} ProductFamily;
#endif



typedef struct {
    // Value of /sys/class/dmi/id/sys_vendor
    char sysVen[DMI_VAL_LEN];
    // Value of /sys/class/dmi/id/board_vendor
    char boardVen[DMI_VAL_LEN];
    // Value of /sys/class/dmi/id/product_family
    char prodFam[DMI_VAL_LEN];
    // Value of /sys/class/dmi/id/board_name
    char boardName[DMI_VAL_LEN];
    // Value of /sys/class/dmi/id/product_name
    char prodName[DMI_VAL_LEN];
} DMIVals;

#ifndef NO_STR_CLEANING
struct TypeName {
    const char *type;
    const ProductFamily family;
    const char *name;
};
#endif



DMIVals *getDMIVals(void);
char *getHost(const DMIVals*);

#endif
