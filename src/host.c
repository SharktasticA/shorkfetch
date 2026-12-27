/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling the      ##
    ## computer's (host) name                           ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "../shorkcommon/general.h"
#include "../shorkcommon/shorkmenu.h"

#include "host.h"
#ifndef NO_STR_CLEANING
#include "replacements.h"
#endif

#include <ctype.h>
#include <linux/limits.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>



/**
 * Gets any DMI/SMBIOS info useful for identifying the host computer with.
 * @return Initialised DMIVals struct containing found DMI/SMBIOS info; NULL
 *         if no DMI/SMBIOS info present or error
 */
DMIVals *getDMIVals(void)
{
    struct stat st;
    if (stat("/sys/class/dmi", &st) != 0 || !S_ISDIR(st.st_mode))
        return NULL;

    DMIVals *vals = calloc(1, sizeof *vals);
    if (!vals)
        return NULL;

    readFile("/sys/class/dmi/id/sys_vendor", vals->sysVen, DMI_VAL_LEN);
    readFile("/sys/class/dmi/id/board_vendor", vals->boardVen, DMI_VAL_LEN);
    readFile("/sys/class/dmi/id/product_family", vals->prodFam, DMI_VAL_LEN);
    readFile("/sys/class/dmi/id/board_name", vals->boardName, DMI_VAL_LEN);
    readFile("/sys/class/dmi/id/product_name", vals->prodName, DMI_VAL_LEN);

    if (vals->sysVen[0] == '\0' && vals->boardVen[0] == '\0' &&
        vals->prodFam[0] == '\0' && vals->boardName[0] == '\0' &&
        vals->prodName[0] == '\0')
    {
        free(vals);
        return NULL;
    }

    return vals;
}

/**
 * Gets the host computer's name by interpreting DMI/SMBIOS values or
 * performing some platform-specific tests.
 * @param vals DMI/SMBIOS values to work with
 * @return String containing host computer's name; NULL if no host info
 *         found or error
 */
char *getHost(const DMIVals *vals)
{
    char *host = malloc(HOST_LEN);
    if (!host)
        return NULL;
    host[0] = '\0';

    // Flags if we know that host string-specific cleaning isn't needed
    int skipCleaning = 0;

    // Quick test if we're in Windows Subsystem for Linux
    int wsl = inWSL();
    if (wsl > 0)
    {
        if (wsl == 1)
            snprintf(host, HOST_LEN, "Windows Subsystem for Linux");
        else
            snprintf(host, HOST_LEN, "Windows Subsystem for Linux 2");
        skipCleaning = 1;
    }
    else if (vals)
    {
        // Quick tests if we're in virtualisation
        if (!strncasecmp(vals->sysVen, "vmware", 6))
        {
            snprintf(host, HOST_LEN, "VMware virtual machine");
            skipCleaning = 1;
        }
        else if (!strncasecmp(vals->prodName, "openstack", 6))
        {
            snprintf(host, HOST_LEN, "%s virtual machine", vals->prodName);
            skipCleaning = 1;
        }
        // Test for ASUS-specific quirks
        else if (isASUSAndChanged(vals, host))
            skipCleaning = 1;
        // Test if we're an IBM product that may be able to use our IBM type
        // number references for a precise name
        else if (isIBMAndChanged(vals, host))
            skipCleaning = 1;
        else
        {
            size_t len = 0;
            int sysVenJunk = isDMIValJunk(vals->sysVen);
            int boardVenJunk = isDMIValJunk(vals->boardVen);
            int prodFamJunk = isDMIValJunk(vals->prodFam);
            int boardNameJunk = isDMIValJunk(vals->boardName);
            int prodNameJunk = isDMIValJunk(vals->prodName);

            if (!sysVenJunk && boardVenJunk)
            {
                len += snprintf(host + len, HOST_LEN - len,
                    "%s%s", len ? " " : "", vals->sysVen);
                if (len > HOST_LEN - 1)
                    len = HOST_LEN - 1;
            }
            else if (sysVenJunk && !boardVenJunk)
            {
                len += snprintf(host + len, HOST_LEN - len,
                    "%s%s", len ? " " : "", vals->boardVen);
                if (len > HOST_LEN - 1)
                    len = HOST_LEN - 1;
            }
            else if (!sysVenJunk && !boardVenJunk)
            {
                // If both options seem similar, pick the longest, which is
                // probably the most telling
                if (strncasecmp(vals->sysVen, vals->boardVen, 4) == 0)
                {
                    // Default to system vendor
                    const char *chosenBuffer = vals->sysVen;
                    if (strlen(vals->boardVen) > strlen(vals->sysVen))
                        chosenBuffer = vals->boardVen;

                    len += snprintf(host + len, HOST_LEN - len, "%s",
                        chosenBuffer);
                }
                // If they're different, we could be looking at a system
                // integrator versus motherboard OEM situation, so we should
                // report both
                else
                    len += snprintf(host + len, HOST_LEN - len, "%s/%s",
                        vals->sysVen, vals->boardVen);
            }

            // Handle known vendors whose useful product name is ONLY in
            // prodName
            if (!prodNameJunk && (strncasecmp(host, "acer", 4) == 0 ||
                    strncasecmp(host, "hp", 2) == 0))
            {
                len += snprintf(host + len, HOST_LEN - len,
                    "%s%s", len ? " " : "", vals->prodName);
                if (len > HOST_LEN - 1)
                    len = HOST_LEN - 1;
            }
            else if (!prodFamJunk && boardNameJunk)
            {
                len += snprintf(host + len, HOST_LEN - len,
                    "%s%s", len ? " " : "", vals->prodFam);
                if (len > HOST_LEN - 1)
                    len = HOST_LEN - 1;
            }
            else if (prodFamJunk && !boardNameJunk)
            {
                len += snprintf(host + len, HOST_LEN - len,
                    "%s%s", len ? " " : "", vals->boardName);
                if (len > HOST_LEN - 1)
                    len = HOST_LEN - 1;
            }
            // If both aren't "junk", we see if they are similar then pick
            // the longest. Otherwise, we default to product family.
            else if (!prodFamJunk && !boardNameJunk)
            {
                const char *chosenBuffer = vals->prodFam;
                if (strncasecmp(vals->prodFam, vals->boardName, 4) ==
                    0 && strlen(vals->boardName) > strlen(vals->prodFam))
                    chosenBuffer = vals->boardName;

                len += snprintf(host + len, HOST_LEN - len, "%s%s",
                    len ? " " : "", chosenBuffer);
                if (len > HOST_LEN - 1)
                    len = HOST_LEN - 1;
            }
        }
    }

#ifndef NO_STR_CLEANING
    if (!skipCleaning)
    {
        // Apply company name replacements
        int replaces = 0;
        for (int i = 0; i < COMPANY_REPLACES_LEN; i++)
        {
            if (COMPANY_REPLACES[i].standalone && replaces > 0)
                continue;
            else if (strstr(host, COMPANY_REPLACES[i].match))
            {
                char *tmp = findReplace(host, HOST_LEN,
                    COMPANY_REPLACES[i].match,
                    COMPANY_REPLACES[i].replacement);
                if (tmp)
                {
                    strncpy(host, tmp, HOST_LEN - 1);
                    host[HOST_LEN - 1] = '\0';
                    free(tmp);
                    replaces++;
                }
            }
        }

        // Apply product name replacements
        replaces = 0;
        for (int i = 0; i < PROD_NAME_REPLACES_LEN; i++)
        {
            if (PROD_NAME_REPLACES[i].standalone && replaces > 0)
                continue;
            else if (strstr(host, PROD_NAME_REPLACES[i].match))
            {
                char *tmp = findReplace(host, HOST_LEN,
                    PROD_NAME_REPLACES[i].match,
                    PROD_NAME_REPLACES[i].replacement);
                if (tmp)
                {
                    strncpy(host, tmp, HOST_LEN - 1);
                    host[HOST_LEN - 1] = '\0';
                    free(tmp);
                    replaces++;
                }
            }
        }

        // Apply generic deletions
        for (int i = 0; i < DELETIONS_LEN; i++)
        {
            const char *pattern = DELETIONS[i];
            if (!strstr(host, pattern))
                continue;
            char *tmp = findErase(host, HOST_LEN, pattern);
            if (tmp)
            {
                strncpy(host, tmp, HOST_LEN - 1);
                host[HOST_LEN - 1] = '\0';
                free(tmp);
            }
        }
    }

    // Apply compact replacements
    if (COMPACT)
    {
        int replaces = 0;
        for (int i = 0; i < COMPACT_HOST_REPLACES_LEN; i++)
        {
            if (COMPACT_HOST_REPLACES[i].standalone && replaces > 0)
                continue;
            else if (strstr(host, COMPACT_HOST_REPLACES[i].match))
            {
                char *tmp = findReplace(host, HOST_LEN,
                    COMPACT_HOST_REPLACES[i].match,
                    COMPACT_HOST_REPLACES[i].replacement);
                strncpy(host, tmp, HOST_LEN - 1);
                host[HOST_LEN - 1] = '\0';
                free(tmp);
                replaces++;
            }
        }

        int strLen  = strlen(host);
        while (strLen > 0 && host[strLen - 1] == ' ')
            strLen--;
        if (strLen > 0 && host[strLen - 1] == ')')
        {
            for (int i = strLen - 1; i >= 0; i--)
            {
                if (host[i] == '(')
                {
                    host[i] = '\0';
                    break;
                }
            }
        }
    }
#else
    (void)skipCleaning;
#endif

    // Catch if the first and second words are duplicates
    size_t firstWordLen = strcspn(host, " ");
    char *secondWordStart = host + firstWordLen + 1;
    if (host[firstWordLen] == ' ' &&
        strncmp(host, secondWordStart, firstWordLen) == 0)
    {
        char charAfterSecond = secondWordStart[firstWordLen];
        if (charAfterSecond == ' ' || charAfterSecond == '\0')
            memmove(host, secondWordStart, strlen(secondWordStart) + 1);
    }

    return host;
}

/**
 * Tests if we're running inside a Windows Subsystem for Linux environment
 * by checking the kernel version, and returns the WSL version.
 * @return 1 if inside WSL1; 2 if inside WSL2; 0 if not; -1 if error
 */
int inWSL(void)
{
    char buffer[256] = { 0 };
    FILE *fStream = fopen("/proc/version", "r");
    if (!fStream)
        return -1;

    size_t len = fread(buffer, 1, 255, fStream);
    fclose(fStream);
    buffer[len] = '\0';

    // WSL kernels should always have "Microsoft" or "microsoft"
    if (!strcasestr(buffer, "microsoft"))
        return 0;

    // WSL2's looks like "6.18.58.1-microsoft-standard-WSL2"
    if (strcasestr(buffer, "wsl2"))
        return 2;

    // WSL1's looks like "4.4.0-43-Microsoft"
    if (strstr(buffer, "-Microsoft"))
        return 1;

    return 0;
}

#ifndef NO_STR_CLEANING
/**
 * Tests if we're running inside an ASUS computer, and if so, tries to get a
 * host string via known ASUS-specific DMI value quirks.
 * @param vals DMI/SMBIOS values to work with
 * @param host Host string to potentially fill
 * @return 1 if ASUS and host replaced; 0 if not or error 
 */
int isASUSAndChanged(const DMIVals *vals, char *host)
{
    // Only proceed if the DMI/SMBIOS values and host strings are present,
    // any vendor value starts with "ASUS", and we have a board name value
    if (!vals || !host || strncmp(vals->sysVen, "ASUS", 4) != 0)
        return 0;

    // Catch Vivobooks with a product name like
    // "VivoBook 12_ASUS Laptop E203MAH_E203MAH" that we can extract just
    // "VivoBook 12" from
    if ((strstr(vals->prodName, "VivoBook 1") ||
            strstr(vals->prodName, "Vivobook 1")) &&
        strstr(vals->prodName, "_ASUS"))
    {
        const char *needle = strstr(vals->prodName, "_ASUS");
        if (needle)
        {
            snprintf(host, HOST_LEN, "ASUS %.*s",
                (int)(needle - vals->prodName), vals->prodName);
            // Normalise to "Vivobook"
            char *c = strstr(host, "VivoBook");
            if (c) c[4] = 'b';
            return 1;
        }
    }
    // Catch Vivobooks that do not have their size in their product name,
    // but can still be inferred from their board name. For example, the
    // "15" in "M1502IA".
    else if (strcasecmp(vals->prodFam, "Vivobook") == 0 && 
        strlen(vals->boardName) >= 7 && vals->boardName[1] == '1' &&
        isdigit((unsigned char)vals->boardName[2]))
    {
        snprintf(host, HOST_LEN, "ASUS Vivobook %c%c", vals->boardName[1],
            vals->boardName[2]);
        return 1;
    }

    return 0;
}
#endif

/**
 * Tests if a given /sys/class/dmi/id/... value is "junk".
 * @param str String to test
 * @return 1 if junk, length less than 2, all-zero; 0 if not
 */
int isDMIValJunk(const char *str)
{
    if (!str || str[0] == '\0' || strlen(str) <= 1)
        return 1;

    int allZero = 1;
    for (; *str != '\0'; str++)
    {
        if (*str != '0')
        {
            allZero = 0;
            break;
        }
    }
    if (allZero)
        return 1;

    for (int i = 0; i < DMI_JUNK_LEN; i++)
        if (strcasecmp(str, DMI_JUNK[i]) == 0)
            return 1;

    return 0;
}

#ifndef NO_STR_CLEANING
/**
 * Tests if we're running inside an IBM computer, and if so, try to assign a
 * specific host string via an IBM type number dictionary.
 * @param vals DMI/SMBIOS values to work with
 * @param host Host string to potentially fill
 * @return 1 if IBM and host replaced; 0 if not or error 
 */
int isIBMAndChanged(const DMIVals *vals, char *host)
{
    // Only proceed if the DMI/SMBIOS values and host strings are present,
    // any vendor value starts with "IBM", and we have a board name value
    if (!vals || !host || strncmp(vals->sysVen, "IBM", 3) != 0 ||
        strncmp(vals->boardVen, "IBM", 3) != 0 ||
        vals->boardName[0] == '\0')
        return 0;

    // Make sure the 4 chars of vals->boardName are numeric
    for (int i = 0; i < 4; i++)
        if (!isdigit((unsigned char)vals->boardName[i]))
            return 0;

    char type[5];
    memcpy(type, vals->boardName, 4);
    type[4] = '\0';

    for (int i = 0; i < IBM_TYPES_LEN; i++)
    {
        if (strcmp(type, IBM_TYPES[i].type) == 0)
        {
            char family[16] = {0};
            if (IBM_TYPES[i].family == PF_THINKPAD)
                snprintf(family, sizeof family, "ThinkPad ");
            snprintf(host, HOST_LEN, "IBM %s%s", family, IBM_TYPES[i].name);
            return 1;
        }
    }

    return 0;
}
#endif
