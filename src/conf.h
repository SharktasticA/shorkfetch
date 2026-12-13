/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions for reading and writing user settings  ##
    ## to a configuration file                          ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifndef CONF
#define CONF

#define CONF_COL_LEN        16
#define CONF_FIELDS_LEN     350
#define CONF_VER_LEN        10
#define MAX_FIELDS          50
#define SE_COUNT            11
#define VM_COUNT            2



typedef enum
{
    VM_BULLETS,
    VM_NORMAL
} VIEW_MODE;

typedef enum
{
    SE_NORMAL,
    SE_ALERTED,
    SE_AMAZED,
    SE_ANGRY,
    SE_CRYING,
    SE_DRUNK,
    SE_GREEDY,
    SE_HAPPY,
    SE_PENSIVE,
    SE_TIRED,
    SE_WIRED
} SHORK_EXPRESSION;



typedef struct
{
    // Version (default: current SHORKFETCH version)
    char ver[CONF_VER_LEN];
    // SHORK ASCII art expression (default: SE_NORMAL)
    SHORK_EXPRESSION artExpr;
    // Bullet point character (default: '*')
    char charBullet;
    // Separator character (default: '-')
    char charSep;
    // Accent colour (default: "bright_cyan")
    char colAccent[CONF_COL_LEN];
    // Bullet point colour (default: "cyan")
    char colBullet[CONF_COL_LEN];
    // High % colour (default: "red")
    char colPctHigh[CONF_COL_LEN];
    // Low % colour (default: "green")
    char colPctLow[CONF_COL_LEN];
    // Medium % colour (default: "yellow")
    char colPctMed[CONF_COL_LEN];
    // Separator colour (default: "off")
    char colSep[CONF_COL_LEN];
    // Compact view (default: 0)
    int compact;
    // Fields
    char fields[CONF_FIELDS_LEN];
    // Maximum data unit (default: 'p')
    char maxDataUnit;
    // Maximum time unit (default: 'd')
    char maxTimeUnit;
    // View mode (default: VM_NORMAL)
    VIEW_MODE mode;
    // Show AMD Bulldozer-specific core counting (default: 1)
    int showABD;
    // Show SHORK ASCII art (default: 1)
    int showArt;
    // Show escape codes (default: 1)
    int showEsc;
    // Show Intel Hybrid Architecture-specific core counting
    // (default: 1)
    int showIHA;
    // Show IP fields (default: 1)
    int showIP;
    // Show architecture in OS (default: 1)
    int showOSArch;
    // Show ARM revision number (default: 0)
    int showRev;
    // Suppress version warning (default: 0)
    int suppVerWarning;
} Config;

typedef struct
{
    const char *id;
    const char *name;
} FieldInfo;



extern int LOADED_CONF;

#ifndef SHORK_DISKETTE
extern const char *POSSIBLE_EXPRESSIONS[SE_COUNT];
extern const FieldInfo POSSIBLE_FIELDS[];
extern const int POSSIBLE_FIELDS_LEN;
#endif



int deleteConf(void);
int launchConf(void);
void readConf(Config*);
char validateDataUnit(const char*);
char validateTimeUnit(const char*);
int validateFields(const char*, char[][5], int);
int versionCompatible(Config);
void writeConf(Config, int);

#endif
