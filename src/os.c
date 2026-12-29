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



#include "../shorkcommon/general.h"
#include "../shorkcommon/shorkmenu.h"

#include "globals.h"
#ifndef NO_STR_CLEANING
#include "replacements.h"
#endif
#include "os.h"

#include <fcntl.h> 
#include <linux/stat.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>



/**
 * @param u Parsed uname data
 * @param uStatus The status returned from uname attempt
 * @param osArch OS architecture substr to add (can be NULL to skip)
 * @return Heap-allocated string containing the OS/Linux distro's name; NULL
 *         if undetermined/error
 */
char *getOS(struct utsname u, int uStatus, char *osArch)
{
    char *os = malloc(OS_LEN);
    if (!os)
        return NULL;
    os[0] = '\0';

    // Try os-release
    FILE *fStream = fopen("/etc/os-release", "r");
    if (fStream)
    {
        char buffer[OS_LEN];
        while (fgets(buffer, sizeof(buffer), fStream))
        {
            if (strncmp(buffer, "PRETTY_NAME=", 12) == 0)
            {
                char *extract = extractFromPoint(buffer, OS_LEN, '=');
                strncpy(os, extract, OS_LEN - 1);
                free(extract);
                break;
            }
        }
        fclose(fStream);
    }

    // Try issue
    if (os[0] == '\0')
    {
        fStream = fopen("/etc/issue", "r");
        if (fStream)
        {
            char buffer[OS_LEN];
            if (fgets(buffer, sizeof(buffer), fStream))
            {
                int len = strlen(buffer);
                if (len > 0 && buffer[len - 1] == '\n')
                    buffer[len - 1] = '\0';
                char *p = strchr(buffer, '\\');
                if (p)
                    *p = '\0';
                strncpy(os, buffer, OS_LEN - 1);
                os[OS_LEN - 1] = '\0';
            }
            fclose(fStream);
        }
    }

    // Try uname -o
    if (os[0] == '\0')
        if (uStatus == 0)
            strncpy(os, u.sysname, OS_LEN - 1);

    // Fallback
    if (os[0] == '\0')
    {
        free(os);
        return NULL;
    }

    // If the name is wrapped in apostrophes, remove them
    if (os[0] == '\'')
    {
        int osLen = strlen(os);
        if (osLen >= 2 && os[osLen - 1] == '\'')
        {
            memmove(os, os + 1, osLen - 2);
            os[osLen - 2] = '\0';
        }
    }
    
    if (COMPACT)
    {
        // Remove trailing bracketed substring if present
        int osLen = strlen(os);
        if (osLen > 0 && os[osLen - 1] == ')')
        {
            for (int i = osLen - 1; i > 0; i--)
            {
                if (os[i] == '(' && i > 0 && os[i - 1] == ' ')
                {
                    os[i - 1] = '\0';
                    break;
                }
            }
        }

#ifndef NO_STR_CLEANING
        int replaces = 0;
        for (int i = 0; COMPACT_OS_REPLACES[i].match != NULL; i++)
        {
            if (COMPACT_OS_REPLACES[i].standalone && replaces > 0)
                continue;
            else if (strstr(os, COMPACT_OS_REPLACES[i].match))
            {
                char *tmp = findReplace(os, OS_LEN,
                    COMPACT_OS_REPLACES[i].match,
                    COMPACT_OS_REPLACES[i].replacement);
                strncpy(os, tmp, OS_LEN - 1);
                os[OS_LEN - 1] = '\0';
                free(tmp);
                replaces++;
            }
        }
#endif
    }
    
    // Append kernel architecture (if present)
    if (osArch && osArch[0] != '\0')
    {
        size_t prevLen = strlen(os);
        size_t newLen = prevLen + strlen(osArch) + 2;

        char *tmp = realloc(os, newLen);
        if (tmp)
        {
            os = tmp;
            snprintf(os + prevLen, newLen - prevLen, " %s", osArch);
        }
    }

    return os;
}

/**
 * @return Heap-allocated string containing OS install age; NULL if
 *         unavailable/error
 */
char *getOSAge(void)
{
#if defined(SYS_statx) && defined(STATX_BTIME)
    struct statx stx;
    // TODO: this would otherwise ENOSYS on kernel 4.11 or older, so we need
    // a fallback solution eventually
    if (syscall(SYS_statx, AT_FDCWD, "/", 0, STATX_BTIME, &stx) != 0)
        return NULL;

    // Make sure the filesystem has a timestamp to use
    if (!(stx.stx_mask & STATX_BTIME) || stx.stx_btime.tv_sec <= 0)
        return NULL;

    time_t now = time(NULL);
    if (now == (time_t)-1 || now < stx.stx_btime.tv_sec)
        return NULL;

    char *result = malloc(OS_AGE_LEN);
    if (!result)
        return NULL;

    long long totalMin = (now - stx.stx_btime.tv_sec) / 60;
    long long years = 0, days = 0, hours = 0, minutes;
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
        snprintf(result, OS_AGE_LEN, "%lldy%s%lldd%s%lldh%s%lldm", years,
            sep, days, sep, hours, sep, minutes);
    else if (days > 0)
        snprintf(result, OS_AGE_LEN, "%lldd%s%lldh%s%lldm", days, sep,
            hours, sep, minutes);
    else if (hours > 0)
        snprintf(result, OS_AGE_LEN, "%lldh%s%lldm", hours, sep, minutes);
    else
        snprintf(result, OS_AGE_LEN, "%lldm", minutes);

    return result;
#else
    return NULL;
#endif
}

/**
 * @param u Parsed uname data
 * @param uStatus The status returned from uname attempt
 * @return String containing the kernel's architecture; NULL if
 *         undetermined/error
 */
char *getOSArch(struct utsname u, int uStatus)
{
    size_t len = 0;
    if (uStatus == 0)
        len = strnlen(u.machine, sizeof u.machine);

    char *osArch = malloc(len + 1);
    if (!osArch)
        return NULL;

    if (len > 0)
        memcpy(osArch, u.machine, len);
    osArch[len] = '\0';
    return osArch;
}
