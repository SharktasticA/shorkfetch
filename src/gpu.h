/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling GPUs/    ##
    ## graphics cards                                   ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef GPU
#define GPU

#include "cpu.h"



#define GPU_NAME_LEN    256
#define MAX_GPUS        4



typedef struct {
    char *name;
    int vendor;
    int device;
    int revision;
} GPUIDs;



extern const IDName GPU_VENDORS[];
#ifndef NO_STR_CLEANING
extern const IDName INTEL_IGPUS[];
#endif



char *cleanGPUName(const char*, const char*, const int);
GPUIDs* getGPUs(int *);
char *interpretGPU(GPUIDs*, const char*, const char *);

#endif
