/*
    ######################################################
    ##          SHORK UTILITY - SHORKFETCH-CONF         ##
    ######################################################
    ## Main program logic                               ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef SHORKFETCH_CONF
#define SHORKFETCH_CONF

#include "../shorkcommon/shorkmenu.h"

#include "../src/conf.h"



extern char FIELDS[MAX_FIELDS][5];
extern int NO_FIELDS;



#if defined(__x86_64__) || defined(__i386__)
void amd64NomenMenu(MenuItem);
void abdMenu(MenuItem);
#endif
int addField(void);
#if defined(__aarch64__) || defined(__arm__)
void armRevMenu(MenuItem);
#endif
void barCharMenu(MenuItem);
void barSizeMenu(MenuItem);
void batNamesMenu(MenuItem);
void bulletCharMenu(MenuItem);
void colArtMenu(MenuItem);
void colBulMenu(MenuItem);
void colCaptMenu(MenuItem);
void cpuArchMenu(MenuItem);
void colMenu(char*, char*, char*);
void colPclMenu(MenuItem);
void colPcmMenu(MenuItem);
void colPchMenu(MenuItem);
void colPlhldrMenu(MenuItem);
void colSepMenu(MenuItem);
void compViewMenu(MenuItem);
void connNamesMenu(MenuItem);
void dtCaptMenu(MenuItem);
void dtFieldFormatMenu(MenuItem);
void escCodesMenu(MenuItem);
int fieldActionsMenu(char*, const int);
void fieldsMenu(MenuItem);
#if defined(__x86_64__) || defined(__i386__)
void ihaMenu(MenuItem);
#endif
void ipMenu(MenuItem);
int mainMenu(void);
void maxDataUnitMenu(MenuItem);
void maxTimeUnitMenu(MenuItem);
int modifyField(MenuItem, const int);
void osArchMenu(MenuItem);
void pctTypeMenu(MenuItem);
void plhldrCharMenu(MenuItem);
int populateFieldsMenu(MenuItem*, const int);
void previewShorkArt(MenuItem, const SHORK_EXPRESSION);
void saveFields(void);
void shorkArtMenu(MenuItem);
void sepCharMenu(MenuItem);
void toggleOptionMenu(char*, char*, int*, int);
void viewModeMenu(MenuItem);

#endif
