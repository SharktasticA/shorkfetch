/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## A lightweight Linux tool for displaying basic    ##
    ## system & environment information in a summarised ##
    ## format, similar to fastfetch, neofetch, etc.     ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#include "../shorkcommon/colours.h"
#include "../shorkcommon/general.h"
#include "../shorkcommon/shorkmenu.h"

#include "art.h"
#include "battery.h"
#include "conf.h"
#include "cpu.h"
#include "datetime.h"
#include "de-wm.h"
#include "disk.h"
#include "globals.h"
#include "gpu.h"
#include "host.h"
#include "hostname.h"
#include "ip.h"
#include "kernel.h"
#include "locale.h"
#include "memory.h"
#include "os.h"
#include "packages.h"
#include "palette.h"
#include "screen.h"
#include "shell.h"
#include "terminal.h"
#include "testing.h"
#include "username.h"

#include <getopt.h>
#include <stdarg.h>
#include <string.h>



enum {
    OPT_A64_NOMEN = 256,
    OPT_ABD,
    OPT_ART,
    OPT_ART_COL,
    OPT_BAR,
    OPT_BAR_SIZE,
    OPT_BAT_NUMS,
    OPT_BULL,
    OPT_BULL_COL,
    OPT_CAPT_COL,
    OPT_COMPACT,
    OPT_CON_NAMES,
    OPT_CPU_ARCH,
    OPT_DAT_UNIT,
    OPT_DT_CAPT,
    OPT_DT_FORMAT,
    OPT_ESC,
    OPT_EXPR,
    OPT_FIELDS,
    OPT_HIGH_COL,
    OPT_IHA,
    OPT_IP,
    OPT_LOW_COL,
    OPT_MED_COL,
    OPT_PCT,
    OPT_PLHD,
    OPT_PLHD_COL,
    OPT_OS_ARCH,
    OPT_REV,
    OPT_SEP,
    OPT_SEP_COL,
    OPT_TIME_UNIT
};

static const char *shortOpts = "hcm::rsv";

static const struct option longOpts[] = {
    { "a64-nomen",      optional_argument,  0,  OPT_A64_NOMEN },
#if defined(__x86_64__) || defined(__i386__)
    { "abd",            optional_argument,  0,  OPT_ABD },
#endif
    { "art",            optional_argument,  0,  OPT_ART },
    { "art-col",        optional_argument,  0,  OPT_ART_COL },
    { "bar",            optional_argument,  0,  OPT_BAR },
    { "bar-size",       optional_argument,  0,  OPT_BAR_SIZE },
    { "bat-nums",       optional_argument,  0,  OPT_BAT_NUMS },
    { "bullet-col",     optional_argument,  0,  OPT_BULL_COL },
    { "bullet",         optional_argument,  0,  OPT_BULL },
    { "capt-col",       optional_argument,  0,  OPT_CAPT_COL },
    { "compact",        optional_argument,  0,  OPT_COMPACT },
    { "conf",           no_argument,        0,  'c' },
    { "con-names",      optional_argument,  0,  OPT_CON_NAMES },
    { "cpu-arch",       optional_argument,  0,  OPT_CPU_ARCH },
    { "data-unit",      optional_argument,  0,  OPT_DAT_UNIT },
    { "dt-capt",        optional_argument,  0,  OPT_DT_CAPT },
    { "dt-format",      optional_argument,  0,  OPT_DT_FORMAT },
    { "esc",            optional_argument,  0,  OPT_ESC },
    { "expr",           optional_argument,  0,  OPT_EXPR },
    { "fields",         optional_argument,  0,  OPT_FIELDS },
    { "help",           no_argument,        0,  'h' },
    { "high-col",       optional_argument,  0,  OPT_HIGH_COL },
#if defined(__x86_64__) || defined(__i386__)
    { "iha",            optional_argument,  0,  OPT_IHA },
#endif
    { "ip",             optional_argument,  0,  OPT_IP },
    { "low-col",        optional_argument,  0,  OPT_LOW_COL },
    { "med-col",        optional_argument,  0,  OPT_MED_COL },
    { "mode",           optional_argument,  0,  'm' },
    { "pct",            optional_argument,  0,  OPT_PCT },
    { "plhd",           optional_argument,  0,  OPT_PLHD },
    { "plhd-col",       optional_argument,  0,  OPT_PLHD_COL },
    { "os-arch",        optional_argument,  0,  OPT_OS_ARCH },
#if defined(__aarch64__) || defined(__arm__)
    { "rev",            optional_argument,  0,  OPT_REV },
#endif
    { "reset",          no_argument,        0,  'r' },
    { "save",           no_argument,        0,  's' },
    { "sep",            optional_argument,  0,  OPT_SEP },
    { "sep-col",        optional_argument,  0,  OPT_SEP_COL },
    { "time-unit",      optional_argument,  0,  OPT_TIME_UNIT },
    { "version",        no_argument,        0,  'v' },
    { 0, 0, 0, 0}
};



/**
 * Returns the appropriate field caption for the given field ID.
 * @param field Field ID
 * @param colCapt Field captions colour escape code to use
 * @param colReset Reset colour escape code to use
 * @return Field caption to use; NULL if field ID could not be matched
 */
char *getFieldCaption(const char *field, const char *colCapt,
    const char *colReset)
{
    char text[10] = {0};
    if (strcmp(field, "date") == 0)
    {
        if (CONFIG.dtCapt == DTFC_DATETIME)
            snprintf(text, sizeof text, "%s", COMPACT ? "D&T" : "Datetime");
        else if (CONFIG.dtCapt == DTFC_DATE)
            snprintf(text, sizeof text, "%s", COMPACT ? "Dte" : "Date");
        else if (CONFIG.dtCapt == DTFC_NOW)
            snprintf(text, sizeof text, "%s", "Now");
        else if (CONFIG.dtCapt == DTFC_TIME)
            snprintf(text, sizeof text, "%s", COMPACT ? "Tme" : "Time");
    }
    else if (strcmp(field, "age") == 0)
        snprintf(text, sizeof text, "Age");
    else if (strcmp(field, "arch") == 0)
        snprintf(text, sizeof text, "Arch");
    else
        return NULL;

    char colon = ':';
    const int visibleWidth = COMPACT ? 5 : 11;
    char formattedText[12] = {0};
    snprintf(formattedText, sizeof formattedText, "%s%c", text, colon);

    static char result[24] = {0};
    snprintf(result, sizeof result, "%s%-*s%s", colCapt, visibleWidth,
        formattedText, colReset);
    return result;
}

/**
 * Frees the heap-allocated memory to all colour strings that store an ANSI
 * escape code.
 */
void freeCols(char *colArt, char *colBullet, char *colCapt,
    char *colPctLow, char *colPctMed, char *colPctHigh, char *colPlhldr,
    char *colSep)
{
    free(colArt);
    free(colBullet);
    free(colCapt);
    free(colPctLow);
    free(colPctMed);
    free(colPctHigh);
    free(colPlhldr);
    free(colSep);
}

/**
 * Prints a single line of the SHORK ASCII art. It is intended to be used
 * during the "assemble output" loop when in no-escape-codes mode.
 */
void printShorkLine(void)
{
    if (!CONFIG.showArt)
        return;

    int height = COMPACT ? SHORK_COMP_HEIGHT : SHORK_NORM_HEIGHT;
    int width = COMPACT ? SHORK_COMP_WIDTH + 1 : SHORK_NORM_WIDTH + 1;
    SHORK_EXPRESSION expr = CONFIG.artExpr;
    if (expr < 0 || expr >= SE_COUNT)
        expr = SE_NORMAL;

    const char *art = COMPACT ? SHORKS_COMP[expr] : SHORKS_NORM[expr];

    if (SHORK_LINE < height - 1)
        printf("%s", art + SHORK_LINE++ * width);
    else
        printf("%*s", width - 1, "");
    return;
}

void showHelp(void)
{
    WORD_WRAPPED *desc = wordWrap("A cute, shark-themed Linux fetch tool "
        "that displays system, hardware, and environment information in a "
        "summarised format.\n", TERM_SIZE.ws_col, NULL, NULL, 0, 0);
    printf("%s\n", desc->str);
    free(desc->str);
    free(desc);

    WORD_WRAPPED *usage = wordWrap("Usage: shorkfetch [OPTIONS]\n\n",
        TERM_SIZE.ws_col, NULL, NULL, 0, 0);
    printf("%s", usage->str);
    free(usage->str);
    free(usage);

    WORD_WRAPPED *options = wordWrap("Options:\n", TERM_SIZE.ws_col, NULL,
        NULL, 0, 0);
    printf("%s", options->str);
    free(options->str);
    free(options);

#if defined(__x86_64__) || defined(__i386__)
    WORD_WRAPPED *a64Nomen = wordWrap("    --a64-nomen=0|1 Disable/enable "
        "AMD64 nomenclature when displaying 64-bit x86 architecture names; "
        "no assignment returns the current setting and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", a64Nomen->str);
    free(a64Nomen->str);
    free(a64Nomen);

    WORD_WRAPPED *abd = wordWrap("    --abd=0|1       Disable/enable AMD "
        "Bulldozer family-specific core counting; no assignment returns "
        "the current setting and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", abd->str);
    free(abd->str);
    free(abd);
#endif

    WORD_WRAPPED *art = wordWrap("    --art=0|1       Disable/enable SHORK "
        "ASCII art; no assignment returns the current setting and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", art->str);
    free(art->str);
    free(art);

    WORD_WRAPPED *artCol = wordWrap("    --art-col       Specifies a "
        "custom SHORK ASCII art colour; no assignment returns the current "
        "colour and exits\n", TERM_SIZE.ws_col, "                    ", NULL,
        0, 0);
    printf("%s", artCol->str);
    free(artCol->str);
    free(artCol);

    WORD_WRAPPED *bar = wordWrap("    --bar           Specifies a custom "
        "single-byte character to use for filling in percentage bars with; "
        "empty assignment makes blank bars instead; no assignment returns "
        "the current character and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", bar->str);
    free(bar->str);
    free(bar);

    WORD_WRAPPED *barSize = wordWrap("    --bar-size      Specifies a "
        "custom percentage bar size between 3 and 18; no assignment "
        "returns the current size and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", barSize->str);
    free(barSize->str);
    free(barSize);

    WORD_WRAPPED *batNums = wordWrap("    --bat-nums=0|1  Disable/enable "
        "battery numbers instead of brand and model names; no "
        "assignment returns the current setting and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", batNums->str);
    free(batNums->str);
    free(batNums);

    WORD_WRAPPED *bullet = wordWrap("    --bullet        Specifies a "
        "custom single-byte character to use with bulleted list mode and "
        "sublists; empty assignment allows lists with no bullet; no "
        "assignment returns the current character and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", bullet->str);
    free(bullet->str);
    free(bullet);

    WORD_WRAPPED *bulletCol = wordWrap("    --bullet-col    Specifies a "
        "custom bullet-point colour; no assignment returns the current "
        "colour and exits\n", TERM_SIZE.ws_col, "                    ", NULL,
        0, 0);
    printf("%s", bulletCol->str);
    free(bulletCol->str);
    free(bulletCol);

    WORD_WRAPPED *captCol = wordWrap("    --capt-col      Specifies a "
        "custom field caption colour; no assignment returns the current "
        "colour and exits\n", TERM_SIZE.ws_col, "                    ", NULL,
        0, 0);
    printf("%s", captCol->str);
    free(captCol->str);
    free(captCol);

    WORD_WRAPPED *compact = wordWrap("    --compact=0|1   Disable/enable "
        "compact view; no assignment returns the current setting and "
        "exits\n", TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", compact->str);
    free(compact->str);
    free(compact);

    WORD_WRAPPED *conf = wordWrap("-c, --conf          Launches SHORKFETCH "
        "Configurator and exits\n", TERM_SIZE.ws_col, "                    ",
        NULL, 0, 0);
    printf("%s", conf->str);
    free(conf->str);
    free(conf);

    WORD_WRAPPED *conNames = wordWrap("    --con-names=0|1 Disable/enable "
        "screen connector names; no assignment returns the current setting "
        "and exits\n", TERM_SIZE.ws_col, "                    ", NULL, 0,
        0);
    printf("%s", conNames->str);
    free(conNames->str);
    free(conNames);

    WORD_WRAPPED *cpuArch = wordWrap("    --cpu-arch=0|1  Disable/enable "
        "CPU architecture name in the CPU field; no assignment returns the "
        "current setting and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", cpuArch->str);
    free(cpuArch->str);
    free(cpuArch);

    WORD_WRAPPED *dataUnit = wordWrap("    --data-unit     Specifies the "
        "largest data unit that can be displayed: [b]ytes, [k]ibi, [m]ebi, "
        "[g]ibi, [t]ebi, [p]ebi (default); no assignment returns the "
        "current unit and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", dataUnit->str);
    free(dataUnit->str);
    free(dataUnit);

    WORD_WRAPPED *dtCapt = wordWrap("    --dt-capt       Specifies "
        "the current date & time field's caption: \"&\" (\"Datetime\", "
        "default), \"d\" (\"Date\"), \"n\" (\"Now\"), \"t\" (\"Time\"); no "
        "assignment returns the current option and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", dtCapt->str);
    free(dtCapt->str);
    free(dtCapt);

    WORD_WRAPPED *dtFormat = wordWrap("    --dt-format     Specifies the "
        "strftime-style datetime format the current date & time field "
        "should use; no assignment returns the current format and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", dtFormat->str);
    free(dtFormat->str);
    free(dtFormat);

    WORD_WRAPPED *esc = wordWrap("    --esc=0|1       Disable/enable ANSI "
        "escape codes and colour features; no assignment returns the "
        "current setting and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", esc->str);
    free(esc->str);
    free(esc);

    WORD_WRAPPED *expr = wordWrap("    --expr          Specifies a custom "
        "SHORK ASCII art expression; no assignment returns the current "
        "expression and exits\n", TERM_SIZE.ws_col, "                    ",
        NULL, 0, 0);
    printf("%s", expr->str);
    free(expr->str);
    free(expr);

    WORD_WRAPPED *fields = wordWrap("    --fields        Specifies a custom "
        "fields list and order; no assignment returns list of current "
        "fields and exits\n", TERM_SIZE.ws_col, "                    ", NULL,
        0, 0);
    printf("%s", fields->str);
    free(fields->str);
    free(fields);

    WORD_WRAPPED *help = wordWrap("-h, --help          Displays help "
        "information and exits\n", TERM_SIZE.ws_col, "                    ",
        NULL, 0, 0);
    printf("%s", help->str);
    free(help->str);
    free(help);

    WORD_WRAPPED *highCol = wordWrap("    --high-col      Specifies a "
        "custom high data/low charge percentage colour; no assignment "
        "returns the current colour and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", highCol->str);
    free(highCol->str);
    free(highCol);

#if defined(__x86_64__) || defined(__i386__)
    WORD_WRAPPED *iha = wordWrap("    --iha=0|1       Disable/enable Intel "
        "Hybrid Architecture-specific core counting; no assignment returns "
        "the current setting and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", iha->str);
    free(iha->str);
    free(iha);
#endif

    WORD_WRAPPED *ip = wordWrap("    --ip=0|1        Disable/enable IP "
        "address fields; no assignment returns the current setting and "
        "exits\n", TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", ip->str);
    free(ip->str);
    free(ip);

    WORD_WRAPPED *lowCol = wordWrap("    --low-col       Specifies a custom "
        "low data/high charge percentage colour; no assignment returns the "
        "current colour and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", lowCol->str);
    free(lowCol->str);
    free(lowCol);

    WORD_WRAPPED *medCol = wordWrap("    --med-col       Specifies a custom "
        "medium percentage colour; no assignment returns the current "
        "colour and exits\n", TERM_SIZE.ws_col, "                    ", NULL,
        0, 0);
    printf("%s", medCol->str);
    free(medCol->str);
    free(medCol);

    WORD_WRAPPED *mode = wordWrap("-m, --mode          Specifies which view "
        "mode to use: [n]ormal (default), [b]ullet list; no assignment "
        "returns the current mode and exits\n",
        TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", mode->str);
    free(mode->str);
    free(mode);

    WORD_WRAPPED *pct = wordWrap("    --pct           Selects which "
        "percentage type to use: [n]umeric (default), [b]ar, n[o]ne; no "
        "assignment returns the current type and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", pct->str);
    free(pct->str);
    free(pct);

    WORD_WRAPPED *plhd = wordWrap("    --plhd          Specifies a custom "
        "single-byte character to use for placeholders; empty assignment "
        "makes blank placeholders instead; no assignment returns the "
        "current character and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", plhd->str);
    free(plhd->str);
    free(plhd);

    WORD_WRAPPED *plhdCol = wordWrap("    --plhd-col      Specifies a "
        "placeholder colour; no assignment returns the current colour and "
        "exits\n", TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", plhdCol->str);
    free(plhdCol->str);
    free(plhdCol);

    WORD_WRAPPED *osArch = wordWrap("    --os-arch=0|1   Disable/enable OS "
        "compiled architecture in the OS field; no assignment "
        "returns the current setting and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", osArch->str);
    free(osArch->str);
    free(osArch);

    WORD_WRAPPED *reset = wordWrap("-r, --reset         Resets to default, "
        "deletes configuration file and exits\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", reset->str);
    free(reset->str);
    free(reset);

#if defined(__aarch64__) || defined(__arm__)
    WORD_WRAPPED *rev = wordWrap("    --rev=0|1       Disable/enable "
        "showing ARM revision numbers; no assignment returns the current "
        "setting and exits\n", TERM_SIZE.ws_col, "                    ",
        NULL, 0, 0);
    printf("%s", rev->str);
    free(rev->str);
    free(rev);
#endif

    WORD_WRAPPED *save = wordWrap("-s, --save          Saves chosen "
        "options to a configuration file\n", TERM_SIZE.ws_col,
        "                    ", NULL, 0, 0);
    printf("%s", save->str);
    free(save->str);
    free(save);

    WORD_WRAPPED *sep = wordWrap("    --sep           Specifies a custom "
        "single-byte character to use for separators; empty assignment "
        "makes blank lines instead; no assignment returns the current "
        "character and exits\n", TERM_SIZE.ws_col, "                    ",
        NULL, 0, 0);
    printf("%s", sep->str);
    free(sep->str);
    free(sep);

    WORD_WRAPPED *sepCol = wordWrap("    --sep-col       Specifies a "
        "custom separator colour; no assignment returns the current colour "
        "and exits\n", TERM_SIZE.ws_col, "                    ", NULL, 0, 0);
    printf("%s", sepCol->str);
    free(sepCol->str);
    free(sepCol);

    WORD_WRAPPED *timeUnit = wordWrap("    --time-unit     Specifies the "
        "largest time unit that can be displayed: [y]ears (default), "
        "[d]ays, [h]ours, [m]inutes; no assignment returns the current "
        "unit and exits\n", TERM_SIZE.ws_col, "                    ", NULL,
        0, 0);
    printf("%s", timeUnit->str);
    free(timeUnit->str);
    free(timeUnit);

    WORD_WRAPPED *version = wordWrap("-v, --version       Displays version "
        "number and exits\n\n", TERM_SIZE.ws_col, "                    ",
        NULL, 0, 0);
    printf("%s", version->str);
    free(version->str);
    free(version);

    WORD_WRAPPED *colours = wordWrap("Colours: off, black, blue, "
        "bright_blue, bright_cyan, bright_green, bright_magenta, "
        "bright_red, bright_white, bright_yellow, cyan, green, grey, "
        "magenta, red, white, yellow\n\n", TERM_SIZE.ws_col, NULL, NULL, 0,
        0);
    printf("%s", colours->str); 
    free(colours->str);
    free(colours);

    WORD_WRAPPED *expressions = wordWrap("Expressions: normal, alerted, "
        "amazed, angry, crying, drunk, greedy, happy, pensive, tired, "
        "wired\n\n", TERM_SIZE.ws_col, NULL, NULL, 0, 0);
    printf("%s", expressions->str); 
    free(expressions->str);
    free(expressions);

    WORD_WRAPPED *fieldNames = wordWrap("Fields: log, date, host, os, age, "
        "krn, upt, pkgs, loc, scn, de, wm, trm, sh, cpu, arch, gpu, ram, "
        "swap, dsk, root, bat, lip, xip, clrs, clba, clbr, "
        "--- (separator), single blank space (blank line)\n",
        TERM_SIZE.ws_col, NULL, NULL,
        0, 0);
    printf("%s", fieldNames->str);
    free(fieldNames->str);
    free(fieldNames);
}

/**
 * A signature-compatible replacement for snprintf that outputs to stdout
 * instead. It used with the writeOutput func* in main() to allow selecting
 * between this and real snprintf depending on no-escape-codes' status.
 */
int snprintfStdout(char *__restrict __s, size_t __maxlen,
    const char *__restrict __format, ...)
{
    // Discard buffer and size since stdout doesn't need either
    (void)__s;
    (void)__maxlen;

    // Mirror how snprintf would gather its trailing arguments
    va_list ap;
    va_start(ap, __format);

    // Pass what's needed to vprintf and forward its return val
    int r = vprintf(__format, ap);
    va_end(ap);
    return r;
}

int shorkfetch(int argc, char *argv[])
{
    readConf(&CONFIG);

    COMPACT = CONFIG.compact;
    HOME = getenv("HOME");
    TERM_SIZE = getTerminalSize();
    int saveConf = 0;

    int opt;
    while ((opt = getopt_long(argc, argv, shortOpts, longOpts, NULL)) != -1)
    {
        if ((opt == 'm' || opt >= OPT_ABD) && !optarg && optind < argc &&
            argv[optind][0] != '-')
            optarg = argv[optind++];

        size_t optargLen = optarg ? strlen(optarg) : 0;
        switch (opt)
        {
        case OPT_A64_NOMEN:
            if (!optarg)
            {
                printf("%d\n", CONFIG.useAMD64Nomen);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.useAMD64Nomen = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.useAMD64Nomen = 1;
            else
            {
                printf("ERROR: --a64-nomen only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

#if defined(__x86_64__) || defined(__i386__)
        case OPT_ABD:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showABD);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showABD = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showABD = 1;
            else
            {
                printf("ERROR: --abd only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;
#endif

        case OPT_ART:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showArt);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showArt = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showArt = 1;
            else
            {
                printf("ERROR: --art only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case OPT_ART_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colArt);
                return 0;
            }
            snprintf(CONFIG.colArt, CONF_COL_LEN, "%s", optarg);
            break;

        case OPT_BAR:
            if (!optarg)
            {
                printf("\"%c\"\n", CONFIG.charBar);
                return 0;
            }
            if (optargLen > 1)
            {
                printf("ERROR: custom percentage bar character can only "
                    "be a single character or \"\" for no character\n");
                return 1;
            }
            CONFIG.charBar = optarg[0] ? optarg[0] : ' ';
            break;

        case OPT_BAR_SIZE:
            if (!optarg)
            {
                printf("%d\n", CONFIG.barSize);
                return 0;
            }
            int optargVal = atoi(optarg);
            if (optargVal < CONF_BAR_SIZE_MIN ||
                optargVal > CONF_BAR_SIZE_MAX)
            {
                printf("ERROR: custom percentage bar size must numeric and "
                    "between 3 and 18\n");
                return 1;
            }
            CONFIG.barSize = optargVal;
            break;

        case OPT_BAT_NUMS:
            if (!optarg)
            {
                printf("%d\n", CONFIG.useBatNums);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.useBatNums = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.useBatNums = 1;
            else
            {
                printf("ERROR: --bat-nums only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case OPT_BULL:
            if (!optarg)
            {
                printf("\"%c\"\n", CONFIG.charBullet);
                return 0;
            }
            if (optargLen > 1)
            {
                printf("ERROR: custom bullet point character can only "
                    "be a single character or \"\" for no character\n");
                return 1;
            }
            CONFIG.charBullet = optarg[0];
            break;

        case OPT_BULL_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colBullet);
                return 0;
            }
            snprintf(CONFIG.colBullet, CONF_COL_LEN, "%s", optarg);
            break;

        case OPT_CAPT_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colCapt);
                return 0;
            }
            snprintf(CONFIG.colCapt, CONF_COL_LEN, "%s", optarg);
            break;

        case OPT_COMPACT:
            if (!optarg)
            {
                printf("%d\n", CONFIG.compact);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.compact = COMPACT = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.compact = COMPACT = 1;
            else
            {
                printf("ERROR: --compact only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
    break;

        case 'c':
            return launchConf();

        case OPT_CON_NAMES:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showConnNames);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showConnNames = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showConnNames = 1;
            else
            {
                printf("ERROR: --con-names only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case OPT_CPU_ARCH:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showCPUArch);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showCPUArch = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showCPUArch = 1;
            else
            {
                printf("ERROR: --cpu-arch only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case OPT_DAT_UNIT:
            if (!optarg)
            {
                printf("'%c'\n", CONFIG.maxDataUnit);
                return 0;
            }

            char possibleMDU = validateDataUnit(optarg);
            if (possibleMDU == '\0')
            {
                printf("ERROR: no or invalid unit given\n");
                return 1;
            }
            else
                CONFIG.maxDataUnit = possibleMDU;
            break;

        case OPT_DT_CAPT:
            if (!optarg)
            {
                if (CONFIG.dtCapt == DTFC_DATETIME)
                    printf("\"date&time\"\n");
                else if (CONFIG.dtCapt == DTFC_DATE)
                    printf("\"date\"\n");
                else if (CONFIG.dtCapt == DTFC_NOW)
                    printf("\"now\"\n");
                else if (CONFIG.dtCapt == DTFC_TIME)
                    printf("\"time\"\n");
                return 0;
            }

            if (optarg[0] == '\0')
            {
                printf("ERROR: no datetime field caption type given\n");
                return 1;
            }
            DT_FIELD_CAPT possibleDTFC = validateDTFieldCapt(optarg);
            if (possibleDTFC == DTFC_UNKNOWN)
            {
                printf("ERROR: unrecognised datetime field caption type "
                    "\"%s\"\n", optarg);
                return 1;
            }
            else
                CONFIG.dtCapt = possibleDTFC;
            break;

        case OPT_DT_FORMAT:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.dtFormat);
                return 0;
            }
            if (optargLen >= CONF_DT_FORMAT_LEN)
            {
                printf("ERROR: given datetime format is too long "
                    "(%zu characters given, %d max)\n", optargLen,
                    CONF_DT_FORMAT_LEN - 1);
                return 1;
            }
            snprintf(CONFIG.dtFormat, CONF_DT_FORMAT_LEN, "%s", optarg);
            break;

        case OPT_ESC:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showEsc);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showEsc = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showEsc = 1;
            else
            {
                printf("ERROR: --esc only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case OPT_EXPR:
            if (!optarg)
            {
                printf("\"%s\"\n", POSSIBLE_EXPRESSIONS[CONFIG.artExpr]);
                return 0;
            }

            int valid = 0;
            for (int i = 0; i < SE_COUNT; i++)
            {
                if (strcasecmp(POSSIBLE_EXPRESSIONS[i], optarg) == 0)
                {
                    CONFIG.artExpr = i;
                    valid = 1;
                    break;
                }
            }

            if (!valid)
            {
                printf("ERROR: unrecognised expression \"%s\"\n", optarg);
                return 1;
            }
            break;

        case OPT_FIELDS:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.fields);
                return 0;
            }
            snprintf(CONFIG.fields, CONF_FIELDS_LEN, "%s", optarg);

            // Remove trailing comma if present
            int len = strlen(CONFIG.fields);
            if (len > 0 && CONFIG.fields[len - 1] == ',')
                CONFIG.fields[len - 1] = '\0';
            break;

        case 'h':
            showHelp();
            return 0;

        case OPT_HIGH_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colPctHigh);
                return 0;
            }
            snprintf(CONFIG.colPctHigh, CONF_COL_LEN, "%s", optarg);
            break;

#if defined(__x86_64__) || defined(__i386__)
        case OPT_IHA:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showIHA);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showIHA = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showIHA = 1;
            else
            {
                printf("ERROR: --iha only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;
#endif

        case OPT_IP:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showIP);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showIP = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showIP = 1;
            else
            {
                printf("ERROR: --ip only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case OPT_LOW_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colPctLow);
                return 0;
            }
            snprintf(CONFIG.colPctLow, CONF_COL_LEN, "%s", optarg);
            break;

        case OPT_MED_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colPctMed);
                return 0;
            }
            snprintf(CONFIG.colPctMed, CONF_COL_LEN, "%s", optarg);
            break;

        case 'm':
            if (!optarg)
            {
                if (CONFIG.mode == VM_NORMAL)
                    printf("\"normal\"\n");
                else if (CONFIG.mode == VM_BULLETS)
                    printf("\"bullets\"\n");
                return 0;
            }
            if (optarg[0] == '\0')
            {
                printf("ERROR: no mode given\n");
                return 1;
            }
            else if (strcmp(optarg, "n") == 0 ||
                strcmp(optarg, "N") == 0 ||
                strcmp(optarg, "normal") == 0)
                CONFIG.mode = VM_NORMAL;
            else if (strcmp(optarg, "b") == 0 ||
                strcmp(optarg, "B") == 0 ||
                strcmp(optarg, "bullet") == 0 ||
                strcmp(optarg, "bullets") == 0)
                CONFIG.mode = VM_BULLETS;
            else
            {
                printf("ERROR: unrecognised mode \"%s\"\n", optarg);
                return 1;
            }
            break;

        case OPT_PCT:
            if (!optarg)
            {
                if (CONFIG.pctType == PT_NUM)
                    printf("\"numeric\"\n");
                else if (CONFIG.pctType == PT_BAR)
                    printf("\"bar\"\n");
                else if (CONFIG.pctType == PT_NONE)
                    printf("\"none\"\n");
                return 0;
            }

            if (optarg[0] == '\0')
            {
                printf("ERROR: no percentage type given\n");
                return 1;
            }
            PCT_TYPE possiblePT = validatePctType(optarg);
            if (possiblePT == PT_UNKNOWN)
            {
                printf("ERROR: unrecognised percentage type \"%s\"\n",
                    optarg);
                return 1;
            }
            else
                CONFIG.pctType = possiblePT;
            break;

        case OPT_PLHD:
            if (!optarg)
            {
                printf("\"%c\"\n", CONFIG.charPlhldr);
                return 0;
            }
            if (optargLen > 1)
            {
                printf("ERROR: custom placeholder character can only "
                    "be a single character or \"\" for no character\n");
                return 1;
            }
            CONFIG.charPlhldr = optarg[0] ? optarg[0] : ' ';
            break;

        case OPT_PLHD_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colPlhldr);
                return 0;
            }
            snprintf(CONFIG.colPlhldr, CONF_COL_LEN, "%s", optarg);
            break;

        case OPT_OS_ARCH:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showOSArch);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showOSArch = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showOSArch = 1;
            else
            {
                printf("ERROR: --os-arch only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;

        case 'r':
            if (deleteConf())
            {
                printf("SHORKFETCH configuration reset\n");
                CONFIG.suppVerWarning = 1;
            }
            else
                printf("Warning: SHORKFETCH configuration already "
                    "default\n");
            return 0;

#if defined(__aarch64__) || defined(__arm__)
        case OPT_REV:
            if (!optarg)
            {
                printf("%d\n", CONFIG.showRev);
                return 0;
            }
            if (strcmp(optarg, "0") == 0)
                CONFIG.showRev = 0;
            else if (strcmp(optarg, "1") == 0)
                CONFIG.showRev = 1;
            else
            {
                printf("ERROR: --rev only accepts 0 (off) or 1 (on) "
                    "(\"%s\" given)\n", optarg);
                return 1;
            }
            break;
#endif

        case 's':
            saveConf = 1;
            break;

        case OPT_SEP:
            if (!optarg)
            {
                printf("\"%c\"\n", CONFIG.charSep);
                return 0;
            }
            if (optargLen > 1)
            {
                printf("ERROR: custom separator character can only be a "
                    "single character or \"\" for no character\n");
                return 1;
            }
            CONFIG.charSep = optarg[0] ? optarg[0] : ' ';
            break;

        case OPT_SEP_COL:
            if (!optarg)
            {
                printf("\"%s\"\n", CONFIG.colSep);
                return 0;
            }
            snprintf(CONFIG.colSep, CONF_COL_LEN, "%s", optarg);
            break;

        case OPT_TIME_UNIT:
            if (!optarg)
            {
                printf("'%c'\n", CONFIG.maxTimeUnit);
                return 0;
            }

            char possibleMTU = validateTimeUnit(optarg);
            if (possibleMTU == '\0')
            {
                printf("ERROR: no or invalid unit given\n");
                return 1;
            }
            else
                CONFIG.maxTimeUnit = possibleMTU;
            break;

        case 'v':
            printf("SHORKFETCH %s\n", VERSION);
            return 0;

        default:
            return 1;
        }
    }

    if (optind < argc)
    {
        printf("ERROR: unrecognised option \"%s\"\n", argv[optind]);
        return 1;
    }

    // SHORK ASCII art colour escape sequence
    char *colArt = NULL;
    // Bullet-point colour escape sequence
    char *colBullet = NULL;
    // Field caption colour escape sequence
    char *colCapt = NULL;
    // Colour escape sequence for percentages >= 0 and < 50
    char *colPctLow = NULL;
    // Colour escape sequence for percentages >= 50 and < 80
    char *colPctMed = NULL;
    // Colour escape sequence for percentages >= 80
    char *colPctHigh = NULL;
    // Colour escape sequence for placeholder text
    char *colPlhldr = NULL;
    // Colour escape sequence for separators
    char *colSep = NULL;
    // General colour reset escape sequence
    char *colReset = NULL;
    // Func* for selecting which *printf-style output backend to use
    int (*writeOutput)
        (char *__restrict, size_t, const char *__restrict, ...);

    // Write to stdout and disable & disable colour output
    if (!CONFIG.showEsc)
    {
        writeOutput = snprintfStdout;
        colArt = strdup("");
        colBullet = strdup("");
        colCapt = strdup("");
        colPctLow = strdup("");
        colPctMed = strdup("");
        colPctHigh = strdup("");
        colPlhldr = strdup("");
        colSep = strdup("");
        colReset = "";
    }
    // Write to output buffer & permit colour output
    else
    {
        writeOutput = snprintf;
        colArt = validateColour(CONFIG.colArt);
        if (!colArt)
        {
            printf("ERROR: unrecognised colour \"%s\"\n", CONFIG.colArt);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colBullet = validateColour(CONFIG.colBullet);
        if (!colBullet)
        {
            printf("ERROR: unrecognised colour \"%s\"\n", CONFIG.colBullet);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colCapt = validateColour(CONFIG.colCapt);
        if (!colCapt)
        {
            printf("ERROR: unrecognised colour \"%s\"\n", CONFIG.colCapt);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colPctLow = validateColour(CONFIG.colPctLow);
        if (!colPctLow)
        {
            printf("ERROR: unrecognised colour \"%s\"\n", CONFIG.colPctLow);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colPctMed = validateColour(CONFIG.colPctMed);
        if (!colPctMed)
        {
            printf("ERROR: unrecognised colour \"%s\"\n", CONFIG.colPctMed);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colPctHigh = validateColour(CONFIG.colPctHigh);
        if (!colPctHigh)
        {
            printf("ERROR: unrecognised colour \"%s\"\n",
                CONFIG.colPctHigh);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colPlhldr = validateColour(CONFIG.colPlhldr);
        if (!colPlhldr)
        {
            printf("ERROR: unrecognised colour \"%s\"\n",
                CONFIG.colPlhldr);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colSep = validateColour(CONFIG.colSep);
        if (!colSep)
        {
            printf("ERROR: unrecognised colour \"%s\"\n",
                CONFIG.colSep);
            freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
                colPctHigh, colPlhldr, colSep);
            return 1;
        }
        colReset = (!CONFIG.showEsc) ? "" : "\033[" COL_RESET "m";
    }

#ifdef TESTS
    testGetHost();
    testInterpretScreen();
    testInterpretGPU();
    testGetCPU();
    testGetCPUArch();
    testInterpretBattery();
    freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed, colPctHigh,
        colPlhldr, colSep);
    return 0;
#endif



    // Validate which field to display
    char fieldsProcessed[MAX_FIELDS][5];
    int noFields = validateFields(CONFIG.fields, fieldsProcessed,
        CONFIG.showEsc);
    if (noFields == 0)
    {
        printf("ERROR: no field names were given to display\n");
        freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
            colPctHigh, colPlhldr, colSep);
        return 1;
    }
    else if (noFields == -1)
    {
        freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed,
            colPctHigh, colPlhldr, colSep);
        return 1;
    }



    MemInfo mi = getMemInfo();

    struct utsname u;
    int uStatus = uname(&u);

    char *envWay = getenv("WAYLAND_DISPLAY");
    WAYLAND_PRESENT = (envWay != NULL && envWay[0] != '\0');
    char *envX11 = getenv("DISPLAY");
    X11_PRESENT = (envX11 != NULL && envX11[0] != '\0');
    if (WAYLAND_PRESENT || X11_PRESENT)
        XDG_CURRENT_DESKTOP = getenv("XDG_CURRENT_DESKTOP");



    // Print SHORK (if needed)
    if (CONFIG.showArt && CONFIG.showEsc)
    {
        int width = COMPACT ? SHORK_COMP_WIDTH + 1 : SHORK_NORM_WIDTH + 1;
        int height = COMPACT ? SHORK_COMP_HEIGHT : SHORK_NORM_HEIGHT;

        SHORK_EXPRESSION expr = CONFIG.artExpr;
        if (expr < 0 || expr >= SE_COUNT)
            expr = SE_NORMAL;

        const char *art = COMPACT ? SHORKS_COMP[expr] : SHORKS_NORM[expr];

        printf("%s", colArt);
        for (int i = 0; i < height; i++)
            printf("%s\n", art + i * width);
        printf("%s", colReset);
    }



    // Output buffer
    char output[OUTPUT_LEN];
    output[0] = '\0';
    int outputPos = 0;

    // Preprepared bullet icon
    char icon[16] = {0};
    if (CONFIG.charBullet != '\0')
        snprintf(icon, 16, " %s%c%s ", colBullet, CONFIG.charBullet,
            colReset);

    // Prepare header
    char *username = getUsername();
    char *hostname = getHostname(u, uStatus);
    int headerWidth = 12;
    if (username && hostname && username[0] != '\0' && hostname[0] != '\0')
        headerWidth = strlen(username) + 1 + strlen(hostname);

    // Preprepared separator
    char separator[headerWidth + 1];
    for (int i = 0; i < headerWidth; i++)
        separator[i] = CONFIG.charSep;
    separator[headerWidth] = '\0';

    // Some things are dependent on others, so we have to look them up
    // regardless
    char *os = getOS(u, uStatus,
        (CONFIG.showOSArch == 1) ? getOSArch(u, uStatus) : NULL);
    char *de = getDE();
    char *wm = getWM(&de);
    char *gpuFromCPU = NULL;
    CPUData *cpu = getCPU("/proc/cpuinfo", &gpuFromCPU);
    char *cpuStr = cpu ? interpretCPU(cpu, &gpuFromCPU) : NULL;

    // Assemble output
    for (int i = 0; i < noFields; i++)
    {
        if (strcmp(fieldsProcessed[i], " ") == 0)
        {
            if (!CONFIG.showEsc) printShorkLine();
            outputPos += writeOutput(output + outputPos,
                OUTPUT_LEN - outputPos, "\n");
        }
        else if (strcmp(fieldsProcessed[i], "---") == 0)
        {
            if (!CONFIG.showEsc) printShorkLine();
            outputPos += writeOutput(output + outputPos,
                OUTPUT_LEN - outputPos, "%s%s%s\n", colSep, separator,
                colReset);
        }
        else if (strcmp(fieldsProcessed[i], "log") == 0)
        {
            if (username && hostname && username[0] != '\0' &&
                hostname[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (i == 0)
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s%s@%s%s%s\n",
                        colCapt, username, colReset, colCapt, hostname,
                        colReset);
                }
                else
                {
                    if (CONFIG.mode == VM_NORMAL)
                    {
                        if (!COMPACT)
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos,
                                "%sLogin:%s     %s@%s\n",
                                colCapt, colReset, username, hostname);
                        else
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos, "%sLog:%s %s@%s\n",
                                colCapt, colReset, username, hostname);
                    }
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s@%s\n", icon,
                            username, hostname);
                    }
            }
        }
        else if (strcmp(fieldsProcessed[i], "date") == 0)
        {
            char *dt = getDatetime();
            if (dt && dt[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n",
                        getFieldCaption(fieldsProcessed[i], colCapt,
                            colReset),
                        dt);
                else
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, dt);
            }
            free(dt);
        }
        else if (strcmp(fieldsProcessed[i], "host") == 0)
        {
            DMIVals *dmiVals = getDMIVals();
            char *host = getHost(dmiVals);
            free(dmiVals);
            if (host && host[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sHost:%s      %s\n",
                            colCapt, colReset, host);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sHst:%s %s\n",
                            colCapt, colReset, host);
                }
                else
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, host);
            }
            free(host);
        }
        else if (strcmp(fieldsProcessed[i], "os") == 0)
        {
            if (os && os[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sOS:%s        %s\n",
                            colCapt, colReset, os);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sOS:%s  %s\n",
                            colCapt, colReset, os);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, os);
                }
            }
        }
        else if (strcmp(fieldsProcessed[i], "age") == 0)
        {
            char *age = getOSAge();
            if (age && age[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n",
                        getFieldCaption(fieldsProcessed[i], colCapt,
                            colReset),
                        age);
                else
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%sCreated %s\n", icon,
                        age);
            }
            free(age);
        }
        else if (strcmp(fieldsProcessed[i], "krn") == 0)
        {
            char *kernel = getKernel(u, uStatus);
            if (kernel && kernel[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sKernel:%s    %s\n",
                            colCapt, colReset, kernel);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sKrn:%s %s\n",
                            colCapt, colReset, kernel);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, kernel);
                }
            }
            free(kernel);
        }
        else if (strcmp(fieldsProcessed[i], "upt") == 0)
        {
            char *uptime = getUptime();
            if (uptime && uptime[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sUptime:%s    %s\n",
                            colCapt, colReset, uptime);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sUp:%s  %s\n",
                            colCapt, colReset, uptime);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%sUp for %s\n", icon,
                        uptime);
                }
            }
            free(uptime);
        }
        else if (strcmp(fieldsProcessed[i], "pkgs") == 0)
        {
            char *pkgs = getPackages(os);
            if (pkgs && pkgs[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sPackages:%s  %s\n",
                            colCapt, colReset, pkgs);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sPkg:%s %s\n",
                            colCapt, colReset, pkgs);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, pkgs);
                }
            }
            free(pkgs);
        }
        else if (strcmp(fieldsProcessed[i], "loc") == 0)
        {
            Locales *locales = getLocales();
            if (locales && locales->found)
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                    {
                        if (locales->count == 1)
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos,
                                "%sLocale:%s    %s\n", colCapt, colReset,
                                locales->found);
                        else
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos,
                                "%sLocales:%s   %s\n", colCapt, colReset,
                                locales->found);
                    }
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sLoc:%s %s\n",
                            colCapt, colReset, locales->found);
                }
                else 
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon,
                        locales->found);
                }
            }
            if (locales)
            {
                free(locales->found);
                free(locales);
            }
        }
        else if (strcmp(fieldsProcessed[i], "scn") == 0)
        {
            int noScreens = 0;
            Screen *screens = getScreens(&noScreens);
            if (screens)
            {
                int pastFirst = 0;
                char icon[100] = {0};
                if (CONFIG.charBullet != '\0')
                    snprintf(icon, sizeof(icon), " %s%c%s ", colBullet,
                        CONFIG.charBullet, colReset);

                for (int j = 0; j < noScreens; j++)
                {
                    char *screen = interpretScreen(&screens[j]);

                    if (screen && screen[0] != '\0')
                    {
                        if (!CONFIG.showEsc) printShorkLine();
                        if (CONFIG.mode == VM_NORMAL)
                        {
                            if (!COMPACT)
                            {
                                // No compact - no bullet - single screen
                                if (noScreens == 1)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sScreen:%s    %s\n", colCapt,
                                        colReset, screen);
                                // No compact - no bullet - multiple screens
                                // - first screen
                                else if (!pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sScreens:%s   %s%s\n", colCapt,
                                        colReset, icon, screen);
                                // No compact - no bullet - multiple screens
                                // - subsequent screens
                                else 
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "           %s%s\n", icon, screen);
                            }
                            else
                            {
                                // Compact - no bullet - single screen OR
                                // multiple screens - first screen
                                if (noScreens == 1 || !pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sScn:%s %s\n", colCapt,
                                        colReset, screen);
                                // Compact - no bullet - multiple screens -
                                // subsequent screens
                                else 
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "     %s\n", screen);
                            }
                        }
                        else
                        {
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos, "%s%s\n", icon,
                                screen);
                        }
                    }

                    free(screen);
                    pastFirst = 1;
                }
                free(screens);
            }
        }
        else if (strcmp(fieldsProcessed[i], "de") == 0)
        {
            if (de && de != wm && de[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sDE:%s        %s\n",
                            colCapt, colReset, de);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sDE:%s  %s\n",
                            colCapt, colReset, de);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, de);
                }
            }
        }
        else if (strcmp(fieldsProcessed[i], "wm") == 0)
        {
            if (wm && wm[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                char server[32] = "";
                if (!COMPACT)
                {
                    if (WAYLAND_PRESENT)
                        snprintf(server, 32, " (Wayland)");
                    else if (X11_PRESENT)
                        snprintf(server, 32, " (X11)");
                }
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sWM:%s        %s%s\n",
                            colCapt, colReset, wm, server);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sWM:%s  %s\n",
                            colCapt, colReset, wm);
                }
                else 
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s%s\n",
                            icon, wm, server);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s\n",
                            icon, wm);
                }
            }
        }
        else if (strcmp(fieldsProcessed[i], "trm") == 0)
        {
            char *trm = getTerminal();
            if (trm)
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos,
                            "%sTerminal:%s  %s\n", colCapt,
                            colReset, trm);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sTrm:%s %s\n",
                            colCapt, colReset, trm);
                }
                else
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s\n",
                            icon, trm);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s\n",
                            icon, trm);
                }
            }
            // If we don't have a terminal name, we can at least still show
            // the console size
            else
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sConsole:%s   %dx%d\n",
                            colCapt, colReset, TERM_SIZE.ws_col,
                            TERM_SIZE.ws_row);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sCon:%s %dx%d\n",
                            colCapt, colReset, TERM_SIZE.ws_col,
                            TERM_SIZE.ws_row);
                }
                else
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos,
                            "%s%dx%d console\n", icon, TERM_SIZE.ws_col,
                            TERM_SIZE.ws_row);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%dx%dch\n",
                            icon, TERM_SIZE.ws_col, TERM_SIZE.ws_row);
                }
            }
            free(trm);
        }
        else if (strcmp(fieldsProcessed[i], "sh") == 0)
        {
            char *shell = getShell();
            if (shell && shell[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sShell:%s     %s\n",
                            colCapt, colReset, shell);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sSh:%s  %s\n",
                            colCapt, colReset, shell);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, shell);
                }
            }
            free(shell);
        }
        else if (strcmp(fieldsProcessed[i], "cpu") == 0)
        {
            if (cpuStr && cpuStr[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos,
                            "%sCPU:%s       %s\n", colCapt, colReset,
                            cpuStr);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sCPU:%s %s\n",
                            colCapt, colReset, cpuStr);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n",  icon,
                        cpuStr);
                }
            }
        }
        else if (strcmp(fieldsProcessed[i], "arch") == 0)
        {
            char *arch = getCPUArch(cpu, 1);
            if (arch && arch[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n",
                        getFieldCaption(fieldsProcessed[i], colCapt,
                            colReset),
                        arch);
                else
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%sCreated %s\n", icon,
                        arch);
            }
            free(arch);
        }
        else if (strcmp(fieldsProcessed[i], "gpu") == 0)
        {
            int noGPUs = 0;
            GPUIDs *gpus = getGPUs(&noGPUs);
            if (gpus && noGPUs > 0)
            {
                int pastFirst = 0;
                char icon[100] = {0};
                if (CONFIG.charBullet != '\0')
                    snprintf(icon, sizeof(icon), " %s%c%s ", colBullet,
                        CONFIG.charBullet, colReset);

                for (int j = 0; j < noGPUs; j++)
                {
                    char *gpuStr = interpretGPU(&gpus[j], cpuStr, os);

                    if (gpuStr && gpuStr[0] != '\0')
                    {
                        if (!CONFIG.showEsc) printShorkLine();
                        if (CONFIG.mode == VM_NORMAL)
                        {
                            if (!COMPACT)
                            {
                                if (noGPUs == 1)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sGPU:%s       %s\n", colCapt,
                                        colReset, gpuStr);
                                else if (!pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sGPUs:%s      %s%s\n", colCapt,
                                        colReset, icon, gpuStr);
                                else
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "           %s%s\n", icon, gpuStr);
                            }
                            else
                            {
                                if (noGPUs == 1 || !pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sGPU:%s %s\n", colCapt,
                                        colReset, gpuStr);
                                else
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "     %s\n", gpuStr);
                            }
                        }
                        else
                        {
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos, "%s%s\n", icon,
                                gpuStr);
                        }
                    }

                    free(gpuStr);
                    pastFirst = 1;
                }
            }
            // If we found no GPUs the "traditional" way, at least check if
            // we received a fallback found during CPU name processing
            else if (gpuFromCPU && gpuFromCPU[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sGPU:%s       %s\n",
                            colCapt, colReset, gpuFromCPU);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sGPU:%s %s\n",
                            colCapt, colReset, gpuFromCPU);
                }
                else
                {
                    outputPos += writeOutput(output + outputPos,
                        OUTPUT_LEN - outputPos, "%s%s\n", icon, gpuFromCPU);
                }
            }
            free(gpus);
        }
        else if (strcmp(fieldsProcessed[i], "ram") == 0 && mi.memTotal > 0)
        {
            char *ram = getRAM(mi, colPctLow, colPctMed, colPctHigh,
                colPlhldr, colReset);
            if (ram)
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sRAM:%s       %s\n",
                            colCapt, colReset, ram);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sRAM:%s %s\n",
                            colCapt, colReset, ram);
                }
                else 
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s RAM\n", icon,
                            ram);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s (R)\n", icon,
                            ram);
                }
            }
            free(ram);
        }
        else if (strcmp(fieldsProcessed[i], "swap") == 0 &&
            mi.swapTotal > 0)
        {
            char *swap = getSwap(mi, colPctLow, colPctMed, colPctHigh,
                colPlhldr, colReset);
            if (swap && swap[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sSwap:%s      %s\n",
                            colCapt, colReset, swap);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sSwp:%s %s\n",
                            colCapt, colReset, swap);
                }
                else 
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s swap\n",
                            icon, swap);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s (S)\n",
                            icon, swap);
                }
            }
            free(swap);
        }
        else if (strcmp(fieldsProcessed[i], "dsk") == 0)
        {
            Disks *disks = getDisks();
            if (disks && disks->count > 0)
            {
                int pastFirst = 0;
                char icon[100] = {0};
                if (CONFIG.charBullet != '\0')
                    snprintf(icon, sizeof(icon), " %s%c%s ", colBullet,
                        CONFIG.charBullet, colReset);

                for (int i = 0; i < disks->count; i++)
                {
                    if (disks->found[i][0] != '\0')
                    {
                        if (!CONFIG.showEsc) printShorkLine();
                        if (CONFIG.mode == VM_NORMAL)
                        {
                            if (!COMPACT)
                            {
                                // No compact - no bullet - single disk
                                if (disks->count == 1)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sDisk:%s      %s\n", colCapt,
                                        colReset, disks->found[i]);
                                // No compact - no bullet - multiple disks -
                                // first disk
                                else if (!pastFirst)
                                    outputPos += writeOutput(output + 
                                        outputPos, OUTPUT_LEN - outputPos,
                                        "%sDisks:%s     %s%s\n", colCapt,
                                        colReset, icon, disks->found[i]);
                                // No compact - no bullet - multiple disks -
                                // subsequent disks
                                else 
                                    outputPos += writeOutput(output +
                                        outputPos, OUTPUT_LEN - outputPos,
                                        "           %s%s\n", icon,
                                        disks->found[i]);
                            }
                            else
                            {
                                // Compact - no bullet - single disks OR
                                // multiple disks - first screen
                                if (disks->count == 1 || !pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sDsk:%s %s\n", colCapt,
                                        colReset, disks->found[i]);
                                // Compact - no bullet - multiple disks -
                                // subsequent disks
                                else 
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos, "     %s\n",
                                        disks->found[i]);
                            }
                        }
                        else
                        {
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos, "%s%s\n", icon,
                                disks->found[i]);
                        }
                    }
                    pastFirst = 1;
                }
            }
            free(disks);
        }
        else if (strcmp(fieldsProcessed[i], "root") == 0)
        {
            char *root = getRoot(colPctLow, colPctMed, colPctHigh,
                colPlhldr, colReset);
            if (root && root[0] != '\0')
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sRoot:%s      %s\n",
                            colCapt, colReset, root);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s/:%s   %s\n",
                            colCapt, colReset, root);
                }
                else 
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s root\n",
                            icon, root);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s (/)\n",
                            icon, root);
                }
            }
            free(root);
        }
        else if (strcmp(fieldsProcessed[i], "bat") == 0)
        {
            int noBatteries = 0;
            Battery *batteries = getBatteries(&noBatteries);

            if (batteries && noBatteries > 0)
            {
                int pastFirst = 0;
                char icon[100] = {0};
                if (CONFIG.charBullet != '\0')
                    snprintf(icon, sizeof(icon), " %s%c%s ", colBullet,
                        CONFIG.charBullet, colReset);

                for (int j = 0; j < noBatteries; j++)
                {
                    char *batteryStr = interpretBattery(&batteries[j],
                        colPctHigh, colPctMed, colPctLow, colPlhldr,
                        colReset);

                    if (batteryStr && batteryStr[0] != '\0')
                    {
                        if (!CONFIG.showEsc) printShorkLine();
                        if (CONFIG.mode == VM_NORMAL)
                        {
                            if (!COMPACT)
                            {
                                if (noBatteries == 1)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sBattery:%s   %s\n", colCapt,
                                        colReset, batteryStr);
                                else if (!pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sBatteries:%s %s%s\n", colCapt,
                                        colReset, icon, batteryStr);
                                else
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "           %s%s\n", icon,
                                        batteryStr);
                            }
                            else
                            {
                                if (noBatteries == 1 || !pastFirst)
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "%sBat:%s %s\n", colCapt,
                                        colReset, batteryStr);
                                else
                                    outputPos += writeOutput(
                                        output + outputPos,
                                        OUTPUT_LEN - outputPos,
                                        "     %s\n", batteryStr);
                            }
                        }
                        else
                        {
                            outputPos += writeOutput(output + outputPos,
                                OUTPUT_LEN - outputPos, "%s%s\n", icon,
                                batteryStr);
                        }
                    }

                    free(batteryStr);
                    pastFirst = 1;
                }
            }
            free(batteries);
        }
        else if (strcmp(fieldsProcessed[i], "lip") == 0 && CONFIG.showIP)
        {
            char *localIP = getLocalIP();
            if (localIP)
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sLocal IP:%s  %s\n",
                            colCapt, colReset, localIP);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sLIP:%s %s\n",
                            colCapt, colReset, localIP);
                }
                else 
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s local\n",
                            icon, localIP);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s (L)\n",
                            icon, localIP);
                }
                free(localIP);
            }
        }
        else if (strcmp(fieldsProcessed[i], "xip") == 0 && CONFIG.showIP)
        {
            char *extIP = getExternalIP();
            if (extIP)
            {
                if (!CONFIG.showEsc) printShorkLine();
                if (CONFIG.mode == VM_NORMAL)
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sExt. IP:%s   %s\n",
                            colCapt, colReset, extIP);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%sXIP:%s %s\n",
                            colCapt, colReset, extIP);
                }
                else 
                {
                    if (!COMPACT)
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s ext.\n",
                            icon, extIP);
                    else
                        outputPos += writeOutput(output + outputPos,
                            OUTPUT_LEN - outputPos, "%s%s (X)\n",
                            icon, extIP);
                }
                free(extIP);
            }
        }
        else if (strcmp(fieldsProcessed[i], "clrs") == 0)
        {
            ColourPalette palette = getColourPalette();
            outputPos += writeOutput(output + outputPos,
                OUTPUT_LEN - outputPos, "%s\n", palette.baseCols);
            outputPos += writeOutput(output + outputPos,
                OUTPUT_LEN - outputPos, "%s\n", palette.brightCols);
        }
        else if (strcmp(fieldsProcessed[i], "clba") == 0)
        {
            ColourPalette palette = getColourPalette();
            outputPos += writeOutput(output + outputPos,
                OUTPUT_LEN - outputPos, "%s\n", palette.baseCols);
        }
        else if (strcmp(fieldsProcessed[i], "clbr") == 0)
        {
            ColourPalette palette = getColourPalette();
            outputPos += writeOutput(output + outputPos,
                OUTPUT_LEN - outputPos, "%s\n", palette.brightCols);
        }
    }

    // Print buffered output
    if (CONFIG.showEsc)
    {
        int shorkWidth = SHORK_NORM_WIDTH;
        int shorkHeight = SHORK_NORM_HEIGHT;
        if (!CONFIG.showArt)
            shorkWidth = 0;
        else if (COMPACT)
        {
            shorkWidth = SHORK_COMP_WIDTH;
            shorkHeight = SHORK_COMP_HEIGHT;
        }

        WORD_WRAPPED *data = NULL;
        if (CONFIG.mode == VM_BULLETS)
            data = wordWrap(output, TERM_SIZE.ws_col - shorkWidth,
                "   ", NULL, 1, 0);
        else
        {
            if (COMPACT)
                data = wordWrap(output, TERM_SIZE.ws_col - shorkWidth,
                    "     ", NULL, 1, 0);
            else
            {
                const int prefixStrLen = 4 + strlen(colBullet) +
                    strlen(colReset);
                char *prefixStr = malloc(prefixStrLen);
                snprintf(prefixStr, prefixStrLen, " %s%c%s ", colBullet,
                    CONFIG.charBullet, colReset);
                data = wordWrap(output, TERM_SIZE.ws_col - shorkWidth,
                    "          ", prefixStr, 1, 0);
                free(prefixStr);
            }
        }

        if (data)
        {
            if (CONFIG.showArt)
            {
                printf("\033[%dA", shorkHeight);
                printf("\033[%dC", shorkWidth);
            }

            for (int i = 0; i < data->len; i++)
            {
                putchar(data->str[i]);
                if (CONFIG.showArt)
                {
                    if (data->str[i] == '\n')
                        printf("\033[%dC", shorkWidth);
                }
            }

            if (CONFIG.showArt && data->lines < shorkHeight)
                printf("\033[%dB", shorkHeight - data->lines);

            free(data->str);
            free(data);

            if (CONFIG.showArt)
                printf("\r");
        }
        else
            printf("ERROR: could not process output string\n");
    }
    // If needed, finish off printing the SHORK
    else if (CONFIG.showArt)
    {
        int target = SHORK_NORM_HEIGHT;
        if (COMPACT)
            target = SHORK_COMP_HEIGHT;
        for (int i = SHORK_LINE; i < target - 1; i++)
        {
            printShorkLine();
            putchar('\n');
        }
    }

    if (saveConf)
        writeConf(CONFIG, 0);

    freeCols(colArt, colBullet, colCapt, colPctLow, colPctMed, colPctHigh,
        colPlhldr, colSep);
    free(username);
    free(hostname);
    free(os);
    if (de != wm)
        free(de);
    free(wm);
    free(gpuFromCPU);
    freeCPU(cpu);
    free(cpuStr);

    return 0;
}



int main(int argc, char *argv[])
{
    int ret = shorkfetch(argc, argv);
    if (!CONFIG.suppVerWarning && !versionCompatible(CONFIG))
    {
        WORD_WRAPPED *warning = wordWrap("Warning: SHORKFETCH read a "
            "configuration file from a different or unknown version. If "
            "you think something is missing or doesn't look quite right, "
            "or experience errors from unrecognised configuration options, "
            "please run shorkfetch-conf (manually fix config) or "
            "shorkfetch --reset (reset config). This warning will not be "
            "repeated.", TERM_SIZE.ws_col, NULL, NULL, 0, 0);
        printf("%s\n", warning->str);
        free(warning->str);
        free(warning);
        writeConf(CONFIG, 1);
    }
    return ret;
}
