/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling the      ##
    ## operating system's name                          ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "../shorkcommon/shorkmenu.h"

#include "globals.h"
#include "uptime.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/utsname.h>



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
            long days = 0, hours = 0, minutes;
            switch (CONFIG.maxTimeUnit)
            {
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
            if (days > 0)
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
