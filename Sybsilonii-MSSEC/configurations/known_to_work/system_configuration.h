
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : sysconfig.h                                                                    **
 **  Description : System-wide Configuration and parameters header (AUTOMATICALLY GENERATED)      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * (*) Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 * (*) Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY YANIV ABRAHAM AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________________ */
#if !defined ( __SYBSILONII_SYSTEM_CONFIGURATION_H__ )
#define __SYBSILONII_SYSTEM_CONFIGURATION_H__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* __________________________________________________________________________________
 * Branch
 */

#define CONFIG_SYSTEM_FUNCTION_CALL_ALIGNMENT 8

/* __________________________________________________________________________________
 * Bootstrap x86
 */

#define CONFIG_BOOTSTRAP_START_PHYSADDR 0x1000
#define CONFIG_BOOTSTRAP_PAGE_TABLE_SIZE (4 * CONFIG_MACHINE_PAGE_SIZE)
#define CONFIG_BOOTSTRAP_BOOT_OTHER_ON_FAILURE 1
#define CONFIG_BOOTSTRAP_UART_CONSOLE 1
#define CONFIG_BOOTSTRAP_UART_CONSOLE_BAUDRATE 9600
#define CONFIG_BOOTSTRAP_PRINT_LOAD_PROGRESS 1
#define CONFIG_BOOTSTRAP_MBR 1
#define CONFIG_BOOTSTRAP_GPT 1
#define CONFIG_BOOTSTRAP_ISO9660 1

/* __________________________________________________________________________________
 *
 */

#define CONFIG_KERNEL_START_PHYSADDR 0x200000
#define CONFIG_KERNEL_START_ADDR 0x1200000
#define CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR 0x10000
#define CONFIG_KERNEL_BOOT_PAGE_TABLE_SIZE CONFIG_BOOTSTRAP_PAGE_TABLE_SIZE
#define CONFIG_KERNEL_BOOT_STACK_SIZE CONFIG_MACHINE_PAGE_SIZE
#define CONFIG_KERNEL_THREAD_STACK_SIZE_NR_PAGES 1
#define CONFIG_KERNEL_INTERRUPT_STACK_SIZE CONFIG_MACHINE_PAGE_SIZE
#define CONFIG_KERNEL_STATIC_EXCEPTION_STACK 1
#define CONFIG_KERNEL_TIMER_NANOSECOND_RESOLUTION 1
#define CONFIG_KERNEL_LOCALE_SYMBOLS_EXTENDED 1

/* __________________________________________________________________________________
 * Machine Architecture
 */

#define CONFIG_MACHINE_ARCH_64BIT 1
#define CONFIG_MACHINE_X86_PAE 1
#define CONFIG_MACHINE_PAGE_SIZE (4 * 1024)
#define CONFIG_MACHINE_PAGE_BITS 12
#define CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS 256
#define CONFIG_MACHINE_VIDEO_FRAME_BUFFER 1
#define CONFIG_MACHINE_VIDEO_FRAME_BUFFER_ADDR 0xb8000

/* __________________________________________________________________________________
 *
 */

#define CONFIG_SYSTEM_SECTOR_SIZE 524288	/* 512KiB */

/* __________________________________________________________________________________
 * System Parameters
 */

#define CONFIG_SYSTEM_MULTIPROCESSOR 1
#define CONFIG_SYSTEM_NR_CPUS 16
#define CONFIG_SYSTEM_NR_IOAPICS 1

/* __________________________________________________________________________________
 * Page colors
 */

#define CONFIG_SYSTEM_NR_PAGE_COLORS 4

/* __________________________________________________________________________________
 * Cache
 */

#define CONFIG_MACHINE_CACHE_LINE_SIZE 64
#define CONFIG_MACHINE_L1_CACHE_SIZE (64 * 1024)
#define CONFIG_MACHINE_L2_CACHE_SIZE (256 * 1024)
#define CONFIG_MACHINE_L1_CACHE_LINE_SIZE 64
#define CONFIG_MACHINE_L2_CACHE_LINE_SIZE 64
#define CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION 1

/* __________________________________________________________________________________
 * TLB
 */

#define CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION 1

/* __________________________________________________________________________________
 * CPU
 */

#define CONFIG_MACHINE_CPU_FEATURES_INFORMATION_DESCRIPTION 1
#define CONFIG_MACHINE_CONFIG_MACHINE_PROCESSOR 1

/* __________________________________________________________________________________
 *
 */

#define CONFIG_GENERAL_STACK_PROTECTOR 1
#undef  STACK_SMASH
#define CONFIG_GENERAL_STACK_FRAME_POINTER 1
#define CONFIG_MM_PHYSMEMZONE_COLLECT_STATISTICS 1

/* __________________________________________________________________________________
 * Kernel options and tuning parameters
 */

#define CONFIG_KERNEL_MODULES 1
#define CONFIG_KERNEL_SYMBOLS 1
#define CONFIG_KERNEL_DEBUGGING 1
#define CONFIG_KERNEL_DEBUGGING_STACKTRACE 1
#define CONFIG_KERNEL_DEBUGGING_DWARF 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_FRAME 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_LINE 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_LOC 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_RANGES 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_ABBREV 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_ARANGES 1
#define CONFIG_KERNEL_DEBUGGING_DWARF_STR 1
#define CONFIG_KERNEL_DEBUGGING_EH_FRAME 1
#define CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE 1
#define CONFIG_SYMBOLS_LOCALS 1

/* __________________________________________________________________________________
 *
 */

#define CONFIG_CONTAINERS_COLLECT_STATISTICS 1
#define CONFIG_CONTAINERS_UNIT_TEST 1

/* __________________________________________________________________________________
 * Physical Page Allocator Parameters
 */

#define CONFIG_SYSTEM_NR_INITIAL_PAGEBLOCK_LEVELS 4
#define CONFIG_SYSTEM_NR_PAGEBLOCK_LEVELS 14

/* __________________________________________________________________________________
 * General System Parameters
 */

#define CONFIG_GENERAL_FUNCTION_TRACES 1
#define CONFIG_GENERAL_DEBUG_MESSAGES 1
#define CONFIG_GENERAL_DYNAMIC_DEBUG_MESSAGES 1
#define CONFIG_GENERAL_FUNCTION_PREPOST_CONDITIONS 1

/* __________________________________________________________________________________
 * Image Configuration
 */

#define CONFIG_GENERAL_LABEL "Sybsiloniix" /* The label */

/* __________________________________________________________________________________
 * Memory Management
 */

/* __________________________________________________________________________________
 * System Management BIOS (SMBIOS)
 */

#define CONFIG_SUBSYSTEM_SMBIOS 1

/* __________________________________________________________________________________
 * Intel Processors
 */

#define CONFIG_MACHINE_PROCESSOR_INTEL_ATOM 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_XEON 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_BROADWELL 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CANNONLAKE 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE2 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE_DUO 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I3 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I5 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I7 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE_I9 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_CORE_SOLO 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_HASWELL 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_ICELAKE 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_IVYBRIDGE 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PRESCOTT 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_SANDYBRIDGE 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_SILVERMONT 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_SKYLAKE 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_NEHALEM 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM2 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM3 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM3M 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM4 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM4M 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUM_M 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_PENTIUMPRO 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_I386 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_I486 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_I586 1
#define CONFIG_MACHINE_PROCESSOR_INTEL_I686 1

/* __________________________________________________________________________________
 * AMD Processors
 */

#define CONFIG_MACHINE_PROCESSOR_AMD_OPTERON 1
#define CONFIG_MACHINE_PROCESSOR_AMD_ATHLON 1
#define CONFIG_MACHINE_PROCESSOR_AMD_ATHLON_TBIRD 1
#define CONFIG_MACHINE_PROCESSOR_AMD_ATHLON64 1
#define CONFIG_MACHINE_PROCESSOR_AMD_K6 1
#define CONFIG_MACHINE_PROCESSOR_AMD_K6_2 1
#define CONFIG_MACHINE_PROCESSOR_AMD_K8 1

/* __________________________________________________________________________________
 * Advanced Configuration and Power Interface (ACPI) Configuration
 */

#define CONFIG_SUBSYSTEM_ACPI 1 /* Enable the ACPI subsystem */

/* __________________________________________________________________________________
 * Subsystems
 */

#define CONFIG_SUBSYSTEM_FDT 1
#define CONFIG_SUBSYSTEM_SCHED_ULE 1 /* ULE scheduler */
#define CONFIG_SUBSYSTEM_PREEMPTION 1 /* Enable kernel thread preemption */
#define CONFIG_SUBSYSTEM_INET 1 /* InterNETworking */
#define CONFIG_SUBSYSTEM_INET6 1 /* IPv6 communications protocols */
#define CONFIG_SUBSYSTEM_IPSEC 1 /* IP (v4/v6) security */
#define CONFIG_SUBSYSTEM_SCTP 1 /* Stream Control Transmission Protocol */
#define CONFIG_SUBSYSTEM_FFS 1 /* Berkeley Fast Filesystem */
#define CONFIG_SUBSYSTEM_SOFTUPDATES 1 /* Enable FFS soft updates support */
#define CONFIG_SUBSYSTEM_UFS_ACL 1 /* Support for access control lists */
#define CONFIG_SUBSYSTEM_UFS_DIRHASH 1 /* Improve performance on big directories */
#define CONFIG_SUBSYSTEM_UFS_GJOURNAL 1 /* Enable gjournal-based UFS journaling */
#define CONFIG_SUBSYSTEM_QUOTA 1 /* Enable disk quotas for UFS */
#define CONFIG_SUBSYSTEM_MD_ROOT 1 /* MD is a potential root device */
#define CONFIG_SUBSYSTEM_NFSCL 1 /* Network Filesystem Client */
#define CONFIG_SUBSYSTEM_NFSD 1 /* Network Filesystem Server */
#define CONFIG_SUBSYSTEM_NFSLOCKD 1 /* Network Lock Manager */
#define CONFIG_SUBSYSTEM_NFS_ROOT 1 /* NFS usable as root device */
#define CONFIG_SUBSYSTEM_MSDOSFS 1 /* MSDOS Filesystem */
#define CONFIG_SUBSYSTEM_CD9660 1 /* ISO 9660 Filesystem */
#define CONFIG_SUBSYSTEM_PROCFS 1 /* Process filesystem (requires PSEUDOFS) */
#define CONFIG_SUBSYSTEM_PSEUDOFS 1 /* Pseudo-filesystem framework */
#define CONFIG_SUBSYSTEM_GEOM_PART_APM 1 /* Apple Partition Maps. */
#define CONFIG_SUBSYSTEM_GEOM_PART_GPT 1 /* GUID Partition Tables. */
#define CONFIG_SUBSYSTEM_GEOM_LABEL 1 /* Provides labelization */
#define CONFIG_SUBSYSTEM_COMPAT_FREEBSD4 1 /* Keep this for a while */
#define CONFIG_SUBSYSTEM_COMPAT_FREEBSD5 1 /* Compatible with FreeBSD5 */
#define CONFIG_SUBSYSTEM_COMPAT_FREEBSD6 1 /* Compatible with FreeBSD6 */
#define CONFIG_SUBSYSTEM_COMPAT_FREEBSD7 1 /* Compatible with FreeBSD7 */
#define CONFIG_SUBSYSTEM_COMPAT_FREEBSD9 1 /* Compatible with FreeBSD9 */
#define CONFIG_SUBSYSTEM_COMPAT_FREEBSD10 1 /* Compatible with FreeBSD10 */
#define CONFIG_SUBSYSTEM_SCSI_DELAY 5000 /* Delay (in ms) before probing SCSI  */
#define CONFIG_SUBSYSTEM_KTRACE 1 /* ktrace(1) syscall trace support */
#define CONFIG_SUBSYSTEM_STACK 1 /* stack(9) support */
#define CONFIG_SUBSYSTEM_SYSVSHM 1 /* SYSV-style shared memory */
#define CONFIG_SUBSYSTEM_SYSVMSG 1 /* SYSV-style message queues */
#define CONFIG_SUBSYSTEM_SYSVSEM 1 /* SYSV-style semaphores */
#define CONFIG_SUBSYSTEM_HWPMC_HOOKS 1 /* Necessary kernel hooks for hwpmc(4) */
#define CONFIG_SUBSYSTEM_AUDIT 1 /* Security event auditing */
#define CONFIG_SUBSYSTEM_CAPABILITY_MODE 1 /* Capsicum capability mode */
#define CONFIG_SUBSYSTEM_CAPABILITIES 1 /* Capsicum capabilities */
#define CONFIG_SUBSYSTEM_MAC 1 /* TrustedBSD MAC Framework */
#define CONFIG_SUBSYSTEM_KDTRACE_HOOKS 1 /* Kernel DTrace hooks */
#define CONFIG_SUBSYSTEM_DDB_CTF 1 /* Kernel ELF linker loads CTF data */
#define CONFIG_SUBSYSTEM_INCLUDE_CONFIG_FILE 1 /* Include this file in kernel */
#define CONFIG_SUBSYSTEM_RACCT 1 /* Resource accounting framework */
#define CONFIG_SUBSYSTEM_RACCT_DEFAULT_TO_DISABLED 1 /* Set kern.racct.enable=0 by default */
#define CONFIG_SUBSYSTEM_RCTL 1 /* Resource limits */
#define CONFIG_SUBSYSTEM_KDB 1 /* Enable kernel debugger support. */
#define CONFIG_SUBSYSTEM_KDB_TRACE 1 /* Print a stack trace for a panic. */
#define CONFIG_SUBSYSTEM_DDB 1 /* Support DDB */
#define CONFIG_SUBSYSTEM_INVARIANTS 1 /* Enable calls of extra sanity checking */
#define CONFIG_SUBSYSTEM_INVARIANT_SUPPORT 1 /* Extra sanity checks of internal structures, required by INVARIANTS */
#define CONFIG_SUBSYSTEM_WITNESS 1 /* Enable checks to detect deadlocks and cycles */
#define CONFIG_SUBSYSTEM_WITNESS_SKIPSPIN 1 /* Don't run witness on spinlocks for speed */
#define CONFIG_SUBSYSTEM_MALLOC_DEBUG_MAXZONES 8 /* Separate malloc(9) zones */
#define CONFIG_SUBSYSTEM_SMP 1 /* Symmetric MultiProcessor Kernel */

/* __________________________________________________________________________________
 * Device drivers (/device-drivers/)
 */

#define CONFIG_BUS_cpufreq 1
#define CONFIG_BUS_pci 1
#define CONFIG_BUS_agp 1
#define CONFIG_BUS_ahci 1 /* AHCI-compatible SATA controllers */
#define CONFIG_BUS_ata 1 /* Legacy ATA/SATA controllers */
#define CONFIG_BUS_mvs 1 /* Marvell 88SX50XX/88SX60XX/88SX70XX/SoC SATA */
#define CONFIG_BUS_siis 1 /* SiliconImage SiI3124/SiI3132/SiI3531 SATA */

#define CONFIG_DEVICE_I2C 1
#define CONFIG_DEVICE_ethdriver 1
#undef  USB1_1_HOST_DRIVER
#define CONFIG_DEVICE_MODULE_realtek_ETH_driver 1 /* enable Realtek driver as a linkable module */
#define CONFIG_DEVICE_ahc 1 /* AHA2940 and onboard AIC7xxx devices */
#define CONFIG_DEVICE_AHC_ALLOW_MEMIO 1 /* Attempt to use memory mapped I/O */
#define CONFIG_DEVICE_AHC_REG_PRETTY_PRINT 1 /* Print register bitfields in debug */
#define CONFIG_DEVICE_isp 1 /* Qlogic family */
#define CONFIG_DEVICE_ispfw 1 /* Firmware module for Qlogic host adapters */
#define CONFIG_DEVICE_mpt 1 /* LSI-Logic MPT-Fusion */
#define CONFIG_DEVICE_mps 1 /* LSI-Logic MPT-Fusion 2 */
#define CONFIG_DEVICE_sym 1 /* NCR/Symbios/LSI Logic 53C8XX/53C1010/53C1510D */
#define CONFIG_DEVICE_scbus 1 /* SCSI bus (required for ATA/SCSI) */
#define CONFIG_DEVICE_da 1 /* Direct Access (disks) */
#define CONFIG_DEVICE_sa 1 /* Sequential Access (tape etc) */
#define CONFIG_DEVICE_cd 1 /* CD */
#define CONFIG_DEVICE_pass 1 /* Passthrough device (direct ATA/SCSI access) */
#define CONFIG_DEVICE_vt 1 /* Generic console driver (pulls in OF FB) */
#define CONFIG_DEVICE_kbdmux 1
#define CONFIG_DEVICE_scc 1
#define CONFIG_DEVICE_uart 1
#define CONFIG_DEVICE_uart_z8530 1
#define CONFIG_DEVICE_firewire 1 /* FireWire bus code */
#define CONFIG_DEVICE_sbp 1 /* SCSI over FireWire (Requires scbus and da) */
#define CONFIG_DEVICE_fwe 1 /* Ethernet over FireWire (non-standard!) */
#define CONFIG_DEVICE_miibus 1 /* MII bus support */
#define CONFIG_DEVICE_bge 1 /* Broadcom BCM570xx Gigabit Ethernet */
#define CONFIG_DEVICE_bm 1 /* Apple BMAC Ethernet */
#define CONFIG_DEVICE_gem 1 /* Sun GEM/Sun ERI/Apple GMAC */
#define CONFIG_DEVICE_dc 1 /* DEC/Intel 21143 and various workalikes */
#define CONFIG_DEVICE_fxp 1 /* Intel EtherExpress PRO/100B (82557, 82558) */
#define CONFIG_DEVICE_loop 1 /* Network loopback */
#define CONFIG_DEVICE_random 1 /* Entropy device */
#define CONFIG_DEVICE_ether 1 /* Ethernet support */
#define CONFIG_DEVICE_vlan 1 /* 802.1Q VLAN support */
#define CONFIG_DEVICE_tun 1 /* Packet tunnel. */
#define CONFIG_DEVICE_md 1 /* Memory "disks" */
#define CONFIG_DEVICE_ofwd 1 /* Open Firmware disks */
#define CONFIG_DEVICE_gif 1 /* IPv6 and IPv4 tunneling */
#define CONFIG_DEVICE_firmware 1 /* firmware assist module */
#define CONFIG_DEVICE_bpf 1 /* Berkeley packet filter */
#define CONFIG_DEVICE_USB_DEBUG 1 /* enable debug msgs */
#define CONFIG_DEVICE_uhci 1 /* UHCI PCI->USB interface */
#define CONFIG_DEVICE_ohci 1 /* OHCI PCI->USB interface */
#define CONFIG_DEVICE_ehci 1 /* EHCI PCI->USB interface */
#define CONFIG_DEVICE_usb 1 /* USB Bus (required) */
#define CONFIG_DEVICE_uhid 1 /* "Human Interface Devices" */
#define CONFIG_DEVICE_ukbd 1 /* Keyboard */
#define CONFIG_DEVICE_ulpt 1 /* Printer */
#define CONFIG_DEVICE_umass 1 /* Disks/Mass storage - Requires scbus and da0 */
#define CONFIG_DEVICE_ums 1 /* Mouse */
#define CONFIG_DEVICE_atp 1 /* Apple USB touchpad */
#define CONFIG_DEVICE_urio 1 /* Diamond Rio 500 MP3 player */
#define CONFIG_DEVICE_aue 1 /* ADMtek USB Ethernet */
#define CONFIG_DEVICE_axe 1 /* ASIX Electronics USB Ethernet */
#define CONFIG_DEVICE_cdce 1 /* Generic USB over Ethernet */
#define CONFIG_DEVICE_cue 1 /* CATC USB Ethernet */
#define CONFIG_DEVICE_kue 1 /* Kawasaki LSI USB Ethernet */
#define CONFIG_DEVICE_IEEE80211_SUPPORT_MESH mesh=1
#define CONFIG_DEVICE_AH_SUPPORT_AR5416 ah=1
#define CONFIG_DEVICE_iicbus 1 /* I2C bus code */
#define CONFIG_DEVICE_kiic 1 /* Keywest I2C */
#define CONFIG_DEVICE_ad7417 1 /* PowerMac7,2 temperature sensor */
#define CONFIG_DEVICE_adt746x 1 /* PowerBook5,8 temperature sensor */
#define CONFIG_DEVICE_ds1631 1 /* PowerMac11,2 temperature sensor */
#define CONFIG_DEVICE_ds1775 1 /* PowerMac7,2 temperature sensor */
#define CONFIG_DEVICE_fcu 1 /* Apple Fan Control Unit */
#define CONFIG_DEVICE_max6690 1 /* PowerMac7,2 temperature sensor */
#define CONFIG_DEVICE_powermac_nvram 1 /* Open Firmware configuration NVRAM */
#define CONFIG_DEVICE_smu 1 /* Apple System Management Unit */
#define CONFIG_DEVICE_adm1030 1 /* Apple G4 MDD fan controller */
#define CONFIG_DEVICE_atibl 1 /* ATI-based backlight driver for PowerBooks/iBooks */
#define CONFIG_DEVICE_nvbl 1 /* nVidia-based backlight driver for PowerBooks/iBooks */

/* __________________________________________________________________________________
 * Thread Scheduler Parameters
 */

#define CONFIG_THREAD_SCHEDULER_NR_PRIORITIES 3
#define CONFIG_SYSTEM_SCHEDULER_THREAD_DWRR
#define CONFIG_SYSTEM_SCHEDULER_RUNQUEUE_PRIORITY

/* __________________________________________________________________________________
 *
 */

#define CONFIG_DEVICE_adb 1
#define CONFIG_DEVICE_cuda 1
#define CONFIG_DEVICE_pmu 1
#define CONFIG_DEVICE_sound 1 /* Generic sound driver (required) */
#define CONFIG_DEVICE_snd_ai2s 1 /* Apple I2S audio */
#define CONFIG_DEVICE_snd_davbus 1 /* Apple DAVBUS audio */
#define CONFIG_DEVICE_snd_uaudio 1 /* USB Audio */
#define CONFIG_DEVICE_crypto 1 /* Required by IPSEC */
#define CONFIG_DEVICE_POWERMAC 1 /* NewWorld Apple PowerMacs */
#define CONFIG_DEVICE_PSIM 1 /* GDB PSIM ppc simulator */
#define CONFIG_DEVICE_MAMBO 1 /* IBM Mambo Full System Simulator */
#define CONFIG_DEVICE_PSERIES 1 /* PAPR-compliant systems */

/* ___________________________________________________________________________________________________ */
#endif /* __SYBSILONII_SYSTEM_CONFIGURATION_H__ */
