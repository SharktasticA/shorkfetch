/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling date and ##
    ## time                                             ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "../shorkcommon/shorkmenu.h"

#include "datetime.h"
#include "globals.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/utsname.h>



/**
 * @return Heap-allocated string containing current date and time; NULL if
 *         error
 */
char *getDatetime(void)
{
    char *result = malloc(DATETIME_LEN);
    if (!result)
        return NULL;

    time_t now = time(NULL);
    struct tm *localTZ = localtime(&now);
    if (!localTZ)
    {
        free(result);
        return NULL;
    }

    if (strftime(result, DATETIME_LEN, CONFIG.dtFormat, localTZ) == 0)
    {
        free(result);
        return NULL;
    }

    return result;
}

/**
 * @return String containing uptime; NULL if undetermined/error
 */
char *getUptime(void)
{
    char *uptime = malloc(UPTIME_LEN);
    if (!uptime)
        return NULL;
    uptime[0] = '\0'; 

    FILE *fStream = fopen("/proc/uptime", "r");
    if (fStream)
    {
        double seconds;
        if (fscanf(fStream, "%lf", &seconds) == 1)
        {
            long totalMin = (long)seconds / 60;
            long years = 0, days = 0, hours = 0, minutes;
            switch (CONFIG.maxTimeUnit)
            {
                case 'y':
                    years = totalMin / 525600;
                    days = (totalMin % 525600) / 1440;
                    hours = (totalMin % 1440) / 60;
                    minutes = totalMin % 60;
                    break;
                case 'd':
                    days = totalMin / 1440;
                    hours = (totalMin % 1440) / 60;
                    minutes = totalMin % 60;
                    break;
                case 'h':
                    hours = totalMin / 60;
                    minutes = totalMin % 60;
                    break;
                default:
                    minutes = totalMin;
                    break;
            }

            const char *sep = COMPACT ? ":" : ", ";
            if (years > 0)
                snprintf(uptime, UPTIME_LEN, "%ldy%s%ldd%s%ldh%s%ldm",
                    years, sep,  days, sep, hours, sep, minutes);
            else if (days > 0)
                snprintf(uptime, UPTIME_LEN, "%ldd%s%ldh%s%ldm", days, sep,
                    hours, sep, minutes);
            else if (hours > 0)
                snprintf(uptime, UPTIME_LEN, "%ldh%s%ldm", hours, sep,
                    minutes);
            else
                snprintf(uptime, UPTIME_LEN, "%ldm", minutes);
        }
        fclose(fStream);
    }

    return uptime;
}
