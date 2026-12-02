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



#include "../shorkcommon/general.h"

#include "battery.h"

#include <ctype.h>
#include <linux/limits.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>



/**
 * Gets possible batteries found within sysfs, their name, charge and
 * status.
 * @param countOut Number of batteries found
 * @return Array of found batteries; NULL if none found or error
 */
Battery *getBatteries(int *countOut)
{
    if (countOut)
        *countOut = 0;

    struct stat st;
    if (stat("/sys/class/power_supply/BAT0", &st) != 0 ||
        !S_ISDIR(st.st_mode))
        return NULL;

    Battery *batteries = calloc(MAX_BATTERIES, sizeof *batteries);
    if (!batteries)
        return NULL;

    char path[PATH_MAX] = {0};
    char buffer[BATTERY_VAL_LEN] = {0};
    int found = 0;

    for (int i = 0; i < MAX_BATTERIES; i++)
    {
        snprintf(path, PATH_MAX, "/sys/class/power_supply/BAT%d", i);
        // BAT0 presence already checked at the start of func
        if (i > 0 && (stat(path, &st) != 0 || !S_ISDIR(st.st_mode)))
            continue;

        // Skip batteries explicitly reported as not installed
        snprintf(path, PATH_MAX, "/sys/class/power_supply/BAT%d/present",
            i);
        if (!readFile(path, buffer, BATTERY_VAL_LEN) && buffer[0] == '0')
            continue;

        size_t nameLen = 0;
        // Try to get manufacturer + model name as battery's name
        snprintf(path, PATH_MAX,
            "/sys/class/power_supply/BAT%d/manufacturer", i);
        if (!readFile(path, buffer, BATTERY_VAL_LEN))
        {
            nameLen += snprintf(batteries[found].name, BATTERY_VAL_LEN,
                "%s", buffer);
            if (nameLen >= BATTERY_VAL_LEN)
                nameLen = BATTERY_VAL_LEN - 1;
        }
        snprintf(path, PATH_MAX, "/sys/class/power_supply/BAT%d/model_name",
            i);
        if (!readFile(path, buffer, BATTERY_VAL_LEN))
            snprintf(batteries[found].name + nameLen,
                BATTERY_VAL_LEN - nameLen, "%s%s", nameLen ? " " : "",
                buffer);

        // Fallback to using the sysfs nomenclature as the name
        if (!batteries[found].name[0])
            snprintf(batteries[found].name, BATTERY_VAL_LEN, "BAT%d", i);

        snprintf(path, PATH_MAX, "/sys/class/power_supply/BAT%d/status", i);
        if (!readFile(path, buffer, BATTERY_VAL_LEN))
        {
            for (char *c = buffer; *c; c++)
                *c = (char)tolower((unsigned char)*c);
            snprintf(batteries[found].status, BATTERY_VAL_LEN, "%s",
                buffer);
        }

        batteries[found].charge = -1;
        snprintf(path, PATH_MAX, "/sys/class/power_supply/BAT%d/capacity",
            i);
        if (!readFile(path, buffer, BATTERY_VAL_LEN))
        {
            char *end;
            long v = strtol(buffer, &end, 10);
            if (end != buffer && v >= 0 && v <= 100)
                batteries[found].charge = (int)v;
        }

        found++;
    }

    if (found == 0)
    {
        free(batteries);
        return NULL;
    }

    if (countOut)
        *countOut = found;
    return batteries;
}

/**
 * Interprets the given battery information into a single string summarising
 * its values.
 * @return String containing the battery's name, charge percentage and
 *         current status; NULL if error
 */
char *interpretBattery(const Battery *battery, char *colPctLow,
    char *colPctMed, char *colPctHigh, const char *colReset)
{
    if (!battery || battery->charge == -1 || battery->name[0] == '\0' ||
        battery->status[0] == '\0')
        return NULL;

    char *result = malloc(BATTERY_LEN);
    if (!result)
        return NULL;
    result[0] = '\0';

    char *col = colPctLow;
    if (battery->charge >= 70)
        col = colPctHigh;
    else if (battery->charge >= 25)
        col = colPctMed;

    snprintf(result, BATTERY_LEN, "%s (%s%d%%%s, %s)", battery->name, col,
        battery->charge, colReset, battery->status);
    return result;
}
