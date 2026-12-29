/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Functions and data relating to handling CPUs     ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



/*
    OPTIMISATION TODO
        * Intel
            * Arrandale embedded (Core iX-XXXE/LE/UE)
*/



#include "../shorkcommon/general.h"
#include "../shorkcommon/shorkmenu.h"

#include "cpu.h"
#include "globals.h"
#include "gpu.h"
#include <strings.h>
#ifndef NO_STR_CLEANING
#include "replacements.h"
#endif

#include <ctype.h>
#include <glob.h>
#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>



#ifndef X86_ONLY
// Hardcoded Apple M-series ARM CPU part numbers to allow specific model
// identification
// Sources: * github.com/AsahiLinux/m1n1/blob/main/src/midr.h
//          * asahilinux.org/docs/hw/soc/soc-codenames/
static const IDName APPLE_M_PARTS[] = {
    { 0x22, "M1", "" },             // T8103 Icestorm
    { 0x23, "M1", "" },             // T8103 Firestorm
    { 0x24, "M1 Pro", "" },         // T6000 Icestorm
    { 0x25, "M1 Pro", "" },         // T6000 Firestorm
    { 0x28, "M1 Max/Ultra", "" },   // T6001/T6002 Icestorm
    { 0x29, "M1 Max/Ultra", "" },   // T6001/T6002 Firestorm
    { 0x32, "M2", "" },             // T8112 Blizzard
    { 0x33, "M2", "" },             // T8112 Avalanche
    { 0x34, "M2 Pro", "" },         // T6020 Blizzard
    { 0x35, "M2 Pro", "" },         // T6020 Avalanche
    { 0x38, "M2 Max/Ultra", "" },   // T6021/T6022 Blizzard
    { 0x39, "M2 Max/Ultra", "" },   // T6021/T6022 Avalanche
    { 0x42, "M3", "" },             // T8122 Sawtooth
    { 0x43, "M3", "" },             // T8122 Everest
    { 0x44, "M3 Pro", "" },         // T6030 Sawtooth
    { 0x45, "M3 Pro", "" },         // T6030 Everest
    { 0x48, "M3 Max", "" },         // T6031/T6034 Sawtooth
    { 0x49, "M3 Max", "" },         // T6031/T6034 Everest
    { 0x52, "M4", "" },             // T8132 Donan E-core
    { 0x53, "M4", "" },             // T8132 Donan P-core
    { 0x54, "M4 Pro", "" },         // T6040 Brava Chop E-core
    { 0x55, "M4 Pro", "" },         // T6040 Brava Chop P-core
    { 0x58, "M4 Max", "" },         // T6041 Brava E-core
    { 0x59, "M4 Max", "" },         // T6041 Brava P-core
    { 0x62, "M5", "" },             // T8142 Hidra E-core
    { 0x63, "M5", "" },             // T8142 Hidra P-core
    { 0x64, "M5 Pro", "" },         // T6050 Sotra M-core
    { 0x65, "M5 Pro", "" },         // T6050 Sotra P-core
    { 0x68, "M5 Max", "" },         // T6051 Sotrac M-core
    { 0x69, "M5 Max", "" },         // T6051 Sotrac P-core
    { 0 }
};

// Hardcoded ARM CPU implementer values to allow basic ARM CPU vendor
// identification
static const IDName ARM_IMPLEMENTERS[] = {
    { 0x00, "Reserved", "" },
    { 0x41, "Arm", "" },
    { 0x42, "Broadcom", "" },
    { 0x43, "Cavium", "" },
    { 0x44, "DEC", "" },
    { 0x46, "Fujitsu", "" },
    { 0x48, "HiSilicon", "" },
    { 0x49, "Infineon", "" },
    { 0x4D, "Motorola/Freescale", "" },
    { 0x4E, "NVIDIA", "" },
    { 0x50, "AMCC/Ampere", "" },
    { 0x51, "Qualcomm", "" },
    { 0x56, "Marvell", "" },
    { 0x61, "Apple", "" },
    { 0x66, "Faraday", "" },
    { 0x69, "Intel", "" },
    { 0x6D, "Microsoft", "" },
    { 0x70, "Phytium", "" },
    { 0xC0, "Ampere", "" },
    { 0 }
};

// Hardcoded Arm CPU part numbers. This is used to address any edge
// cases, shortcomings, or times when Linux may "misreport" an ARM revision
// number of a 64-bit CPU in 32-bit mode
// Sources: * en.wikipedia.org/wiki/Comparison_of_ARM_processors
//          * www.raspberrypi.com/documentation/computers/processors.html
static const IDName ARM_PARTS[] = {
    { 0xb76,    "ARM1176",      "ARMv6" },
    { 0xd01,    "Cortex-A32",   "ARMv8" },
    { 0xd02,    "Cortex-A34",   "ARMv8" },
    { 0xd03,    "Cortex-A53",   "ARMv8" },
    { 0xd04,    "Cortex-A35",   "ARMv8" },
    { 0xd05,    "Cortex-A55",   "ARMv8" },
    { 0xd06,    "Cortex-A65",   "ARMv8" },
    { 0xd07,    "Cortex-A57",   "ARMv8" },
    { 0xd08,    "Cortex-A72",   "ARMv8" },
    { 0xd09,    "Cortex-A73",   "ARMv8" },
    { 0xd0a,    "Cortex-A75",   "ARMv8" },
    { 0xd0b,    "Cortex-A76",   "ARMv8" },
    { 0xd0d,    "Cortex-A77",   "ARMv8" },
    { 0xd0e,    "Cortex-A76AE", "ARMv8" },
    { 0xd41,    "Cortex-A78",   "ARMv8" },
    { 0xd43,    "Cortex-A65AE", "ARMv8" },
    { 0xd44,    "Cortex-X1",    "ARMv8" },
    { 0 }
};
#endif

#ifndef NO_STR_CLEANING
// Hardcoded search needles to use when looking for a GPU name inside a CPU
// name
static const char *const GPU_FROM_CPU_NEEDLES[] = {
    "with AMD Radeon",
    "with Radeon",
    "w/ Radeon",
    " RADEON",
    " Radeon",
    NULL,
};
#endif

#ifndef X86_ONLY
// Common POWER CPU name prefixes to PowerPC/Power ISA revision numbers
// Sources: * en.wikipedia.org/wiki/IBM_Power_microprocessors
//          * en.wikipedia.org/wiki/Power_ISA
//          * https://en.wikipedia.org/wiki/Cell_(processor)
static const CPUISA POWER_NAMES_TO_ISAS[] = {
    { "power3",                 "PowerPC 1.1",       6 },
    { "power4+",                "PowerPC 2.01",      7 },
    { "PowerPC G5",             "PowerPC 2.01",     10 },
    { "PowerPC 970",            "PowerPC 2.01",     11 },
    { "power4",                 "PowerPC 2.0",       6 },
    { "power5+",                "Power ISA 2.03",    7 },
    { "PowerPC 405",            "Power ISA 2.03",   11 },
    { "PowerPC 44",             "Power ISA 2.03",   10 },
    { "PowerPC 45",             "Power ISA 2.03",   10 },
    { "PowerPC 46",             "Power ISA 2.03",   10 },
    { "power5",                 "PowerPC 2.02",      6 },
    { "Cell/B.E.",              "PowerPC 2.02",      9 },
    { "power6",                 "Power ISA 2.05",    6 },
    { "PowerPC 47",             "Power ISA 2.05",   10 },
    { "power7",                 "Power ISA 2.06",    6 },
    { "power8",                 "Power ISA 2.07",    6 },
    { "power9",                 "Power ISA 3.0",     6 },
    { "power10",                "Power ISA 3.1",     7 },
    { "power11",                "Power ISA 3.1",     7 },
    { "PowerPC ",               "PowerPC 1.x",       8 },
    { "MCP",                    "PowerPC 1.x",       3 },
    { "Motorola PowerQUICC",    "PowerPC 1.x",      19 },
};
#endif

// Known CPU vendor canonical-alias name mappings
static const VendorAlias VENDOR_ALIASES[] = {
    { "Intel",          "GenuineIntel" },
    { "Intel",          "GenuineIotel" },
    { "AMD",            "AuthenticAMD" },
    { "Cyrix",          "CyrixInstead" },
    { "Centaur/IDT",    "CentaurHauls" },
    { "Centaur",        "CentaurHauls" },
    { "IDT",            "CentaurHauls" },
    { "VIA",            "CentaurHauls" },
    { "Transmeta",      "GenuineTMx86" },
    { "Transmeta",      "TransmetaCPU" },
#ifndef X86_ONLY
    { "HiSilicon",      "HUAWEI" },
#endif
    { 0 }
};

static const char *const X86_64_V2_FLAGS[] = {
    "cx16", "lahf_lm", "popcnt", "pni", "ssse3", "sse4_1", "sse4_2", NULL
};

static const char *const X86_64_V3_FLAGS[] = {
    "avx", "avx2", "bmi1", "bmi2", "f16c", "fma", "abm", "movbe", "xsave",
    NULL
};

static const char *const X86_64_V4_FLAGS[] = {
    "avx512f", "avx512bw", "avx512cd", "avx512dq", "avx512vl", NULL
};



#ifndef NO_STR_CLEANING
/**
 * Cleans a CPU's name so it is less needlessly verbose and 'to the point'.
 * @param uarch CPU microarchitecture
 * @param input Input string
 * @param inputSize Size to use when allocating the result string
 * @return String containing the result after cleaning
 */
static char *cleanCPUName(const CPU_ARCH arch, const char *input, int inputSize)
{
    if (!input || inputSize < 2)
        return strdup("");

    // Prepare result string
    char *result = malloc(inputSize);
    if (!result)
        return strdup("");
    
    // Copy input string to result
    strncpy(result, input, inputSize - 1);
    result[inputSize - 1] = '\0';

    // Shorten " / " to "/"
    if (strstr(result, " / "))
    {
        char *tmp = findReplace(result, inputSize, " / ", "/");
        strncpy(result, tmp, inputSize - 1);
        result[inputSize - 1] = '\0';
        free(tmp);
    }

    // Apply generic deletions
    for (int i = 0; DELETIONS[i] != NULL; i++)
    {
        const char *pattern = DELETIONS[i];
        if (!strstr(result, pattern))
            continue;
        char *tmp = findErase(result, inputSize, pattern);
        strncpy(result, tmp, inputSize - 1);
        result[inputSize - 1] = '\0';
        free(tmp);
    }

    // Remove clock speed from CPU name
    char *hz = strstr(result, "Hz");
    if (hz)
    {
        // Walk back from "Hz" to find the beginning of the frequency
        // substring
        char *at = hz;
        if (at > result && isalpha(*(at-1)))
            at--;

        // Allow a space between the number and the unit
        if (at > result && *(at-1) == ' ')
            at--;

        while (at > result && (isdigit(*(at-1)) || *(at-1) == '.' ||
            *(at-1) == '+'))
            at--;

        // Take into account possible @ or " " in front
        if (at > result && *(at-1) == ' ')
            at--;
        if (at > result && *(at-1) == '@')
            at--;
        if (at > result && *(at-1) == ' ')
            at--;

        char *leftBrac = strchr(hz + 2, '(');
        // If brackets for core/thread count present, selective removal
        if (leftBrac)
            memmove(at, leftBrac - 1, strlen(leftBrac - 1) + 1);
        // If no brackets for core/thread count, just nuke
        else
            *at = '\0';
    }

    if (arch == ARCH_X86)
    {
        // Shorten "Advanced Micro Devices" to "AMD"
        if (strstr(result, "Advanced Micro Devices"))
        {
            char *tmp = findReplace(result, inputSize,
                "Advanced Micro Devices", "AMD");
            strncpy(result, tmp, inputSize - 1);
            result[inputSize - 1] = '\0';
            free(tmp);
        }

        // Apply AMD-specific replacements
        if (strstr(result, "AMD"))
        {
            int replaces = 0;
            for (int i = 0; AMD_REPLACES[i].match != NULL; i++)
            {
                if (AMD_REPLACES[i].standalone && replaces > 0)
                    continue;
                else if (strstr(result, AMD_REPLACES[i].match))
                {
                    char *tmp = findReplace(result, inputSize,
                        AMD_REPLACES[i].match, AMD_REPLACES[i].replacement);
                    strncpy(result, tmp, inputSize - 1);
                    result[inputSize - 1] = '\0';
                    free(tmp);
                    replaces++;
                }
            }

            // Remove possible "-Core", " Cores", etc. substrings from Zen
            // model name
            if (strstr(result, "Ryzen") || strstr(result, "EPYC"))
            {
                char *needle = strstr(result, "-Core");
                if (!needle)
                    needle = strstr(result, " Cores");

                if (needle)
                {
                    // Walk back over the digits
                    char *start = needle;
                    while (start > result &&
                        isdigit((unsigned char)*(start - 1)))
                        start--;

                    // If there were digits and a space before them, erase
                    // it all
                    if (start != needle && start > result &&
                        *(start - 1) == ' ')
                    {
                        char *end = needle + (*needle == '-' ? 5 : 6);
                        memmove(start - 1, end, strlen(end) + 1);
                    }
                }
            }
        }
        // Apply Intel-specific replacements
        else if (strstr(result, "Intel"))
        {
            // Catch redundant "x Gen" in the name of late Intel Core CPUs
            if (strstr(result, " Core ") && strstr(result, " Gen "))
            {
                char *needle = strstr(result, " Gen ");
                if (needle)
                {
                    if (needle - result >= 2)
                    {
                        char *suffix = needle - 2;
                        // Proceed if we find a "st", "nd", "rd" or "th"
                        // suffix
                        if ((suffix[0] == 's' && suffix[1] == 't') ||
                            (suffix[0] == 'n' && suffix[1] == 'd') ||
                            (suffix[0] == 'r' && suffix[1] == 'd') ||
                            (suffix[0] == 't' && suffix[1] == 'h'))
                        {
                            // Walk back to find the ordinal
                            char *ordinal = suffix;
                            while (ordinal > result &&
                                isdigit((unsigned char)*(ordinal - 1)))
                                ordinal--;

                            // Make the deletion
                            memmove(ordinal, needle + 5, strlen(needle + 5)
                                + 1);
                        }
                    }
                }
            }

            int replaces = 0;
            for (int i = 0; INTEL_REPLACES[i].match != NULL; i++)
            {
                if (INTEL_REPLACES[i].standalone && replaces > 0)
                    continue;
                else if (strstr(result, INTEL_REPLACES[i].match))
                {
                    char *tmp = findReplace(result, inputSize,
                        INTEL_REPLACES[i].match,
                        INTEL_REPLACES[i].replacement);
                    strncpy(result, tmp, inputSize - 1);
                    result[inputSize - 1] = '\0';
                    free(tmp);
                    replaces++;
                }
            }
        }
        // Apply VIA-specific replacements
        else if (strstr(result, "VIA"))
        {
            int replaces = 0;
            for (int i = 0; VIA_REPLACES[i].match != NULL; i++)
            {
                if (VIA_REPLACES[i].standalone && replaces > 0)
                    continue;
                else if (strstr(result, VIA_REPLACES[i].match))
                {
                    char *tmp = findReplace(result, inputSize,
                        VIA_REPLACES[i].match, VIA_REPLACES[i].replacement);
                    strncpy(result, tmp, inputSize - 1);
                    result[inputSize - 1] = '\0';
                    free(tmp);
                    replaces++;
                }
            }
        }
    }

    // Compact mode specific cleaning
    if (COMPACT)
    {
        // Apply compact-specific CPU name shortenings
        int replaces = 0;
        for (int i = 0; COMPACT_CPU_REPLACES[i].match != NULL; i++)
        {
            if (COMPACT_CPU_REPLACES[i].standalone && replaces > 0)
                continue;
            else if (strstr(result, COMPACT_CPU_REPLACES[i].match))
            {
                char *tmp = findReplace(result, inputSize,
                    COMPACT_CPU_REPLACES[i].match,
                    COMPACT_CPU_REPLACES[i].replacement);
                strncpy(result, tmp, inputSize - 1);
                result[inputSize - 1] = '\0';
                free(tmp);
                replaces++;
            }
        }

        // Remove potential bracketed data at the end. Start by finding
        // first  non-null character...
        int strLen  = strlen(result);
        while (strLen > 0 && result[strLen - 1] == ' ')
            strLen--;
        if (strLen > 0 && result[strLen - 1] == ')')
        {
            for (int i = strLen - 1; i >= 0; i--)
            {
                if (result[i] == '(')
                {
                    result[i] = '\0';
                    break;
                }
            }
        }
    }

    return result;
}
#else
static char *cleanCPUName(const CPU_ARCH arch, const char *input, int inputSize)
{
    (void)arch;

    if (!input || inputSize < 2)
        return strdup("");

    // Prepare result string
    char *result = malloc(inputSize);
    if (!result)
        return strdup("");
    
    // Copy input string to result
    strncpy(result, input, inputSize - 1);
    result[inputSize - 1] = '\0';

    return result;
}
#endif

/**
 * Gets Intel Hybrid Architecture-specific CPU data such as LPE-, E- and
 * P-core counts.
 * @param cpu Initialised CPUData struct to potentially add new data to
 * @return 1 if CPU is Intel Hybrid Architecture; 0 if not; -1 if error
 */
static int getIntelHybridCPU(CPUData *cpu)
{
    if (!fileExists("/sys/devices/system/cpu/cpufreq/policy0/"
            "base_frequency") ||
        !fileExists("/sys/devices/cpu_atom/cpus") ||
        !fileExists("/sys/devices/cpu_core/cpus"))
        return 0;

    // Count of each type of thread: 0=LPE, 1=E, 2=P
    int count[3] = {0};
    // The cpu index numbers for each thread found for each thread type.
    // Again, 0=LPE, 1=E, 2=P.
    int indices[3][MAX_INDEX] = {{0}};

    glob_t g;
    // Primary: Count how many /sys/devices/systemd/cpu/cpufreq/policyX
    // exists and how many unique base_frequency values there are. If we
    // find 2 uniques, we have E and P. If 3, we have LPE, E and P!
    if (glob("/sys/devices/system/cpu/cpufreq/policy*", 0, NULL, &g) == 0)
    {
        cpu->threads = cpu->index = g.gl_pathc;
        globfree(&g);

        const int bufferSize = 9;
        // The frequency for each thread type
        char freq[3][bufferSize];
        memset(freq, 0, sizeof(freq));

        for (int i = 0; i < cpu->threads; i++)
        {
            char baseFreqPath[PATH_MAX];
            snprintf(baseFreqPath, PATH_MAX,
                "/sys/devices/system/cpu/cpufreq/policy%d/base_frequency",
                i);

            FILE *fStream = fopen(baseFreqPath, "r");
            if (!fStream)
                return -1;
            char buffer[bufferSize];
            if (!fgets(buffer, bufferSize, fStream))
            {
                fclose(fStream);
                return -1;
            }
            fclose(fStream);

            for (int j = 0; j < 3; j++)
            {
                // Empty freq slot: claim
                if (freq[j][0] == '\0')
                {
                    snprintf(freq[j], bufferSize, "%s", buffer);
                    indices[j][count[j]++] = i;
                    break;
                }
                // Not empty: test if the same
                else if (!strcmp(freq[j], buffer))
                {
                    indices[j][count[j]++] = i;
                    break;
                }
            }
        }

        // We want count and indices to be sorted by ascending type
        // (LPE->E->P), yet sysfs almost certainly wasn't ordered...
        for (int a = 0; a < 2; a++)
        {
            for (int b = a + 1; b < 3; b++)
            {
                // Skip if b >= a (empty for no LPE will naturally fall to
                // 0)
                if (atoi(freq[b]) >= atoi(freq[a]))
                    continue;

                int n = (count[a] > count[b]) ? count[a] : count[b];
                for (int j = 0; j < n; j++)
                {
                    int t = indices[a][j];
                    indices[a][j] = indices[b][j];
                    indices[b][j] = t;
                }

                char tmpFreq[bufferSize];
                memcpy(tmpFreq, freq[a], bufferSize);
                memcpy(freq[a], freq[b], bufferSize);
                memcpy(freq[b], tmpFreq, bufferSize);

                int tmpCount = count[a];
                count[a] = count[b];
                count[b] = tmpCount;
            }
        }
    }
    // Fallback: Get the E and P from /sys/devices/cpu_atom/cpus and
    // /sys/devices/cpu_core/cpus, respectively. Potential LPE will be
    // counted as E though, hence this is not main.
    else
    {
        const char *paths[2] = {
            "/sys/devices/cpu_atom/cpus",
            "/sys/devices/cpu_core/cpus",
        };

        for (int i = 0; i < 2; i++)
        {
            char buffer[256];
            FILE *fStream = fopen(paths[i], "r");
            if (!fStream)
                return -1;
            if (!fgets(buffer, 256, fStream))
            {
                fclose(fStream);
                return -1;
            }
            fclose(fStream);

            // Normally, there should only be one range, but just in case
            // the ranges get broken up if cpus are offline (mayhaps?), we
            // look for multiple...
            int noRanges = 1;
            for (const char *p = buffer; *p; p++)
                if (*p == ',')
                    noRanges++;
            char *ranges[noRanges];
            if (loadCSVLine(buffer, ranges, noRanges) != noRanges)
                return -1;

            // For each range found, we find out how many cpus is in it.
            int threads = 0;
            for (int j = 0; j < noRanges; j++)
            {
                int a, b;
                int got = sscanf(ranges[j], "%d-%d", &a, &b);
                if (got == 1)
                    b = a;
                else if (got != 2)
                    return -1;

                for (int c = a; c <= b && threads < MAX_INDEX; c++)
                    indices[i+1][threads++] = c;
            }
            count[i+1] = threads;
        }

        cpu->threads = cpu->index = count[1] + count[2];
    }

    // Cross-reference our saved cpu indices with
    // /sys/devices/system/cpu/cpuX/topology/thread_siblings_list to find
    // real cores
    for (int i = 0; i < 3; i++)
    {
        // In case we found no LPEs previously
        if (count[i] == 0)
            continue;

        int cores = 0;
        for (int j = 0; j < count[i]; j++)
        {
            char tslPath[PATH_MAX], buffer[64];
            snprintf(tslPath, PATH_MAX, "/sys/devices/system/cpu/cpu%d/"
                "topology/thread_siblings_list", indices[i][j]);

            FILE *fStream = fopen(tslPath, "r");
            if (!fStream)
                return -1;
            if (!fgets(buffer, 64, fStream))
            {
                fclose(fStream);
                return -1;
            }
            fclose(fStream);

            int first;
            if (sscanf(buffer, "%d", &first) != 1)
                return -1;
            if (first == indices[i][j])
                cores++;
        }

        if (i == 0)
            cpu->lpeCores = cores;
        else if (i == 1)
            cpu->eCores = cores;
        else
            cpu->pCores = cores;
    }

    return 1;
}

/**
 * Checks if the given CPU flag is present in the captured data.
 * @param cpu Initialised CPUData struct containing the flags string to
 *            search
 * @param flag The flag to find ("ht", "pae", etc.)
 * @return 1 if flag found; 0 if not found or no data
 */
static int hasFlag(const CPUData *cpu, const char *flag)
{
    // No flags were found, so let's exit...
    if (cpu->flags[0] == '\0')
        return 0;

    const char *needle = cpu->flags;
    int flagLen = strlen(flag);

    while ((needle = strstr(needle, flag)))
    {
        // Unless we're at the end of the flags string, we want to search
        // for the flag with spaces surrounding it so we don't match "sse2"
        // when we want "sse" (etc.). If we're at the start of the flags
        // string, we add a "fake" space so the boundary check doesn't read
        // before the buffer
        char before = (needle == cpu->flags) ? ' ' : *(needle - 1);
        char after  = *(needle + flagLen);

        if (before == ' ' && (after == ' ' || after == '\0' ||
            after == '\n'))
            return 1;

        needle += flagLen;
    }

    return 0;
}

/**
 * Checks if all the given CPU flags are present in the captured data.
 * @param cpu Initialised CPUData struct containing the flags string to
 *            search
 * @param flags Static array of flags to find
 * @return 1 if all flags found; 0 if not found or no data
 */
static int hasAllFlags(const CPUData *cpu, const char *const *flags)
{
    if (cpu->flags[0] == '\0')
        return 0;
    for (; *flags; flags++)
        if (!hasFlag(cpu, *flags))
            return 0;
    return 1;
}

#ifndef X86_ONLY
/**
 * Interprets a RISC-V's CPU ISA information into the standardised RVxx ISA
 * name. They can be comprised of the following:
 * Base: RVxxIMA (no float), RVxxIMAF (float only), RVxxG (float+double,
 *       general-purpose)
 * Optional: Q (quad float), C (compressed instructions), B (bit
 *           manipulation), V (vector), H (hypervisor)
 * @param cpu CPUData struct containing target CPU data
 * @param result String of CPU_ARCH_LEN bytes to put the result in
 * @return 1 if successfully interpreted; 0 if not (result will be
 *         untouched)
 */
static int interpretRVxx(CPUData *cpu, char *result)
{
    if (strncmp(cpu->flags, "rv64", 4) != 0 &&
        strncmp(cpu->flags, "rv32", 4) != 0)
        return 0;

    // Get single-letter ISA extensions, which end at the first '_', 'x' or
    // 'z'
    char base[128];
    snprintf(base, sizeof(base), "%.*s",
        (int)strcspn(cpu->flags + 4, "_xz"), cpu->flags + 4);

    // Test if we have 'G', a shorthand for "IMAFD"
    int g = strchr(base, 'g') || (strchr(base, 'i') && strchr(base, 'm') &&
        strchr(base, 'a') && strchr(base, 'f') && strchr(base, 'd'));
    // In case needed, infer 'B' from having Zba, Zbb and Zbs
    int zb = strstr(cpu->flags, "_zba") && strstr(cpu->flags, "_zbb") &&
        strstr(cpu->flags, "_zbs");

    // Create RVxxG or RVxxI prefix
    snprintf(result, CPU_ARCH_LEN, "RV%.2s%c", cpu->flags + 2,
        g ? 'G' : 'I');
    char *out = result + 5;

    // Append other extensions in a fixed order
    for (const char *ext = g ? "qcbvh" : "mafdqcbvh"; *ext; ext++)
        if (strchr(base, *ext) || (*ext == 'b' && zb))
            *out++ = toupper(*ext);
    *out = '\0';

    return 1;
}
#endif



/**
 * Frees the memory of a given CPUData struct and its children.
 */
void freeCPU(CPUData *cpu)
{
    if (!cpu)
        return;
#ifndef X86_ONLY
    free(cpu->processor);
    free(cpu->uarch);
    free(cpu->platform);
    free(cpu->machine);
    free(cpu->revisionStr);
#endif
    free(cpu->vendor);
    free(cpu->name);
    free(cpu);
}

/**
 * Extracts CPU data from the given cpuinfo file and packs it into a
 * CPUData struct for future processing and interpretation.
 * @param cpuInfo A file path to a cpuinfo file to read
 * @param gpuFromCPU A pointer to a string for returning an extracted GPU
 *                   name
 * @return A CPUData struct containing CPU data; NULL if no info found/
 *         error
 */
CPUData *getCPU(char *cpuInfo, char **gpuFromCPU)
{
    if (!cpuInfo)
        return NULL;

    CPUData *result = malloc(sizeof(CPUData));
    if (!result)
        return NULL;

    *result = (CPUData) {
        .intepreted = 0,
        .arch = ARCH_UNKNOWN,
#ifndef X86_ONLY
        .part = 0,
#endif
        .family = -1,
        .model = -1,
        .stepping = -1,
#ifndef X86_ONLY
        .revisionNo = -1,
#endif
        .freq = -1,
        .index = 0,
        .physIDs = (PhysIDs) {
            .uniquePhysIDs = {0},
            .noUniquePhysIDs = 0,
            .maxPhysID = -1
        },
        .cores = -1,
        .lpeCores = -1,
        .eCores = -1,
        .pCores = -1,
        .fUnits = -1,
        .iUnits = -1,
        .threads = -1,
        .cacheSize = -1,
        .flags[0] = '\0',
        .physAddrSize = -1,
        .virtAddrSize = -1
    };



    FILE *fStream = fopen(cpuInfo, "r");
    if (fStream)
    {
        char buffer[CPUINFO_BUFFER_LEN];
        int inFlags = 0;
        while (fgets(buffer, sizeof(buffer), fStream))
        {
            // Tolerate x86 flags that may wrap onto newlines
            if (inFlags)
            {
                if (buffer[strspn(buffer, " \t\r\n")] != '\0' &&
                    !strchr(buffer, ':'))
                {
                    size_t currLen = strlen(result->flags);
                    snprintf(result->flags + currLen, FLAGS_LEN - currLen,
                        " %s", buffer);
                    continue;
                }
                inFlags = 0;
            }
        
#ifndef X86_ONLY
            // RISC-V: get micro architecture (uarch)
            if (!result->uarch && strncasecmp(buffer, "uarch", 5) == 0)
            {
                char *extract = extractFromPoint(buffer, UARCH_LEN, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_RISCV;

                    result->uarch = malloc(UARCH_LEN);
                    strncpy(result->uarch, extract, UARCH_LEN - 1);
                    result->uarch[UARCH_LEN - 1] = '\0';
                    free(extract);
                }
            }
            // x86: get vendor ID
            else if (!result->vendor &&
                strncasecmp(buffer, "vendor_id", 9) == 0)
#else
            if (!result->vendor && strncasecmp(buffer, "vendor_id", 9) == 0)
#endif
            {
                char *extract = extractFromPoint(buffer, VENDOR_LEN, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->vendor = malloc(VENDOR_LEN);
                    strncpy(result->vendor, extract, VENDOR_LEN - 1);
                    result->vendor[VENDOR_LEN - 1] = '\0';
                    free(extract);
                }
            }
#ifndef X86_ONLY
            // ARM: get CPU implementer name
            else if (!result->vendor &&
                (strncasecmp(buffer, "cpu implementer", 15) == 0 ||
                strncasecmp(buffer, "cpu implementor", 15) == 0))
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                if (extract)
                {
                    long val = strtol(extract, NULL, 0);
                    int i;

                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_ARM;

                    for (i = 0; ARM_IMPLEMENTERS[i].name != NULL; i++)
                    {
                        if (ARM_IMPLEMENTERS[i].id == val)
                        {
                            result->vendor = malloc(VENDOR_LEN);
                            strncpy(result->vendor,
                                ARM_IMPLEMENTERS[i].name, VENDOR_LEN - 1);
                            result->vendor[VENDOR_LEN - 1] = '\0';
                            break;
                        }
                    }

                    free(extract);
                }
            }
#endif
            // ARM/x86: get model name
            else if (!result->name &&
                strncasecmp(buffer, "model name", 10) == 0)
            {
                char *extract = extractFromPoint(buffer, NAME_LEN, ':');
                if (extract)
                {
                    result->name = malloc(NAME_LEN);
                    strncpy(result->name, extract, NAME_LEN - 1);
                    result->name[NAME_LEN - 1] = '\0';
                    free(extract);
                }
            }
#ifndef X86_ONLY
            // ARM: get CPU architecture
            else if (!result->uarch &&
                strncasecmp(buffer, "CPU architecture", 16) == 0)
            {
                char *extract = extractFromPoint(buffer, NAME_LEN, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_ARM;

                    result->uarch = malloc(NAME_LEN);
                    // If likely ARM version number
                    if (extract[0] >= '0' && extract[0] <= '9')
                        snprintf(result->uarch, NAME_LEN, "ARMv%s",
                        extract);
                    // If "AArch64", etc.
                    else
                        snprintf(result->uarch, NAME_LEN, "%s", extract);
                    free(extract);
                }
            }
#endif
            // x86: get family number
            else if (result->family == -1 &&
                strncasecmp(buffer, "cpu family", 10) == 0)
            {
                char *extract = extractFromPoint(buffer, 4, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->family = atoi(extract);
                    free(extract);
                }
            }
#ifndef X86_ONLY
            // MIPS: get CPU model name
            else if (!result->name &&
                strncasecmp(buffer, "cpu model", 9) == 0)
            {
                char *extract = extractFromPoint(buffer, NAME_LEN, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_MIPS;

                    result->name = malloc(NAME_LEN);
                    strncpy(result->name, extract, NAME_LEN - 1);
                    result->name[NAME_LEN - 1] = '\0';
                    free(extract);
                }
            }
            // ARM: get part name
            else if (result->part == 0 &&
                strncasecmp(buffer, "CPU part", 8) == 0)
            {
                char *extract = extractFromPoint(buffer, 9, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_ARM;
                    result->part = strtol(extract, NULL, 0);;
                    free(extract);
                }
            }
            // ARM: get revision number
            else if (result->revisionNo == -1 &&
                strncasecmp(buffer, "CPU revision", 12) == 0)
            {
                char *extract = extractFromPoint(buffer, 4, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_ARM;

                    result->revisionNo = atoi(extract);
                    free(extract);
                }
            }
            // m68k: get CPU model name
            else if (!result->name && strncmp(buffer, "CPU:", 4) == 0)
            {
                char *extract = extractFromPoint(buffer, NAME_LEN, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_M68K;

                    result->name = malloc(NAME_LEN);
                    strncpy(result->name, extract, NAME_LEN - 1);
                    result->name[NAME_LEN - 1] = '\0';
                    free(extract);
                }
            }
            // POWER: get CPU name
            else if (!result->name && strncmp(buffer, "cpu", 3) == 0 &&
                buffer[3 + strspn(buffer + 3, " \t")] == ':')
            {
                char *extract = extractFromPoint(buffer, NAME_LEN, ':');
                // Strip the buffer of whitespace so we can double-check the
                // field is actually "cpu:"
                char stripped[NAME_LEN] = {0};
                for (int i = 0, j = 0; buffer[i] && j < NAME_LEN - 1; i++)
                    if (!isspace((unsigned char)buffer[i]))
                        stripped[j++] = buffer[i];

                if (extract && strncmp(stripped, "cpu:", 4) == 0)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_POWER;

                    result->name = malloc(NAME_LEN);
                    strncpy(result->name, extract, NAME_LEN - 1);
                    result->name[NAME_LEN - 1] = '\0';

                    // In cases like "..., altivec supported", we want to
                    // remove the comma and everything after
                    char *comma = strchr(result->name, ',');
                    if (comma)
                        *comma = '\0';
                }
                free(extract);
            }
            // RISC-V: get instruction set architecture (ISA)
            else if (result->flags[0] == '\0' &&
                strncasecmp(buffer, "isa", 3) == 0)
            {
                char *extract = extractFromPoint(buffer, FLAGS_LEN, ':');
                if (extract && extract[0] == 'r' && extract[1] == 'v')
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_RISCV;

                    strncpy(result->flags, extract, FLAGS_LEN - 1);
                    result->flags[FLAGS_LEN - 1] = '\0';

                    if (!result->name)
                    {
                        result->name = strdup("RISC-V");
                    }
                }
                free(extract);
            }
#endif
            // x86: get model number
            else if (result->model == -1 &&
                strncasecmp(buffer, "model", 5) == 0)
            {
                char *extract = extractFromPoint(buffer, 4, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->model = atoi(extract);
                    free(extract);
                }
            }
            // x86: get stepping number
            else if (result->stepping == -1 &&
                strncasecmp(buffer, "stepping", 8) == 0)
            {
                char *extract = extractFromPoint(buffer, 4, ':');
                if (extract && extract[0] != 'u')
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->stepping = atoi(extract);
                }
                free(extract);
            }
            // x86: get clock frequency in MHz
            else if (result->freq < 0 &&
                strncasecmp(buffer, "cpu mhz", 7) == 0)
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->freq = atof(extract);
                    free(extract);
                }
            }
#ifndef X86_ONLY
            // m68k: get clocking speed in MHz
            else if (result->freq < 0 &&
                strncasecmp(buffer, "clocking", 8) == 0)
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_M68K;

                    result->freq = atof(extract);
                    free(extract);
                }
            }
            // POWER: get clock speed in MHz
            else if (result->freq < 0 &&
                strncasecmp(buffer, "clock", 5) == 0)
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_POWER;

                    result->freq = atof(extract);
                    free(extract);
                }
            }
            // RISC-V: get clock speed in MHz
            else if (result->freq < 0 &&
                strncasecmp(buffer, "cpu-freq", 8) == 0)
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_RISCV;

                    // RISC-V CPU frequencies are in GHz but the rest of the
                    // code will expect MHz, so let's convert
                    result->freq = atof(extract) * 1000;
                    free(extract);
                }
            }
#endif
            // All: get processor index count (must repeat to get the final
            // value) OR ARM: get processor name
            else if (strncasecmp(buffer, "processor", 9) == 0)
            {
                char *extract = extractFromPoint(buffer, PROCESSOR_LEN,
                    ':');
                if (extract)
                {
                    if (isNumeric(extract, -1))
                        result->index = (atoi(extract) + 1);
#ifndef X86_ONLY
                    else
                    {
                        if (result->arch == ARCH_UNKNOWN)
                            result->arch = ARCH_ARM;

                        result->processor = malloc(PROCESSOR_LEN);
                        strncpy(result->processor, extract,
                            PROCESSOR_LEN - 1);
                        result->processor[PROCESSOR_LEN - 1] = '\0';
                    }
#endif
                    free(extract);
                }
            }
            // x86: get maximum physical ID (must repeat to get the final
            // value)
            else if (strncasecmp(buffer, "physical id", 11) == 0)
            {
                char *extract = extractFromPoint(buffer, 5, ':');
                if (extract)
                {
                    int val = atoi(extract);

                    if (result->physIDs.noUniquePhysIDs !=
                        IGNORE_UNIQUE_PHYS_IDS)
                    {
                        // Check if we already recorded this ID before
                        int found = 0;
                        for (int i = 0; i < result->physIDs.noUniquePhysIDs;
                            i++)
                        {
                            if (result->physIDs.uniquePhysIDs[i] == val)
                            {
                                found = 1;
                                break;
                            }
                        }

                        // Record said ID if it's new
                        if (!found)
                        {
                            if (result->physIDs.noUniquePhysIDs <
                                UNIQUE_PHYS_IDS_SIZE)
                                result->physIDs.uniquePhysIDs[
                                    result->physIDs.noUniquePhysIDs++
                                ] = val;
                            // If over the buffer size, mark this as
                            // unreliable instead of silently under-
                            // reporting it
                            else
                                result->physIDs.noUniquePhysIDs = 
                                    IGNORE_UNIQUE_PHYS_IDS;
                        }
                    }

                    // Find the highest recorded value (+1 so it starts at
                    // 1)
                    if ((val + 1) > result->physIDs.maxPhysID)
                        result->physIDs.maxPhysID = (val + 1);

                    free(extract);
                }
            }
            // x86: get physical core count
            else if (result->cores == -1 &&
                strncasecmp(buffer, "cpu cores", 9) == 0)
            {
                char *extract = extractFromPoint(buffer, 5, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->cores = atoi(extract);
                    free(extract);
                }
            }
            // x86: get logical thread count
            else if (result->threads == -1 &&
                (strncasecmp(buffer, "siblings", 8) == 0 ||
                strncasecmp(buffer, "Number of siblings", 18) == 0))
            {
                char *extract = extractFromPoint(buffer, 5, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->threads = atoi(extract);
                    free(extract);
                }
            }
#ifndef X86_ONLY
            // RISC-V: Count hardware threads (hart)
            else if (strncasecmp(buffer, "hart", 4) == 0 &&
                strncasecmp(buffer, "hart isa", 8) != 0)
            {
                char *extract = extractFromPoint(buffer, 5, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_RISCV;
                    if (result->threads == -1)
                        result->threads = 0;
                    result->threads++;
                }
            }
#endif
            // x86: get cache size in KB
            else if (result->cacheSize == -1 &&
                strncasecmp(buffer, "cache size", 10) == 0)
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    result->cacheSize = atoi(extract);
                    free(extract);
                }
            }
            // x86: get CPU flags
            else if (result->flags[0] == '\0' &&
                strncasecmp(buffer, "flags", 5) == 0)
            {
                char *extract = extractFromPoint(buffer, FLAGS_LEN, ':');
                if (extract)
                {
                    inFlags = 1;
                    strncpy(result->flags, extract, FLAGS_LEN - 1);
                    result->flags[FLAGS_LEN - 1] = '\0';
                    free(extract);
                }
            }
            // x86: get physical and virtual address sizes
            else if ((result->physAddrSize == -1 || 
                result->virtAddrSize == -1) &&
                strncasecmp(buffer, "address sizes", 13) == 0)
            {
                char *extract = extractFromPoint(buffer, 32, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_X86;

                    int phys, virt;
                    if (sscanf(extract, "%d bits physical, %d bits virtual",
                        &phys, &virt) == 2)
                    {
                        result->physAddrSize = phys;
                        result->virtAddrSize = virt;
                    }
                    free(extract);
                }
            }
#ifndef X86_ONLY
            // POWER: get platform name
            else if (!result->platform &&
                strncasecmp(buffer, "platform", 8) == 0)
            {
                char *extract = extractFromPoint(buffer, PLATFORM_LEN, ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_POWER;

                    result->platform = malloc(PLATFORM_LEN);
                    strncpy(result->platform, extract, PLATFORM_LEN - 1);
                    result->platform[PLATFORM_LEN - 1] = '\0';
                    free(extract);
                }
            }
            // POWER: get machine name
            else if (!result->machine &&
                strncasecmp(buffer, "machine", 7) == 0)
            {
                char *extract = extractFromPoint(buffer, MACHINE_LEN, ':');
                // Strip the buffer of whitespace so we can double-check the
                // field is actually "machine:"
                char stripped[MACHINE_LEN] = {0};
                for (int i = 0, j = 0; buffer[i] && j < MACHINE_LEN - 1;
                    i++)
                    if (!isspace((unsigned char)buffer[i]))
                        stripped[j++] = buffer[i];

                if (extract && strncmp(stripped, "machine:", 8) == 0)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_POWER;

                    result->machine = malloc(MACHINE_LEN);
                    strncpy(result->machine, extract, MACHINE_LEN - 1);
                    result->machine[MACHINE_LEN - 1] = '\0';
                }
                free(extract);
            }
            // POWER: get vendor name
            else if (!result->vendor &&
                (strncasecmp(buffer, "vendor", 6) == 0))
            {
                char *extract = extractFromPoint(buffer, 16, ':');
                // Strip the buffer of whitespace so we can double-check the
                // field is actually "vendor:"
                char stripped[VENDOR_LEN] = {0};
                for (int i = 0, j = 0; buffer[i] && j < VENDOR_LEN - 1; i++)
                    if (!isspace((unsigned char)buffer[i]))
                        stripped[j++] = buffer[i];

                if (extract && strncmp(stripped, "vendor:", 7) == 0)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_POWER;

                    result->vendor = malloc(VENDOR_LEN);
                    strncpy(result->vendor, extract, VENDOR_LEN - 1);
                    result->vendor[VENDOR_LEN - 1] = '\0';
                }
                free(extract);
            }
            // POWER: get revision str
            else if (!result->revisionStr &&
                (strncasecmp(buffer, "revision", 6) == 0))
            {
                char *extract = extractFromPoint(buffer, REVISION_STR_LEN,
                    ':');
                if (extract)
                {
                    if (result->arch == ARCH_UNKNOWN)
                        result->arch = ARCH_POWER;

                    result->revisionStr = malloc(REVISION_STR_LEN);
                    strncpy(result->revisionStr, extract,
                        REVISION_STR_LEN - 1);
                    result->revisionStr[REVISION_STR_LEN - 1] = '\0';
                    free(extract);
                }
            }
#endif
        }
        fclose(fStream);
    }
    else 
    {
        freeCPU(result);
        return NULL;
    }



    if (CONFIG.showIHA && result->arch == ARCH_X86)
        getIntelHybridCPU(result);

    // Remove possible invisible word joiner characters
    // See: AMD E2-1800
    if (result->name)
    {
        char *src = result->name, *dst = result->name;
        while (*src)
        {
            if ((unsigned char)src[0] == 0xE2 &&
                (unsigned char)src[1] == 0x81 &&
                (unsigned char)src[2] == 0xA0)
                src += 3;
            else
                *dst++ = *src++;
        }
        *dst = '\0';
    }

    // Collapse multiple contiguous spaces or tabs
    if (result->vendor && result->vendor[0] != '\0')
    {
        char *src = result->vendor, *dst = result->vendor;
        while (*src)
        {
            if (*src == ' ' || *src == '\t')
            {
                if (dst != result->vendor)
                    *dst++ = ' ';
                while (*src == ' ' || *src == '\t')
                    src++;
            }
            else
                *dst++ = *src++;
        }
        *dst = '\0';
        // Remove trailing space if present
        if (dst != result->vendor && dst[-1] == ' ')
            dst[-1] = '\0';
    }
    if (result->name && result->name[0] != '\0')
    {
        char *src = result->name, *dst = result->name;
        while (*src)
        {
            if (*src == ' ' || *src == '\t')
            {
                if (dst != result->name)
                    *dst++ = ' ';
                while (*src == ' ' || *src == '\t')
                    src++;
            }
            else
                *dst++ = *src++;
        }
        *dst = '\0';
        // Remove trailing space if present
        if (dst != result->name && dst[-1] == ' ')
            dst[-1] = '\0';
    }

    // Replace any newlines with " " in the x86 CPU flags string (needed for
    // when said flags were originally broken onto multiple lines)
    if (result->arch == ARCH_X86)
        for (char *p = result->flags; *p; p++)
            if (*p == '\n')
                *p = ' ';

#ifndef NO_STR_CLEANING
    if (result->arch == ARCH_X86 && result->name)
    {
        // If the model name has GPU name in it, we will extract it and save
        // if for later in case we need it as a fallback when GPU detection
        // fails or produces no results
        for (int i = 0; GPU_FROM_CPU_NEEDLES[i] != NULL; i++)
        {
            char *found = strstr(result->name, GPU_FROM_CPU_NEEDLES[i]);
            if (found)
            {
                // Save it for later
                *gpuFromCPU = malloc(GPU_NAME_LEN);
                if (*gpuFromCPU)
                {
                    const char *gpuVendor = "AMD";
                    const char *gpuStart = found +
                        (strchr(GPU_FROM_CPU_NEEDLES[i], ' ') -
                        GPU_FROM_CPU_NEEDLES[i]) + 1;

                    // In case the name we're about to extract already says
                    // "AMD"
                    if (strncmp(gpuStart, "AMD ", 4) == 0)
                        gpuStart += 4;

                    snprintf(*gpuFromCPU, GPU_NAME_LEN, "%s %s", gpuVendor,
                        gpuStart);

                    // Discard comma and after if present
                    // See: A4-9120e, A9-9410, A10-7890K
                    char *commaNeedle = strchr(*gpuFromCPU, ',');
                    if (commaNeedle)
                        *commaNeedle = '\0';

                    // Remove possible trailing suffixes like "Graphics" if
                    // present
                    for (int i = 0; GPU_FROM_CPU_SUFFIXES[i] != NULL; i++)
                    {
                        int gpuLen = strlen(*gpuFromCPU);
                        int suffixLen = strlen(GPU_FROM_CPU_SUFFIXES[i]);
                        if (gpuLen > suffixLen && 
                            strcmp(*gpuFromCPU + gpuLen - suffixLen,
                                GPU_FROM_CPU_SUFFIXES[i]) == 0)
                        {
                            (*gpuFromCPU)[gpuLen - suffixLen] = '\0';
                            break;
                        }
                    }

                    // Replace "RADEON" -> "Radeon"
                    // See: A4-9120e, A9-9410
                    char *capsRadeonNeedle = strstr(*gpuFromCPU, "RADEON");
                    if (capsRadeonNeedle)
                        memcpy(capsRadeonNeedle, "Radeon", 6);

                    char *tmp = cleanGPUName(gpuVendor, *gpuFromCPU, 1);
                    strncpy(*gpuFromCPU, tmp, GPU_NAME_LEN - 1);
                    (*gpuFromCPU)[GPU_NAME_LEN - 1] = '\0';
                    free(tmp);
                }

                // Remove it from model name
                *found = '\0';

                // Make sure there isn't any trailing nonsense left
                char *end = found - 1;
                while (end > result->name && (*end == ' ' || *end == ',' ||
                    *end == '-'))
                    *end-- = '\0';
            }
        }
    }
#endif

    (void)gpuFromCPU;
    return result;
}

/**
 * Summarises the architecture for the given CPU. The format is different
 * depending on the architecture:
 * ARM: "ARMvX..."
 * POWER: "PowerPC x.x" or "Power ISA x.x"
 * RISC-V: "RVxx..."
 * x86 (32-bit): "ix86+[MMX/SSE[1/2/3/4.[1/2]]/SSSE3]"
 * x86 (64-bit): "amd64vX" or "x86-64-vX"
 * @param data CPUData struct containing target CPU data
 * @param ignoreInterpeted Flags if cpu->intepreted doesn't need to be
 *                         checked
 * @return Heap-allocated string containing the CPU architecture
 */
char *getCPUArch(CPUData *cpu, const int ignoreInterpeted)
{
    if (!cpu)
        return NULL;

    // Some of the following logic relies on changes made in interpretCPU().
    // Normally, interpretCPU() is called before, but if so some reason it
    // wasn't, we should call it now.
    if (!ignoreInterpeted)
    {
        if (!cpu->intepreted)
            free(interpretCPU(cpu, NULL));
        if (!cpu->intepreted)
            return NULL;
    }

    char *result = malloc(CPU_ARCH_LEN);
    if (!result)
        return NULL;
    result[0] = '\0';

    if (cpu->arch == ARCH_X86)
    {
        // "long mode" flag present = 64-bit
        if (hasFlag(cpu, "lm"))
        {
            int level = 1;
            if (hasAllFlags(cpu, X86_64_V2_FLAGS))
            {
                level = 2;
                if (hasAllFlags(cpu, X86_64_V3_FLAGS))
                {
                    level = 3;
                    if (hasAllFlags(cpu, X86_64_V4_FLAGS))
                        level = 4;
                }
            }
            if (CONFIG.useAMD64Nomen)
                snprintf(result, CPU_ARCH_LEN, "amd64v%d", level);
            else
                snprintf(result, CPU_ARCH_LEN, "x86-64-v%d", level);
        }
        else
        {
            if (cpu->family == 3)
                snprintf(result, CPU_ARCH_LEN, "i386");
            else if (cpu->family == 4)
                snprintf(result, CPU_ARCH_LEN, "i486");
            else if (cpu->family == 5 || (cpu->family >= 6 &&
                cpu->flags[0] != '\0' && !hasFlag(cpu, "cmov")))
            {
                snprintf(result, CPU_ARCH_LEN, "i586%s",
                    hasFlag(cpu, "mmx") ? "+MMX" : "");
            }
            else if (cpu->flags[0] == '\0')
                snprintf(result, CPU_ARCH_LEN, "x86");
            else if (cpu->family >= 6)
            {
                // Family 6+ is very broad, so we include possible SSE as a
                // useful differentiator
                const char *sse = "";
                if (hasFlag(cpu, "sse"))
                {
                    sse = "+SSE";
                    if (hasFlag(cpu, "sse2"))
                    {
                        sse = "+SSE2";
                        if (hasFlag(cpu, "pni"))
                        {
                            sse = "+SSE3";
                            if (hasFlag(cpu, "ssse3"))
                            {
                                sse = "+SSSE3";
                                // To be real, most i686s will never get
                                // here, but added just in case a VM is
                                // presenting a 32-bit CPU that still
                                // exposes SSE4.x flags
                                if (hasFlag(cpu, "sse4_1"))
                                {
                                    sse = "+SSE4.1";
                                    if (hasFlag(cpu, "sse4_2"))
                                        sse = "+SSE4.2";
                                }
                            }
                        }
                    }
                }
                snprintf(result, CPU_ARCH_LEN, "i686%s", sse);
            }
            else
                snprintf(result, CPU_ARCH_LEN, "x86-32");
        }
    }
#ifndef X86_ONLY
    else if (cpu->arch == ARCH_ARM)
    {
        if (cpu->uarch && cpu->uarch[0] != '\0')
            snprintf(result, CPU_ARCH_LEN, "%s", cpu->uarch);
        else
            snprintf(result, CPU_ARCH_LEN, "ARM");
    }
    else if (cpu->arch == ARCH_M68K)
        snprintf(result, CPU_ARCH_LEN, "m68k");
    else if (cpu->arch == ARCH_MIPS)
        snprintf(result, CPU_ARCH_LEN, "MIPS");
    else if (cpu->arch == ARCH_POWER)
    {
        int found = 0;
        for (int i = 0; POWER_NAMES_TO_ISAS[i].prefix != NULL; i++)
        {
            if (strncasecmp(cpu->name, POWER_NAMES_TO_ISAS[i].prefix,
                    POWER_NAMES_TO_ISAS[i].len) == 0)
            {
                snprintf(result, CPU_ARCH_LEN, "%s",
                    POWER_NAMES_TO_ISAS[i].isa);
                found = 1;
                break;
            }
        }
        if (!found)
            snprintf(result, CPU_ARCH_LEN, "Power");
    }
    else if (cpu->arch == ARCH_RISCV)
    {
        if (!interpretRVxx(cpu, result))
            snprintf(result, CPU_ARCH_LEN, "RV");
    }
#endif
    else
    {
        free(result);
        return NULL;
    }

    return result;
}

/**
 * Builds a complete CPU string from given CPU data. It also applies various
 * corrections to handle quirks and edgecases, and tries to differentiate
 * processors with similar data.
 * @param cpu A pointer to a CPUData struct containing the data to interpret
 * @param gpuFromCPU A pointer to a string for returning an possible GPU
 *                   name decided by a specific CPUs
 * @return String containing the CPU's name and core/thread specs; empty
 *         string if unknown/error
 */
char *interpretCPU(CPUData *cpu, char **gpuFromCPU)
{
    if (!cpu || cpu->intepreted)
        return NULL;

    const int RESULT_LEN = NAME_LEN * 2;
    char *result = malloc(RESULT_LEN);
    if (!result) return NULL;
    result[0] = '\0';
    result[RESULT_LEN - 1] = '\0';



#ifndef X86_ONLY

    // ARM-specific quirk fixing and customisations
    if (cpu->arch == ARCH_ARM)
    {
        // If we don't have a threads value already, see if can infer from
        // the processor index count
        if (cpu->threads <= 0 && cpu->index > 0)
            cpu->threads = cpu->index;

        // We'll need this
        if (!cpu->name)
        {
            cpu->name = malloc(NAME_LEN);
            cpu->name[0] = '\0';
        }

        // Look up our predefined ARM part number tables if we have a part
        // number
        const IDName *parts = NULL;
        int partFound = 0;
        if (cpu->vendor && cpu->part != 0)
        {
            if (strcmp(cpu->vendor, "Apple") == 0)
                parts = APPLE_M_PARTS;
            else if (strcmp(cpu->vendor, "Arm") == 0)
                parts = ARM_PARTS;
        }

        if (parts)
        {
            for (int i = 0; parts[i].name != NULL; i++)
            {
                if (parts[i].id == cpu->part)
                {
                    snprintf(cpu->name, NAME_LEN, "%s", parts[i].name);
                    partFound = 1;

                    // The "extra" may contain an uarch override to
                    // compensate for 32-bit mode obfuscating the true uarch
                    // to the kernel
                    if (parts[i].extra[0] != '\0')
                    {
                        if (!cpu->uarch)
                            cpu->uarch = malloc(NAME_LEN);
                        if (cpu->uarch)
                            snprintf(cpu->uarch, NAME_LEN, "%s",
                                parts[i].extra);
                    }
                    break;
                }
            }
        }

        // If we didn't find a set part name...
        if (!partFound)
        {
            // If we have an empty or generic "ARMvX" model name (ARMv
            // numbers are optionally added on elsewhere), try using the
            // "Processor" name instead
            if (cpu->name && (cpu->name[0] == '\0' ||
                    strncmp(cpu->name, "ARMv", 4) == 0))
            {
                cpu->name[0] = '\0';
                if (cpu->processor &&
                    strncasecmp(cpu->processor, "ARMv", 4) != 0)
                    snprintf(cpu->name, NAME_LEN, "%s", cpu->processor);

                // If we have nothing else, just make sure this CPU is
                // called "ARM"
                if (cpu->name[0] == '\0')
                    snprintf(cpu->name, NAME_LEN, "ARM");
            }
        }

#ifndef NO_STR_CLEANING
        if (cpu->name[0] != '\0')
        {
            // Remove any existing bracketed content
            char *tmp = removeBrackets(cpu->name, NAME_LEN);
            if (tmp)
            {
                free(cpu->name);
                cpu->name = tmp;
            }
        }
#endif

        // If absent and desired, add the revision number in
        if (CONFIG.showRev && cpu->revisionNo != -1 &&
            (cpu->name[0] == '\0' || !strstr(cpu->name, " rev ")))
        {
            size_t len = strlen(cpu->name);
            snprintf(cpu->name + len, NAME_LEN - len, "%srev %d",
                (len > 0) ? " " : "", cpu->revisionNo);
        }
        // If revision numbers aren't desired, remove any existing one
        else if (!CONFIG.showRev && cpu->name)
        {
            char *needle = strstr(cpu->name, " rev ");
            if (needle)
            {
                char *end = needle + strlen(" rev ");
                while (*end >= '0' && *end <= '9')
                    end++;
                memmove(needle, end, strlen(end) + 1);
            }
        }
    }

    // m68k-specific quirk fixing and customisations
    if (cpu->arch == ARCH_M68K)
    {
        // m68k is guaranteed to be single-core
        cpu->index = cpu->cores = cpu->threads = 1;
    }

    // POWER-specific quirk fixing and customisations
    if (cpu->arch == ARCH_POWER)
    {
#ifndef NO_STR_CLEANING
        if (cpu->name && cpu->name[0] != '\0')
        {
            // Remove any existing bracketed content like "(gs)", "(raw)",
            // "(architected)", etc.
            char *tmp = removeBrackets(cpu->name, NAME_LEN);
            if (tmp)
            {
                free(cpu->name);
                cpu->name = tmp;
            }
        }
#endif

        // IBM pSeries and PowerNV customisations
        if (cpu->platform && (strstr(cpu->platform, "pSeries") ||
            strstr(cpu->platform, "PowerNV")))
        {
            // Set/override the vendor name with the certain,
            // appropriate one
            free(cpu->vendor);
            cpu->vendor = malloc(VENDOR_LEN);
            if (cpu->vendor)
                snprintf(cpu->vendor, VENDOR_LEN, "IBM");
        }
        // Sony-Toshiba-IBM Cell customisations
        else if (cpu->name && strncmp(cpu->name, "Cell", 4) == 0)
        {
            // Set/override the vendor name with the certain,
            // appropriate one
            free(cpu->vendor);
            cpu->vendor = malloc(VENDOR_LEN);
            if (cpu->vendor)
                snprintf(cpu->vendor, VENDOR_LEN, "STI");
            
            // Contract "Broadband Engine" to "/B.E." to save length
            char *tmp = findReplace(cpu->name, NAME_LEN,
                " Broadband Engine", "/B.E.");
            if (tmp)
            {
                free(cpu->name);
                cpu->name = tmp;
                tmp = NULL;
            }

            // See if we can add the a cue to what host this Cell is being
            // used for (e.g., Sony PS3, IBM CHRP)
            tmp = malloc(NAME_LEN);
            if (tmp)
            {
                tmp[0] = '\0';
                if (cpu->platform &&
                    strcmp(cpu->platform, "PS3") == 0)
                    snprintf(tmp, NAME_LEN, "%s (Sony PS3)", cpu->name);
                else if (cpu->machine &&
                    strncmp(cpu->machine, "CHRP IBM", 8) == 0)
                    snprintf(tmp, NAME_LEN, "%s (IBM CHRP)", cpu->name);

                if (tmp[0] != '\0')
                {
                    free(cpu->name);
                    cpu->name = tmp;
                }
                else
                    free(tmp);
            }
        }
        // Motorola customisations
        else if ((cpu->vendor && strstr(cpu->vendor, "Motorola") != 0) ||
            (cpu->name && strcmp(cpu->name, "8xx") == 0))
        {
            if (cpu->vendor && cpu->vendor[0] != '\0')
            {
                // Remove redundant "MCG" from vendor name if it already
                // contains "Motorola"
                char *tmp = findReplace(cpu->vendor, VENDOR_LEN,
                    "Motorola MCG", "Motorola");
                if (tmp)
                {
                    free(cpu->vendor);
                    cpu->vendor = tmp;
                }
            }

            // If the machine name contains an "MCP" model number, we can
            // use it as the canonical model name
            // See: Motorola MCP750
            if (cpu->machine && cpu->name)
            {
                char *open = strchr(cpu->machine, '(');
                char *close = strchr(cpu->machine, ')');
                if (open && close && close > open)
                {
                    int len = close - open - 1;
                    if (len >= NAME_LEN)
                        len = NAME_LEN - 1;

                    char potentialMCP[NAME_LEN];
                    memcpy(potentialMCP, open + 1, len);
                    potentialMCP[len] = '\0';

                    if (len > 3 && potentialMCP[0] == 'M' &&
                        potentialMCP[1] == 'C' && potentialMCP[2] == 'P')
                    {
                        memcpy(cpu->name, potentialMCP, len);
                        cpu->name[len] = '\0';
                    }
                }
            }
            else if (cpu->revisionStr && cpu->revisionStr[0] != '\0')
            {
                // Test for PowerQUICC (MCP8xx) via the PVR value in the
                // revision string
                if (strstr(cpu->revisionStr, "pvr 0050") != 0)
                {
                    char *tmp = malloc(NAME_LEN);
                    if (tmp)
                    {
                        snprintf(tmp, NAME_LEN,
                            "Motorola PowerQUICC (MCP%s)",
                            cpu->name ? cpu->name : "");
                        free(cpu->name);
                        cpu->name = tmp;
                    }
                }
            }
        }
        // PowerPC customisations
        else
        {
            PPC_GEN gen = PPC_GEN_UNKNOWN;

            // Put aside the existing model name, which should have the IBM-
            // nomenclature model number
            const char *ibmModel = cpu->name ? cpu->name : "";
            if (strncmp(ibmModel, "PPC", 3) == 0)
                ibmModel += 3;
            else if (strncmp(ibmModel, "PowerPC", 7) == 0)
                ibmModel += 7;
            while (isspace(*ibmModel))
                ibmModel++;

            // Infer the generation from the PVR value in the revision
            // string
            if (cpu->revisionStr && cpu->revisionStr[0] != '\0')
            {
                if (strstr(cpu->revisionStr, "pvr 0009") != 0)
                    gen = PPC_6XX;
                else if (strstr(cpu->revisionStr, "pvr 0008") != 0 ||
                    strstr(cpu->revisionStr, "pvr 7000") != 0)
                    gen = PPC_7XX;
                else if (strstr(cpu->revisionStr, "pvr 800") != 0 ||
                    strstr(cpu->revisionStr, "pvr 000c") != 0)
                    gen = PPC_74XX;
                else if (strstr(cpu->revisionStr, "pvr 003") != 0 ||
                    strstr(cpu->revisionStr, "pvr 004") != 0)
                    gen = PPC_9XX;
            }

            // If nothing from PVR, we will try to infer by IBM model number
            // instead
            if (gen == PPC_GEN_UNKNOWN)
            {
                if (strncmp(ibmModel, "601", 3) == 0 ||
                    strncmp(ibmModel, "603", 3) == 0 ||
                    strncmp(ibmModel, "604", 3) == 0 ||
                    strncmp(ibmModel, "620", 3) == 0)
                    gen = PPC_6XX;
                else if ((strncmp(ibmModel, "740", 3) == 0 &&
                        !isdigit((unsigned char)ibmModel[3])) ||
                    (strncmp(ibmModel, "745", 3) == 0 &&
                        !isdigit((unsigned char)ibmModel[3])) ||
                    strncmp(ibmModel, "750", 3) == 0 ||
                    strncmp(ibmModel, "755", 3) == 0 ||
                    strncmp(ibmModel, "740/750", 7) == 0 ||
                    strncmp(ibmModel, "745/755", 7) == 0)
                    gen = PPC_7XX;
            }

            // We set the known core/thread counts so that multi-CPU
            // detection later can work. We know only 9xx can be either
            // single or dual-core, whereas everything else is single-core.
            if (gen == PPC_9XX)
            {
                if (!strstr(ibmModel, "970MP"))
                    cpu->cores = cpu->threads = 1;
                else
                    cpu->cores = cpu->threads = 2;
            }
            else if (gen != PPC_GEN_UNKNOWN)
                cpu->cores = cpu->threads = 1;

            // If we're dealing with an IBM CPU that should have "PowerPC"
            // in its name but just contains "IBM" and a model number, we
            // need to shuffle things around
            if (cpu->name && strstr(cpu->name, "IBM 4"))
            {
                // Put the vendor name in the proper field
                free(cpu->vendor);
                cpu->vendor = malloc(VENDOR_LEN);
                if (cpu->vendor)
                    snprintf(cpu->vendor, VENDOR_LEN, "IBM");
                
                char *tmp = findReplace(cpu->name, NAME_LEN, "IBM 4",
                    "PowerPC 4");
                if (tmp)
                {
                    free(cpu->name);
                    cpu->name = tmp;
                }
            }
            // For Apple, if we know the CPU should be G3, G4 or G5, we
            // should construct the model containing Gx and the IBM model
            // number in brackets
            else if (gen >= 3 && ((cpu->platform &&
                    strstr(cpu->platform, "PowerMac") != 0) ||
                (cpu->machine && (strstr(cpu->machine, "Power Mac") != 0 ||
                    strstr(cpu->machine, "PowerMac") != 0 ||
                    strstr(cpu->machine, "PowerBook") != 0 ||
                    strstr(cpu->machine, "iMac") != 0))))
            {
                char *tmp = malloc(NAME_LEN);
                if (tmp)
                {
                    snprintf(tmp, NAME_LEN, "PowerPC G%d (%s)", gen,
                        ibmModel);
                    free(cpu->name);
                    cpu->name = tmp;
                }
            }
            // ...otherwise, just use the IBM model number standalone
            else
            {
                char *tmp = malloc(NAME_LEN);
                if (tmp)
                {
                    snprintf(tmp, NAME_LEN, "PowerPC %s", ibmModel);
                    free(cpu->name);
                    cpu->name = tmp;
                }
            }
        }
    }

#endif

    // x86-specific quirk fixing and customisations
    if (cpu->arch == ARCH_X86)
    {
        if (!cpu->name)
            cpu->name = calloc(1, NAME_LEN);
        if (!cpu->name)
        {
            free(result);
            return NULL;
        }

        // Physical IDs don't always seem to be sequential, so may defer to
        // our count of now many unique IDs were recorded instead of the
        // highest value recorded.
        if(cpu->physIDs.noUniquePhysIDs > 1)
            cpu->physIDs.maxPhysID = cpu->physIDs.noUniquePhysIDs;

        // Set the vendor name to a sane canonical name found in
        // VENDOR_ALIASES
        if (cpu->vendor && cpu->vendor[0] != '\0')
        {
            for (int i = 0; VENDOR_ALIASES[i].canonical != NULL; i++)
            {
                if (strcmp(cpu->vendor, VENDOR_ALIASES[i].alias) == 0)
                {
                    strncpy(cpu->vendor, VENDOR_ALIASES[i].canonical,
                        VENDOR_LEN - 1);
                    cpu->vendor[VENDOR_LEN - 1] = '\0';
                    break;
                }
            }
        }
        else
        {
            char *tmp = malloc(VENDOR_LEN);
            if (tmp)
            {
                snprintf(tmp, VENDOR_LEN, "unknown");
                free(cpu->vendor);
                cpu->vendor = tmp;
            }
        }

        // 486
        if (cpu->family == 4)
        {
            if (cpu->vendor[0] == 'C' && cpu->vendor[1] == 'y')
            {
                // If we have a Cx486Dxxx or Cx486Sxxx with FPU, make sure
                // 387 is included in the model name
                if ((strstr(cpu->name, "Cx486DLC") ||
                    strstr(cpu->name, "Cx486DRx2") ||
                    strstr(cpu->name, "Cx486SLC") ||
                    strstr(cpu->name, "Cx486SRx2")) && hasFlag(cpu, "fpu"))
                        strncat(cpu->name, " + 387",
                            NAME_LEN - strlen(cpu->name) - 1);
                // If we have a Cx486S with FPU, make sure 487 is included
                // in the model name
                else if (strstr(cpu->name, "Cx486S") && hasFlag(cpu, "fpu"))
                    strncat(cpu->name, " + 487",
                        NAME_LEN - strlen(cpu->name) - 1);
            }
            // Most notably 86Box allows pairing a i486SX-S or i486SX2 with
            // a 487SX. In the real world, the 487SX would disable the 486,
            // but 86Box seems to treat it like adding on the x87 extensions
            // to the SX.
            if (cpu->vendor[0] == 'I' && cpu->vendor[1] == 'n' &&
                strstr(cpu->name, "486 SX") && hasFlag(cpu, "fpu"))
                    strncat(cpu->name, " + x87",
                        NAME_LEN - strlen(cpu->name) - 1);
            else
            {
                // If we have a vendorless and revisionless 486, we can at
                // least infer if its purely 486SX, or a 486DX, 487SX (true
                // 486SX + 487SX) or 486SX + 387 (eg, IBM 486BLx/486SLCx +
                // 387), via the presence of an FPU
                if (cpu->model == 0 && (cpu->vendor[0] == '\0' ||
                    cpu->vendor[0] == 'u') && cpu->name[0] != '\0' &&
                    strcmp(cpu->name, "486") == 0)
                {
                    if (hasFlag(cpu, "fpu"))
                        snprintf(cpu->name, NAME_LEN,
                            "486DX/487SX/486SX + 387");
                    else
                        snprintf(cpu->name, NAME_LEN, "486SX");
                }
            }
        }
        // Pentium/P5, K6 and Quark
        else if (cpu->family == 5)
        {
            if (cpu->vendor[0] == 'A')
            {
                // If we have a K6, we will try to distinguish if it's a
                // Model 6 or Model 7
                if (cpu->model == 6)
                    snprintf(cpu->name, NAME_LEN, "AMD K6 (Model 6)");
                else if (cpu->model == 7)
                    snprintf(cpu->name, NAME_LEN, "AMD K6 (Model 7)");
                // If we have a Geode LX, we replace its long but unspecific
                // name with the correct model based on frequency
                else if (cpu->model == 10 && cpu->name[0] == 'G')
                {
                    // LX 600 (366MHz)
                    if (cpu->freq >= 350 && cpu->freq <= 380)
                        snprintf(cpu->name, NAME_LEN, "AMD Geode LX 600");
                    // LX 700 (433MHz)
                    else if (cpu->freq >= 420 && cpu->freq <= 450)
                        snprintf(cpu->name, NAME_LEN, "AMD Geode LX 700");
                    // LX 800 (500MHz)
                    else if (cpu->freq >= 480 && cpu->freq <= 535)
                        snprintf(cpu->name, NAME_LEN, "AMD Geode LX 800");
                    // LX 900 (600MHz)
                    else if (cpu->freq >= 580 && cpu->freq <= 620)
                        snprintf(cpu->name, NAME_LEN, "AMD Geode LX 900");
                    // Generic fallback
                    else
                        snprintf(cpu->name, NAME_LEN, "AMD Geode LX");
                }
                // If we have a supposed K6-III, it may actually be a K6-2+
                // or K6-III+, and we may be able to tell from the stepping
                else if (cpu->model == 13)
                {
                    if (cpu->stepping == 0)
                        snprintf(cpu->name, NAME_LEN, "AMD K6-III+");
                    else if (cpu->stepping == 4)
                        snprintf(cpu->name, NAME_LEN, "AMD K6-2+");
                }
            }
            else if (cpu->vendor[0] == 'I' && cpu->vendor[1] == 'n')
            {
                // Pentium OverDrives for Sockets 4 and 5 do not distinguish
                // themselves by name from their base P5 or P54C Pentiums,
                // but we can use OverDrive's 100+MHz clockspeeds to tell
                // them apart
                if (cpu->model == 1 && cpu->freq >= 100)
                    snprintf(cpu->name, NAME_LEN,
                        "Intel Pentium OverDrive (P5)");
                else if (cpu->model == 2 && cpu->freq >= 100)
                    snprintf(cpu->name, NAME_LEN,
                        "Intel Pentium OverDrive (P54C)");
                // The Pentium OverDrive for Socket 3 is guaranteed to be
                // P54C, so let's report that to distinguish it from P5
                // OverDrives for Socket 4
                else if (cpu->model == 3 && cpu->freq < 84)
                    snprintf(cpu->name, NAME_LEN,
                        "Intel Pentium OverDrive (P54C)");
                // Model 9 @ ~400MHz with no meaningful name is most likely
                // an Intel Quark X10xx series, so we override it.
                // See: Intel Quark X1000
                else if (cpu->model == 9 && cpu->freq >= 380 &&
                    cpu->freq <= 420 && strstr(cpu->name, "05/09"))
                    snprintf(cpu->name, NAME_LEN, "Intel Quark X10xx");
            }
            else if (cpu->vendor[0] == 'C' && cpu->vendor[1] == 'e')
            {
                // WinChip C6 probably has a meaningless model name, thus
                // override it.
                if (cpu->model == 4 && strstr(cpu->name, "05/04"))
                    snprintf(cpu->name, NAME_LEN, "IDT WinChip C6");
                // WinChip 2 and 2A may be identified as a "2-3D", thus we
                // override it based on stepping.
                else if (cpu->model == 8)
                {
                    if (cpu->stepping == 0 || cpu->stepping == 5)
                        snprintf(cpu->name, NAME_LEN, "IDT WinChip 2");
                    else if (cpu->stepping == 7)
                        snprintf(cpu->name, NAME_LEN, "IDT WinChip 2A");
                }
            }
        }
        // Pentium/P6 & K7
        else if (cpu->family == 6)
        {
            if (cpu->vendor[0] == 'A')
            {
                // AMD Mobile Athlon and Duron have the "mobile" part of their
                // name before "AMD" *and* is not capitalised
                if (strstr(cpu->name, "mobile AMD"))
                {
                    char *tmp = findReplace(cpu->name, NAME_LEN, "mobile AMD", "AMD Mobile");
                    if (tmp)
                    {
                        free(cpu->name);
                        cpu->name = tmp;
                    }
                }

                if (cpu->model == 3)
                {
                    // Some Spitfire Durons were either incorrectly programmed
                    // as "Athlon" or the Linux kernel once determined and
                    // assembled their name incorrectly
                    if (strstr(cpu->name, "Athlon"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN, "Athlon", "Duron");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }

                if (cpu->model == 6 || cpu->model == 8 || cpu->model == 10)
                {
                    // Athlon XP/MP (models 6, 8 and 10) sometimes just call
                    // themselves "Athlon", and given XP and MP are basically
                    // the same, it is hard to distinguish them. We can try
                    // looking for the obvious signs (multi-CPU configuration)
                    // or if the "mp" (Linux's multi-processor) flag is
                    // present.
                    if (strstr(cpu->name, "Athlon") && !strstr(cpu->name, " MP ") && !strstr(cpu->name, " XP "))
                    {
                        int hasMPFlag = hasFlag(cpu, "mp");
                        char *tmp = NULL;

                        // Literally checking for multiple CPUs counted is the
                        // only sure way to figure this out for all possible
                        // models
                        if (cpu->index > 1)
                            tmp = findReplace(cpu->name, NAME_LEN, "Athlon", "Athlon MP");
                        // Palomino XP and MP always receive the "mp" flag, so
                        // sans multiple CPUs counted, there is no reliable way
                        // to tell XP and MP apart
                        else if (cpu->model == 6)
                            tmp = findReplace(cpu->name, NAME_LEN, "Athlon", "Athlon XP/MP");
                        // Thoroughbred and Barton will be given the "mp" flag
                        // appropriately, so we can use that!
                        else if (cpu->model == 8 || cpu->model == 10)
                        {
                            if (hasMPFlag)
                                tmp = findReplace(cpu->name, NAME_LEN, "Athlon", "Athlon MP");
                            else
                                tmp = findReplace(cpu->name, NAME_LEN, "Athlon", "Athlon XP");
                        }

                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }

                    // All Athlon MPs were single core, so if the processor
                    // index is higher than 1, we are definitely dealing with a
                    // multi-CPU config and should set the core/thread count to
                    // 1 to correctly flag this instead of 'having' two cores
                    // for later
                    if (cpu->index > 1 && cpu->cores == -1 && cpu->threads == -1)
                        cpu->cores = cpu->threads = 1;
                }

                // There are multiple generations of K7-era Athlon and Duron
                // that can reuse model numbers or lack them completely, so we
                // should always append the core names to them
                // See: Athlon K7750MTR52B A (6-2-2), Athlon K7850MPR52B A
                //      (6-2-1), Athlon K7100MNR53B A (6-2-2)
                // Argon: Athlon "Classic"
                if (cpu->model == 1)
                    strncat(cpu->name, " (Argon)", NAME_LEN - strlen(cpu->name) - 1);
                // Pluto/Orion: Athlon "Classic"
                else if (cpu->model == 2)
                {
                    // Pluto and Orion are both model 2 and could have stepping
                    // 1 or 2, but we at least know Orion is 900MHz and
                    // higher...
                    if (cpu->freq > 0 && cpu->freq < 855)
                        strncat(cpu->name, " (Pluto)", NAME_LEN - strlen(cpu->name) - 1);
                    else if (cpu->freq > 895)
                        strncat(cpu->name, " (Orion)", NAME_LEN - strlen(cpu->name) - 1);
                    else
                        strncat(cpu->name, " (Pluto/Orion)", NAME_LEN - strlen(cpu->name) - 1);
                }
                // Spitfire: Duron
                else if (cpu->model == 3)
                    strncat(cpu->name, " (Spitfire)", NAME_LEN - strlen(cpu->name) - 1);
                // Thunderbird: Athlon "Classic"
                else if (cpu->model == 4)
                    strncat(cpu->name, " (Thunderbird)", NAME_LEN - strlen(cpu->name) - 1);
                // Palomino: Athlon XP/MP
                else if (cpu->model == 6)
                    strncat(cpu->name, " (Palomino)", NAME_LEN - strlen(cpu->name) - 1);
                // Morgan: Duron
                else if (cpu->model == 7)
                    strncat(cpu->name, " (Morgan)", NAME_LEN - strlen(cpu->name) - 1);
                // Thoroughbred: Athlon XP/MP
                else if (cpu->model == 8)
                    strncat(cpu->name, " (Thoroughbred)", NAME_LEN - strlen(cpu->name) - 1);
                // Barton: Athlon XP/MP
                else if (cpu->model == 10)
                    strncat(cpu->name, " (Barton)", NAME_LEN - strlen(cpu->name) - 1);
            }
            else if (cpu->vendor[0] == 'I' && cpu->vendor[1] == 'n')
            {
                // If missing, we set the core/thread count to 1 for Dothan
                // or older to ensure multi-CPU detection works
                if (cpu->model <= 13 && cpu->cores == -1 &&
                    cpu->threads == -1)
                    cpu->cores = cpu->threads = 1;

                // Klamath and Deschutes (OverDrive)
                if (cpu->model == 3)
                {
                    // Pentium II OverDrive is actually a Deschutes core
                    // despite reporting the same model as Klamath
                    if (cpu->stepping == 2)
                        snprintf(cpu->name, NAME_LEN,
                            "Intel Pentium II OverDrive (Deschutes)");
                }
                // Deschutes (non-OverDrive) & Covington
                else if (cpu->model == 5)
                {
                    // Pentium II (Deschutes) and the Deschutes-based
                    // Pentium II Xeon and Celeron (Covington) have
                    // basically the same CPU ID, but we can tell *some*
                    // apart from the cache size. For sure: 32KB = Celeron;
                    // 512KB = Pentium II; 1024/2048KB = Pentium II Xeon.
                    // The 512KB Xeon cannot presently be distinguished,
                    // though...
                    if (cpu->cacheSize == 32)
                        snprintf(cpu->name, NAME_LEN,
                            "Intel Celeron (Covington)");
                    else if (cpu->cacheSize == 512)
                    {
                        // Don't need to do anything, yet... At some point,
                        // we will try to distinguish standard II and II
                        // Xeon at this cache amount
                    }
                    else if (cpu->cacheSize >= 1024)
                        snprintf(cpu->name, NAME_LEN,
                            "Intel Pentium II Xeon");
                }
                // Banias
                else if (cpu->model == 9)
                {
                    // Both generations of Pentium M and related Celeron M
                    // do not distinguish themselves in their model names
                    // nor model numbers, so we add "(Banias)" to the first
                    // gen's name to distinguish it from second-gen Dothan
                    if (strstr(cpu->name, "(R) M p"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN,
                            "M processor", "M (Banias)");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Tualatin
                else if (cpu->model == 11)
                {
                    // Make sure "Tualatin" is in the model name to
                    // differentiate it from other IIIs
                    if (!strstr(cpu->name, "Tualatin"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN, "III",
                            "III (Tualatin)");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }

                    // If the cache size is 512KB, this is actually a
                    // Pentium III-S and should be differentiated
                    if (cpu->cacheSize == 512 &&
                        !strstr(cpu->name, "III-S"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN, "III",
                            "III-S");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Dothan
                else if (cpu->model == 13)
                {
                    // Both generations of Pentium M and related Celeron M
                    // do not distinguish themselves in their model names
                    // nor model numbers, so we add "(Dothan)" to the second
                    // gen's name to distinguish it from first-gen Banias
                    if (strstr(cpu->name, "(R) M p"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN,
                            "M processor", "M (Dothan)");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Yonah
                else if (cpu->model == 14)
                {
                    // Core (Yonah) may not have "Core" in their name, so we
                    // will try to add it and a "Solo" or "Duo" suffix
                    // depending on the core count
                    // See: Core Solo T1300, Core Duo T2300
                    if (cpu->stepping == 8 &&
                        strstr(cpu->name, "Intel(R) CPU"))
                    {
                        char *tmp = NULL;
                        if (cpu->cores == 1 || cpu->index == 1)
                            tmp = findReplace(cpu->name, NAME_LEN,
                                "CPU ", "Core Solo ");
                        else if (cpu->cores == 2 || cpu->index == 2)
                            tmp = findReplace(cpu->name, NAME_LEN,
                            "CPU ", "Core Duo ");

                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                    // Some Yonah-based Celeron Ms only report as simply
                    // "Celeron", so we will add the "M" in if so
                    // See: Celeron M 215
                    else if (cpu->stepping == 8 &&
                        strstr(cpu->name, "Celeron(R) CPU"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN,
                            "Celeron(R) CPU", "Celeron M");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Merom and Allendale
                else if (cpu->model == 15)
                {
                    // Core 2 Duo
                    if (cpu->cores == 2 || cpu->index == 2)
                    {
                        // Some Merom-based Pentium Dual-Cores have a rogue
                        // "Dual" in their name
                        // See: Pentium T3200
                        if (strstr(cpu->name, "Dual CPU"))
                        {
                            char *tmp = findReplace(cpu->name, NAME_LEN,
                                " Dual CPU", "");
                            if (tmp)
                            {
                                free(cpu->name);
                                cpu->name = tmp;
                            }
                        }
                        // Mobile Core 2 Duo (Merom) may not have "Duo" in
                        // their name, so we will try to add it in
                        // See: Core 2 Duo T7400
                        else if (strstr(cpu->name, "2 CPU"))
                        {
                            char *tmp = findReplace(cpu->name, NAME_LEN,
                                "CPU ", "Duo ");
                            if (tmp)
                            {
                                free(cpu->name);
                                cpu->name = tmp;
                            }
                        }

                        // Allendale-based Core 2 Duo E4xxx and E6xxx may
                        // lack the "E" in their name
                        // See: Core 2 Duo E4400, Core 2 Duo E6300
                        if (cpu->stepping == 2)
                        {
                            if (strstr(cpu->name, "Duo 4") ||
                                strstr(cpu->name, "Duo 6"))
                            {
                                char *tmp = findReplace(cpu->name, NAME_LEN,
                                    "Duo ", "Duo E");
                                if (tmp)
                                {
                                    free(cpu->name);
                                    cpu->name = tmp;
                                }
                            }
                        }
                    }
                }
                // Penryn
                else if (cpu->model == 23)
                {
                    if (cpu->stepping == 6 || cpu->stepping == 10)
                    {
                        // ULV Pentium Dual-Core Mobile lacks both the
                        // "Pentium" branding and the "S" in their model
                        // number
                        // See: Pentium SU2700, Pentium SU4100
                        if (strstr(cpu->name, "Intel(R) CPU U"))
                        {
                            char *tmp = findReplace(cpu->name, NAME_LEN,
                                "(R) CPU ", " Pentium S");
                            if (tmp)
                            {
                                free(cpu->name);
                                cpu->name = tmp;
                            }
                        }
                        // LV and ULV Core 2 Duo lacks the "S" in their
                        // model number
                        // See: Core 2 Duo SL9600, Core 2 Duo SU9300
                        else if (strstr(cpu->name, "Duo CPU L") ||
                            strstr(cpu->name, "Duo CPU U"))
                        {
                            char *tmp = findReplace(cpu->name, NAME_LEN,
                                "CPU ", "S");
                            if (tmp)
                            {
                                free(cpu->name);
                                cpu->name = tmp;
                            }
                        }
                    }
                }
                // Nehalem (Bloomfield (26), Clarksfield/Lynnfield (30))
                // and Westmere (Arrandale/Clarkdale (37), Gulftown (44))
                else if (cpu->model == 26 || cpu->model == 30 ||
                    cpu->model == 37 || cpu->model == 44)
                {
                    // Bloomfield Core i7 Extremes do not call themselves
                    // "Extreme"
                    // See: Core i7-965 Extreme, Core i7-975 Extreme
                    if (cpu->model == 26 && (strstr(cpu->name, "965") ||
                        strstr(cpu->name, "975")))
                    {
                        char *needle = strrchr(cpu->name, '@');
                        if (needle)
                        {
                            char *p = needle - 1;
                            while (p > cpu->name && *p == ' ')
                                p--;
                            strcpy(p + 1, " Extreme");
                        }
                    }
                    // If present at all, Nehalem/Westmere has what should
                    // be the suffix as the prefix *and* Clarksfield
                    // specifically lacks the "M" to denote those are mobile
                    // chips
                    // See: Core i3-380UM, Core i5-540M, Core i5-750,
                    //      Core i7-640LM, Core i7-740QM, Core i7-860S,
                    //      Core i7-920XM, Core i7-980, Core i7-990X
                    else if ((cpu->stepping == 2 || cpu->stepping == 5) &&
                        strstr(cpu->name, "Core"))
                    {
                        const char *suffix = NULL;
                        if (strstr(cpu->name, " M"))
                            suffix = "M";
                        else if (strstr(cpu->name, " Q"))
                            suffix = "QM";
                        else if (strstr(cpu->name, " X"))
                            suffix = (cpu->model == 30) ? "XM" :
                                (cpu->model == 44) ? "X" : suffix;
                        else if (strstr(cpu->name, " S"))
                            suffix = "S";
                        else if (strstr(cpu->name, " K"))
                            suffix = "K";
                        else if (strstr(cpu->name, " L"))
                            suffix = "LM";
                        else if (strstr(cpu->name, " U"))
                            suffix = "UM";

                        if (suffix)
                        {
                            // Remove the incorrect prefix
                            char search[32];
                            snprintf(search, 32, " CPU %c ",
                                suffix[0]);
                            char *tmp = findReplace(cpu->name, NAME_LEN,
                                search, "-");
                            if (tmp)
                            {
                                free(cpu->name);
                                cpu->name = tmp;
                            }

                            // Add the correct suffix and discard the clock
                            // speed whilst we're at it
                            char *needle = strchr(cpu->name, '@');
                            if (needle)
                            {
                                char *p = needle - 1;
                                while (p > cpu->name && *p == ' ')
                                    p--;
                                strcpy(p + 1, suffix);
                            }
                        }
                    }

                    // Close the gap between "iX" and the model number
                    if (strstr(cpu->name, ") i") &&
                        strstr(cpu->name, " CPU "))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN,
                            " CPU ", "-");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Sandy Bridge
                else if (cpu->model == 42)
                {
                    if (cpu->stepping == 7)
                    {
                        // Sandy Bridge-based Xeon E3s may lack a "-"
                        // separating the "E3" prefix and the rest of the
                        // model number
                        // See: Xeon E3-1230, Xeon E3-1275
                        if (strstr(cpu->name, "E31"))
                        {
                            char *tmp = findReplace(cpu->name, NAME_LEN,
                                "E31", "E3-1");
                            if (tmp)
                            {
                                free(cpu->name);
                                cpu->name = tmp;
                            }
                        }
                    }
                }
                // Sandy Bridge-EP
                else if (cpu->model == 45)
                {
                    // Some Xeon E5 names may have a rough "0" just after
                    // the model number
                    // See: Xeon E5-2690 (original/v1)
                    if (strstr(cpu->name, " 0 @"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN,
                            " 0 ", " ");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Westmere EX
                else if (cpu->model == 47)
                {
                    // Some Xeon E7 model names have a rogue space between
                    // the "E7-" prefix and the following four numbers
                    // See: Xeon E7-4820 (original/v1)
                    if (strstr(cpu->name, "- "))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN, "- ",
                            "-");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Ivy Bridge
                else if (cpu->model == 58)
                {
                    // Some Xeon refreshes may have a capital "V" in their
                    // version discriminator when the marketing names
                    // standardise a lowercase "v"
                    // See: Xeon E3-1230 v2
                    char *vNeedle = strstr(cpu->name, "V");
                    if (vNeedle) *vNeedle = 'v';
                }
                // Silvermont (Merriefield)
                else if (cpu->model == 74)
                {
                    // The 500MHz Intel Atom variant for the Intel Edison
                    // has a non-descriptive name like "Intel 4000", thus we
                    // discard it and create a new model name
                    if (cpu->stepping == 8 && cpu->freq == 500)
                        snprintf(cpu->name, NAME_LEN,
                            "Intel Atom Z34xx (Edison)");
                }

                // There are some examples of Intel Core processors with
                // generic names (likely from hosting/virtualisation
                // platforms) that we want to tidy up a bit. This can happen
                // to several micro-architectures...
                if (strstr(cpu->name, "Core Processor ("))
                {
                    char *uarch = NULL;
                    // Broadwell
                    if (cpu->model == 61)
                        uarch = "Broadwell";
                    // Skylake
                    else if (cpu->model == 94)
                        uarch = "Skylake";

                    if (uarch)
                    {
                        char *needle = strstr(cpu->name, " Processor");
                        if (needle)
                            snprintf(needle,
                                NAME_LEN - (needle - cpu->name), " (%s)",
                                uarch);
                    }
                }
            }
        }
        // Larrabee
        else if (cpu->family == 11)
        {
            // Xeon Phis may have 'nonsense' in the model name like simply
            // "0b/01" for 7110P, so we may discard it and create a new
            // model name with the microarchitecture revision included
            // instead
            if (!strstr(cpu->name, "Xeon"))
            {
                // Knights Ferry
                if (cpu->model == 0)
                    snprintf(cpu->name, NAME_LEN,
                        "Intel Xeon Phi (Knights Ferry)");
                // Knights Corner
                // See: Xeon Phi 7110P
                else if (cpu->model == 1)
                    snprintf(cpu->name, NAME_LEN,
                        "Intel Xeon Phi (Knights Corner)");
                // Fallback
                else
                    snprintf(cpu->name, NAME_LEN, "Intel Xeon Phi");
            }
        }
        // NetBurst & K8
        else if (cpu->family == 15)
        {
            if (cpu->vendor[0] == 'A')
            {
                // SledgeHammer (5), Athens/Troy (37), San Diego (39)
                if (cpu->model == 5 || cpu->model == 37 || cpu->model == 39)
                {
                    // Some entire models of K8-based Opterons were always
                    // single core, so if the processor index is higher than
                    // 1, we are definitely dealing with a multi-CPU config
                    // and should set the core/thread count to 1 to
                    // correctly flag this instead of 'having' two cores for
                    // later
                    // See: Opteron 148 (E4), Opteron 246 (CG),
                    //      Opteron 246 (E4), Opteron 848 (E4)
                    if (cpu->index > 1 && cpu->cores == -1 &&
                        cpu->threads == -1)
                        cpu->cores = cpu->threads = 1;
                }
                // Brisbane
                else if (cpu->model == 107)
                {
                    // Some Athlon 64 X2s do not report "X2" in their model
                    // name
                    // See: Athlon 64 X2 5000+
                    if (strstr(cpu->name, "64 Dual Core"))
                    {
                        char *tmp = findReplace(cpu->name, NAME_LEN,
                            "64 Dual Core", "64 X2");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }

                // Early AMD Mobile Semprons may have the "Mobile" part
                // before "AMD"
                if (strstr(cpu->name, "Mobile AMD Sempron"))
                {
                    char *tmp = findReplace(cpu->name, NAME_LEN,
                        "Mobile AMD Sempron", "AMD Mobile Sempron");
                    if (tmp)
                    {
                        free(cpu->name);
                        cpu->name = tmp;
                    }
                }
            }
            else if (cpu->vendor[0] == 'I' && cpu->vendor[1] == 'n')
            {
                // Early Pentium 4s generally don't have a model number, and
                // the later ones that do *don't* report it, so we will
                // distinguish them via their core name
                if (strstr(cpu->name, "Pentium(R) 4") ||
                    strstr(cpu->name, "Celeron"))
                {
                    char *tmp = NULL;
                    // Willamette
                    if (cpu->model == 0 || cpu->model == 1)
                        tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                            "(Willamette)");
                    // Northwood
                    else if (cpu->model == 2)
                        tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                            "(Northwood)");
                    // Prescott
                    // See: B80546PE0561M, RK80546PG0881M, RK80546PG0961M
                    else if (cpu->model == 3 || cpu->model == 4)
                        tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                            "(Prescott)");
                    // Cedar Mill
                    // See: Pentium 4 631 (5), Pentium 4 641 (2),
                    //      Pentium 4 651 (4)
                    else if (cpu->model == 6)
                        tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                            "(Cedar Mill)");

                    if (tmp)
                    {
                        free(cpu->name);
                        cpu->name = tmp;
                    }
                }
                // Ditto for Pentium D
                else if (!strstr(cpu->name, ") X") && cpu->cores == 2 &&
                    cpu->stepping != 8)
                {
                    // Non-Extreme (no Hyper-Threading)
                    if (cpu->cores == cpu->threads)
                    {
                        char *tmp = NULL;
                        // Smithfield
                        // See: Pentium D 805 (7), Pentium D 830 (4)
                        if (cpu->model == 4)
                            tmp = findReplace(cpu->name, NAME_LEN, "D CPU",
                                "D (Smithfield)");
                        // Presler
                        // See: Pentium D 920 (2), Pentium D 945 (5),
                        //      Pentium D 960 (4)
                        else if (cpu->model == 6)
                            tmp = findReplace(cpu->name, NAME_LEN, "D CPU",
                                "D (Presler)");

                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                    // There are so few 2C/4T Pentium Extreme Editions
                    // (really Pentium D with Hyper-Threading) and all with
                    // unique clock speeds that we might as well just fully
                    // identify them instead of just adding the core name
                    // See: Pentium Extreme 840, Pentium Extreme 955,
                    //      Pentium Extreme 965
                    else if (cpu->cores == 2 && cpu->threads == 4)
                    {
                        char *tmp = NULL;
                        if (cpu->model == 4 &&
                            strstr(cpu->name, "3.2"))
                            tmp = findReplace(cpu->name, NAME_LEN, "D CPU",
                                "Extreme 840");
                        else if (cpu->model == 6 &&
                            strstr(cpu->name, "3.4"))
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "Pentium Extreme 955");
                        else if (cpu->model == 6 &&
                            strstr(cpu->name, "3.7"))
                            tmp = findReplace(cpu->name, NAME_LEN, "D CPU",
                                "Extreme 965");

                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                    }
                }
                // Ditto for Xeon
                else
                {
                    char *tmp = NULL;

                    // For Xeons that don't call themselves Xeon...
                    if (strstr(cpu->name, "Intel(R) CPU"))
                    {
                        tmp = findReplace(cpu->name, NAME_LEN,
                            "Intel(R) CPU", "Intel Xeon CPU");
                        if (tmp)
                        {
                            free(cpu->name);
                            cpu->name = tmp;
                        }
                        tmp = NULL;
                    }

                    // For Xeons that call themselves "XEON"...
                    char *xeonPos = strstr(cpu->name, "XEON");
                    if (xeonPos)
                    {
                        xeonPos[1] = 'e';
                        xeonPos[2] = 'o';
                        xeonPos[3] = 'n';
                    }

                    // Foster
                    if (cpu->model == 0)
                    {
                        // If for some reason we don't have core/thread
                        // info, we know for sure that Foster is always
                        // 1C/1T despite exposing the "ht" flag
                        if (cpu->cores == -1 || cpu->threads == -1)
                            cpu->cores = cpu->threads = 1;

                        tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                            "(Foster)");
                    }
                    // Foster & Foster MP
                    else if (cpu->model == 1)
                    {
                        // We at least know either only has 1 core
                        if (cpu->cores == -1)
                            cpu->cores = 1;

                        // Foster MP can support HT and up to octo-CPU
                        // config, whereas Foster DP always lacks HT despite
                        // having the "ht" flag and can only support up to
                        // dual-CPU config
                        if (cpu->threads == 2 || cpu->index > 2 ||
                            cpu->physIDs.maxPhysID > 2)
                        {
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Foster MP)");
                            // If the processor index count is higher than
                            // 8, we must have HT enabled, so we can set a
                            // sure thread value if needed
                            if (cpu->index > 8 && cpu->threads == -1)
                                cpu->threads = 2;
                        }
                        // Foster MP only went up to 1.6GHz, so if the
                        // reported frequency is more than that, we must be
                        // dealing with a Foster DP
                        else if (cpu->freq > 1650)
                        {
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Foster)");
                            // If for some reason we don't have core/thread
                            // info, we know for sure that Foster is always
                            // 1C/1T despite exposing the "ht" flag
                            if (cpu->cores == -1 || cpu->threads == -1)
                                cpu->cores = cpu->threads = 1;
                        }

                        // Generic fallback
                        if (!tmp)
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Foster)");
                    }
                    // Prestonia, Gallatin or Gallatin MP
                    else if (cpu->model == 2)
                    {
                        // We at least know all three only have 1 core
                        if (cpu->cores == -1)
                            cpu->cores = 1;

                        // Gallatin MP support up to octo-CPU config, so we
                        // can filter the other two out if we have processor
                        // index or physical ID count more than 4 and 2
                        // respectively
                        if (cpu->index > 4 || cpu->physIDs.maxPhysID > 2)
                        {
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Gallatin MP)");
                            // If the processor index count is higher than
                            // 8, we must have HT enabled, so we can set a
                            // sure thread value if needed
                            if (cpu->index > 8 && cpu->threads == -1)
                                cpu->threads = 2;
                        }

                        // Generic fallback
                        if (!tmp)
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Prestonia/Gallatin)");
                    }
                    // Nocona
                    else if (cpu->model == 3)
                        tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                            "(Nocona)");
                    // Cranford, Irwindale, Paxville DP or Paxville
                    else if (cpu->model == 4)
                    {
                        // Cranford and others
                        if (cpu->stepping == 1)
                        {
                            // For 15-4-1, Cranford is uniquely 3.16GHz or
                            // 3.66GHz
                            if (strstr(cpu->name, "3.16GHz") ||
                                strstr(cpu->name, "3.66GHz"))
                                tmp = findReplace(cpu->name, NAME_LEN,
                                    "CPU", "(Cranford)");
                        }
                        // Paxville DP or Paxville
                        else if (cpu->stepping == 8)
                        {
                            // Paxville DP only came as 2.8GHz and no MP has
                            // the same speed
                            if (strstr(cpu->name, "2.80GHz"))
                                tmp = findReplace(cpu->name, NAME_LEN,
                                    "CPU", "(Paxville DP)");
                            else
                                tmp = findReplace(cpu->name, NAME_LEN,
                                    "CPU", "(Paxville)");
                        }

                        // Generic fallback
                        if (!tmp)
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Cranford/Irwindale/Paxville)");
                    }
                    // Dempsey or Tulsa
                    else if (cpu->model == 6)
                    {
                        // If there is more than 2048KB cache, this must be
                        // a Tusla
                        if (cpu->cacheSize > 2048)
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Tulsa)");
                        // Generic fallback
                        else
                            tmp = findReplace(cpu->name, NAME_LEN, "CPU",
                                "(Dempsey/Tulsa)");
                    }

                    if (tmp)
                    {
                        free(cpu->name);
                        cpu->name = tmp;
                    }
                }
            }
        }
        // Bulldozer
        else if (cpu->family == 21)
        {
            if (cpu->vendor[0] == 'A')
            {
                // Bulldozer CPUs are made up of modules containing two
                // integer units but one floating-point unit and shared
                // front-end and L2 cache. Linux reports this as difference
                // between cores and threads as if this is SMT, but it isn't
                // really. Thus, we offer the option to replace C/T with F/I
                // to be more precise. In case of virtualisation mudding
                // this, we only do this when we see thread count is double
                // core count or have the expected thread count for a given
                // model name.
                if (CONFIG.showABD)
                {
                    if ((cpu->threads / 2) == cpu->cores)
                    {
                        cpu->fUnits = cpu->cores;
                        cpu->iUnits = cpu->threads;
                    }
                    else if (strstr(cpu->name, "FX(tm)-4") &&
                        cpu->threads == 4)
                    {
                        cpu->fUnits = 2;
                        cpu->iUnits = 4;
                    }
                    else if (strstr(cpu->name, "FX(tm)-6") &&
                        cpu->threads == 6)
                    {
                        cpu->fUnits = 3;
                        cpu->iUnits = 6;
                    }
                    else if ((strstr(cpu->name, "FX(tm)-8") ||
                            strstr(cpu->name, "FX(tm)-9")) &&
                        cpu->threads == 8)
                    {
                        cpu->fUnits = 4;
                        cpu->iUnits = 8;
                    }
                }

                // Zambezi (1), Trinity (16), Godavari (56), Toronto/Carrizo
                // (96)
                if (cpu->model == 1 || cpu->model == 16 ||
                    cpu->model == 56 || cpu->model == 96)
                {
                    // Some AMD APUs and FXs are reported with a physical ID
                    // count that starts at 1 instead of 0, potentially
                    // flagging it as  a multi-CPU config when it isn't...
                    // We can ensure that we aren't in such a config if the
                    // no. of unique physical IDs recorded is just 1.
                    // See: A10-5800K, A10-7890K, Athlon X4 845, FX-8150
                    if (cpu->physIDs.noUniquePhysIDs == 1 &&
                        cpu->physIDs.maxPhysID > 1)
                        cpu->physIDs.maxPhysID = 1;

                    // Excavator-based Opterons are APUs, but they don't
                    // report "Radeon" in their CPU model name like other
                    // AMD APUs. If not already used, we use gpuFromCPU to
                    // report this in case it's needed later.
                    // See: Opteron X3418
                    if (cpu->model == 96 && gpuFromCPU && !*gpuFromCPU &&
                        strstr(cpu->name, "Opteron") &&
                        strstr(cpu->name, "APU"))
                        *gpuFromCPU = strdup("AMD Radeon");
                }
            }
        }
    }



    // Use the CPU name as the core of the result string
    if (cpu->name)
        strncpy(result, cpu->name, RESULT_LEN - 1);

    // If we have a vendor name, add it to the start
    if (cpu->vendor && cpu->vendor[0] != '\0' && cpu->vendor[0] != 'u' &&
        !strstr(result, cpu->vendor))
    {
        int proceed = 1;
        // If the current result already contains an alias to a known
        // vendor, we don't need to proceed with adding another such name
        for (int i = 0; VENDOR_ALIASES[i].canonical != NULL; i++)
        {
            if (strstr(result, VENDOR_ALIASES[i].alias) ||
                strstr(result, VENDOR_ALIASES[i].canonical))
            {
                proceed = 0;
                break;
            }
        }

#ifndef X86_ONLY
        // For ARM with "Arm" implementer ID and a generic "ARM" name,
        // don't bother adding the vendor name
        if (cpu->arch == ARCH_ARM && cpu->name &&
            strcmp(cpu->vendor, "Arm") == 0 &&
            (strcmp(cpu->name, "ARM") == 0 ||
                strncmp(cpu->name, "ARM rev ", 8) == 0))
            proceed = 0;
#endif

        if (proceed)
        {
            char tmp[RESULT_LEN];
            if (result[0] == '\0')
                snprintf(tmp, RESULT_LEN, "%s", cpu->vendor);
            else
                snprintf(tmp, RESULT_LEN, "%s %s", cpu->vendor, result);
            snprintf(result, RESULT_LEN, "%s", tmp);
        }
    }



    // Clean up the result string
    char *cleanedResult = cleanCPUName(cpu->arch, result, RESULT_LEN);
    strncpy(result, cleanedResult, RESULT_LEN-1);
    free(cleanedResult);



    // CPU arch + cores/threads substring
    if (!COMPACT)
    {
        // Compile the cores/threads sub-substring
        char coresAndThreads[56] = "";

        // Simple core/thread safety net
        if (cpu->threads > 0 && cpu->cores > cpu->threads)
            cpu->threads = cpu->cores;

        // If we don't have cores or threads, we use the processor index
        // count in its place
        if (cpu->cores <= 0 && cpu->threads <= 0 && cpu->index > 0)
        {
#ifndef X86_ONLY
            // We don't have a good way to tell cores from threads for ARM
            // and most POWER CPUs at the moment, so let's not imply our
            // value is for cores
            if (cpu->arch == ARCH_ARM || cpu->arch == ARCH_POWER)
                snprintf(coresAndThreads, sizeof coresAndThreads, "%dT",
                    cpu->index);
            else
#endif
                snprintf(coresAndThreads, sizeof coresAndThreads, "%dC",
                    cpu->index);
        }
        // If we any Intel Hybrid Architecture-specific counts, show each
        // found core type and threads
        else if (cpu->lpeCores > 0 || cpu->eCores > 0 || cpu->pCores > 0)
        {
            if (cpu->lpeCores > 0)
                snprintf(coresAndThreads, sizeof coresAndThreads,
                    "%dL/%dE/%dP/%dT", cpu->lpeCores, cpu->eCores,
                    cpu->pCores, cpu->threads);
            else
                snprintf(coresAndThreads, sizeof coresAndThreads,
                    "%dE/%dP/%dT", cpu->eCores, cpu->pCores, cpu->threads);
        }
        // If we have AMD Bulldozer module-specific counts, show
        // floating-point and integer unit counts instead of cores and
        // threads
        else if (cpu->fUnits > 0 && cpu->iUnits > 0)
        {
            snprintf(coresAndThreads, sizeof coresAndThreads, "%dF/%dI",
                cpu->fUnits, cpu->iUnits);
        }
        // If we don't have cores but have threads, just show threads
        else if (cpu->cores <= 0 && cpu->threads > 0)
            snprintf(coresAndThreads, sizeof coresAndThreads, "%dT",
                cpu->threads);
        // If we have cores but no threads, show cores as threads because we
        // can't determine if SMT and better to not suggest all processors
        // counted are real cores
        else if (cpu->cores > 0 && cpu->threads <= 0)
            snprintf(coresAndThreads, sizeof coresAndThreads, "%dT",
                cpu->cores);
        // If we have cores and threads, and they are the same value, just
        // show cores
        else if (cpu->cores > 0 && cpu->cores == cpu->threads)
            snprintf(coresAndThreads, sizeof coresAndThreads, "%dC",
                cpu->cores);
        // If we have cores and threads, and they are different values, show
        // both
        else if (cpu->cores > 0 && cpu->threads > 0)
            snprintf(coresAndThreads, sizeof coresAndThreads, "%dC/%dT",
                cpu->cores, cpu->threads);

        // Fold the potential CPU arch and cores/threads strings into one
        char substr[sizeof(coresAndThreads) + CPU_ARCH_LEN + 1] = {0};
        size_t substrLen = 0;

        if (CONFIG.showCPUArch)
        {
            char *arch = getCPUArch(cpu, 1);
            if (arch)
            {
                substrLen = snprintf(substr, sizeof(substr), "%s", arch);
                free(arch);
            }
        }

        if (coresAndThreads[0] != '\0')
            substrLen = snprintf(substr + substrLen,
                sizeof(substr) - substrLen, "%s%s",
                substrLen > 0 ? ", " : "", coresAndThreads);

        if (substrLen > 0)
        {
            // If our result string has vendor and/or name, we add our
            // arch+cores/threads substring on the end
            if (result[0] != '\0')
            {
                size_t resultLen = strlen(result);
                snprintf(result + resultLen, RESULT_LEN - resultLen,
                    " (%s)", substr);
            }
            // If our result is blank, we make it our arch+cores/threads
            // substring
            else
                strncpy(result, substr, RESULT_LEN-1);
        }
    }



    // If the maximum physical ID found is more than 1, we should be dealing
    // with a multi-CPU configuration and need to indicate this
    if (cpu->physIDs.maxPhysID > 1)
    {
        char tmp[RESULT_LEN];
        snprintf(tmp, RESULT_LEN, "%dx %s", cpu->physIDs.maxPhysID, result);
        strncpy(result, tmp, RESULT_LEN-1);
    }
    // If maxPhysID was not computed or not x86, we can also infer likely
    // multi-CPU configuration when the processor index count is higher than
    // the thread count
    else if (cpu->index > cpu->threads && cpu->threads > 0)
    {
        int cpus = cpu->index / cpu->threads;
        char tmp[RESULT_LEN];
        snprintf(tmp, RESULT_LEN, "%dx %s", cpus, result);
        strncpy(result, tmp, RESULT_LEN-1);
    }
    // Ditto with core count if we don't have a valid thread count
    else if (cpu->cores > cpu->threads && cpu->index > cpu->cores &&
        cpu->cores > 0)
    {
        int cpus = cpu->index / cpu->cores;
        char tmp[RESULT_LEN];
        snprintf(tmp, RESULT_LEN, "%dx %s", cpus, result);
        strncpy(result, tmp, RESULT_LEN-1);
    }



    cpu->intepreted = 1;
    return result;
}
