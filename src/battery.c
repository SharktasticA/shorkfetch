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
#include "../shorkcommon/shorkmenu.h"

#include "battery.h"
#include "globals.h"

#include <linux/limits.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



static const BatteryStatus BATTERY_STATUSES[] = {
    { "Charging",       "charging", "+", "high" },
    { "Discharging",    "draining", "-", "low" },
    { "Full",           "full",     "=", "high" },
    { "Not charging",   "constant", "=", "med" },
    { "Unknown",        "unknown",  "?", "med" },
    {0}
};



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
    char buffer[BATTERY_VAL_LEN - 1] = {0};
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
        if (!readFile(path, buffer, sizeof(buffer)) && buffer[0] == '0')
            continue;

        // Clear leftovers from a potential previously skipped battery
        memset(&batteries[found], 0, sizeof batteries[found]);

        size_t nameLen = 0;
        if (!CONFIG.useBatNums)
        {
            // Try to get manufacturer + model name as battery's name
            snprintf(path, PATH_MAX,
                "/sys/class/power_supply/BAT%d/manufacturer", i);
            if (!readFile(path, buffer, sizeof(buffer)))
            {
                nameLen += snprintf(batteries[found].name, BATTERY_VAL_LEN,
                    "%s", buffer);
                if (nameLen >= BATTERY_VAL_LEN)
                    nameLen = BATTERY_VAL_LEN - 1;
            }
            snprintf(path, PATH_MAX,
                "/sys/class/power_supply/BAT%d/model_name", i);
            if (!readFile(path, buffer, sizeof(buffer)))
                snprintf(batteries[found].name + nameLen,
                    BATTERY_VAL_LEN - nameLen, "%s%s", nameLen ? " " : "",
                    buffer);
        }

        // if CONFIG.useBatNums=1 or as a fallback, use the sysfs-derived
        // battery number as the name
        if (nameLen == 0)
            snprintf(batteries[found].name, BATTERY_VAL_LEN, "#%d", i + 1);

        snprintf(path, PATH_MAX, "/sys/class/power_supply/BAT%d/status", i);
        if (!readFile(path, buffer, sizeof(buffer)))
        {
            for (int i = 0; BATTERY_STATUSES[i].colour != NULL; i++)
                if (strcmp(BATTERY_STATUSES[i].kernel, buffer) == 0)
                    batteries[found].status = BATTERY_STATUSES[i];
            if (batteries[found].status.kernel == NULL)
                continue;
        }

        batteries[found].charge = -1;
        long now = 0, full = 0;

        // Try to calculate charge based on energy_now and energy_full to
        // take into account possible battery degradation
        snprintf(path, PATH_MAX,
            "/sys/class/power_supply/BAT%d/energy_now", i);
        if (!readFile(path, buffer, sizeof(buffer)))
        {
            char *end;
            now = strtol(buffer, &end, 10);
        }
        snprintf(path, PATH_MAX,
            "/sys/class/power_supply/BAT%d/energy_full", i);
        if (!readFile(path, buffer, sizeof(buffer)))
        {
            char *end;
            full = strtol(buffer, &end, 10);
        }
        if (full > 0)
            batteries[found].charge = (now * 100) / full;

        // Fallback: use the given capacity value (does NOT take into
        // account possible battery degradation)
        if (batteries[found].charge == -1)
        {
            snprintf(path, PATH_MAX,
                "/sys/class/power_supply/BAT%d/capacity", i);
            if (!readFile(path, buffer, sizeof(buffer)))
            {
                char *end;
                long v = strtol(buffer, &end, 10);
                if (end != buffer && v >= 0 && v <= 100)
                    batteries[found].charge = (int)v;
            }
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
    char *colPctMed, char *colPctHigh, char *colPlhldr,
    const char *colReset)
{
    if (!battery || battery->charge == -1 || battery->name[0] == '\0' ||
        battery->status.kernel == NULL)
        return NULL;

    char *result = malloc(BATTERY_LEN);
    if (!result)
        return NULL;
    result[0] = '\0';

    char *pctCol = colPctLow;
    if (battery->charge >= 70)
        pctCol = colPctHigh;
    else if (battery->charge >= 30)
        pctCol = colPctMed;

    if (CONFIG.pctType == PT_BAR)
    {
        char *bar = getProgressBar(CONFIG.barSize, CONFIG.charBar,
            CONFIG.charPlhldr, pctCol, colPlhldr, colReset,
            battery->charge);
        snprintf(result, BATTERY_LEN, "%s %s", battery->name, bar);
        free(bar);
    }
    else
    {
        char *statusCol = colPctMed;
        if (strcmp(battery->status.colour, "high") == 0)
            statusCol = colPctHigh;
        else if (strcmp(battery->status.colour, "low") == 0)
            statusCol = colPctLow;

        snprintf(result, BATTERY_LEN, "%s (%s%d%%%s, %s%s%s)",
            battery->name, pctCol, battery->charge, colReset, statusCol,
            COMPACT ? battery->status.compact : battery->status.normal,
            colReset);
    }

    return result;
}
