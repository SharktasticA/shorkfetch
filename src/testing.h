/*
    ######################################################
    ##            SHORK UTILITY - SHORKFETCH            ##
    ######################################################
    ## Testing functions used when compiled with        ##
    ## TESTS=1                                          ##
    ######################################################
    ## Licence: GNU GENERAL PUBLIC LICENSE Version 3    ##
    ######################################################
    ## Kali (links.sharktastica.co.uk)                  ##
    ######################################################
*/



#ifdef TESTS

#include "battery.h"
#include "cpu.h"
#include "gpu.h"
#include "host.h"

#include <ctype.h>
#include <dirent.h>
#include <linux/limits.h>



static const DMIVals DMI_VALS[] = {
    {
        "Apple Inc.", "Apple Inc.", "MacBook Pro", "Mac-6F01561E16C75D06",
        ""
    },
    {
        "ASUS", "ASUSTeK COMPUTER INC.", "To be filled by O.E.M.",
        "ROG STRIX X870E-H GAMING WIFI7 HATSUNE MIKU EDITION", ""
    },
    {
        "ASUSTeK COMPUTER INC.", "ASUSTeK COMPUTER INC.", "ROG Strix G16",
        "G614PR", ""
    },
    {
        "Framework", "Framework", "Desktop", "FRANMFCP06", ""
    },
    {
        "FUJITSU", "FUJITSU", "FUTRO-FTS", "D3313-E1", ""
    },
    {
        "Gigabyte Technology Co., Ltd.", "Gigabyte Technology Co., Ltd.",
        "B550 MB", "B550I AORUS PRO AX", ""
    },
    {
        "Gigabyte Technology Co., Ltd.", "Gigabyte Technology Co., Ltd.",
        "B650 MB", "B650 GAMING X AX V2", ""
    },
    {
        "Gigabyte Technology Co., Ltd.", "Gigabyte Technology Co., Ltd.",
        "To be filled by O.E.M.", "B85N PHOENIX-CF", ""
    },
    {
        "IBM", "IBM", "265365U", "265365U", ""
    },
    {
        "Intel", "Intel Corporation", "", "NUC5i5RYB", ""
    },
    {
        "LENOVO", "LENOVO", "LOQ 15APH8", "LNVNB161216", ""
    },
    {
        "MEDIONPC", "MICRO-STAR INTERNATIONAL CO., LTD", "", "MS-7012", ""
    },
    {
        "Micro-Star International Co., Ltd.",
        "Micro-Star International Co., Ltd.", "GF", "MS-16W2", ""
    },
    {
        "Micro-Star International Co., Ltd.",
        "Micro-Star International Co., Ltd.",
        "To be filled by O.E.M.", "PRO B850-P WIFI (MS-7E56)", ""
    },
    {
        "Microsoft Corporation", "Microsoft Corporation", "Surface",
        "Surface Pro 9", ""
    },
    {
        "System76", "System76", "Default string", "Thelio Mira", ""
    },
    {
        "VMware, Inc.", "Intel Corporation", "",
        "440BX Desktop Reference Platform", ""
    },
    {
        "HP", "HP", "103C_53311M HP Pavilion Desktop PC", "8906",
        "HP Pavilion Gaming Desktop TG01-2xxx"
    },
    {
        "TOSHIBA", "TOSHIBA", "0000000000", "Satellite Pro R50-B",
        "Satellite Pro R50-B"
    },
    {
        "Acer", "Acer", "BDW", "USOPP_BH", "Aspire V3-574G"
    },
    {
        "Acer, inc.", "Acer, Inc.", "", "Crane II", "TravelMate 4100"
    },
    {
        "ASUSTeK COMPUTER INC.", "ASUSTeK COMPUTER INC.", "VivoBook",
        "E203MAH", "VivoBook 12_ASUS Laptop E203MAH_E203MAH"
    },
    {
        "ASUSTeK COMPUTER INC.", "ASUSTeK COMPUTER INC.", "Vivobook",
        "M1502IA", "Vivobook_ASUSLaptop M1502IA_M1502IA"
    },
    {
        "LENOVO", "LENOVO", "ThinkPad W700", "2758MQG", "2758MQG"
    },
    {
        "ASUSTeK COMPUTER INC.", "ASUSTeK COMPUTER INC.", "S", "S551LN",
        "S551LN"
    },
    {
        "OpenStack Foundation", "", "Virtual Machine", "", "OpenStack Nova"
    }
};
static const int DMI_VALS_LEN = sizeof(DMI_VALS) / sizeof(DMI_VALS[0]);

GPUIDs GPUS[] = {
    {
        "3dfx Voodoo 3",
        0x121a,
        0x0005,
        -1
    },
    {
        "AMD/ATI 68800AX [Graphics Ultra Pro PCI]",
        0x1002,
        0x4158,
        0x00
    },
    {
        "AMD/ATI FirePro V (FireGL V) Graphics Adapter",
        0x1002,
        0x6784,
        0x00
    },
    {
        "AMD/ATI Caicos [Radeon HD 6450/7450/8450 / R5 230 OEM]",
        0x1002,
        0x6779,
        -1
    },
    {
        "AMD/ATI Tahiti XT GL [FirePro W9000]",
        0x1002,
        0x6780,
        -1
    },
    {
        "AMD/ATI Tahiti XT GL [FirePro W9000]",
        0x1002,
        0x6780,
        0x00
    },
    {
        "AMD/ATI Tahiti [FirePro Series Graphics Adapter]",
        0x1002,
        0x6784,
        -1
    },
    {
        "AMD/ATI Navi 33 [Radeon RX 7600/7600 XT/7600M XT/7600S/7700S / PRO W7600]",
        0x1002,
        0x7480,
        -1
    },
    {
        "AMD/ATI Navi 33 [Radeon RX 7600/7600 XT/7600M XT/7600S/7700S / PRO W7600]",
        0x1002,
        0x7480, 
        0xC1
    },
    {
        "Chips and Technologies F69000 HiQVideo",
        0x102c,
        0x00c0,
        -1
    },
    {
        "Intel 82810 (CGC) Chipset Graphics Controller",
        0x8086,
        0x7121,
        -1
    },
    {
        "Intel Alder Lake-P GT1 [UHD Graphics]",
        0x8086,
        0x46a3,
        -1
    },
    {
        "Matrox MGA 2164W [Millennium II]",
        0x102b,
        0x051b,
        -1
    },
    {
        "Neomagic NM2160 [MagicGraph 128XD]",
        0x10c8,
        0x0004,
        -1
    },
    {
        "NVIDIA NV11 [GeForce2 MX/MX 400]",
        0x10de,
        0x0110,
        -1
    },
    {
        "NVIDIA NV43M [GeForce Go6200 TE / 6600 TE]",
        0x10de,
        0x0146,
        -1
    },
    {
        "NVIDIA G92GLM [Quadro FX 3700M]",
        0x10de,
        0x061e,
        -1
    },
    {
        "NVIDIA G94 [GeForce 9600 GT Green Edition]",
        0x10de,
        0x0624,
        -1
    },
    {
        "NVIDIA G96 [GeForce 9500 GA / 9600 GT / GTS 250]",
        0x10de,
        0x065d,
        -1
    },
    {
        "NVIDIA GF110 [GeForce GTX 560 Ti OEM]",
        0x10de,
        0x1082,
        -1
    },
    {
        "NVIDIA GF110 [GeForce GTX 560 Ti 448 Cores]",
        0x10de,
        0x1087,
        -1
    },
    {
        "NVIDIA GM204M [GeForce GTX 960 OEM / 970M]",
        0x10de,
        0x13d8,
        -1
    },
    {
        "NVIDIA GM204 [GeForce GTX 980]",
        0x10de,
        0x13c0,
        0xa1
    },
    {
        "NVIDIA TU104GLM [Quadro RTX 5000 Mobile / Max-Q]",
        0x10de,
        0x1eb5,
        -1
    },
    {
        "NVIDIA TU106 [GeForce RTX 2070 Rev. A]",
        0x10de,
        0x1f07,
        -1
    },
    {
        "NVIDIA AD103 [GeForce RTX 4080 SUPER]",
        0x10de,
        0x2702,
        -1
    },
    {
        "VMware SVGA II Adapter",
        0x15ad,
        0x0405,
        -1
    }
};
const int GPUS_LEN = sizeof(GPUS) / sizeof(GPUS[0]);



void testGetCPU(void)
{
    DIR *testingDir = opendir("cpuinfo-ds");
    if (!testingDir) return;

    printf("##################\n");
    printf("## GET CPU TEST ##\n");
    printf("##################\n");

    const int MAX_CPUINFOS = 700;
    char cpuinfos[MAX_CPUINFOS][PATH_MAX];
    int count = 0;
    int showRaw = 0;

    struct dirent *dirEntry;
    while ((dirEntry = readdir(testingDir)) != NULL)
    {
        if (count == MAX_CPUINFOS)
            break;

        if (dirEntry->d_type == DT_DIR)
        {
            if (strcmp(dirEntry->d_name, ".") == 0 || strcmp(dirEntry->d_name, "..") == 0 ||
                strcmp(dirEntry->d_name, "excluded") == 0)
                continue;

            char subPath[PATH_MAX];
            snprintf(subPath, PATH_MAX, "cpuinfo-ds/%s", dirEntry->d_name);
            DIR *subDir = opendir(subPath);
            if (!subDir) continue;

            struct dirent *subEntry;
            while ((subEntry = readdir(subDir)) != NULL && count < MAX_CPUINFOS)
            {
                const char *ext = strrchr(subEntry->d_name, '.');
                if (ext == NULL || strcmp(ext, ".cpuinfo") != 0)
                    continue;
                snprintf(cpuinfos[count++], PATH_MAX, "%s/%s", dirEntry->d_name, subEntry->d_name);
            }
            closedir(subDir);
            continue;
        }

        const char *ext = strrchr(dirEntry->d_name, '.');
        if (ext == NULL || strcmp(ext, ".cpuinfo") != 0)
            continue;
        snprintf(cpuinfos[count++], PATH_MAX, "%s", dirEntry->d_name);
    }
    closedir(testingDir);

    qsort(cpuinfos, count, sizeof(cpuinfos[0]), natCmp);
    for (int i = 0; i < count; i++)
    {
        char cpuinfo[PATH_MAX + 11];
        snprintf(cpuinfo, PATH_MAX + 11, "cpuinfo-ds/%s", cpuinfos[i]);

        char bName[PATH_MAX];
        strncpy(bName, cpuinfos[i], sizeof(bName) - 1);
        bName[sizeof(bName) - 1] = '\0';
        char *slash = strrchr(bName, '/');
        char *base = slash ? slash + 1 : bName;
        char *dot = strrchr(base, '.');
        if (dot) *dot = '\0';

        char *gpuFromCPU = NULL;
        CPUData *cpu = getCPU(cpuinfo, &gpuFromCPU);
        char *cpuStr = interpretCPU(cpu, &gpuFromCPU);

        if (!showRaw)
        {
            int maxLeft = 42;
            int maxRight = 65;
            int colWidth = maxLeft + 1 + maxRight;

            int numCols;
            if (TERM_SIZE.ws_col >= colWidth * 5 + 4)
                numCols = 5;
            else if (TERM_SIZE.ws_col >= colWidth * 4 + 3)
                numCols = 4;
            else if (TERM_SIZE.ws_col >= colWidth * 3 + 2)
                numCols = 3;
            else if (TERM_SIZE.ws_col >= colWidth * 2 + 1)
                numCols = 2;
            else
                numCols = 1;

            char rightSide[512];
            if (gpuFromCPU)
                snprintf(rightSide, sizeof(rightSide), "%s (%s)", cpuStr, gpuFromCPU);
            else
                snprintf(rightSide, sizeof(rightSide), "%s", cpuStr ? cpuStr : "");

            printf("\033[31m%-*s\033[0m \033[32m%-*s\033[0m", maxLeft, base, (i + 1) % numCols == 0 || i + 1 == count ? 0 : maxRight, rightSide);
            if ((i + 1) % numCols == 0 || i + 1 == count)
                printf("\n");
            else
                printf("  ");
        }
        else
        {
            if (gpuFromCPU)
                printf("\033[31m%s:\033[0m \033[32m%s\033[0m \033[36m(%s)\033[0m\n", base, cpuStr, gpuFromCPU);
            else
                printf("\033[31m%s:\033[0m \033[32m%s\033[0m\n", base, cpuStr);

            if (cpu->arch == ARCH_X86)
                printf("    arch:               X86\n");
#ifndef X86_ONLY
            else if (cpu->arch == ARCH_ARM)
                printf("    arch:               ARM\n");
            else if (cpu->arch == ARCH_M68K)
                printf("    arch:               M68K\n");
            else if (cpu->arch == ARCH_MIPS)
                printf("    arch:               MIPS\n");
            else if (cpu->arch == ARCH_POWER)
                printf("    arch:               POWER\n");
            else if (cpu->arch == ARCH_RISCV)
                printf("    arch:               RISCV\n");
#endif
            else
                printf("    arch:               CPU_ARCH_UNKNOWN\n");
#ifndef X86_ONLY
            printf("    uarch:              \"%s\"\n", cpu->uarch ? cpu->uarch : "(null)");
#endif
            printf("    vendor:             \"%s\"\n", cpu->vendor ? cpu->vendor : "(null)");
#ifndef X86_ONLY
            printf("    platform:           \"%s\"\n", cpu->platform ? cpu->platform : "(null)");
            printf("    machine:            \"%s\"\n", cpu->machine ? cpu->machine : "(null)");
#endif
            printf("    name:               \"%s\"\n", cpu->name ? cpu->name : "(null)");
#ifndef X86_ONLY
            printf("    part:               \"%d\"\n", cpu->part);
#endif
            printf("    family:             %d\n", cpu->family);
            printf("    model:              %d\n", cpu->model);
            printf("    stepping:           %d\n", cpu->stepping);
#ifndef X86_ONLY
            printf("    revisionNo:         %d\n", cpu->revisionNo);
            printf("    revisionStr:        \"%s\"\n", cpu->revisionStr ? cpu->revisionStr : "(null)");
#endif
            printf("    freq:               %.0f\n", cpu->freq);
            printf("    noUniquePhysIDs:    %d\n", cpu->physIDs.noUniquePhysIDs);
            printf("    maxPhysID:          %d\n", cpu->physIDs.maxPhysID);
            printf("    index:              %d\n", cpu->index);
            printf("    cores:              %d\n", cpu->cores);
            printf("    lpeCores:           %d\n", cpu->lpeCores);
            printf("    eCores:             %d\n", cpu->eCores);
            printf("    pCores:             %d\n", cpu->pCores);
            printf("    fUnits:             %d\n", cpu->fUnits);
            printf("    iUnits:             %d\n", cpu->iUnits);
            printf("    threads:            %d\n", cpu->threads);
            printf("    cacheSize:          %d\n", cpu->cacheSize);
            printf("    flags:              \"%s\"\n", cpu->flags);
            printf("    physAddrSize:       %d\n", cpu->physAddrSize);
            printf("    virtAddrSize:       %d\n", cpu->virtAddrSize);
        }

        freeCPU(cpu);
        free(gpuFromCPU);
    }
}

void testGetCPUArch(void)
{
    DIR *testingDir = opendir("cpuinfo-ds");
    if (!testingDir) return;

    printf("#######################\n");
    printf("## GET CPU ARCH TEST ##\n");
    printf("#######################\n");

    const int MAX_CPUINFOS = 600;
    char cpuinfos[MAX_CPUINFOS][PATH_MAX];
    int count = 0;

    struct dirent *dirEntry;
    while ((dirEntry = readdir(testingDir)) != NULL)
    {
        if (count == MAX_CPUINFOS)
            break;

        if (dirEntry->d_type == DT_DIR)
        {
            if (strcmp(dirEntry->d_name, ".") == 0 ||
                strcmp(dirEntry->d_name, "..") == 0 ||
                strcmp(dirEntry->d_name, "excluded") == 0)
                continue;

            char subPath[PATH_MAX];
            snprintf(subPath, PATH_MAX, "cpuinfo-ds/%s", dirEntry->d_name);
            DIR *subDir = opendir(subPath);
            if (!subDir) continue;

            struct dirent *subEntry;
            while ((subEntry = readdir(subDir)) != NULL &&
                count < MAX_CPUINFOS)
            {
                const char *ext = strrchr(subEntry->d_name, '.');
                if (ext == NULL || strcmp(ext, ".cpuinfo") != 0)
                    continue;
                snprintf(cpuinfos[count++], PATH_MAX, "%s/%s",
                    dirEntry->d_name, subEntry->d_name);
            }
            closedir(subDir);
            continue;
        }

        const char *ext = strrchr(dirEntry->d_name, '.');
        if (ext == NULL || strcmp(ext, ".cpuinfo") != 0)
            continue;
        snprintf(cpuinfos[count++], PATH_MAX, "%s", dirEntry->d_name);
    }
    closedir(testingDir);

    qsort(cpuinfos, count, sizeof(cpuinfos[0]), natCmp);
    for (int i = 0; i < count; i++)
    {
        char cpuinfo[PATH_MAX + 11];
        snprintf(cpuinfo, PATH_MAX + 11, "cpuinfo-ds/%s", cpuinfos[i]);

        char bName[PATH_MAX];
        strncpy(bName, cpuinfos[i], sizeof(bName) - 1);
        bName[sizeof(bName) - 1] = '\0';
        char *slash = strrchr(bName, '/');
        char *base = slash ? slash + 1 : bName;
        char *dot = strrchr(base, '.');
        if (dot) *dot = '\0';

        char *gpuFromCPU = NULL;
        CPUData *cpu = getCPU(cpuinfo, &gpuFromCPU);
        char *cpuArchStr = getCPUArch(cpu, 0);

        if (cpuArchStr && cpuArchStr[0] != '\0')
        {
            int maxLeft = 42;
            int maxRight = 65;
            int colWidth = maxLeft + 1 + maxRight;
            int colGap = 1;

            int numCols = (TERM_SIZE.ws_col + colGap) / (colWidth + colGap);
            if (numCols > 5) numCols = 5;
            if (numCols < 1) numCols = 1;

            char rightSide[512];
            snprintf(rightSide, sizeof(rightSide), "%s",
                cpuArchStr ? cpuArchStr : "");

            printf("\033[31m%-*s\033[0m \033[32m%-*s\033[0m", maxLeft, base,
                (i + 1) % numCols == 0 || i + 1 == count ? 0 : maxRight,
                rightSide);
            if ((i + 1) % numCols == 0 || i + 1 == count)
                printf("\n");
            else
                printf("  ");
        }
  
        freeCPU(cpu);
        free(gpuFromCPU);
        free(cpuArchStr);
    }
}

void testGetHost(void)
{
    printf("###################\n");
    printf("## GET HOST TEST ##\n");
    printf("###################\n");

    for (int i = 0; i < DMI_VALS_LEN; i++)
    {
        char *host = getHost(&DMI_VALS[i]);
        if (host)
        {
            printf(
                "\033[31m\"%s\", \"%s\", \"%s\", \"%s\", \"%s\"\033[0m:\n\033[32m%s\033[0m\n",
                DMI_VALS[i].sysVen, DMI_VALS[i].boardVen,
                DMI_VALS[i].prodFam, DMI_VALS[i].boardName,
                DMI_VALS[i].prodName, host);
        }
        free(host);
    }
}

void testInterpretBattery(void)
{
    printf("############################\n");
    printf("## INTERPRET BATTERY TEST ##\n");
    printf("############################\n");

    const Battery batteries[] = {
        { 100, "BAT0", { "Full", "full", "=", "high" } },
        { 55, "BAT1", { "Charging", "charging", "+", "high" } },
        { 0, "BAT0", { "Unknown", "unknown", "?", "med" } },
        { 10, "BAT3", { "Discharging", "draining", "-", "low" } },
        { 90, "LGC 01AV421", { "Not charging", "constant", "=", "med" } },
        { 55, "LGC 01AV490", { "Discharging", "draining", "-", "low" } },
    };
    const int batteriesLen = sizeof(batteries) / sizeof(batteries[0]);

    char *colPctLow = validateColour(CONFIG.colPctLow);
    char *colPctMed = validateColour(CONFIG.colPctMed);
    char *colPctHigh = validateColour(CONFIG.colPctHigh);
    char *colPlhldr = validateColour(CONFIG.colPlhldr);
    char *colReset = "\033[" COL_RESET "m";

    for (int i = 0; i < batteriesLen; i++)
    {
        char *battery = interpretBattery(&batteries[i], colPctHigh,
            colPctMed, colPctLow, colPlhldr, colReset);
        if (battery)
            printf("%s\n", battery);
        free(battery);
    }

    free(colPctLow);
    free(colPctMed);
    free(colPctHigh);
}

/**
 * Tests the interpretGPU function to ensure it finds and cleans GPU names as
 * we expect it to.
 */
void testInterpretGPU(void)
{
    printf("########################\n");
    printf("## INTERPRET GPU TEST ##\n");
    printf("########################\n");

    char *gpuFromCPU = NULL;
    CPUData *cpu = getCPU("/proc/cpuinfo", &gpuFromCPU);
    char *cpuStr = cpu ? interpretCPU(cpu, &gpuFromCPU) : NULL;

    for (int i = 0; i < GPUS_LEN; i++)
    {
        char *gpu = interpretGPU(&GPUS[i], cpuStr, NULL);
        if (gpu && gpu[0] != '\0')
        {
            if (GPUS[i].revision == -1)
                printf("%04x:%04x:--: \033[31m%s\033[0m -> \033[32m%s\033[0m\n", GPUS[i].vendor, GPUS[i].device, GPUS[i].name, gpu);
            else
                printf("%04x:%04x:%02X: \033[31m%s\033[0m -> \033[32m%s\033[0m\n", GPUS[i].vendor, GPUS[i].device, GPUS[i].revision, GPUS[i].name, gpu);
        }
        free(gpu);
    }

    free(gpuFromCPU);
    freeCPU(cpu);
    free(cpuStr);
}

/**
 * Tests the interpretScreen function to ensure it assembles screen specs
 * strings as we expect it to.
 */
void testInterpretScreen(void)
{
    printf("###########################\n");
    printf("## INTERPRET SCREEN TEST ##\n");
    printf("###########################\n");

    Screen screens[] = {
        // table.flip 34"
        {
            strdup("DP-3"),
            1,
            800.000000,
            335.000000,
            3440,
            1440,
            0
        },
        // SN-MAIN 34"
        {
            strdup("DP-4"),
            1,
            798.000000,
            334.000000,
            3440,
            1440,
            100
        },
        // table.flip - 27"
        {
            strdup("DP-4"),
            1,
            597.000000,
            336.000000,
            2560,
            1440,
            0
        },
        // W530
        {
            strdup("LVDS-1-1"),
            1,
            344.000000,
            193.000000,
            1920,
            1080,
            60
        },
        // R500
        {
            strdup("LVDS"),
            1,
            331.000000,
            207.000000,
            1650,
            1050,
            60
        },
        // L430
        {
            strdup("LVDS-1"),
            1,
            309.000000,
            174.000000,
            1366,
            768,
            60
        },
        // T480
        {
            strdup("eDP-1"),
            1,
            309.000000,
            173.000000,
            1920,
            1080,
            60
        }
    };
    const int noScreens = sizeof(screens) / sizeof(screens[0]);

    for (int i = 0; i < noScreens; i++)
    {
        char *screen = interpretScreen(&screens[i]);
        float diagMm = fSqrt(screens[i].physX * screens[i].physX + screens[i].physY * screens[i].physY);
        float diagIn = (float)diagMm / 25.4f;
        if (screen && screen[0] != '\0')
            printf("\033[31m%f\"\033[0m -> \033[32m%s\033[0m\n", diagIn, screen);
        free(screen);
    }
}

#endif
