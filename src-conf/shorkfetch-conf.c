/*
    ######################################################
    ##          SHORK UTILITY - SHORKFETCH-CONF         ##
    ######################################################
    ## Main program logic                               ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "../shorkcommon/colours.h"
#include "../shorkcommon/shorkmenu.h"

#include "../src/art.h"
#include "../src/globals.h"
#include "shorkfetch-conf.h"

#include <sys/ioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



char FIELDS[MAX_FIELDS][5];
int NO_FIELDS = 0;



/**
 * Shows a menu of possible field types to select.
 * @return Index of POSSIBLE_FIELDS that was selected; -1 if quit
 */
int addField(void)
{
    MenuItem menu[POSSIBLE_FIELDS_LEN];
    memset(menu, 0, sizeof(menu));
    for (int i = 0; i < POSSIBLE_FIELDS_LEN; i++)
    {
        snprintf(menu[i].id, MENU_ITEM_ID_LEN, "%s",
            POSSIBLE_FIELDS[i].id);
        snprintf(menu[i].name, MENU_ITEM_NAME_LEN, "%s",
            POSSIBLE_FIELDS[i].name);
        menu[i].isVisible = 1;
        menu[i].isStatic = 0;
    }

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    while (running)
    {
        if (fullRedraw)
        {
            clearScreen();
            printHeader("Select field to add");
            printMenu(menu, POSSIBLE_FIELDS_LEN, NULL, 1,
                TERM_SIZE.ws_col - 6, POSSIBLE_FIELDS_LEN, &cursorX,
                &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, POSSIBLE_FIELDS_LEN, NULL, 1,
                TERM_SIZE.ws_col - 6, POSSIBLE_FIELDS_LEN, &cursorX,
                &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = POSSIBLE_FIELDS_LEN;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > POSSIBLE_FIELDS_LEN) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                return cursorY - 1;
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }

    return -1;
}

/**
 * Standardised menu for colour selecting options.
 * @param title Menu title
 * @param desc Menu description (can be NULL to skip)
 * @param val Option of char[CONF_COL_LEN] to change
 */
static void colOptionMenu(char *title, char *desc, char *val)
{
    MenuItem menu[] = {
        { "black",
            "\033["COL_FOR_BLACK"mBlack\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "blue",
            "\033["COL_FOR_BLUE"mBlue\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_blue",
            "\033["COL_FOR_BRIGHT_BLUE"mBright blue\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_cyan",
            "\033["COL_FOR_BRIGHT_CYAN"mBright cyan\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_green",
            "\033["COL_FOR_BRIGHT_GREEN"mBright green\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_magenta",
            "\033["COL_FOR_BRIGHT_MAGENTA"mBright magenta\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_red",
            "\033["COL_FOR_BRIGHT_RED"mBright red\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_white",
            "\033["COL_FOR_BRIGHT_WHITE"mBright white\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "bright_yellow",
            "\033["COL_FOR_BRIGHT_YELLOW"mBright yellow\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "cyan",
            "\033["COL_FOR_CYAN"mCyan\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "green",
            "\033["COL_FOR_GREEN"mGreen\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "grey",
            "\033["COL_FOR_GREY"mGrey\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "magenta",
            "\033["COL_FOR_MAGENTA"mMagenta\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "red",
            "\033["COL_FOR_RED"mRed\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "white",
            "\033["COL_FOR_WHITE"mWhite\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "yellow",
            "\033["COL_FOR_YELLOW"mYellow\033["COL_RESET"m",
            NULL, NULL, 1, 0 },
        { "off", 
            "Off (use terminal's foreground colour)",
            NULL, NULL, 1, 0 },
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    while (running)
    {
        if (fullRedraw)
        {
            for (int i = 0; i < menuSize; i++)
            {
                if (!strcmp(menu[i].id, val))
                {
                    markEntry(menu[i].name, NULL, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }

            clearScreen();
            printHeader(title);
            printMenu(menu, menuSize, desc, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, desc, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY,  &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                snprintf(val, CONF_COL_LEN, "%s", menu[cursorY-1].id);
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

static void saveFields(void);

/**
 * Performs the desired action to FIELDS the selected field index. Should
 * only be called by fieldActionsMenu().
 * @param action Selected action's MenuItem from 
 * @param int Selected field's current index number
 * @return Selected field's index number after any changes or previous index
 *         number if deleted
 */
static int modifyField(MenuItem action, const int ind)
{
    int returnInd = ind;

    if (!strncmp(action.id, "mov", 3))
    {
        // Use returnInd as our "to" and ind as our "from"
        if (!strcmp(action.id, "movT"))
            returnInd = 0;
        else if (!strcmp(action.id, "movB"))
            returnInd = NO_FIELDS - 1;
        else if (!strcmp(action.id, "movU"))
            returnInd = ind - 1;
        else if (!strcmp(action.id, "movD"))
            returnInd = ind + 1;

        char tmp[sizeof(FIELDS[0])];
        memcpy(tmp, FIELDS[ind], sizeof(tmp));

        if (ind < returnInd)
            memmove(FIELDS[ind], FIELDS[ind + 1],
                (returnInd - ind) * sizeof(FIELDS[0]));
        else
            memmove(FIELDS[returnInd + 1], FIELDS[returnInd],
                (ind - returnInd) * sizeof(FIELDS[0]));

        memcpy(FIELDS[returnInd], tmp, sizeof(tmp));
    }
    else if (!strncmp(action.id, "add", 3))
    {
        int selected = addField();
        // -1 means user selected "Back", so just exit
        if (selected == -1)
            return returnInd;

        int pos = !strcmp(action.id, "addA") ? ind : ind + 1;

        memmove(FIELDS[pos + 1], FIELDS[pos],
            (NO_FIELDS - pos) * sizeof(FIELDS[0]));

        snprintf(FIELDS[pos], sizeof(FIELDS[0]), "%s",
            POSSIBLE_FIELDS[selected].id);
        NO_FIELDS++;

        returnInd = pos;
    }
    else if (!strncmp(action.id, "rep", 3))
    {
        int selected = addField();
        // -1 means user selected "Back", so just exit
        if (selected == -1)
            return returnInd;
        snprintf(FIELDS[returnInd], sizeof(FIELDS[0]), "%s",
            POSSIBLE_FIELDS[selected].id);
    }
    else if (!strcmp(action.id, "del"))
    {
        // Remove the field at ind by shifting everything below it up one
        // index
        memmove(FIELDS[ind], FIELDS[ind + 1],
            (NO_FIELDS - ind - 1) * sizeof(FIELDS[0]));

        // Clear the now-unused last slot and shrink field count
        NO_FIELDS--;
        memset(FIELDS[NO_FIELDS], 0, sizeof(FIELDS[0]));

        if (ind == 0)
            returnInd = 0;
        else
            returnInd--;
    }

    saveFields();
    return returnInd;
}

static void previewShorkArt(MenuItem context, const SHORK_EXPRESSION expr)
{
    if (expr >= SE_COUNT)
        return;

    int width = CONFIG.compact ? SHORK_COMP_WIDTH + 1 :
        SHORK_NORM_WIDTH + 1;
    int height = CONFIG.compact ? SHORK_COMP_HEIGHT :
        SHORK_NORM_HEIGHT;
    const char *art = CONFIG.compact ? SHORKS_COMP[expr] :
        SHORKS_NORM[expr];

    char buffer[256] = {0};
    size_t offset = 0;
    for (int i = 0; i < height; i++)
        offset += snprintf(buffer + offset, 256 - offset, "%s\n",
            art + i * width);

    printTextScreen(context.name, buffer, height - 1, 1);
}

/**
 * Saves the contents of the FIELDS array into the CONFIG.fields string.
 */
static void saveFields(void)
{
    char buffer[CONF_FIELDS_LEN];
    buffer[0] = '\0';

    for (int i = 0; i < NO_FIELDS; i++)
    {
        if (i > 0)
            strncat(buffer, ",", CONF_FIELDS_LEN - strlen(buffer) - 1);
        strncat(buffer, FIELDS[i], CONF_FIELDS_LEN - strlen(buffer) - 1);
    }

    snprintf(CONFIG.fields, sizeof(CONFIG.fields), "%s", buffer);
    writeConf(CONFIG, 0);
}

/**
 * Standardised menu for simple toggle (enable/disable) options.
 * @param title Menu title
 * @param desc Menu description (can be NULL to skip)
 * @param val Integer whose value to flip (passed by reference)
 * @param invert Flags if the toggled value should be inverted (for when
 *               dealing with a no* variable instead of a is*)
 */
static void toggleOptionMenu(char *title, char *desc, int *val, int invert)
{
    MenuItem menu[] = {
        { "enb", "Enable", NULL, NULL, 1, 0 }
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    while (running)
    {
        if (fullRedraw)
        {
            if (invert ? !*val : *val)
            {
                snprintf(menu[0].name, MENU_ITEM_NAME_LEN, "Disable");
                markEntry(menu[0].name, COL_FOR_RED, 1);
            }
            else
            {
                snprintf(menu[0].name, MENU_ITEM_NAME_LEN, "Enable");
                markEntry(menu[0].name, COL_FOR_GREEN, 1);
            }

            clearScreen();
            printHeader(title);
            printMenu(menu, menuSize, desc, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Toggle [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, desc, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY,  &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                *val = !*val;
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}



#if defined(__x86_64__) || defined(__i386__)
void amd64NomenMenu(MenuItem context)
{
    (void)context;
    MenuItem menu[] = {
        { "", "x86-64-vX (default)", NULL, NULL, 1, 0 },
        { "", "amd64vX", NULL, NULL, 1, 0 }
    };
    int realMenuSize = sizeof(menu) / sizeof(menu[0]);
    int menuSize = realMenuSize;

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[150] = "Selects which 64-bit x86 nomenclature should be used "
        "when displaying such's architecture names";

    while (running)
    {
        if (fullRedraw)
        {
            // Mark/unmark the selected expression
            for (int i = 0; i < menuSize; i++)
            {
                if (i == (int)CONFIG.useAMD64Nomen)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }
            menuSize = realMenuSize;

            clearScreen();
            printHeader("64-bit x86 nomenclature");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY,  &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.useAMD64Nomen = cursorY - 1;
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void abdMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("AMD Bulldozer support",
        "Controls whether AMD Bulldozer family-specific core counting is"
            "used, which replaces the core/thread count with a "
            "floating-point/integer unit count. This attempts to address "
            "concerns with quantifying the components of AMD Bulldozer's "
            "module design. For example, the AMD FX-8350's core count "
            "would be \"4F/8I\" instead of \"4C/8T\".",
        &CONFIG.showABD, 0);
}
#endif

#if defined(__aarch64__) || defined(__arm__)
void armRevMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("ARM revision number",
        "Controls whether the ARM revision number is shown",
        &CONFIG.showRev, 0);
}
#endif

void artSpacingMenu(MenuItem context)
{
    (void)context;

    char msg[150] = {0};
    snprintf(msg, 150, "Please enter how much spacing should be "
        "between the SHORK ASCII art and field captions. Current spacing: "
        "%d", CONFIG.artSpacing);
    int i = printIntInputScreen("Art to field caption spacing", msg,
        CONF_ART_SPACING_MIN, CONF_ART_SPACING_MAX, 0);
    CONFIG.artSpacing = i;
    writeConf(CONFIG, 0);
}

void barCharMenu(MenuItem context)
{
    (void)context;

    char current[10] = {0};
    if (CONFIG.charBullet == '\0')
        snprintf(current, 10, "(none)");
    else
        snprintf(current, 10, "%c", CONFIG.charBar);

    char msg[150] = {0};
    snprintf(msg, 150, "Please type a single-byte character to use for "
        "filling in percentage bars. Current character: '%s'", current);
    int c = printCharInputScreen("Percentage bar fill character", msg, 1);

    if (c != -1)
    {
        CONFIG.charBar = (char)c;
        writeConf(CONFIG, 0);
    }
}

void barSizeMenu(MenuItem context)
{
    (void)context;

    char msg[150] = {0};
    snprintf(msg, 150, "Please enter the number of segments the percentage "
        "bar (if enabled) should have. Current size: %d", CONFIG.barSize);
    int i = printIntInputScreen("Percentage bar size", msg,
        CONF_BAR_SIZE_MIN, CONF_BAR_SIZE_MAX, 0);
    CONFIG.barSize = i;
    writeConf(CONFIG, 0);
}

void batNamesMenu(MenuItem context)
{
    (void)context;
    MenuItem menu[] = {
        { "", "Use brand & model names (if available)", NULL, NULL, 1, 0 },
        { "", "Use numbers", NULL, NULL, 1, 0 }
    };
    int realMenuSize = sizeof(menu) / sizeof(menu[0]);
    int menuSize = realMenuSize;

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[150] = "Selects which battery name nomenclature is preferred";

    while (running)
    {
        if (fullRedraw)
        {
            // Mark/unmark the selected expression
            for (int i = 0; i < menuSize; i++)
            {
                if (i == (int)CONFIG.useBatNums)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }
            menuSize = realMenuSize;

            clearScreen();
            printHeader("Battery name nomenclature");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY,  &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.useBatNums = cursorY - 1;
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void bulletCharMenu(MenuItem context)
{
    (void)context;

    char current[10] = {0};
    if (CONFIG.charBullet == '\0')
        snprintf(current, 10, "(none)");
    else
        snprintf(current, 10, "%c", CONFIG.charBullet);

    char msg[150] = {0};
    snprintf(msg, 150, "Please type a single-byte character to use for "
        "bullet points when in bulleted list mode and for sublists. "
        "Current character: '%s'", current);
    int c = printCharInputScreen("Bullet character", msg, 1);

    if (c != -1)
    {
        CONFIG.charBullet = (char)c;
        writeConf(CONFIG, 0);
    }
}

void captDelimCharMenu(MenuItem context)
{
    (void)context;

    char current[10] = {0};
    if (CONFIG.charCaptDelim == '\0')
        snprintf(current, 10, "(none)");
    else
        snprintf(current, 10, "%c", CONFIG.charCaptDelim);

    char msg[150] = {0};
    snprintf(msg, 150, "Please type a single-byte character to use for "
        "field caption delimiters. Current character: '%s'", current);
    int c = printCharInputScreen("Field caption delimiter character", msg,
        1);

    if (c != -1)
    {
        CONFIG.charCaptDelim = (char)c;
        writeConf(CONFIG, 0);
    }
}

void captSpacingMenu(MenuItem context)
{
    (void)context;

    char msg[150] = {0};
    snprintf(msg, 150, "Please enter how much spacing should be "
        "between field captions and their data. Current spacing: "
        "%d", CONFIG.captSpacing);
    int i = printIntInputScreen("Field caption to data spacing", msg,
        CONF_CAPT_SPACING_MIN, CONF_CAPT_SPACING_MAX, 0);
    CONFIG.captSpacing = i;
    writeConf(CONFIG, 0);
}

void colArtMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for SHORK ASCII art",
        "Sets the colour used for SHORK ASCII art", CONFIG.colArt);
}

void colBulMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for bullets",
        "Sets the bullet character colour when in bulleted list mode and "
            "for sublists",
        CONFIG.colBullet);
}

void colCaptMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for field captions",
        "Sets the colour used for field captions", CONFIG.colCapt);
}

void cpuArchMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("CPU architecture in CPU field",
        "Controls whether the CPU's architecture is shown in the CPU "
        "field. If enabled, it will be added to the start of the brackets "
        "that contains the core/thread count. This extra information is the "
        "same as what would be reported in the dedicated CPU architecture "
        "field.",
        &CONFIG.showCPUArch, 0);
}

void colPclMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for low data/high charge \%",
        "Sets the colour for a percentage when it is below 30 (data) or 70 "
        "or above (charge)", CONFIG.colPctLow);
}

void colPcmMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for medium \%",
        "Sets the colour for a percentage when it is between 30 and 69",
        CONFIG.colPctMed);
}

void colPchMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for high data/low charge \%",
        "Sets the colour for a percentage when it is 70 or above (data) "
        "or below 30 (charge)", CONFIG.colPctHigh);
}

void colPlhldrMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for placeholders",
        "Sets the colour for placeholder characters", CONFIG.colPlhldr);
}

void colSepMenu(MenuItem context)
{
    (void)context;
    colOptionMenu("Colour for separators", "Sets the colour for all separators",
        CONFIG.colSep);
}

void compViewMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("Compact view",
        "Compact mode limits field captions to just 3 letters, uses "
        "appropriate shorthands and contractions, and removes any "
        "non-essential data that does not compromise the overall result",
        &CONFIG.compact, 0);
}

void connNamesMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("Screen connector names",
        "Controls whether connector names in brackets are shown for each "
            "screen", &CONFIG.showConnNames, 0);
}

void dtCaptMenu(MenuItem context)
{
    (void)context;
    MenuItem menu[] = {
        { "", "Datetime/D&T", NULL, NULL, 1, 0 },
        { "", "Date/Dte", NULL, NULL, 1, 0 },
        { "", "Now", NULL, NULL, 1, 0 },
        { "", "Time/Tme", NULL, NULL, 1, 0 },
    };
    int realMenuSize = sizeof(menu) / sizeof(menu[0]);
    int menuSize = realMenuSize;

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[150] = "Selects the current date & time field's caption. If "
        "present, the text before the slash is used in normal view, and "
        "after for compact view.";

    while (running)
    {
        if (fullRedraw)
        {
            // Mark/unmark the selected expression
            for (int i = 0; i < menuSize; i++)
            {
                if (i == (int)CONFIG.dtCapt)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }
            menuSize = realMenuSize;

            clearScreen();
            printHeader("Date & time field caption");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [i] Preview [Enter] Toggle [q] "
                "Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY,  &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.dtCapt = cursorY - 1;
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void dtFieldFormatMenu(MenuItem context)
{
    (void)context;

    char msg[100] = {0};
    snprintf(msg, 100, "Please enter the strftime-style datetime format "
        "for the current date & time field.");

    char *str = printStringInputScreen("Date & time field format", msg,
        CONFIG.dtFormat, CONF_DT_FORMAT_LEN - 1);
    if (str)
    {
        snprintf(CONFIG.dtFormat, CONF_DT_FORMAT_LEN, "%s", str);
        free(str);
        writeConf(CONFIG, 0);
    }
}

void escCodesMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("Escape codes",
        "Controls whether SHORKFETCH is allowed to use ANSI escape codes "
        "in its output. Disabling them can increase compatibility with "
        "programs that interpret and/or modify the output of another, but "
        "it will also disable SHORKFETCH's colour output, colour palette "
        "fields and word-wrapping for small terminals.",
        &CONFIG.showEsc, 0);
}

/**
 * Shows a menu to select what action (move, add, remove, etc.) to apply at
 * the selected field.
 * @param name Selected field's name
 * @param id Selected field's current index number
 * @return Selected field's index number after any changes or previous index
 *         number if removed
 */
int fieldActionsMenu(char *name, const int ind)
{
    int returnInd = ind;

    MenuItem rawMenu[] = {
        { "movT", "Move to top", NULL, NULL, ind > 0, 0 },
        { "movB", "Move to bottom", NULL, NULL, ind < (NO_FIELDS - 1), 0 },
        { "movU", "Move up", NULL, NULL, ind > 0, 0 },
        { "movD", "Move down", NULL, NULL, ind < (NO_FIELDS - 1), 0 },
        { "addA", "Add above", NULL, NULL, NO_FIELDS < MAX_FIELDS, 0 },
        { "addB", "Add below", NULL, NULL, NO_FIELDS < MAX_FIELDS, 0 },
        { "rep", "Replace", NULL, NULL, 1, 0 },
        { "del", "Remove", NULL, NULL, 1, 0 }
    };
    int rawMenuSize = sizeof(rawMenu) / sizeof(rawMenu[0]);

    // Filter menu to just what should actually be visible
    MenuItem menu[rawMenuSize];
    int menuSize = 0;
    for (int i = 0; i < rawMenuSize; i++)
        if (rawMenu[i].isVisible)
            menu[menuSize++] = rawMenu[i];
    freeMenu(rawMenu, rawMenuSize);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char header[MENU_ITEM_NAME_LEN];
    snprintf(header, MENU_ITEM_NAME_LEN, "Actions for field %d (%s)",
        ind + 1, name);

    while (running)
    {
        if (fullRedraw)
        {
            clearScreen();
            printHeader(header);
            printMenu(menu, menuSize, NULL, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, NULL, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                returnInd = modifyField(menu[cursorY - 1], ind);
                running = 0;
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }

    return returnInd;
}

void fieldsMenu(MenuItem context)
{
    (void)context;

    MenuItem menu[MAX_FIELDS];
    int menuSize = 0;

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[200] = "The fields you want to see. You can select a field to "
        "move it, insert around it, replace it, or remove it. You may "
        "specify a total of 50 fields.";

    while (running)
    {
        if (fullRedraw)
        {
            if (populateFieldsMenu(menu, MAX_FIELDS) != 0)
            {
                EXIT_MSG = strdup("ERROR: could not parse field data");
                exit(1);
            }
            menuSize = NO_FIELDS;
            
            // If no fields, give *something* to use...
            if (NO_FIELDS == 0)
            {
                snprintf(menu[0].id, MENU_ITEM_ID_LEN, "add");
                snprintf(menu[0].name, MENU_ITEM_NAME_LEN, "Add field");
                menu[0].isVisible = 1;
                menuSize = 1;
            }

            clearScreen();
            printHeader("Fields");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                if (NO_FIELDS == 0)
                {
                    int selected = addField();
                    if (selected != -1)
                    {
                        snprintf(FIELDS[0], sizeof(FIELDS[0]), "%s",
                            POSSIBLE_FIELDS[selected].id);
                        NO_FIELDS = 1;
                        saveFields();
                        cursorY = 1;
                    }
                }
                else
                    cursorY = fieldActionsMenu(menu[cursorY - 1].name,
                        cursorY - 1) + 1;
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

#if defined(__x86_64__) || defined(__i386__)
void ihaMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("Intel Hybrid Architecture support",
        "Controls whether Intel Hybrid Architecture-specific core "
            "counting is used, which distinguishes low-power efficient "
            "(L), efficient (E), and performance (P) cores from a combined "
            "core count for applicable CPUs. For example, the Intel Core "
            "Ultra 7 155H's core/thread count would be \"2L/8E/6P/22T\" "
            "instead of \"16C/22T\".",
        &CONFIG.showIHA, 0);
}
#endif

void ipMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("IP addresses",
        "Controls whether fields with IP addresses are shown. If you turn "
            "this option off, it will override any IP address-related "
            "fields you may have.",
        &CONFIG.showIP, 0);
}

/**
 * Shows SHORKFETCH-CONF's main menu.
 * @returns 0 if exits normally
 */
int mainMenu(void)
{
    setupMenuSys(50, 12);
    readConf(&CONFIG);

    MenuItem menu[] = {
        { "", "Fields", "", fieldsMenu, 1, 0 },
        { "", "General", "", NULL, 1, 1 },
        { "", "View mode", "", viewModeMenu, 1, 0 },
        { "", "Compact view", "", compViewMenu, 1, 0 },
        { "", "SHORK ASCII art", "", shorkArtMenu, 1, 0 },
        { "", "Escape codes", "", escCodesMenu, 1, 0 },
        { "", "Percentage bar size", "", barSizeMenu, 1, 0 },
        { "", "Percentage type", "", pctTypeMenu, 1, 0 },
        { "", "Largest data unit", "", maxDataUnitMenu, 1, 0 },
        { "", "Largest time unit", "", maxTimeUnitMenu, 1, 0 },
        { "", "Uniform field captions", "", uniformCaptsMenu, 1, 0 },
        { "", "Characters", "", NULL, 1, 1 },
        { "", "Bullets", "", bulletCharMenu, 1, 0 },
        { "", "Field caption delimiters", "", captDelimCharMenu, 1, 0 },
        { "", "Percentage bar fill", "", barCharMenu, 1, 0 },
        { "", "Placeholders", "", plhldrCharMenu, 1, 0 },
        { "", "Separators", "", sepCharMenu, 1, 0 },
        { "", "Colours", "", NULL, 1, 1 },
        { "", "Art", "", colArtMenu, 1, 0 },
        { "", "Bullets", "", colBulMenu, 1, 0 },
        { "", "Field captions", "", colCaptMenu, 1, 0 },
        { "", "Low data/high charge \%", "", colPclMenu, 1, 0 },
        { "", "Medium \%", "", colPcmMenu, 1, 0 },
        { "", "High data/low charge \%", "", colPchMenu, 1, 0 },
        { "", "Placeholders", "", colPlhldrMenu, 1, 0 },
        { "", "Separators", "", colSepMenu, 1, 0 },
        { "", "Spacing", "", NULL, 1, 1 },
        { "", "Art to field captions", "", artSpacingMenu, 1, 0 },
        { "", "Field captions to data", "", captSpacingMenu, 1, 0 },
        { "", "Datetime", "", NULL, 1, 1 },
        { "", "Date & time field caption", "", dtCaptMenu, 1, 0 },
        { "", "Date & time field format", "", dtFieldFormatMenu, 1, 0 },
        { "", "OS", "", NULL, 1, 1 },
        { "", "OS architecture in OS field", "", osArchMenu, 1, 0 },
        { "", "Screen", "", NULL, 1, 1 },
        { "", "Screen connector names", "", connNamesMenu, 1, 0 },
        { "", "CPU", "", NULL, 1, 1 },
#if defined(__x86_64__) || defined(__i386__)
        { "", "64-bit x86 nomenclature", "", amd64NomenMenu, 1, 0 },
        { "", "AMD Bulldozer support", "", abdMenu, 1, 0 },
#endif
#if defined(__aarch64__) || defined(__arm__)
        { "", "ARM revision number", "", armRevMenu, 1, 0 },
#endif
        { "", "CPU architecture in CPU field", "", cpuArchMenu, 1, 0 },
#if defined(__x86_64__) || defined(__i386__)
        { "", "Intel Hybrid Architecture support", "", ihaMenu, 1, 0 },
#endif
        { "", "Battery", "", NULL, 1, 1 },
        { "", "Battery name nomenclature", "", batNamesMenu, 1, 0 },
        { "", "IP", "", NULL, 1, 1 },
        { "", "IP addresses", "", ipMenu, 1, 0 }
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    while (running)
    {
        if (fullRedraw)
        {
            clearScreen();
            printHeader("SHORKFETCH Configurator");
            printMenu(menu, menuSize, NULL, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Quit");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, NULL, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                menu[cursorY - 1].action(menu[cursorY - 1]);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }

    clearScreen();
    return 0;
}

void maxDataUnitMenu(MenuItem context)
{
    (void)context;

    MenuItem menu[] = {
        { "b", "Bytes", NULL, NULL, 1, 0 },
        { "k", "Kibibytes", NULL, NULL, 1, 0 },
        { "m", "Mebibytes", NULL, NULL, 1, 0 },
        { "g", "Gibibytes", NULL, NULL, 1, 0 },
        { "t", "Tebibytes", NULL, NULL, 1, 0 },
        { "p", "Pebibytes", NULL, NULL, 1, 0 }
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[200] = "The largest data unit SHORKFETCH can display on "
        "applicable fields. Any smaller units than selected will still be "
        "used if appropriate.";

    while (running)
    {
        if (fullRedraw)
        {
            for (int i = 0; i < menuSize; i++)
            {
                if (menu[i].id[0] == CONFIG.maxDataUnit)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }

            clearScreen();
            printHeader("Largest data unit");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.maxDataUnit = menu[cursorY - 1].id[0];
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void maxTimeUnitMenu(MenuItem context)
{
    (void)context;

    MenuItem menu[] = {
        { "m", "Minutes", NULL, NULL, 1, 0 },
        { "h", "Hours", NULL, NULL, 1, 0 },
        { "d", "Days", NULL, NULL, 1, 0 },
        { "y", "Years", NULL, NULL, 1, 0 }
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[200] = "The largest time unit SHORKFETCH can display on "
        "applicable fields. Any smaller units than selected will still be "
        "used if appropriate.";

    while (running)
    {
        if (fullRedraw)
        {
            for (int i = 0; i < menuSize; i++)
            {
                if (menu[i].id[0] == CONFIG.maxTimeUnit)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }

            clearScreen();
            printHeader("Largest time unit");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.maxTimeUnit = menu[cursorY - 1].id[0];
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void osArchMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("OS architecture in OS field",
        "Controls whether the operating system's compiled architecture is "
            "shown at the end of the OS field's value. This can differ to "
            "the CPU's architecture (for example, running an i686-compiled "
            "kernel on a x86_64 CPU).",
        &CONFIG.showOSArch, 0);
}

void pctTypeMenu(MenuItem context)
{
    (void)context;

    MenuItem menu[] = {
        { "", "Numeric", NULL, NULL, 1, 0 },
        { "", "Bar", NULL, NULL, 1, 0 },
        { "", "None", NULL, NULL, 1, 0 }
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[200] = "How SHORKFETCH should show data that can expressed "
        "as a percentage (for example, battery charge or used RAM)";

    while (running)
    {
        if (fullRedraw)
        {
            for (int i = 0; i < menuSize; i++)
            {
                if (i == (int)CONFIG.pctType)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }

            clearScreen();
            printHeader("Percentage type");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.pctType = cursorY - 1;
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void plhldrCharMenu(MenuItem context)
{
    (void)context;

    char current[10] = {0};
    if (CONFIG.charBullet == '\0')
        snprintf(current, 10, "(none)");
    else
        snprintf(current, 10, "%c", CONFIG.charPlhldr);

    char msg[150] = {0};
    snprintf(msg, 150, "Please type a single-byte character to use for "
        "placeholders. Current character: '%s'", current);
    int c = printCharInputScreen("Placeholder character", msg, 1);

    if (c != -1)
    {
        CONFIG.charPlhldr = (char)c;
        writeConf(CONFIG, 0);
    }
}

/**
 * Fills a given MenuItem menu with SHORKFETCH fields loaded in CONFIG.
 * @param menu Menu to (re)populate
 * @return 0 on success; -1 on error
 */
int populateFieldsMenu(MenuItem *menu, const int menuSize)
{
    if (menu == NULL)
        return -1;

    // Zero out the menu
    memset(menu, 0, sizeof(MenuItem) * menuSize);

    // Validate CONFIG.fields and get an array of fields
    NO_FIELDS = validateFields(CONFIG.fields, FIELDS, 1);
    if (NO_FIELDS == -1)
        return -1;

    // Copy the fields into the menu
    for(int i = 0; i < NO_FIELDS; i++)
    {
        snprintf(menu[i].id, MENU_ITEM_ID_LEN, "%s", FIELDS[i]);
        for (int j = 0; j < POSSIBLE_FIELDS_LEN; j++)
        {
            if (!strcmp(FIELDS[i], POSSIBLE_FIELDS[j].id))
            {
                snprintf(menu[i].name, MENU_ITEM_NAME_LEN, "%s",
                    POSSIBLE_FIELDS[j].name);
                break;
            }
        }
        menu[i].isVisible = 1;
    }

    return 0;
}

void sepCharMenu(MenuItem context)
{
    (void)context;

    char current[10] = {0};
    if (CONFIG.charSep == '\0')
        snprintf(current, 10, "(none)");
    else
        snprintf(current, 10, "%c", CONFIG.charSep);

    char msg[150] = {0};
    snprintf(msg, 150, "Please type a single-byte character to use for "
        "separators. Current character: '%s'", current);
    int c = printCharInputScreen("Separator character", msg, 1);

    if (c != -1)
    {
        CONFIG.charSep = (char)c;
        writeConf(CONFIG, 0);
    }
}

void shorkArtMenu(MenuItem context)
{
    (void)context;
    MenuItem menu[] = {
        { "", "Enable", NULL, NULL, 1, 0 },
        { "", "Normal expression", NULL, NULL, 1, 0 },
        { "", "Alerted expression", NULL, NULL, 1, 0 },
        { "", "Amazed expression", NULL, NULL, 1, 0 },
        { "", "Angry expression", NULL, NULL, 1, 0 },
        { "", "Crying expression", NULL, NULL, 1, 0 },
        { "", "Drunk expression", NULL, NULL, 1, 0 },
        { "", "Greedy expression", NULL, NULL, 1, 0 },
        { "", "Happy expression", NULL, NULL, 1, 0 },
        { "", "Pensive expression", NULL, NULL, 1, 0 },
        { "", "Tired expression", NULL, NULL, 1, 0 },
        { "", "Wired expression", NULL, NULL, 1, 0 }
    };
    int realMenuSize = sizeof(menu) / sizeof(menu[0]);
    int menuSize = realMenuSize;

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[150] = "Controls whether the SHORK ASCII art to the left of "
        "SHORKFETCH's output is displayed, and if enabled, what expression "
        "it should have";

    while (running)
    {
        if (fullRedraw)
        {
            // Set enable/disable item's default value
            if (CONFIG.showArt)
            {
                snprintf(menu[0].name, MENU_ITEM_NAME_LEN, "Disable");
                markEntry(menu[0].name, COL_FOR_RED, 1);

                // Mark/unmark the selected expression
                for (int i = 1; i < menuSize; i++)
                {
                    if ((i-1) == (int)CONFIG.artExpr)
                        markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    else
                        unmarkEntry(menu[i].name);
                }
                menuSize = realMenuSize;
            }
            else
            {
                snprintf(menu[0].name, MENU_ITEM_NAME_LEN, "Enable");
                markEntry(menu[0].name, COL_FOR_GREEN, 1);
                menuSize = 1;
            }

            clearScreen();
            printHeader("SHORK ASCII art");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [i] Preview [Enter] Toggle [q] "
                "Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY,  &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                if (cursorY == 1)
                    CONFIG.showArt = !CONFIG.showArt;
                else
                    CONFIG.artExpr = cursorY - 2;
                writeConf(CONFIG, 0);
                break;

            case INSPECT:
                if (cursorY > 1)
                    previewShorkArt(menu[cursorY - 1], cursorY - 2);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}

void uniformCaptsMenu(MenuItem context)
{
    (void)context;
    toggleOptionMenu("Uniform field captions",
        "Controls whether field captions should be one uniform column "
            "where any data always comes after the longest caption or "
            "should data always immediately follow the captions",
        &CONFIG.uniformCapts, 0);
}

void viewModeMenu(MenuItem context)
{
    (void)context;

    MenuItem menu[] = {
        { "nrm", "Normal (field captions)", NULL, NULL, 1, 0 },
        { "bul", "Bulleted list", NULL, NULL, 1, 0 }
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);

    int running = 1;
    int cursorX = 1;
    int cursorY = 1;
    int cursorXPrev = 1;
    int cursorYPrev = 0;
    int fullRedraw = 1;

    char msg[200] = "The overall view mode SHORKFETCH should use";

    while (running)
    {
        if (fullRedraw)
        {
            for (int i = 0; i < menuSize; i++)
            {
                if (i == (int)CONFIG.mode)
                {
                    markEntry(menu[i].name, COL_FOR_GREEN, 0);
                    cursorY = i + 1;
                }
                else
                    unmarkEntry(menu[i].name);
            }

            clearScreen();
            printHeader("View mode");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
            printFooter("[jk] Navigate [Enter] Select [q] Back");
        }
        else
        {
            if (COL_ENABLED)
                printf("\x1b[2;1H");
            else
                printf("\x1b[3;1H");
            printMenu(menu, menuSize, msg, 1, TERM_SIZE.ws_col - 6,
                menuSize, &cursorX, &cursorY, &cursorXPrev, &cursorYPrev);
        }

        NavInput input = getNavInput();

        fullRedraw = 1;
        cursorYPrev = 0;
        switch (input)
        {
            case CURSOR_UP:
                cursorYPrev = cursorY;
                cursorY--;
                if (cursorY < 1) cursorY = menuSize;
                fullRedraw = 0;
                break;

            case CURSOR_DOWN:
                cursorYPrev = cursorY;
                cursorY++;
                if (cursorY > menuSize) cursorY = 1;
                fullRedraw = 0;
                break;

            case ENTER:
                CONFIG.mode = cursorY - 1;
                writeConf(CONFIG, 0);
                break;

            case QUIT:
                running = 0;
                break;

            default:
                fullRedraw = 0;
                break;
        }
    }
}
