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

#define CONF_BAR_SIZE_MAX       18
#define CONF_BAR_SIZE_MIN       3
#define CONF_COL_LEN            16
#define CONF_DT_FORMAT_LEN      51
#define CONF_FIELDS_LEN         350
#define CONF_VER_LEN            10
#define DTFC_COUNT              4
#define MAX_ART_SPACING         16
#define MAX_CAPT_SPACING        16
#define MIN_ART_SPACING         0
#define MIN_CAPT_SPACING        0
#define MAX_FIELDS              50
#define PT_COUNT                3
#define SE_COUNT                11
#define VM_COUNT                2



typedef enum
{
    DTFC_DATE,
    DTFC_DATETIME,
    DTFC_NOW,
    DTFC_TIME,
    DTFC_UNKNOWN
} DT_FIELD_CAPT;

typedef enum
{
    PT_NUM,
    PT_BAR,
    PT_NONE,
    PT_UNKNOWN
} PCT_TYPE;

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

typedef enum
{
    VM_NORMAL,
    VM_BULLETS
} VIEW_MODE;



typedef struct
{
    // Version (default: current SHORKFETCH version)
    char ver[CONF_VER_LEN];
    // SHORK ASCII art expression (default: SE_NORMAL)
    SHORK_EXPRESSION artExpr;
    // SHORK ASCII art to field caption spacing (default: 1)
    int artSpacing;
    // Percentage bar size (default: 9)
    int barSize;
    // Field caption spacing (default: 1)
    int captSpacing;
    // Percentage bar fill character (default: '#')
    char charBar;
    // Bullet point character (default: '*')
    char charBullet;
    // Field caption delimiter character (default: ':')
    char charCaptDelim;
    // Placeholder character (default: '.')
    char charPlhldr;
    // Separator character (default: '-')
    char charSep;
    // SHORK ASCII art colour (default: "bright_cyan")
    char colArt[CONF_COL_LEN];
    // Bullet point colour (default: "cyan")
    char colBullet[CONF_COL_LEN];
    // Field caption colour (default: "bright_cyan")
    char colCapt[CONF_COL_LEN];
    // High % colour (default: "red")
    char colPctHigh[CONF_COL_LEN];
    // Low % colour (default: "green")
    char colPctLow[CONF_COL_LEN];
    // Medium % colour (default: "yellow")
    char colPctMed[CONF_COL_LEN];
    // Placeholder colour (default: "grey")
    char colPlhldr[CONF_COL_LEN];
    // Separator colour (default: "off")
    char colSep[CONF_COL_LEN];
    // Compact view (default: 0)
    int compact;
    // Datetime field caption (default: DTFC_NOW)
    DT_FIELD_CAPT dtCapt;
    // Datetime field format (default: "%Y-%m-%d %H:%M:%S %Z")
    char dtFormat[CONF_DT_FORMAT_LEN];
    // Fields
    char fields[CONF_FIELDS_LEN];
    // Maximum data unit (default: 'p')
    char maxDataUnit;
    // Maximum time unit (default: 'y')
    char maxTimeUnit;
    // View mode (default: VM_NORMAL)
    VIEW_MODE mode;
    // Percentage type (default: PT_NUM)
    PCT_TYPE pctType;
    // Show AMD Bulldozer-specific core counting (default: 1)
    int showABD;
    // Show SHORK ASCII art (default: 1)
    int showArt;
    // Show screen connector names (default: 1)
    int showConnNames;
    // Show architecture in CPU (default: 1)
    int showCPUArch;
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
    // Uniform field captions (default: 1)
    int uniformCapts;
    // Use AMD64 nomenclature for 64-bit x86 architecture (default: 0)
    int useAMD64Nomen;
    // Use battery numbers instead of brand & model names (default: 0)
    int useBatNums;
} Config;

typedef struct
{
    const char *id;
    const char *name;
} FieldInfo;



extern int LOADED_CONF;
extern const char *POSSIBLE_EXPRESSIONS[SE_COUNT];
extern const FieldInfo POSSIBLE_FIELDS[];
extern const int POSSIBLE_FIELDS_LEN;



int deleteConf(void);
int launchConf(void);
void readConf(Config*);
char validateDataUnit(const char*);
DT_FIELD_CAPT validateDTFieldCapt(const char*);
PCT_TYPE validatePctType(const char*);
char validateTimeUnit(const char*);
int validateFields(const char*, char[][5], int);
int versionCompatible(Config);
void writeConf(Config, int);

#endif
