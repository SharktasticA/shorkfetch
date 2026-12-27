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



#ifndef CPU
#define CPU

#include <stdio.h>



// /proc/cpuinfo read buffer string length
#define CPUINFO_BUFFER_LEN      4096
// CPU architecture string length
#define CPU_ARCH_LEN            18
// Flag value for PHYS_IDS.noUniquePhysIDs when PHYS_IDS.uniquePhysIDs is
// unreliable and should be ignored
#define IGNORE_UNIQUE_PHYS_IDS  -1
// CPUData.flags string length
#define FLAGS_LEN               3072
// CPUData.machine string length
#define MACHINE_LEN             128
// Highest processor index no. to try processing
#define MAX_INDEX               1024
// CPUData.name string length
#define NAME_LEN                128
// CPUData.platform string length
#define PLATFORM_LEN            128
// CPUData.processor string length
#define PROCESSOR_LEN           128
// CPUData.revisionStr string length
#define REVISION_STR_LEN        128
// CPUData.uarch string length
#define UARCH_LEN               128
// PHYS_IDS.uniquePhysIDs array size
#define UNIQUE_PHYS_IDS_SIZE    128
// CPUData.vendor string length
#define VENDOR_LEN              16



// The CPU architectures supported by SHORKFETCH
typedef enum
{
    ARCH_UNKNOWN,
#ifndef X86_ONLY
    ARCH_ARM,
    ARCH_M68K,
    ARCH_MIPS,
    ARCH_POWER,
    ARCH_RISCV,
#endif
    ARCH_X86
} CPU_ARCH;

#ifndef X86_ONLY

// PowerPC generation
typedef enum
{
    PPC_GEN_UNKNOWN = 0,
    // PowerPC 6xx
    PPC_6XX = 1,
    // PowerPC 7xx/G3
    PPC_7XX = 3,
    // PowerPC 74xx/G4
    PPC_74XX = 4,
    // PowerPC 9xx/G5
    PPC_9XX = 5
} PPC_GEN;

#endif



// Datapoints for x86 physical ID
typedef struct {
    // Unique physical IDs recorded
    int uniquePhysIDs[UNIQUE_PHYS_IDS_SIZE];
    // Number of unique physical IDs recorded
    int noUniquePhysIDs;
    // Highest phyiscal ID found
    int maxPhysID;
} PhysIDs;

// Datapoints for a CPU being read and processed
typedef struct {
    // Flags if this data has already been intepreted by interpretCPU()
    int intepreted;
    // Major architecture (all)
    CPU_ARCH arch;
#ifndef X86_ONLY
    // Processor name (ARM)
    char *processor;
    // Micro architecture (ARM, RISC-V)
    char *uarch;
    // Platform name (POWER)
    char *platform;
    // Machine name (POWER)
    char *machine;
#endif
    // Vendor name (ARM, POWER, x86)
    char *vendor;
    // Model or architecture name (all)
    char *name;
#ifndef X86_ONLY
    // Part number (ARM)
    unsigned int part;
#endif
    // Family number (x86)
    int family;
    // Model number (x86)
    int model;
    // Stepping number (x86)
    int stepping;
#ifndef X86_ONLY
    // Revision number (ARM)
    int revisionNo;
    // Revision string (POWER)
    char *revisionStr;
#endif
    // Clock frequency in MHz (m68k, POWER, some RISC-V, x86)
    float freq;
    // Processor index count (some ARM, POWER, some RISC-V, x86)
    int index;
    // Physical IDs (x86)
    PhysIDs physIDs;
    // Physical core count (x86)
    int cores;
    // Physical low-power Efficient-core count (x86-IHA)
    int lpeCores;
    // Physical Efficient-core count (x86-IHA)
    int eCores;
    // Physical Performance-core count (x86-IHA)
    int pCores;
    // Physical floating-point unit count (x86-CMT)
    int fUnits;
    // Physical integer unit count (x86-CMT)
    int iUnits;
    // Logical thread count (RISC-V, x86)
    int threads;
    // Cache size in KB (x86)
    int cacheSize;
    // CPU flags (x86)/ISA flags (RISC-V)
    char flags[FLAGS_LEN];
    // Physical address size (x86)
    int physAddrSize;
    // Virtual address size (x86)
    int virtAddrSize;
} CPUData;

// Maps a CPU name prefix to a ISA name
typedef struct {
    const char *prefix;
    const char *isa;
    int len;
} CPUISA;

// Maps an unsigned ID number to some name
typedef struct {
    unsigned id;
    const char *name;
    const char *extra;
} IDName;

// Maps a canonical/base CPU vendor name to an alias
typedef struct {
    const char *canonical;
    const char *alias;
} VendorAlias;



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



char *cleanCPUName(const CPU_ARCH, const char*, int);
void freeCPU(CPUData*);
CPUData *getCPU(char*, char**);
char *getCPUArch(CPUData*, const int);
int getIntelHybridCPU(CPUData*);
int hasFlag(const CPUData*, const char*);
int hasAllFlags(const CPUData*, const char* const*);
char *interpretCPU(CPUData*, char**);
#ifndef X86_ONLY
int interpretRVxx(CPUData*, char*);
#endif

#endif
