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



#include "../shorkcommon/colours.h"
#include "../shorkcommon/general.h"

#include "conf.h"

#include <linux/limits.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>



int LOADED_CONF = 0;



const char *POSSIBLE_EXPRESSIONS[SE_COUNT] =
{
    "normal",
    "alerted",
    "amazed",
    "angry",
    "crying",
    "drunk",
    "greedy",
    "happy",
    "pensive",
    "tired",
    "wired"
};

const FieldInfo POSSIBLE_FIELDS[] =
{
    { " ",      "(blank line)" },
    { "---",    "(separator)" },
    { "date",   "Current date & time" },
    { "log",    "Login (user@hostname)" },
    { "host",   "Host computer" },
    { "os",     "Operating system" },
    { "age",    "OS install age" },
    { "krn",    "Kernel" },
    { "upt",    "Uptime" },
    { "pkgs",   "Packages" },
    { "loc",    "Locales" },
    { "scn",    "Screens" },
    { "de",     "Desktop environment" },
    { "wm",     "Window manager and/or Wayland compositor" },
    { "trm",    "Terminal emulator/console size" },
    { "sh",     "Shell" },
    { "cpu",    "CPU" },
    { "arch",   "CPU architecture" },
    { "gpu",    "GPUs" },
    { "ram",    "Physical memory" },
    { "swap",   "Swap memory" },
    { "dsk",    "Disk sizes" },
    { "root",   "Root partition size" },
    { "bat",    "Batteries" },
    { "lip",    "Local IP address" },
    { "xip",    "External IP address" },
    { "clrs",   "ANSI escape code base & bright 16-colour palette" },
    { "clba",   "ANSI escape code base 8-colour palette" },
    { "clbr",   "ANSI escape code bright 8-colour palette" }
};
// Predefined length since several parts of SHORKFETCH need it
const int POSSIBLE_FIELDS_LEN = sizeof(POSSIBLE_FIELDS) /
    sizeof(POSSIBLE_FIELDS[0]);



/**
 * Parses a whole number read from shorkfetch.conf. If the input is out of
 * bounds or invalid, a fallback is used in its place.
 * @param str Input string to parse
 * @param min Lowest accepted value
 * @param max Highest accepted value
 * @param fallback Value to return if input is invalid
 * @return Parsed number; fallback if out of bounds or invalid
 */
static int parseInt(const char *str, int min, int max, int fallback)
{
    char *end;
    long val = strtol(str, &end, 10);
    if (end == str || *end != '\0' || val < min || val > max)
        return fallback;
    return (int)val;
}

/**
 * Parses a single printable ASCII character read from shorkfetch.conf.
 * @param str Input string to parse
 * @param empty Value to return if input is blank
 * @param fallback Value to return if input is invalid
 * @return Parsed character; empty if blank; fallback longer than one char
 *         or not printable ASCII
 */
static char parseChar(const char *str, char empty, char fallback)
{
    if (str[0] == '\0')
        return empty;
    if (str[1] != '\0' || str[0] < ' ' || str[0] > '~')
        return fallback;
    return str[0];
}

/**
 * Validates a SHORKMENU colour name read from shorkfetch.conf. dest is left
 * unchanged if the colour name isn't recognised.
 * @param val Input string to validate
 * @param dest String of CONF_COL_LEN bytes to copy the name into
 */
static void parseColour(char *val, char *dest)
{
    char *esc = validateColour(val);
    if (esc)
        snprintf(dest, CONF_COL_LEN, "%s", val);
    free(esc);
}



/**
 * Deletes shorkfetch.conf.
 * @return 1 if deleted successfully; 0 if not
 */
int deleteConf(void)
{
    char path[PATH_MAX];
    snprintf(path, PATH_MAX, "%s/.config/shorkutils/shorkfetch.conf",
        getenv("HOME"));

    if (remove(path) != 0)
        return 0;
    else
        return 1;
}

/**
 * Launches SHORKFETCH Configurator (shorkfetch-conf).
 * @return 0 if successful; 1 if not
 */
int launchConf(void)
{
    // Look for global shorkfetch-conf
    if (isProgramInstalled("shorkfetch-conf", 1))
    {
        int result = runCmd("shorkfetch-conf", NULL);
        return (result >= 0) ? result : 1;
    }

    // Look for shorkfetch-conf in shorkfetch's bin dir
    char *binDir = getBinDir();
    if (binDir)
    {
        char local[PATH_MAX];
        snprintf(local, sizeof(local), "%sshorkfetch-conf", binDir);

        if (isProgramInstalled(local, 1))
        {
            int result = runCmd(local, NULL);
            return (result >= 0) ? result : 1;
        }
    }
    
    printf("ERROR: could not find shorkfetch-conf\n");
    return 1;
}

/**
 * Reads shorkfetch.conf. Settings with invalid values are ignored, leaving
 * what conf already holds.
 */
void readConf(Config *conf)
{
    char path[PATH_MAX];
    snprintf(path, PATH_MAX, "%s/.config/shorkutils/shorkfetch.conf",
        getenv("HOME"));

    FILE *stream = fopen(path, "r");
    if (!stream)
        return;

    char line[1024];
    while (fgets(line, sizeof(line), stream))
    {
        line[strcspn(line, "\r\n")] = '\0';

        char *eq = strchr(line, '=');
        if (!eq)
            continue;
        *eq = '\0';

        char *key = line;
        char *value = eq + 1;

        if (strcmp(key, "ver") == 0)
            snprintf(conf->ver, CONF_VER_LEN, "%s", value);
        else if (strcmp(key, "artExpr") == 0)
            conf->artExpr = parseInt(value, 0, SE_COUNT - 1, conf->artExpr);
        else if (strcmp(key, "artSpacing") == 0)
            conf->artSpacing = parseInt(value, CONF_ART_SPACING_MIN,
                CONF_ART_SPACING_MAX, conf->artSpacing);
        else if (strcmp(key, "barSize") == 0)
            conf->barSize = parseInt(value, CONF_BAR_SIZE_MIN,
                CONF_BAR_SIZE_MAX, conf->barSize);
        else if (strcmp(key, "captSpacing") == 0)
            conf->captSpacing = parseInt(value, CONF_CAPT_SPACING_MIN,
                CONF_CAPT_SPACING_MAX, conf->captSpacing);
        else if (strcmp(key, "charBar") == 0)
            conf->charBar = parseChar(value, ' ', conf->charBar);
        else if (strcmp(key, "charBullet") == 0)
            conf->charBullet = parseChar(value, '\0', conf->charBullet);
        else if (strcmp(key, "charCaptDelim") == 0)
            conf->charCaptDelim = parseChar(value, '\0',
                conf->charCaptDelim);
        else if (strcmp(key, "charPlhldr") == 0)
            conf->charPlhldr = parseChar(value, ' ', conf->charPlhldr);
        else if (strcmp(key, "charSep") == 0)
            conf->charSep = parseChar(value, ' ', conf->charSep);
        else if (strcmp(key, "colArt") == 0)
            parseColour(value, conf->colArt);
        else if (strcmp(key, "colBullet") == 0)
            parseColour(value, conf->colBullet);
        else if (strcmp(key, "colCapt") == 0)
            parseColour(value, conf->colCapt);
        else if (strcmp(key, "colPctHigh") == 0)
            parseColour(value, conf->colPctHigh);
        else if (strcmp(key, "colPctLow") == 0)
            parseColour(value, conf->colPctLow);
        else if (strcmp(key, "colPctMed") == 0)
            parseColour(value, conf->colPctMed);
        else if (strcmp(key, "colPlhldr") == 0)
            parseColour(value, conf->colPlhldr);
        else if (strcmp(key, "colSep") == 0)
            parseColour(value, conf->colSep);
        else if (strcmp(key, "compact") == 0)
            conf->compact = parseInt(value, 0, 1, conf->compact);
        else if (strcmp(key, "dtCapt") == 0)
            conf->dtCapt = parseInt(value, 0, DTFC_COUNT - 1, conf->dtCapt);
        else if (strcmp(key, "dtFormat") == 0)
        {
            if (value[0] && strlen(value) < CONF_DT_FORMAT_LEN)
                strcpy(conf->dtFormat, value);
        }
        else if (strcmp(key, "fields") == 0)
        {
            if (value[0] && strlen(value) < CONF_FIELDS_LEN)
                strcpy(conf->fields, value);
        }
        else if (strcmp(key, "maxDataUnit") == 0)
        {
            char unit = validateDataUnit(value);
            if (unit)
                conf->maxDataUnit = unit;
        }
        else if (strcmp(key, "maxTimeUnit") == 0)
        {
            char unit = validateTimeUnit(value);
            if (unit)
                conf->maxTimeUnit = unit;
        }
        else if (strcmp(key, "mode") == 0)
            conf->mode = parseInt(value, 0, VM_COUNT - 1, conf->mode);
        else if (strcmp(key, "pctType") == 0)
            conf->pctType = parseInt(value, 0, PT_COUNT - 1, conf->pctType);
        else if (strcmp(key, "showABD") == 0)
            conf->showABD = parseInt(value, 0, 1, conf->showABD);
        else if (strcmp(key, "showArt") == 0)
            conf->showArt = parseInt(value, 0, 1, conf->showArt);
        else if (strcmp(key, "showConnNames") == 0)
            conf->showConnNames = parseInt(value, 0, 1,
                conf->showConnNames);
        else if (strcmp(key, "showCPUArch") == 0)
            conf->showCPUArch = parseInt(value, 0, 1, conf->showCPUArch);
        else if (strcmp(key, "showEsc") == 0)
            conf->showEsc = parseInt(value, 0, 1, conf->showEsc);
        else if (strcmp(key, "showIHA") == 0)
            conf->showIHA = parseInt(value, 0, 1, conf->showIHA);
        else if (strcmp(key, "showIP") == 0)
            conf->showIP = parseInt(value, 0, 1, conf->showIP);
        else if (strcmp(key, "showOSArch") == 0)
            conf->showOSArch = parseInt(value, 0, 1, conf->showOSArch);
        else if (strcmp(key, "showRev") == 0)
            conf->showRev = parseInt(value, 0, 1, conf->showRev);
        else if (strcmp(key, "suppVerWarning") == 0)
            conf->suppVerWarning = parseInt(value, 0, 1,
                conf->suppVerWarning);
        else if (strcmp(key, "uniformCapts") == 0)
            conf->uniformCapts = parseInt(value, 0, 1, conf->uniformCapts);
        else if (strcmp(key, "useAMD64Nomen") == 0)
            conf->useAMD64Nomen = parseInt(value, 0, 1,
                conf->useAMD64Nomen);
        else if (strcmp(key, "useBatNums") == 0)
            conf->useBatNums = parseInt(value, 0, 1, conf->useBatNums);
    }

    fclose(stream);
    LOADED_CONF = 1;
}

/**
 * Validates if the given possible data unit is valid and one supported by
 * SHORKFETCH.
 * @param unit Possible data unit to validate
 * @return 'b' for bytes, 'k' for kibibytes, 'm' for mebibytes, 'g' for
 *         gibibytes, 't' for tebibytes, 'p' for pebibytes; '\0' if
 *         unrecognised or invalid 
 */
char validateDataUnit(const char *unit)
{
    if (strcasecmp(unit, "p") == 0 || strcasecmp(unit, "pebi") == 0)
        return 'p';
    else if (strcasecmp(unit, "t") == 0 || strcasecmp(unit, "tebi") == 0)
        return 't';
    else if (strcasecmp(unit, "g") == 0 || strcasecmp(unit, "gibi") == 0)
        return 'g';
    else if (strcasecmp(unit, "m") == 0 || strcasecmp(unit, "mebi") == 0)
        return 'm';
    else if (strcasecmp(unit, "k") == 0 || strcasecmp(unit, "kibi") == 0)
        return 'k';
    else if (strcasecmp(unit, "b") == 0 || strcasecmp(unit, "byte") == 0)
        return 'b';
    return '\0';
}

/**
 * Validates if the given possible datetime field caption is valid and one
 * supported by SHORKFETCH, and if so, returns the appropriate DT_FIELD_CAPT
 * for it.
 * @param capt Possible datetime field caption to validate
 * @return Matched DT_FIELD_CAPT; DTFC_UNKNOWN if unknown
 */
DT_FIELD_CAPT validateDTFieldCapt(const char *capt)
{
    if (strcasecmp(capt, "n") == 0 || strcasecmp(capt, "now") == 0)
        return DTFC_NOW;
    else if (strcasecmp(capt, "&") == 0 ||
        strcasecmp(capt, "date&time") == 0 ||
        strcasecmp(capt, "datetime") == 0)
        return DTFC_DATETIME;
    else if (strcasecmp(capt, "d") == 0 || strcasecmp(capt, "date") == 0)
        return DTFC_DATE;
    else if (strcasecmp(capt, "t") == 0 || strcasecmp(capt, "time") == 0)
        return DTFC_TIME;
    return DTFC_UNKNOWN;
}

/**
 * Validates if the given possible percentage type is valid and one
 * supported by SHORKFETCH, and if so, returns the appropriate PCT_TYPE
 * for it.
 * @param capt Possible percentage type to validate
 * @return Matched PCT_TYPE; PT_UNKNOWN if unknown
 */
PCT_TYPE validatePctType(const char *capt)
{
    if (strcasecmp(capt, "n") == 0 || strcasecmp(capt, "numeric") == 0)
        return PT_NUM;
    else if (strcasecmp(capt, "b") == 0 || strcasecmp(capt, "bar") == 0)
        return PT_BAR;
    else if (strcasecmp(capt, "o") == 0 || strcasecmp(capt, "none") == 0)
        return PT_NONE;
    return PT_UNKNOWN;
}

/**
 * Validates if the given possible time unit is valid and one supported by
 * SHORKFETCH.
 * @param unit Possible data unit to validate
 * @return 'm' for minutes, 'h' for hours, 'd' for days, 'y' for years; '\0'
 *         if unrecognised or invalid 
 */
char validateTimeUnit(const char *unit)
{
    if (strcasecmp(unit, "y") == 0 || strcasecmp(unit, "year") == 0)
        return 'y';
    else if (strcasecmp(unit, "d") == 0 || strcasecmp(unit, "day") == 0)
        return 'd';
    else if (strcasecmp(unit, "h") == 0 || strcasecmp(unit, "hour") == 0)
        return 'h';
    else if (strcasecmp(unit, "m") == 0 || strcasecmp(unit, "min") == 0)
        return 'm';
    return '\0';
}

/**
 * Validates the given CONFIG.fields string, breaking it up and putting it
 * into the fieldsOut array.
 * @param fields CONFIG.fields value
 * @param fieldsOut Array to put the validated fields in (must be
 *                  char[MAX_FIELDS][5])
 * @param showEsc CONFIG.showEsc value
 * @return Number of fields in fieldsOut; -1 if error
 */
int validateFields(const char *fields, char fieldsOut[][5], int showEsc)
{
    char *fieldsCopy = strdup(fields);
    if (!fieldsCopy)
    {
        printf("ERROR: could not allocate memory to process fields\n");
        return -1;
    }
    int noFields = 0;

    if (fieldsCopy && fieldsCopy[0] != '\0')
    {
        char *currTok = strtok(fieldsCopy, ",");
        while (currTok)
        {
            // Make sure current field is a known one
            int valid = 0;
            for (int i = 0; i < POSSIBLE_FIELDS_LEN; i++)
            {
                if (strcmp(currTok, POSSIBLE_FIELDS[i].id) == 0)
                {
                    valid = 1;
                    break;
                }
            }

            if (valid)
            {
                if (noFields >= MAX_FIELDS)
                {
                    int total = noFields;
                    while (currTok)
                    {
                        total++;
                        currTok = strtok(NULL, ",");
                    }

                    free(fieldsCopy);
                    printf("ERROR: too many fields given (max %d, given "
                        "%d)\n", MAX_FIELDS, total);
                    return -1;
                }

                // Queue this field up
                strncpy(fieldsOut[noFields], currTok, 4);
                fieldsOut[noFields][4] = '\0';
                noFields++;
            }
            else
            {
                printf("ERROR: unrecognised field name \"%s\"\n", currTok);
                free(fieldsCopy);
                return -1;
            }

            currTok = strtok(NULL, ",");
        }

        // If no-escape-codes mode, we need to strip out colour palette
        // fields since they are not supported. For good measure, we also
        // remove any blank space padding above them.
        if (!showEsc)
        {
            int write = 0;
            for (int read = 0; read < noFields; read++)
            {
                // Skip clrs, clba or clbr
                if (strcmp(fieldsOut[read], "clrs") == 0 ||
                    strcmp(fieldsOut[read], "clba") == 0 ||
                    strcmp(fieldsOut[read], "clbr") == 0)
                    continue;
                // Skip space if previous ele was clrs
                if (strcmp(fieldsOut[read], " ") == 0 && read > 0 &&
                    (strcmp(fieldsOut[read - 1], "clrs") == 0 ||
                    strcmp(fieldsOut[read - 1], "clba") == 0 ||
                    strcmp(fieldsOut[read - 1], "clbr") == 0))
                    continue;
                // Keep ele
                if (write != read)
                    strcpy(fieldsOut[write], fieldsOut[read]);
                write++;
            }
            noFields = write;
        }
    }

    free(fieldsCopy);
    return noFields;
}

/**
 * Checks if the SHORKFETCH version in a read shorkfetch.conf is valid and
 * compatible with the current SHORKFETCH version. It specifically checks
 * the first two numbers, as a change in them could mean a significant
 * internal change. This automatically handles if no conf file was loaded
 * and we're using default values instead.
 * @param conf Given conf
 * @return 1 if compatible; 0 if not
 */
int versionCompatible(Config conf)
{
    // If no conf is loaded, we are already using valid default values
    if (!LOADED_CONF)
        return 1;

    // If no loaded version given, we must assume conf may be
    // invalid/compromised
    if (conf.ver[0] == '\0')
        return 0;

    // The first three chars will contain the two numbers we need to compare
    return strncmp(conf.ver, VERSION, 3) == 0;
}

/**
 * Writes shorkfetch.conf.
 */
void writeConf(Config conf, int suppVerWarning)
{
    char path[PATH_MAX];

    // Create directory to store the conf file - this is broken into parts
    // in case the system does not have .config/
    snprintf(path, PATH_MAX, "%s/.config/", getenv("HOME"));
    mkdir(path, 0755);
    strncat(path, "shorkutils/", PATH_MAX - strlen(path) - 1);
    mkdir(path, 0755);

    strncat(path, "shorkfetch.conf", PATH_MAX - strlen(path) - 1);
    FILE *stream = fopen(path, "w");
    if (stream)
    {
        if (!suppVerWarning)
        {
            snprintf(conf.ver, CONF_VER_LEN, "%s", VERSION);
            fprintf(stream, "ver=%s\n", conf.ver);
        }
        else if (conf.ver[0] != '\0')
            fprintf(stream, "ver=%s\n", conf.ver);
        fprintf(stream, "artExpr=%d\n", conf.artExpr);
        fprintf(stream, "artSpacing=%d\n", conf.artSpacing);
        fprintf(stream, "barSize=%d\n", conf.barSize);
        fprintf(stream, "captSpacing=%d\n", conf.captSpacing);
        if (conf.charBar == '\0')
            fprintf(stream, "charBar=\n");
        else
            fprintf(stream, "charBar=%c\n", conf.charBar);
        if (conf.charBullet == '\0')
            fprintf(stream, "charBullet=\n");
        else
            fprintf(stream, "charBullet=%c\n", conf.charBullet);
        if (conf.charCaptDelim == '\0')
            fprintf(stream, "charCaptDelim=\n");
        else
            fprintf(stream, "charCaptDelim=%c\n", conf.charCaptDelim);
        if (conf.charPlhldr == '\0')
            fprintf(stream, "charPlhldr=\n");
        else
            fprintf(stream, "charPlhldr=%c\n", conf.charPlhldr);
        if (conf.charSep == '\0')
            fprintf(stream, "charSep=\n");
        else
            fprintf(stream, "charSep=%c\n", conf.charSep);
        fprintf(stream, "colArt=%s\n", conf.colArt);
        fprintf(stream, "colBullet=%s\n", conf.colBullet);
        fprintf(stream, "colCapt=%s\n", conf.colCapt);
        fprintf(stream, "colPctHigh=%s\n", conf.colPctHigh);
        fprintf(stream, "colPctLow=%s\n", conf.colPctLow);
        fprintf(stream, "colPctMed=%s\n", conf.colPctMed);
        fprintf(stream, "colPlhldr=%s\n", conf.colPlhldr);
        fprintf(stream, "colSep=%s\n", conf.colSep);
        fprintf(stream, "compact=%d\n", conf.compact);
        fprintf(stream, "dtCapt=%d\n", conf.dtCapt);
        fprintf(stream, "dtFormat=%s\n", conf.dtFormat);
        fprintf(stream, "fields=%s\n", conf.fields);
        fprintf(stream, "maxDataUnit=%c\n", conf.maxDataUnit);
        fprintf(stream, "maxTimeUnit=%c\n", conf.maxTimeUnit);
        fprintf(stream, "mode=%d\n", conf.mode);
        fprintf(stream, "pctType=%d\n", conf.pctType);
        fprintf(stream, "showABD=%d\n", conf.showABD);
        fprintf(stream, "showArt=%d\n", conf.showArt);
        fprintf(stream, "showConnNames=%d\n", conf.showConnNames);
        fprintf(stream, "showCPUArch=%d\n", conf.showCPUArch);
        fprintf(stream, "showEsc=%d\n", conf.showEsc);
        fprintf(stream, "showIHA=%d\n", conf.showIHA);
        fprintf(stream, "showIP=%d\n", conf.showIP);
        fprintf(stream, "showOSArch=%d\n", conf.showOSArch);
        fprintf(stream, "showRev=%d\n", conf.showRev);
        fprintf(stream, "suppVerWarning=%d\n", suppVerWarning);
        fprintf(stream, "uniformCapts=%d\n", conf.uniformCapts);
        fprintf(stream, "useAMD64Nomen=%d\n", conf.useAMD64Nomen);
        fprintf(stream, "useBatNums=%d\n", conf.useBatNums);
        
        fflush(stream);
        fsync(fileno(stream));
        fclose(stream);
    }
}
