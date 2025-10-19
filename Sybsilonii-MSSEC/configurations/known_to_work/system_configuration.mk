
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : sysconfig.mk                                                                   ##
 ##  Description : System-wide Configuration and parameters header (AUTOMATICALLY GENERATED)      ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

### _______________________________________________________________________
### Branch
###########################################################################

CONFIG_SYSTEM_FUNCTION_CALL_ALIGNMENT = 8

### _______________________________________________________________________
### Bootstrap x86
###########################################################################

CONFIG_BOOTSTRAP_START_PHYSADDR = 0x1000
CONFIG_BOOTSTRAP_PAGE_TABLE_SIZE = (4 * CONFIG_MACHINE_PAGE_SIZE)
CONFIG_BOOTSTRAP_BOOT_OTHER_ON_FAILURE =
CONFIG_BOOTSTRAP_UART_CONSOLE = yes
CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE = 9600
CONFIG_BOOTSTRAP_PRINT_LOAD_PROGRESS = yes
CONFIG_BOOTSTRAP_MBR = yes
CONFIG_BOOTSTRAP_GPT = yes
CONFIG_BOOTSTRAP_ISO9660 = yes

### _______________________________________________________________________
###
###########################################################################

CONFIG_KERNEL_START_PHYSADDR = 0x200000
CONFIG_KERNEL_START_ADDR = 0x1200000
CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR = 0x10000
CONFIG_KERNEL_BOOT_PAGE_TABLE_SIZE = CONFIG_BOOTSTRAP_PAGE_TABLE_SIZE
CONFIG_KERNEL_BOOT_STACK_SIZE = CONFIG_MACHINE_PAGE_SIZE
CONFIG_KERNEL_THREAD_STACK_SIZE_NR_PAGES = 1
CONFIG_KERNEL_STATIC_EXCEPTION_STACK = yes
CONFIG_KERNEL_TIMER_NANOSECOND_RESOLUTION = yes
CONFIG_KERNEL_LOCALE_SYMBOLS_EXTENDED = yes

### _______________________________________________________________________
### Machine Architecture
###########################################################################

CONFIG_MACHINE_ARCH_64BIT = yes
CONFIG_MACHINE_X86_PAE = yes
CONFIG_MACHINE_PAGE_SIZE = (4 * 1024)
CONFIG_MACHINE_PAGE_BITS = 12
CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS = 256
CONFIG_MACHINE_VIDEO_FRAME_BUFFER = yes
CONFIG_MACHINE_VIDEO_FRAME_BUFFER_ADDR = 0xb8000

### _______________________________________________________________________
###
###########################################################################

CONFIG_SYSTEM_SECTOR_SIZE = 524288	/* 512KiB */

### _______________________________________________________________________
### System Parameters
###########################################################################

CONFIG_SYSTEM_MULTIPROCESSOR = yes
CONFIG_SYSTEM_NR_CPUS = 16
CONFIG_SYSTEM_NR_IOAPICS = 1

### _______________________________________________________________________
### Page colors
###########################################################################

CONFIG_SYSTEM_NR_PAGE_COLORS = 4

### _______________________________________________________________________
### Cache
###########################################################################

CONFIG_MACHINE_CACHE_LINE_SIZE = 64
CONFIG_MACHINE_L1_CACHE_SIZE = (64 * 1024)
CONFIG_MACHINE_L2_CACHE_SIZE = (256 * 1024)
CONFIG_MACHINE_L1_CACHE_LINE_SIZE = 64
CONFIG_MACHINE_L2_CACHE_LINE_SIZE = 64
CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION = yes

### _______________________________________________________________________
### TLB
###########################################################################

CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION = yes

### _______________________________________________________________________
### CPU
###########################################################################

CONFIG_MACHINE_CPU_FEATURES_INFORMATION_DESCRIPTION = yes
CONFIG_MACHINE_CONFIG_MACHINE_PROCESSOR =

### _______________________________________________________________________
###
###########################################################################

CONFIG_GENERAL_STACK_PROTECTOR = yes
CONFIG_GENERAL_STACK_FRAME_POINTER = yes

### _______________________________________________________________________
### Kernel options and tuning parameters
###########################################################################

CONFIG_KERNEL_MODULES = yes
CONFIG_KERNEL_SYMBOLS = yes
CONFIG_KERNEL_DEBUGGING = yes
CONFIG_KERNEL_DEBUGGING_STACKTRACE = yes
CONFIG_KERNEL_DEBUGGING_DWARF = yes
CONFIG_KERNEL_DEBUGGING_DWARF_FRAME = yes
CONFIG_KERNEL_DEBUGGING_DWARF_LINE = yes
CONFIG_KERNEL_DEBUGGING_DWARF_LOC = yes
CONFIG_KERNEL_DEBUGGING_DWARF_RANGES = yes
CONFIG_KERNEL_DEBUGGING_DWARF_ABBREV = yes
CONFIG_KERNEL_DEBUGGING_DWARF_ARANGES = yes
CONFIG_KERNEL_DEBUGGING_DWARF_STR = yes
CONFIG_KERNEL_DEBUGGING_EH_FRAME = yes
CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE = yes
CONFIG_SYMBOLS_LOCALS = yes

### _______________________________________________________________________
###
###########################################################################

CONFIG_CONTAINERS_COLLECT_STATISTICS = yes
CONFIG_CONTAINERS_UNIT_TEST = yes

### _______________________________________________________________________
### Physical Page Allocator Parameters
###########################################################################

CONFIG_SYSTEM_NR_INITIAL_PAGEBLOCK_LEVELS = 4
CONFIG_SYSTEM_NR_PAGEBLOCK_LEVELS = 14

### _______________________________________________________________________
### General System Parameters
###########################################################################

CONFIG_GENERAL_FUNCTION_TRACES = yes
CONFIG_GENERAL_DEBUG_MESSAGES = yes
CONFIG_GENERAL_DYNAMIC_DEBUG_MESSAGES = yes
CONFIG_GENERAL_FUNCTION_PREPOST_CONDITIONS = yes
CONFIG_GENERAL_CONFIG_SYSTEM_MULTIPROCESSOR = yes
CONFIG_GENERAL_CONFIG_SYSTEM_NR_IOAPICS = 1

### _______________________________________________________________________
### Image Configuration
###########################################################################

CONFIG_GENERAL_LABEL = "Sybsiloniix" # The label

### _______________________________________________________________________
### Memory Management
###########################################################################

### _______________________________________________________________________
### System Management BIOS (SMBIOS)
###########################################################################

CONFIG_SUBSYSTEM_SMBIOS = yes

### _______________________________________________________________________
### Intel Processors
###########################################################################

CONFIG_MACHINE_PROCESSOR_INTEL_ATOM = yes
CONFIG_MACHINE_PROCESSOR_INTEL_XEON = yes
CONFIG_MACHINE_PROCESSOR_INTEL_BROADWELL = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CANNONLAKE = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE2 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE_DUO = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I3 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I5 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I7 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I9 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_CORE_SOLO = yes
CONFIG_MACHINE_PROCESSOR_INTEL_HASWELL = yes
CONFIG_MACHINE_PROCESSOR_INTEL_ICELAKE = yes
CONFIG_MACHINE_PROCESSOR_INTEL_IVYBRIDGE = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PRESCOTT = yes
CONFIG_MACHINE_PROCESSOR_INTEL_SANDYBRIDGE = yes
CONFIG_MACHINE_PROCESSOR_INTEL_SILVERMONT = yes
CONFIG_MACHINE_PROCESSOR_INTEL_SKYLAKE = yes
CONFIG_MACHINE_PROCESSOR_INTEL_NEHALEM = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM2 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM3 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM3M = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM4 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM4M = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM_M = yes
CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUMPRO = yes
CONFIG_MACHINE_PROCESSOR_INTEL_I386 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_I486 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_I586 = yes
CONFIG_MACHINE_PROCESSOR_INTEL_I686 = yes

### _______________________________________________________________________
### AMD Processors
###########################################################################

CONFIG_MACHINE_PROCESSOR_AMD_OPTERON = yes
CONFIG_MACHINE_PROCESSOR_AMD_ATHLON = yes
CONFIG_MACHINE_PROCESSOR_AMD_ATHLON_TBIRD = yes
CONFIG_MACHINE_PROCESSOR_AMD_ATHLON64 = yes
CONFIG_MACHINE_PROCESSOR_AMD_K6 = yes
CONFIG_MACHINE_PROCESSOR_AMD_K6_2 = yes
CONFIG_MACHINE_PROCESSOR_AMD_K8 = yes

### _______________________________________________________________________
### Advanced Configuration and Power Interface (ACPI) Configuration
###########################################################################

CONFIG_SUBSYSTEM_ACPI = yes

### _______________________________________________________________________
### Process Scheduler
###########################################################################

CONFIG_SUBSYSTEM_FDT = yes
CONFIG_SUBSYSTEM_SCHED_ULE = yes
CONFIG_SUBSYSTEM_PREEMPTION = yes
CONFIG_SUBSYSTEM_INET = yes
CONFIG_SUBSYSTEM_INET6 = yes
CONFIG_SUBSYSTEM_IPSEC = yes
CONFIG_SUBSYSTEM_SCTP = yes
CONFIG_SUBSYSTEM_FFS = yes
CONFIG_SUBSYSTEM_SOFTUPDATES = yes
CONFIG_SUBSYSTEM_UFS_ACL = yes
CONFIG_SUBSYSTEM_UFS_DIRHASH = yes
CONFIG_SUBSYSTEM_UFS_GJOURNAL = yes
CONFIG_SUBSYSTEM_QUOTA = yes
CONFIG_SUBSYSTEM_MD_ROOT = yes
CONFIG_SUBSYSTEM_NFSCL = yes
CONFIG_SUBSYSTEM_NFSD = yes
CONFIG_SUBSYSTEM_NFSLOCKD = yes
CONFIG_SUBSYSTEM_NFS_ROOT = yes
CONFIG_SUBSYSTEM_MSDOSFS = yes
CONFIG_SUBSYSTEM_CD9660 = yes
CONFIG_SUBSYSTEM_PROCFS = yes
CONFIG_SUBSYSTEM_PSEUDOFS = yes
CONFIG_SUBSYSTEM_GEOM_PART_APM = yes
CONFIG_SUBSYSTEM_GEOM_PART_GPT = yes
CONFIG_SUBSYSTEM_GEOM_LABEL = yes
CONFIG_SUBSYSTEM_COMPAT_FREEBSD4 = yes
CONFIG_SUBSYSTEM_COMPAT_FREEBSD5 = yes
CONFIG_SUBSYSTEM_COMPAT_FREEBSD6 = yes
CONFIG_SUBSYSTEM_COMPAT_FREEBSD7 = yes
CONFIG_SUBSYSTEM_COMPAT_FREEBSD9 = yes
CONFIG_SUBSYSTEM_COMPAT_FREEBSD10 = yes
CONFIG_SUBSYSTEM_SCSI_DELAY = 5000
CONFIG_SUBSYSTEM_KTRACE = yes
CONFIG_SUBSYSTEM_STACK = yes
CONFIG_SUBSYSTEM_SYSVSHM = yes
CONFIG_SUBSYSTEM_SYSVMSG = yes
CONFIG_SUBSYSTEM_SYSVSEM = yes
CONFIG_SUBSYSTEM_HWPMC_HOOKS = yes
CONFIG_SUBSYSTEM_AUDIT = yes
CONFIG_SUBSYSTEM_CAPABILITY_MODE = yes
CONFIG_SUBSYSTEM_CAPABILITIES = yes
CONFIG_SUBSYSTEM_MAC = yes
CONFIG_SUBSYSTEM_KDTRACE_HOOKS = yes
CONFIG_SUBSYSTEM_DDB_CTF = yes
CONFIG_SUBSYSTEM_INCLUDE_CONFIG_FILE = yes
CONFIG_SUBSYSTEM_RACCT = yes
CONFIG_SUBSYSTEM_RACCT_DEFAULT_TO_DISABLED = yes
CONFIG_SUBSYSTEM_RCTL = yes
CONFIG_SUBSYSTEM_KDB =
CONFIG_SUBSYSTEM_KDB_TRACE =
CONFIG_SUBSYSTEM_DDB =
CONFIG_SUBSYSTEM_INVARIANTS =
CONFIG_SUBSYSTEM_INVARIANT_SUPPORT =
CONFIG_SUBSYSTEM_WITNESS =
CONFIG_SUBSYSTEM_WITNESS_SKIPSPIN =
CONFIG_SUBSYSTEM_MALLOC_DEBUG_MAXZONES = 8
CONFIG_SUBSYSTEM_SMP =

### _______________________________________________________________________
### Device drivers (/device-drivers/)
###########################################################################

CONFIG_BUS_cpufreq = yes
CONFIG_BUS_pci = yes
CONFIG_BUS_agp = yes
CONFIG_BUS_ahci = yes
CONFIG_BUS_ata = yes
CONFIG_BUS_mvs = yes
CONFIG_BUS_siis = yes
CONFIG_DEVICE_I2C = yes
CONFIG_DEVICE_ethdriver = yes
CONFIG_DEVICE_realtek_ETH_driver = kmod
CONFIG_DEVICE_ahc = yes
CONFIG_DEVICE_AHC_ALLOW_MEMIO =
CONFIG_DEVICE_AHC_REG_PRETTY_PRINT =
CONFIG_DEVICE_isp = yes
CONFIG_DEVICE_ispfw = yes
CONFIG_DEVICE_mpt = yes
CONFIG_DEVICE_mps = yes
CONFIG_DEVICE_sym = yes
CONFIG_DEVICE_scbus = yes
CONFIG_DEVICE_da = yes
CONFIG_DEVICE_sa = yes
CONFIG_DEVICE_cd = yes
CONFIG_DEVICE_pass = yes
CONFIG_DEVICE_vt = yes
CONFIG_DEVICE_kbdmux = yes
CONFIG_DEVICE_scc = yes
CONFIG_DEVICE_uart = yes
CONFIG_DEVICE_uart_z8530 = yes
CONFIG_DEVICE_firewire = yes
CONFIG_DEVICE_sbp = yes
CONFIG_DEVICE_fwe = yes
CONFIG_DEVICE_miibus = yes
CONFIG_DEVICE_bge = yes
CONFIG_DEVICE_bm = yes
CONFIG_DEVICE_gem = yes
CONFIG_DEVICE_dc = yes
CONFIG_DEVICE_fxp = yes
CONFIG_DEVICE_loop = yes
CONFIG_DEVICE_random = yes
CONFIG_DEVICE_ether = yes
CONFIG_DEVICE_vlan = yes
CONFIG_DEVICE_tun = yes
CONFIG_DEVICE_md = yes
CONFIG_DEVICE_ofwd = yes
CONFIG_DEVICE_gif = yes
CONFIG_DEVICE_firmware = yes
CONFIG_DEVICE_bpf = yes
CONFIG_DEVICE_USB_DEBUG =
CONFIG_DEVICE_uhci = yes
CONFIG_DEVICE_ohci = yes
CONFIG_DEVICE_ehci = yes
CONFIG_DEVICE_usb = yes
CONFIG_DEVICE_uhid = yes
CONFIG_DEVICE_ukbd = yes
CONFIG_DEVICE_ulpt = yes
CONFIG_DEVICE_umass = yes
CONFIG_DEVICE_ums = yes
CONFIG_DEVICE_atp = yes
CONFIG_DEVICE_urio = yes
CONFIG_DEVICE_aue = yes
CONFIG_DEVICE_axe = yes
CONFIG_DEVICE_cdce = yes
CONFIG_DEVICE_cue = yes
CONFIG_DEVICE_kue = yes
CONFIG_DEVICE_IEEE80211_SUPPORT_MESH = yes
CONFIG_DEVICE_AH_SUPPORT_AR5416 = yes 
CONFIG_DEVICE_iicbus = yes
CONFIG_DEVICE_kiic = yes
CONFIG_DEVICE_ad7417 = yes
CONFIG_DEVICE_adt746x = yes
CONFIG_DEVICE_ds1631 = yes
CONFIG_DEVICE_ds1775 = yes
CONFIG_DEVICE_fcu = yes
CONFIG_DEVICE_max6690 = yes
CONFIG_DEVICE_powermac_nvram = yes
CONFIG_DEVICE_smu = yes
CONFIG_DEVICE_adm1030 = yes
CONFIG_DEVICE_atibl = yes
CONFIG_DEVICE_nvbl = yes

### _______________________________________________________________________
### Thread Scheduler Parameters
###########################################################################

CONFIG_THREAD_SCHEDULER_NR_PRIORITIES = 3
CONFIG_SYSTEM_SCHEDULER_THREAD_DWRR = yes
CONFIG_SYSTEM_SCHEDULER_RUNQUEUE_PRIORITY = yes

### _______________________________________________________________________
###
###########################################################################

CONFIG_DEVICE_adb = yes
CONFIG_DEVICE_cuda = yes
CONFIG_DEVICE_pmu = yes
CONFIG_DEVICE_sound = yes
CONFIG_DEVICE_snd_ai2s = yes
CONFIG_DEVICE_snd_davbus = yes
CONFIG_DEVICE_snd_uaudio = yes
CONFIG_DEVICE_crypto = yes
CONFIG_DEVICE_POWERMAC = yes
CONFIG_DEVICE_PSIM = yes
CONFIG_DEVICE_MAMBO = yes
CONFIG_DEVICE_PSERIES = yes

### EOF #######################################################################################
