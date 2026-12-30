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



// Diagonal screen sizes we should never round
static const float SIZE_WHITELIST[] = {
    7.8f,
    8.4f,
    9.4f,
    9.5f,
    9.8f,
    10.1f,
    10.3f,
    10.4f,
    11.3f,
    11.8f,
    12.1f,
    12.6f,
    13.3f,
    14.1f,
    14.2f,
    15.4f,
    15.6f,
    16.1f,
    16.2f,
    20.1f
};

/**
 * Attempts to populate up to 8 Screens with sysfs DRM data. This method
 * will parse /sys/class/drm/%s/modes (fallback), /sys/class/drm/%s/edid and
 * kernel ioctl. This is the girst method used for Wayland. It likely
 * doesn't provide info when the proprietary NVIDIA driver is used.
 * @param count Number of screens detected (passed by reference)
 * @return Heap-allocated Screen array of MAX_SCREENS size containing
 *         possible screen data; NULL if none found or error
 */
static Screen *getScreensViaDRM(int *count)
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
            FILE *stream = fopen(path, "r");
            if (!stream)
                continue;

            // Move on if anything but "connected"
            char status[64] = {0};
            fgets(status, 64, stream);
            fclose(stream);
            if (strncmp(status, "connected", 9) != 0)
                continue;

            // Prepare to parse /sys/class/drm/%s/modes
            snprintf(path, PATH_MAX, "/sys/class/drm/%s/modes",
                entry->d_name);
            stream = fopen(path, "r");
            if (!stream)
                continue;

            // Parse mode for resolution (first fallback)
            char mode[64] = {0};
            fgets(mode, 64, stream);
            fclose(stream);
            int pResX = 0, pResY = 0;
            sscanf(mode, "%dx%d", &pResX, &pResY);

            // Parse EDID for physical size, and if nothing from parsing
            // mode, resolution and preferred timing (second fallback)
            snprintf(path, PATH_MAX, "/sys/class/drm/%s/edid",
                entry->d_name);
            unsigned char edid[128] = {0};
            size_t len = 0;
            stream = fopen(path, "rb");
            if (stream)
            {
                len = fread(edid, 1, sizeof(edid), stream);
                fclose(stream);
            }
            int pRefresh = 0, pPhysX = 0, pPhysY = 0;

            // Check the first detailed timing descriptor:
            //    54-55: pixel clock (lil-edian, 10kHz units)
            //    56-58: hotizontal (active, blanking, upper bits of both)
            //    59-61: vertical (active, blanking, upper bits of both)
            //    66-68: image size in mm (width, height, upper bits of
            //           both)
            unsigned long clock = edid[54] | (edid[55] << 8);
            if (len == sizeof(edid) && clock)
            {
                pPhysX = edid[66] | ((edid[68] & 0xF0) << 4);
                pPhysY = edid[67] | ((edid[68] & 0x0F) << 8);

                if (pResX <= 0 || pResY <= 0)
                {
                    pResX = edid[56] | ((edid[58] & 0xF0) << 4);
                    pResY = edid[59] | ((edid[61] & 0xF0) << 4);
                    unsigned long total = (unsigned long)(pResX +
                        (edid[57] | ((edid[58] & 0x0F) << 8))) *
                        (pResY + (edid[60] | ((edid[61] & 0x0F) << 8)));
                    if (total)
                        pRefresh = (clock * 10000 + total / 2) / total;
                }
            }

            // Ask the kernel for the active mode and refresh rate via ioctl
            snprintf(path, PATH_MAX, "/sys/class/drm/%s/connector_id",
                entry->d_name);
            struct drm_mode_get_connector conn = {0};
            stream = fopen(path, "r");
            if (stream)
            {
                fscanf(stream, "%u", &conn.connector_id);
                fclose(stream);
            }

            // Open the card that "owns" the connector
            int fDesc = -1;
            int card = 0;
            if (conn.connector_id &&
                sscanf(entry->d_name, "card%d-", &card) == 1)
            {
                snprintf(path, PATH_MAX, "/dev/dri/card%d", card);
                fDesc = open(path, O_RDONLY | O_CLOEXEC);
            }

            if (fDesc >= 0)
            {
                // count_modes = 1 to prevent the kernel reprobing the
                // monitor
                struct drm_mode_modeinfo mi;
                conn.count_modes = 1;
                conn.modes_ptr = (uint64_t)(uintptr_t)&mi;

                if (ioctl(fDesc, DRM_IOCTL_MODE_GETCONNECTOR, &conn) == 0)
                {
                    // Prefer kernel's physical size over EDID
                    if (conn.mm_width && conn.mm_height)
                    {
                        pPhysX = conn.mm_width;
                        pPhysY = conn.mm_height;
                    }

                    // Connector -> encoder -> CRTC (which holds the mode)
                    struct drm_mode_get_encoder enc = {
                        .encoder_id = conn.encoder_id
                    };
                    struct drm_mode_crtc crtc = {0};

                    // No encoder means the connector is "off", so zero the
                    // resolution to skip this connection/screen
                    if (!conn.encoder_id)
                        pResX = pResY = 0;
                    // Get encoder, note its CRTC, get said CRTC, check it 
                    // as a usable mode
                    else if (ioctl(fDesc, DRM_IOCTL_MODE_GETENCODER,
                            &enc) == 0 && (crtc.crtc_id = enc.crtc_id) &&
                        ioctl(fDesc, DRM_IOCTL_MODE_GETCRTC, &crtc) == 0 &&
                        crtc.mode_valid && crtc.mode.htotal &&
                        crtc.mode.vtotal)
                    {
                        pResX = crtc.mode.hdisplay;
                        pResY = crtc.mode.vdisplay;
                        uint64_t total = (uint64_t)crtc.mode.htotal *
                            crtc.mode.vtotal;
                        pRefresh = (crtc.mode.clock * 1000ULL + total / 2) /
                            total;
                    }
                }

                close(fDesc);
            }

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
            screens[*count].physX = pPhysX;
            screens[*count].physY = pPhysY;
            screens[*count].resX = pResX;
            screens[*count].resY = pResY;
            screens[*count].refresh = pRefresh;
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
static Screen *getScreensViaXrandr(int *count)
{
    FILE *stream = popen("xrandr --current 2>/dev/null", "r");
    if (!stream)
        return NULL;

    Screen *screens = NULL;
    // Screen we're currently reading (stored so that it kept when reading
    // multiple lines)
    Screen *current = NULL;
    // What we use to read lines of xrandr output in to
    char buffer[512];

    while ((current || *count < MAX_SCREENS) &&
        fgets(buffer, sizeof(buffer), stream))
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
    pclose(stream);

    return screens;
}

/**
 * Potentially rounds a given diagonal screen size.
 * @param diagIn Diagonal screen size in inches
 * @return Size to 1dp potentially rounded to a whole number if within
 *         SIZE_ROUNDING_THRES or left alone if not
 */
static float roundDiagSize(float diagIn)
{
    // Tenths to avoid float comparison issues
    int tenths = (int)(diagIn * 10.0f + 0.5f);

    // Check the screen size whitelist for fractional sizes we shouldn't
    // round (think 15.6 must always be 15.6)
    size_t total = sizeof(SIZE_WHITELIST) / sizeof(SIZE_WHITELIST[0]);
    for (size_t i = 0; i < total; i++)
        if (tenths == (int)(SIZE_WHITELIST[i] * 10.0f + 0.5f))
            return tenths / 10.0f;

    // Round to the closest whole number if we are within
    // SIZE_ROUNDING_THRES of it
    int closest = (tenths + 5) / 10 * 10;
    if (abs(tenths - closest) <= (int)(SIZE_ROUNDING_THRES * 10.0f + 0.5f))
        tenths = closest;
    return tenths / 10.0f;
}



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
    if (CONFIG.showConnNames)
    {
        for (int i = 0; i < *count; i++)
        {
            char *needle = strstr(screens[i].connector, "Virtual-");
            if (needle)
            {
                memcpy(needle, "Virt-", 5);
                memmove(needle + 5, needle + 8, strlen(needle + 8) + 1);
            }
        }
    }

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
        float diagIn = roundDiagSize(diagMm / 25.4f);
        if (diagIn == (int)diagIn)
            snprintf(physSize, 32, "%d\" ", (int)diagIn);
        else
            snprintf(physSize, 32, "%.1f\" ", diagIn);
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
    if (CONFIG.showConnNames && screen->connector[0] != '\0')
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
