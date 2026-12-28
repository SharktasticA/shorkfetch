/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling screens  ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "../shorkcommon/general.h"
#include "../shorkcommon/shorkmenu.h"

#include "globals.h"
#include "screen.h"

#include <dirent.h>
#include <drm/drm.h>
#include <drm/drm_mode.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>



/**
 * @param count Number of screens detected (passed by reference)
 * @return Heap-allocated Screen array of MAX_SCREENS size containing
 *         possible screen data; NULL if none found, count not allocated or
 *         error
 */
Screen *getScreens(int *count)
{
    if (!count)
        return NULL;

    // If we don't think we're in a graphical environment, time to leave...
    if (!WAYLAND_PRESENT && !X11_PRESENT)
        return NULL;

    Screen *screens = NULL;
    if (WAYLAND_PRESENT)
        screens = getScreensViaDRM(count);
    if (!screens)
        screens = getScreensViaXrandr(count);

    // Replace possible "Virtual-" with "Virt-"
    for (int i = 0; i < *count; i++)
    {
        char *needle = strstr(screens[i].connector, "Virtual-");
        if (needle)
        {
            memcpy(needle, "Virt-", 5);
            memmove(needle + 5, needle + 8, strlen(needle + 8) + 1);
        }
    }

    return screens;
}

/**
 * Attempts to populate up to 8 Screens with sysfs DRM data. This is the
 * first method used for Wayland. It likely doesn't provide info when the
 * proprietary NVIDIA driver is used.
 * @param count Number of screens detected (passed by reference)
 * @return Heap-allocated Screen array of MAX_SCREENS size containing
 *         possible screen data; NULL if none found or error
 */
Screen *getScreensViaDRM(int *count)
{
    Screen *screens = NULL;

    DIR *dirStream = opendir("/sys/class/drm");
    if (dirStream)
    {
        struct dirent *entry;
        while (*count < MAX_SCREENS && (entry = readdir(dirStream)))
        {
            // Skip non-connector entries
            if (strstr(entry->d_name, "-") == NULL)
                continue;

            char path[PATH_MAX];

            // Prepare to test connector status
            snprintf(path, PATH_MAX, "/sys/class/drm/%s/status",
                entry->d_name);
            FILE *fileStream = fopen(path, "r");
            if (!fileStream)
                continue;

            // Move on if anything but "connected"
            char status[64] = {0};
            fgets(status, 64, fileStream);
            fclose(fileStream);
            if (strncmp(status, "connected", 9) != 0)
                continue;
    
            // Prepare to parse mode for resolution
            snprintf(path, PATH_MAX, "/sys/class/drm/%s/modes",
                entry->d_name);
            fileStream = fopen(path, "r");
            if (!fileStream)
                continue;
    
            // Parse mode for resolution
            char mode[64] = {0};
            fgets(mode, 64, fileStream);
            fclose(fileStream);
            int pResX = 0, pResY = 0;
            sscanf(mode, "%dx%d", &pResX, &pResY);

            // If we got nothing, no point of continuing...
            if (pResX <= 0 || pResY <= 0)
                continue;

            if (!screens)
            {
                screens = calloc(MAX_SCREENS, sizeof(Screen));
                if (!screens)
                    break;
            }

            // Populate screen data, dropping the "cardX-" prefix
            char *dash = strchr(entry->d_name, '-');
            screens[*count].connector = strdup(dash + 1);
            screens[*count].physX = 0.0;
            screens[*count].physY = 0.0;
            screens[*count].resX = pResX;
            screens[*count].resY = pResY;
            screens[*count].refresh = 0;
            (*count)++;

        }
        closedir(dirStream);
    }

    return screens;
}

/**
 * Attempts to populate up to 8 Screens with xrandr data. This is the
 * preferred method for X11. It can be used as a fallback for XWayland, but
 * it likely doesn't take into account display scaling.
 * @param count Number of screens detected (passed by reference)
 * @return Heap-allocated Screen array of MAX_SCREENS size containing
 *         possible screen data; NULL if none found or error
 */
Screen *getScreensViaXrandr(int *count)
{
    FILE *fStream = popen("xrandr --current 2>/dev/null", "r");
    if (!fStream)
        return NULL;

    Screen *screens = NULL;
    // Screen we're currently reading (stored so that it kept when reading
    // multiple lines)
    Screen *current = NULL;
    // What we use to read lines of xrandr output in to
    char buffer[512];

    while ((current || *count < MAX_SCREENS) &&
        fgets(buffer, sizeof(buffer), fStream))
    {
        // An unindented line means new block
        if (buffer[0] != ' ')
        {
            current = NULL;

            // Only process lines for things "connected"
            char *isConnected = strstr(buffer, " connected");
            if (!isConnected || *count >= MAX_SCREENS)
                continue;

            // Skip past " connected " and "primary " if present
            char *needle = isConnected + strlen(" connected ");
            int isPrimary = strncmp(needle, "primary ", 8) == 0;
            if (isPrimary)
                needle += 8;

            // Parse connector name and resolution
            char pConnector[64] = {0};
            int pResX = 0, pResY = 0;
            if (sscanf(needle, "%dx%d", &pResX, &pResY) != 2 ||
                sscanf(buffer, "%63s", pConnector) != 1)
                continue;

            if (!screens)
            {
                screens = calloc(MAX_SCREENS, sizeof(Screen));
                if (!screens)
                    break;
            }

            // Populate screen data
            current = &screens[(*count)++];
            current->connector = strdup(pConnector);
            current->isPrimary = isPrimary;
            current->resX = pResX;
            current->resY = pResY;
    
            // Parse physical size
            current->physX = 0.0;
            current->physY = 0.0;
            needle = strstr(buffer, "mm x");
            if (needle)
            {
                char *start = needle;
                while (start > buffer && *(start - 1) != ' ')
                    start--;

                int pPhysX = 0, pPhysY = 0;
                if (sscanf(start, "%dmm x %dmm", &pPhysX, &pPhysY) == 2)
                {
                    current->physX = pPhysX;
                    current->physY = pPhysY;
                }
            }
        }
        // Look for current refresh rate
        else if (current && strchr(buffer, '*'))
        {
            char *start = strchr(buffer, '*');
            while (start > buffer && strchr("0123456789.", *(start - 1)))
                start--;
            current->refresh = (int)(atof(start) + 0.5);
        }

    }
    pclose(fStream);

    return screens;
}

/**
 * @param screen Screen struct containing some screen data
 * @return Heap-allocated string containing a summary of the screen data;
 *         NULL if no workable data or error
 */
char *interpretScreen(Screen *screen)
{
    // Quick check to make sure we have something to work with...
    if (screen->resX <= 0 || screen->resY <= 0)
        return NULL;

    char *result = malloc(SCREEN_LEN);
    if (!result)
        return NULL;

    // Prepare physical screen size
    char physSize[32] = "";
    if (screen->physX > 0.0 && screen->physY > 0.0)
    {
        float diagMm = fSqrt(
            screen->physX * screen->physX + screen->physY * screen->physY);
        float diagIn = diagMm / 25.4f;

        if ((int)(diagIn * 10.0f) % 10 == 0)
            snprintf(physSize, 32, "%d\" ", (int)diagIn);
        else
        {
            float diagInRounded = (float)(int)(diagIn * 10.0f + 0.5f) /
                10.0f;
            if (diagInRounded == (int)diagInRounded)
                snprintf(physSize, 32, "%d\" ", (int)diagInRounded);
            else
                snprintf(physSize, 32, "%.1f\" ", diagInRounded);
        }
    }

    // Prepare refresh rate
    char refresh[32] = "";
    if (screen->refresh > 0)
    {
        if (COMPACT)
            snprintf(refresh, 32, "@%d", screen->refresh);
        else
            snprintf(refresh, 32, " @ %dHz", screen->refresh);
    }

    // Prepare connector name
    char connector[32] = "";
    if (screen->connector[0] != '\0')
        snprintf(connector, 32, " (%s)", screen->connector);
    free(screen->connector);

    // Assemble the string
    if (!COMPACT)
        snprintf(result, SCREEN_LEN, "%s%dx%d%s%s", physSize, screen->resX,
            screen->resY, refresh, connector);
    else
        snprintf(result, SCREEN_LEN, "%dx%d%s", screen->resX, screen->resY,
            refresh);

    return result;
}
