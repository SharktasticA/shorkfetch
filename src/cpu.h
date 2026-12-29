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



void freeCPU(CPUData*);
CPUData *getCPU(char*, char**);
char *getCPUArch(CPUData*, const int);
char *interpretCPU(CPUData*, char**);

#endif
