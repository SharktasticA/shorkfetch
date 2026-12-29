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



static const char *const DMI_JUNK[] = {
    "To be filled by O.E.M.",
    "Not Available",
    "None",
    "No Asset Tag",
    "Default string",
    NULL
};

#ifndef NO_STR_CLEANING
// Hardcoded IBM type numbers to use in isIBMAndChanged(). We only record
// product series that include members post-DMI 2.0 (1998), which for
// ThinkPads, may provide the IBM type number but not the product name.
static const struct TypeName IBM_TYPES[] = {
    { "1161", PF_THINKPAD, "i Series 1200/1300" },
    { "1171", PF_THINKPAD, "130/i Series 1200/1300" },
    { "1829", PF_THINKPAD, "R50/R51" },
    { "1830", PF_THINKPAD, "R50/R51" },
    { "1831", PF_THINKPAD, "R50/R51" },
    { "1832", PF_THINKPAD, "R50p" },
    { "1833", PF_THINKPAD, "R50p" },
    { "1834", PF_THINKPAD, "R50e" },
    { "1836", PF_THINKPAD, "R50/R51" },
    { "1840", PF_THINKPAD, "R50/R51" },
    { "1841", PF_THINKPAD, "R50/R51" },
    { "1842", PF_THINKPAD, "R50e" },
    { "1843", PF_THINKPAD, "R51e" },
    { "1844", PF_THINKPAD, "R51e" },
    { "1845", PF_THINKPAD, "R51e" },
    { "1846", PF_THINKPAD, "R52" },
    { "1847", PF_THINKPAD, "R52" },
    { "1848", PF_THINKPAD, "R52" },
    { "1849", PF_THINKPAD, "R52" },
    { "1850", PF_THINKPAD, "R52" },
    { "1858", PF_THINKPAD, "R52" },
    { "1859", PF_THINKPAD, "R52" },
    { "1860", PF_THINKPAD, "R52" },
    { "1861", PF_THINKPAD, "R52" },
    { "1862", PF_THINKPAD, "R52" },
    { "1863", PF_THINKPAD, "R52" },
    { "1864", PF_THINKPAD, "X41" },
    { "1865", PF_THINKPAD, "X41" },
    { "1866", PF_THINKPAD, "X41 Tablet" },
    { "1867", PF_THINKPAD, "X41 Tablet" },
    { "1869", PF_THINKPAD, "X41 Tablet" },
    { "1870", PF_THINKPAD, "R52" },
    { "2366", PF_THINKPAD, "T30" },
    { "2367", PF_THINKPAD, "T30" },
    { "2369", PF_THINKPAD, "X40" },
    { "2370", PF_THINKPAD, "X40" },
    { "2371", PF_THINKPAD, "X40" },
    { "2372", PF_THINKPAD, "X40" },
    { "2373", PF_THINKPAD, "T40/T41/T42/p" },
    { "2374", PF_THINKPAD, "T40/T41/T42/p" },
    { "2375", PF_THINKPAD, "T40/T41/T42/p" },
    { "2376", PF_THINKPAD, "T40/T41/T42/p" },
    { "2378", PF_THINKPAD, "T40/T41/T42/p" },
    { "2379", PF_THINKPAD, "T40/T41/T42/p" },
    { "2382", PF_THINKPAD, "X40" },
    { "2384", PF_THINKPAD, "G40" },
    { "2386", PF_THINKPAD, "X40" },
    { "2387", PF_THINKPAD, "G40" },
    { "2388", PF_THINKPAD, "G40" },
    { "2389", PF_THINKPAD, "G40" },
    { "2525", PF_THINKPAD, "X41" },
    { "2526", PF_THINKPAD, "X41" },
    { "2527", PF_THINKPAD, "X41" },
    { "2528", PF_THINKPAD, "X41" },
    { "2607", PF_THINKPAD, "235" },
    { "2609", PF_THINKPAD, "240 Series/i Series 1124" },
    { "2611", PF_THINKPAD, "i Series 1400/1500" },
    { "2612", PF_THINKPAD, "240X" },
    { "2621", PF_THINKPAD, "i Series 1400/1500" },
    { "2624", PF_THINKPAD, "390X/i Series 1700" },
    { "2626", PF_THINKPAD, "390/390E/i Series 1700" },
    { "2627", PF_THINKPAD, "390/390X/i Series 1700" },
    { "2628", PF_THINKPAD, "A20m/A21m/A22m/i Series 1800" },
    { "2629", PF_THINKPAD, "A20p/A21p/A22p" },
    { "2632", PF_THINKPAD, "i Series 1800" },
    { "2633", PF_THINKPAD, "A20m/A21m/A22m" },
    { "2635", PF_THINKPAD, "380/385 Series" },
    { "2639", PF_THINKPAD, "i Series s30/s31" },
    { "2640", PF_THINKPAD, "560 Series" },
    { "2643", PF_THINKPAD, "570 Series" },
    { "2644", PF_THINKPAD, "570 Series/i Series 1157" },
    { "2645", PF_THINKPAD, "600 Series" },
    { "2646", PF_THINKPAD, "600X" },
    { "2647", PF_THINKPAD, "T20/T21/T22/T23" },
    { "2648", PF_THINKPAD, "T20/T21/T22/T23" },
    { "2651", PF_THINKPAD, "i Series 1400/1500" },
    { "2652", PF_THINKPAD, "A30/A31" },
    { "2653", PF_THINKPAD, "A30p/A31p" },
    { "2654", PF_THINKPAD, "A30/A31" },
    { "2655", PF_THINKPAD, "A21e/A22e/i Series 1800" },
    { "2656", PF_THINKPAD, "R30/R31" },
    { "2657", PF_THINKPAD, "R31" },
    { "2658", PF_THINKPAD, "R32" },
    { "2659", PF_THINKPAD, "R32" },
    { "2660", PF_THINKPAD, "X20/X21/X22/X23/X24" },
    { "2661", PF_THINKPAD, "X20/i Series 1620" },
    { "2662", PF_THINKPAD, "X20/X21/X22/X23/X24" },
    { "2662", PF_THINKPAD, "i Series 1620" },
    { "2663", PF_THINKPAD, "A22e" },
    { "2664", PF_THINKPAD, "A22e" },
    { "2668", PF_THINKPAD, "T43/T43p" },
    { "2669", PF_THINKPAD, "T43/T43p" },
    { "2670", PF_THINKPAD, "R50e" },
    { "2672", PF_THINKPAD, "X30/X31/X32" },
    { "2673", PF_THINKPAD, "X30/X31/X32" },
    { "2675", PF_THINKPAD, "TransNote" },
    { "2676", PF_THINKPAD, "R31" },
    { "2677", PF_THINKPAD, "R32" },
    { "2678", PF_THINKPAD, "T43/T43p" },
    { "2679", PF_THINKPAD, "T43/T43p" },
    { "2681", PF_THINKPAD, "R40" },
    { "2682", PF_THINKPAD, "R40" },
    { "2683", PF_THINKPAD, "R40" },
    { "2684", PF_THINKPAD, "R40e" },
    { "2685", PF_THINKPAD, "R40e" },
    { "2686", PF_THINKPAD, "T43/T43p" },
    { "2687", PF_THINKPAD, "T43/T43p" },
    { "2722", PF_THINKPAD, "R40" },
    { "2723", PF_THINKPAD, "R40" },
    { "2724", PF_THINKPAD, "R40" },
    { "2881", PF_THINKPAD, "G41" },
    { "2882", PF_THINKPAD, "G41" },
    { "2883", PF_THINKPAD, "R51" },
    { "2884", PF_THINKPAD, "X30/X31/X32" },
    { "2885", PF_THINKPAD, "X30/X31/X32" },
    { "2886", PF_THINKPAD, "G41" },
    { "2887", PF_THINKPAD, "R51" },
    { "2888", PF_THINKPAD, "R51" },
    { "2889", PF_THINKPAD, "R51" },
    { "2894", PF_THINKPAD, "R51" },
    { "2895", PF_THINKPAD, "R51" },
    { "2896", PF_THINKPAD, "R40" },
    { "2897", PF_THINKPAD, "R40" },
    { "2898", PF_THINKPAD, "R40" },
    { "2899", PF_THINKPAD, "R40" },
    { "9548", PF_THINKPAD, "770/770E/770ED" },
    { "9549", PF_THINKPAD, "770X/770Z" },
    { 0 }
};
#endif



/**
 * Tests if we're running inside a Windows Subsystem for Linux environment
 * by checking the kernel version, and returns the WSL version.
 * @return 1 if inside WSL1; 2 if inside WSL2; 0 if not; -1 if error
 */
static int inWSL(void)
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
static int isASUSAndChanged(const DMIVals *vals, char *host)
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
static int isDMIValJunk(const char *str)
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

    for (int i = 0; DMI_JUNK[i] != NULL; i++)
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
static int isIBMAndChanged(const DMIVals *vals, char *host)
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

    for (int i = 0; IBM_TYPES[i].type != NULL; i++)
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
#ifndef NO_STR_CLEANING
        // Test for ASUS-specific quirks
        else if (isASUSAndChanged(vals, host))
            skipCleaning = 1;
        // Test if we're an IBM product that may be able to use our IBM type
        // number references for a precise name
        else if (isIBMAndChanged(vals, host))
            skipCleaning = 1;
#endif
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
        for (int i = 0; COMPANY_REPLACES[i].match != NULL; i++)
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
        for (int i = 0; PROD_NAME_REPLACES[i].match != NULL; i++)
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
        for (int i = 0; DELETIONS[i] != NULL; i++)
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
        for (int i = 0; COMPACT_HOST_REPLACES[i].match != NULL; i++)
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
