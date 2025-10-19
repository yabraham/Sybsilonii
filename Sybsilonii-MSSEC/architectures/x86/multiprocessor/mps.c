
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : architectures/x86/multiprocessor/mps.c                                         **
 **  Description : x86 multiple processor initialization and configuration code following the     **
 **                Intel® Multiprocessor Specification (MPS) specifications v1.4.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  From the Intel 64 and IA-32 “Architectures Software Developer's Manual” - Volume 3:          **
 **                                                                                               **
 **  The IA-32 architecture (beginning with the P6 family processors) defines a multiple-         **
 **  processor (MP) initialization protocol called the Multiprocessor Specification (MPS) V1.4.   **
 **  This specification defines the boot protocol to be used by IA-32 processors in multiple-     **
 **  processor systems. (Here, multiple processors is defined as two or more processors.)         **
 **  The MP initialization protocol has the following important features:                         **
 **                                                                                               **
 **  ○ It supports controlled booting of multiple processors without requiring dedicated system   **
 **    hardware.                                                                                  **
 **  ○ It allows hardware to initiate the booting of a system without the need for a dedicated    **
 **    signal or a predefined boot processor.                                                     **
 **  ○ It allows all IA-32 processors to be booted in the same manner, including those supporting **
 **    Intel® Hyper-Threading Technology (HTT).                                                   **
 **  ○ The MP initialization protocol also applies to MP systems using Intel 64 processors.       **
 **                                                                                               **
 **  The mechanism for carrying out the MP initialization protocol differs depending on the Intel **
 **  processor generations:                                                                       **
 **                                                                                               **
 **  ○ For P6 family or older processors supporting MP operations: The selection of the BSP and   **
 **    APs (see Section 8.4.1, “BSP and AP Processors”) is handled through arbitration on the     **
 **    APIC bus, using BIPI and FIPI messages. These processor generations have CPUID signatures  **
 **    of (family=06H, extended_model=0, model<=0DH), or family <06H. See Section 8.11.1,         **
 **    “Overview of the MP Initialization Process For P6 Family Processors” for a complete        **
 **    discussion of MP initialization for P6 family processors.                                  **
 **  ○ Early generations of IA processors with family 0FH - The selection of the BSP and APs (see **
 **    Section 8.4.1, “BSP and AP Processors”) is handled through arbitration on the system bus,  **
 **    using BIPI and FIPI messages (see Section 8.4.3, “MP Initialization Protocol Algorithm for **
 **    MP Systems”). These processor generations have CPUID signatures of family=0FH, model=0H,   **
 **    stepping<=09H.                                                                             **
 **  ○ Later generations of IA processors with family 0FH, and IA processors with system bus -    **
 **    The selection of the BSP and APs is handled through a special system bus cycle, without    **
 **    using BIPI and FIPI message arbitration (see Section 8.4.3, “MP Initialization Protocol    **
 **    Algorithm for MP Systems”). These processor generations have CPUID signatures of family=   **
 **    0FH with (model=0H, stepping>=0AH) or (model >0, all steppings); or family=06H,            **
 **    extended_model=0, model>=0EH.                                                              **
 **  ○ All other modern IA processor generations supporting MP operations: The selection of the   **
 **    BSP and APs in the system is handled by platform-specific arrangement of the combination   **
 **    of hardware, BIOS, and/or configuration input options. The basis of the selection mechani- **
 **    sm is similar to those of the Later generations of family 0FH and other Intel processor    **
 **    using system bus (see Section 8.4.3, “MP Initialization Protocol Algorithm for MP Syste-   **
 **    ms”). These processor generations have CPUID signatures of family=06H, extended_model>0.   **
 **                                                                                               **
 **  The MP configuration table contains explicit configuration information about APICs, process- **
 **  ors, buses, and interrupts.  The table consists of a header, followed by a number of entries **
 **  of various types.  The format and length of each entry depends on its type.                  **
 **                                                                                               **
 **                      .---------------------------------------------------------------.        **
 **                      :                                                               :        **
 **                      :                                                               :        **
 **                      :           Variable Number of Variable-Length Entries          :        **
 **                      :                                                               :        **
 **                      :_______________________________________________________________:        **
 **   Floating Pointer   |                                                               |        **
 **      Structure _.    |                                               .---------------|        **
 **                 |    |       Entry 2 (Length depends on Entry Type)  :               |        **
 **                 |    |                                               :  Entry Type   |        **
 **                 |    |_______________________________________________.---------------|        **
 **                 |    |                                                               |        **
 **                 |    |       Entry 1 (Length depends on Entry Type)  .--------------.|        **
 **                 |    |                                               :  Entry Type   |        **
 **                 |    |_______________________________________________.---------------|        **
 **                 |    |                                                               |        **
 **                 |    |                     Fixed-Length Header                       |        **
 **                 |    |                                                               |        **
 **                 \--> ._______________________________________________________________.        **
 **                                                                                               **
 **  The MPS defines a `MP floating pointer structure' which is a memory blocks containing the    **
 **  physical base address of the MP configuration table.                                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual” and     **
 **  version 1.4 of the Intel MPS:                                                                **
 **    Intel MultiProcessor Specification version 1.4 (May 1997).                                 **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The Intel MultiProcessor Specification v1.4 covers PC/AT-compatible MP platform designs bas- **
 **  ed on Intel processor architectures and Advanced Programmable Interrupt Controller (APIC)    **
 **  architectures.                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/multiprocessor/mps.h>
#include <architecture/machine/mmu.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/delay.h>
#include <architecture/machine/bus.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/apics/ioapic.h>
#include <architecture/machine/apics/lapic.h>
#include <architecture/machine/apics/x2apic.h>
#include <architecture/machine/timers/timer_APIC.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <system/parameters.h>
#include <boot/boot_print.h>
#include <locale/symbols.h>
#include <memory-management/translation.h>
#include <debug/debug_trace_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define DEBUG_LOG_PREFIX	"x86_iMPS"

#define BOOT_PRINTF_PREFIX_iMPS	"x86_iMPS"
#define BOOT_PRINTF_PREFIX_iMPSv	"x86_iMPSv1.%u"
#define BOOT_PRF_iMPS_CONT			" : "

#define BOOT_iMPS_ERROR_MESSAGE_SKIP(_status, _msg, ...)																			\
	BOOT_PRINTF_ERROR_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, " -> (Skipping this entry)", iMPS, __VA_ARGS__)

#define BOOT_iMPS_ERROR_MESSAGE(_msg, ...)					\
	BOOT_PRINTF_ERROR_FORMAT_SUBSYS(_msg, iMPS, __VA_ARGS__)

#define BOOT_iMPS_WARNING_MESSAGE_SKIP(_status, _msg, ...)																			\
	BOOT_PRINTF_WARNING_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, " -> (Skipping this entry)", iMPS, __VA_ARGS__)

#define BOOT_iMPS_WARNING_MESSAGE(_msg, ...)				\
	BOOT_PRINTF_WARNING_FORMAT_SUBSYS(_msg, iMPS, __VA_ARGS__)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static const char *const MPS_IRQ_Type_to_String[] =
	{
		[__x86_MPS_IOINTR_INT] 		= "INT",
		[__x86_MPS_IOINTR_NMI] 		= "NMI",
		[__x86_MPS_IOINTR_SMI]		= "SMI",
		[__x86_MPS_IOINTR_EXTINT]	= "ExtINT",
	 };

static const char *const MPS_IRQ_Polarity_to_String[] =
	{
		[__x86_MPS_IOINTR_POLARITY_BUS] 		= "Bus",
		[__x86_MPS_IOINTR_POLARITY_ACTHI] 	= "ActHi",
		[__x86_MPS_IOINTR_POLARITY_ACTLOW]	= "ActLow",
		[2] 											= "RES",
	 };

static const char *const MPS_IRQ_Trigger_to_String[] =
	{
		[__x86_MPS_IOINTR_TRIGGER_BUS] 	= "Bus",
		[__x86_MPS_IOINTR_TRIGGER_EDGE]	= "Edge",
		[__x86_MPS_IOINTR_TRIGGER_LEVEL]	= "Level",
		[2] 										= "RES",
	 };

static const char *const MPS_AddrType_to_String[] =
	{
		[__x86_MPS_ADDRTYPE_IO] 		= "I/O",
		[__x86_MPS_ADDRTYPE_MEMORY]	= "Memory",
		[__x86_MPS_ADDRTYPE_PREFETCH]	= "Prefetch",
	 };

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void mps_map_bios_area (phys_addr_t physaddr, size_t len);
static inline void mps_unmap_bios_area (phys_addr_t physaddr, size_t len);
static inline phys_addr_t bios_ebda_physptr (void);

static int mps_checksum (const void* p, size_t length);

/* Attach discovered objects to the system */
static status_t attach_processor (const __arch_x86_MPS_mpc_processor_entry_t* cpu_spec, unsigned int entry_idx, const __arch_x86_MPS_conftable_header_t* mp_conftable);
static status_t attach_ioapic (const __arch_x86_MPS_mpc_ioapic_entry_t* ioapic_spec, unsigned int entry_idx);
static status_t attach_bus (const __arch_x86_MPS_mpc_bus_entry_t* bus_spec, unsigned int entry_idx);
static status_t attach_io_interrupt_source (const __arch_x86_MPS_mpc_iointsrc_entry_t* iointsrc_spec, unsigned int entry_idx);
static status_t attach_local_interrupt_source (const __arch_x86_MPS_mpc_lintsrc_entry_t* lintsrc_spec, unsigned int entry_idx);

/* Standard entries */
static void parse_processor_entry (const __arch_x86_MPS_mpc_processor_entry_t* cpu_entry, __arch_x86_cpu_t* cpu, const __arch_x86_MPS_conftable_header_t* mp_conftable);
static void parse_ioapic_entry (const __arch_x86_MPS_mpc_ioapic_entry_t* ioapic_entry, __arch_x86_ioapic_t* ioapic);
static void parse_bus_entry (const __arch_x86_MPS_mpc_bus_entry_t* bus_entry, __arch_x86_bus_t* bus);
static void parse_iointsrc_entry (const __arch_x86_MPS_mpc_iointsrc_entry_t* iointsrc_entry, __arch_x86_interrupt_t* intr);
static void parse_local_intsrc_entry (const __arch_x86_MPS_mpc_lintsrc_entry_t* lintsrc_entry, __arch_x86_interrupt_t* intr);

/* Extended entries */
static void parse_sys_addrspace_mapping_entry (const __arch_x86_MPS_sys_addrspace_mapping_entry_t* ext_entry);
static void parse_bus_hierarchy_desc_entry (const __arch_x86_MPS_bus_hier_desc_entry_t* ext_entry);
static void parse_compat_bus_addrspace_modifier_entry (const __arch_x86_MPS_compat_bus_addrspace_modifier_t* ext_entry);

/* Default configuration entries */
static void mps_construct_default_processor_entry (int defconf_code, __arch_x86_MPS_mpc_processor_entry_t* def_cpu_entry);
static void mps_construct_default_bus_entry (int defconf_code, __arch_x86_MPS_mpc_bus_entry_t* def_bus_entry);
static void mps_construct_default_ioapic_entry (int defconf_code, __arch_x86_MPS_mpc_ioapic_entry_t* def_ioapic_entry);
static void mps_construct_default_iointsrc_entry (int defconf_code, __arch_x86_MPS_mpc_iointsrc_entry_t* def_iointsrc_entry);
static void mps_construct_default_local_intsrc_entry (int defconf_code, __arch_x86_MPS_mpc_lintsrc_entry_t* def_lintsrc_entry);

/* Print entries */
static inline void print_processor_entry (const __arch_x86_MPS_mpc_processor_entry_t* cpu_entry, uint8_t spec);
static inline void print_ioapic_entry (const __arch_x86_MPS_mpc_ioapic_entry_t* ioapic_entry, uint8_t spec);
static inline void print_bus_entry (const __arch_x86_MPS_mpc_bus_entry_t* bus_entry, uint8_t spec);
static inline void print_iointsrc_entry (const __arch_x86_MPS_mpc_iointsrc_entry_t* iointsrc_entry, uint8_t spec);
static inline void print_local_intsrc_entry (const __arch_x86_MPS_mpc_lintsrc_entry_t* lintsrc_entry, uint8_t spec);
static inline void print_sys_addrspace_mapping_entry (const __arch_x86_MPS_sys_addrspace_mapping_entry_t* addrspace_entry, uint8_t spec);
static inline void print_bus_hierarchy_desc_entry (const __arch_x86_MPS_bus_hier_desc_entry_t* bushier_entry, uint8_t spec);
static inline void print_compat_bus_addrspace_modifier_entry (const __arch_x86_MPS_compat_bus_addrspace_modifier_t* busaddrspace_entry, uint8_t spec);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_MPS_probe
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Probe the x86 system for support of the Intel MPS version 1.1 or version 1.4 MP.
 **************************************************************************************************************/

extern bool
 __arch_x86_MPS_probe (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	const __arch_x86_MPS_floating_pointer_t* mpflp = NULL;
	phys_addr_t mpfl_physaddr;

	boot_puts_normal(BOOT_PRF_PREFIX(iMPS) __CONSOLE_ANSI_SEQ_C_BRYELLOW "Scanning the system for Intel" __encoding_symbol_REGISTERED " MPS v1.1/4 multiprocessor hardware support:" __CONSOLE_ANSI_SEQ_RESET);
	boot_puts_verbose(__CONSOLE_ENDL);

	mps_map_bios_area(0, 640 * 1024);
	mps_map_bios_area(0xF0000, 0x10000);

	do {

		/*
		 * Scan the system for MPS v1.1/4 Floating Pointer (MPF) Structure which designates MPS-compliant system.
		 * According to the spec the search for the MPF structure should be at those physmem areas:
		 *  1. The first 1KiB of the system base 640KiB memory [0, 0x400).
		 *  2. The last 1KiB of the system base 640KiB memory [0x9FC00, 0xA0000).
		 *  3. The BIOS ROM address space between 0xF0000 and 0x0FFFFF.
		 *  4. The first 1KiB of the Extended BIOS Data Area (EBDA).
		 */

		/* Intel MPS v1.1/4: "In the first kilobyte of the EBDA" */
		boot_puts_verbose(BOOT_PRF_PREFIX(iMPS) BOOT_PRF_iMPS_CONT "Searching the first 1KiB of the system 640KiB base memory... ");
		mpflp = __arch_x86_mps_search_floating_pointer(0, 1024, false, &mpfl_physaddr);

		if ( mpflp != NULL )
			break;

		/* Intel MPS v1.1/4: "Within the last kilobyte of base system 640Kib memory" */
		boot_puts_verbose("Not found. " __CONSOLE_ENDL);
		boot_puts_verbose(BOOT_PRF_PREFIX(iMPS) BOOT_PRF_iMPS_CONT "Searching the last 1KiB of the system 640KiB base memory... ");
		mpflp = __arch_x86_mps_search_floating_pointer(639 * 1024, 1024, false, &mpfl_physaddr);

		if ( mpflp != NULL )
			break;

		/* Intel MPS v1.1/4: "In the BIOS ROM address space between 0xF0000 and 0xFFFFF" */
		boot_puts_verbose("Not found. " __CONSOLE_ENDL);
		boot_puts_verbose(BOOT_PRF_PREFIX(iMPS) BOOT_PRF_iMPS_CONT "Searching the BIOS ROM address space between 000F:0000h and 000F:FFFFh... ");
		mpflp = __arch_x86_mps_search_floating_pointer(0xF0000, 0x10000, false, &mpfl_physaddr);

		if ( mpflp != NULL )
			break;

		/*
		 * Intel MPS v1.1/4:
		 * "The exact starting address of the EBDA segment for EISA or MCA systems can be found in a twobyte
		 * location (40:0Eh) of the BIOS data area."
		 */
		boot_puts_verbose("Not found. " __CONSOLE_ENDL);
		boot_puts_verbose(BOOT_PRF_PREFIX(iMPS) BOOT_PRF_iMPS_CONT "Searching the BIOS EBDA segment 40:0Eh... ");
		const phys_addr_t bios_ebda = bios_ebda_physptr();
		mpflp = __arch_x86_mps_search_floating_pointer(bios_ebda, 1024, false, &mpfl_physaddr);

	} while (0);

	if ( mpflp == NULL ) {
		mps_unmap_bios_area (0xF0000, 0x10000);
		mps_unmap_bios_area (0, 640 * 1024);
		boot_puts_normal("Not found. " __CONSOLE_ENDL);
		boot_puts_normal(BOOT_PRF_PREFIX(iMPS) "This system is not compliant with Intel" __encoding_symbol_REGISTERED " MPS v1.1/4: Skipping initialization and configuration." __CONSOLE_ENDL);
		return false;
	}

	boot_printf_verbose("Found! (MPFPS is at %'pas)", mpfl_physaddr);
	boot_puts_normal(__CONSOLE_ENDL);

	bool mps_is_valid = false;

	do {

		const int mps_chksum = mps_checksum(mpflp, mpflp->length * 16);

		if ( mps_chksum != 0 ) {
			boot_printf_error(BOOT_iMPS_ERROR_MESSAGE("iMPS: Bad MPS Floating Pointer checksum (expected 0, got 0x%x) !",
																	mps_chksum));
			break;
		}

		if ( mpflp->specification != 0x1 && mpflp->specification != 0x4 ) {
			boot_printf_error(BOOT_iMPS_ERROR_MESSAGE("iMPS: Invalid MP specification 1.%u (expected either v1.1 or v1.4) !",
																	 mpflp->specification));
			break;
		}

		if ( mpflp->length != 1 ) {
			boot_printf_error(BOOT_iMPS_ERROR_MESSAGE("iMPS: Invalid MPS Floating Pointer length of %u byte (expected 1 byte) !",
																	mpflp->length));
			break;
		}

		mps_is_valid = true;

	} while ( 0 );

	if ( unlikely ( !mps_is_valid ) ) {
		mps_unmap_bios_area (0xF0000, 0x10000);
		mps_unmap_bios_area (0, 640 * 1024);
		boot_puts_normal(BOOT_PRF_PREFIX(iMPS) "This system is NOT compliant with Intel" __encoding_symbol_REGISTERED " MPS v1.1/4 (due to error and/or corruption)." __CONSOLE_ENDL);
		return false;
	}

	bool default_config = false;

	/*
	 * If the MPS configuration table does not exist, the operating system configures the multiprocessor setup
	 * using a default system configuration indicated by the default configuration bits of the MPS feature
	 * information bytes. In this case, only two processors and one I/O APIC exist in the system; both
	 * processors have the same type and features.
	 */

	if ( mpflp->physaddr == 0 ) {
		default_config = true;
		boot_printf_normal(BOOT_PRF_PREFIX(iMPS) __CONSOLE_ANSI_SEQ_C_BRWHITE "This system is compliant with Intel" __encoding_symbol_REGISTERED " MPS v1.%u " __CONSOLE_ANSI_SEQ_RESET "(using default MP configuration code #%u)." __CONSOLE_ENDL,
								mpflp->specification, mpflp->feature_byte1);
	} else {
		if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE )
			boot_printf_normal(BOOT_PRF_PREFIX(iMPS) __CONSOLE_ANSI_SEQ_C_BRWHITE "This system is compliant with Intel" __encoding_symbol_REGISTERED " MPS version 1.%u " __CONSOLE_ANSI_SEQ_RESET "(MP config table is at %'pas)" __CONSOLE_ENDL,
									 mpflp->specification, mpflp->physaddr);
		else
			boot_printf_normal(BOOT_PRF_PREFIX(iMPS) __CONSOLE_ANSI_SEQ_C_BRWHITE "This system is compliant with Intel" __encoding_symbol_REGISTERED " MPS version 1.%u " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
									 mpflp->specification);
	}

	const __arch_x86_MPS_conftable_header_t *const mp_conftable = __x86_mm_phys_to_virt_addr(mpflp->physaddr);

	boot_printf_normal(BOOT_PRF_PREFIX(iMPSv) __CONSOLE_ANSI_SEQ_RESET "System information: "
							__CONSOLE_ANSI_SEQ_UNDERLINE "OEM ID: %.7s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_UNDERLINE "Product ID: %.12s"
							__CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL, mp_conftable->specification, mp_conftable->oem_id, mp_conftable->product_id);

	if ( mpflp->feature_byte2 & __x86_MPS_FEATURE2_IMCR )
		boot_printf_normal(BOOT_PRF_PREFIX(iMPSv) __CONSOLE_ANSI_SEQ_RESET "The System APIC is running in " __CONSOLE_ANSI_SEQ_UNDERLINE "PIC" __CONSOLE_ANSI_SEQ_RESET " mode." __CONSOLE_ENDL,
								 mpflp->specification);
	else
		boot_printf_normal(BOOT_PRF_PREFIX(iMPSv) __CONSOLE_ANSI_SEQ_RESET "The System APIC is running in " __CONSOLE_ANSI_SEQ_UNDERLINE "Virtual Wire" __CONSOLE_ANSI_SEQ_RESET " mode." __CONSOLE_ENDL,
								 mpflp->specification);

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Local APIC MMIO address space is located at physical address " __CONSOLE_ANSI_SEQ_UNDERLINE "%'pas" __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,
							  mp_conftable->specification, mp_conftable->lapic_mmio_physaddr);

	if ( !default_config ) {

		/* Parse the MPS configuration table and enumerate components into the system. */
		__arch_x86_mps_enumerate_config_table(mp_conftable);

		const __arch_x86_MPS_extconftbl_header_t mp_extconftable = {
			.base = (__arch_x86_MPS_extconftbl_entry_t*) __x86_mm_phys_to_virt_addr(mpflp->physaddr + mp_conftable->length),
			.length = mp_conftable->extended_table_len,
			.specification = mp_conftable->specification
		};

		/* Parse the MPS extended configuration table and enumerate components into the system. */
		__arch_x86_mps_enumerate_extended_config_table(&mp_extconftable);

	} else { /* default_config */
		const int defconf_code = mpflp->feature_byte1;
		__arch_x86_mps_enumerate_default_configuration(defconf_code);
	}

	mps_unmap_bios_area(0xF0000, 0x10000);
	mps_unmap_bios_area(0, 640 * 1024);

	return true;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : __arch_x86_mps_search_floating_pointer
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Search the given physical address range [@start_addr, @start_addr+@len) for the MP Floating Pointer
 *                 Structure, as per the MPS, containing the physical pointer to the MP configuration table.
 **********************************************************************************************************************/

extern const __arch_x86_MPS_floating_pointer_t*
 __arch_x86_mps_search_floating_pointer (const phys_addr_t start_addr, const size_t len, bool heuristic,
													  phys_addr_t* mpsflp_physaddr)
{
	debug_printf_function_trace("start_addr=%pa,len=%lu,heuristic=%d,mpsflp_physaddr=%p", start_addr, len, heuristic, mpsflp_physaddr);

	function_precondition ( len >= sizeof(__arch_x86_MPS_floating_pointer_t) );

	const __arch_x86_MPS_floating_pointer_t* mpsflp = NULL;
	const uint8_t *const start = __x86_mm_phys_to_virt_addr(start_addr);

	if ( heuristic ) {

		for ( uint32_t offset = 0; offset < len; offset += 16 ) {

			const uint8_t *const cursor = start + offset;
			const uint32_t signature = * (uint32_t*) cursor;

			if ( signature == __x86_MPS_FLOATING_POINTER_SIGNATURE ) {
				if ( mps_checksum(cursor, 16) == 0 ) {
					mpsflp = (__arch_x86_MPS_floating_pointer_t*) cursor;
					if ( mpsflp->specification == 1 || mpsflp->specification == 4 ) {
						if ( mpsflp->length == 1 ) {
							if ( mpsflp_physaddr != NULL )
								*mpsflp_physaddr = start_addr + (cursor - start);
							return mpsflp;
						}
					}
				}
			}
		}
	} else { /* !heuristic */

		for ( uint32_t offset = 0; offset < len; offset += 16 ) {

			const uint8_t *const cursor = start + offset;
			const uint32_t signature = * (uint32_t*) cursor;

			if ( signature == __x86_MPS_FLOATING_POINTER_SIGNATURE ) {
				mpsflp = (__arch_x86_MPS_floating_pointer_t*) cursor;
				if ( mpsflp_physaddr != NULL )
					*mpsflp_physaddr = start_addr + (cursor - start);
				return mpsflp;
			}
		}
	}

	return mpsflp;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_mps_enumerate_config_table
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse the MPS Configuration Table @table and enumerate the entries into the kernel.
 **************************************************************************************************************/

extern void
__arch_x86_mps_enumerate_config_table (const __arch_x86_MPS_conftable_header_t *const table)
{
	debug_printf_function_trace("table=%p", table);

	function_precondition ( table != NULL );

	debug_printf_trace("The MPS entries table is based at physical address %pa.", mm_virt_to_phys_addr(table));

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Enumerating the MPS configuration table entries at %'pap... " __CONSOLE_ENDL,
							  table->specification, mm_virt_to_phys_addr(table));

	/* the following is for grouping the MPS configuration table by entry type instead of
	 * the (arbitrarily?) grouping by the BIOS firmware. */

	static const __x86_MPCTbl_Entry_Type_t parsing_order[] = {
		__x86_MPCTbl_Entry_Processor,
		__x86_MPCTbl_Entry_IOAPIC,
		__x86_MPCTbl_Entry_SysINTSrc,
		__x86_MPCTbl_Entry_Bus,
		__x86_MPCTbl_Entry_BusINTSrc,
	};

	for ( unsigned int order_i = 0; order_i < array_capacity(parsing_order); ++order_i ) {

		const __x86_MPCTbl_Entry_Type_t curr_entry_type = parsing_order[order_i];

		/*
		 * A variable number of variable length entries follow the header of the MP configuration table.
		 * The first byte of each entry identifies the entry type. Each entry type has a known, fixed length.
		 * The total length of the MP configuration table depends upon the configuration of the system.
		 */

		const unsigned char* entry_table = (unsigned char*)table + sizeof(__arch_x86_MPS_conftable_header_t);
		const size_t nr_entries = table->entry_count;

		for ( unsigned long entry_idx = 0; entry_idx < nr_entries; ++entry_idx ) {

			debug_printf_trace("Parsing MP configuration entry #%u at physical address %pas... ",
									 entry_idx, mm_virt_to_phys_addr(entry_table));

			const __x86_MPCTbl_Entry_Type_t entry_type = entry_table[0];

			switch ( entry_type ) {

			case __x86_MPCTbl_Entry_Processor: {
					const __arch_x86_MPS_mpc_processor_entry_t *const cpu_entry = (void*) entry_table;
					if ( curr_entry_type == __x86_MPCTbl_Entry_Processor ) {
						print_processor_entry(cpu_entry, table->specification);
						attach_processor(cpu_entry, entry_idx, table);
					}
					entry_table += sizeof(__arch_x86_MPS_mpc_processor_entry_t);
					break;
				}

			case __x86_MPCTbl_Entry_IOAPIC: {
					const __arch_x86_MPS_mpc_ioapic_entry_t *const ioapic_entry = (void*) entry_table;
					if ( curr_entry_type == __x86_MPCTbl_Entry_IOAPIC ) {
						print_ioapic_entry(ioapic_entry, table->specification);
						attach_ioapic(ioapic_entry, entry_idx);
					}
					entry_table += sizeof(__arch_x86_MPS_mpc_ioapic_entry_t);
				}
				break;

			case __x86_MPCTbl_Entry_Bus: {
					const __arch_x86_MPS_mpc_bus_entry_t *const bus_entry = (void*) entry_table;
					if ( curr_entry_type == __x86_MPCTbl_Entry_Bus ) {
						print_bus_entry(bus_entry, table->specification);
						attach_bus(bus_entry, entry_idx);
					}
					entry_table += sizeof(__arch_x86_MPS_mpc_bus_entry_t);
				}
				break;

			case __x86_MPCTbl_Entry_BusINTSrc: {
					const __arch_x86_MPS_mpc_iointsrc_entry_t *const iointsrc_entry = (void*) entry_table;
					if ( curr_entry_type == __x86_MPCTbl_Entry_BusINTSrc ) {
						print_iointsrc_entry(iointsrc_entry, table->specification);
						attach_io_interrupt_source(iointsrc_entry, entry_idx);
					}
					entry_table += sizeof(__arch_x86_MPS_mpc_iointsrc_entry_t);
				}
				break;

			case __x86_MPCTbl_Entry_SysINTSrc: {
					const __arch_x86_MPS_mpc_lintsrc_entry_t *const lintsrc_entry = (void*) entry_table;
					if ( curr_entry_type == __x86_MPCTbl_Entry_SysINTSrc ) {
						attach_local_interrupt_source(lintsrc_entry, entry_idx);
						print_local_intsrc_entry(lintsrc_entry, table->specification);
					}
					entry_table += sizeof(__arch_x86_MPS_mpc_lintsrc_entry_t);
				}
				break;

			default:
				boot_printf_warning(BOOT_PRF_PREFIX(iMPSv) "WARNING: Unrecognized the entry type 0x%x at index #%u. " __CONSOLE_ENDL,
										  table->specification, entry_type, entry_idx);
				break;

			} /* switch */

		} /* for */

	} /* while */

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "DONE: Completed the enumeration of the MPS configuration table. " __CONSOLE_ENDL,
							  table->specification);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_mps_enumerate_extended_config_table
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Read the MPS Extended MP Configuration Table @table and enumerate the entries into the
 *                 system.
 **************************************************************************************************************/

extern void
__arch_x86_mps_enumerate_extended_config_table (const __arch_x86_MPS_extconftbl_header_t *const ext_table)
{
	debug_printf_function_trace("ext_table=%p", ext_table);

	function_precondition ( ext_table != NULL );

	debug_printf_trace("The MPS extended entries table is based at physical address %pa.", mm_virt_to_phys_addr(ext_table));

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Enumerating the MPS extended configuration table entries at %'pap... " __CONSOLE_ENDL,
							  ext_table->specification, mm_virt_to_phys_addr(ext_table));

	__x86_MPCTbl_Ext_Entry_Type_t curr_ext_entry_type = __x86_MPS_ExtTbl_Entry_AddrSpcMapping;

	while ( curr_ext_entry_type <= __x86_MPS_ExtTbl_Entry_CompatBusAddr ) {

		/*
		 * A variable number of variable length entries follow the header of the MP extended configuration table.
		 * The first byte of each entry identifies the extended entry type. Unlike the standard MP configuration table
		 * entry, each extended entry encodes its own length.
		 */

		const unsigned char* ext_entry_table = (unsigned char*) ext_table->base;
		const size_t nr_entries = ext_table->length;

		for ( unsigned long entry_idx = 0; entry_idx < nr_entries; ++entry_idx ) {

			debug_printf_trace("Parsing MP extended configuration entry #%u at physical address %pas... ",
									 entry_idx, mm_virt_to_phys_addr(ext_entry_table));

			const uint8_t ext_entry_type = ext_entry_table[0];
			const __arch_x86_MPS_extconftbl_entry_t *const ext_generic_entry = (void*) ext_entry_table;

			if ( ext_entry_type != curr_ext_entry_type ) {
				ext_entry_table += ext_generic_entry->entry_length;
				continue;
			}

			switch ( ext_entry_type ) {

			case __x86_MPS_ExtTbl_Entry_AddrSpcMapping: {
					const __arch_x86_MPS_sys_addrspace_mapping_entry_t *const iointsrc_entry = (void*) ext_generic_entry;
					print_sys_addrspace_mapping_entry(iointsrc_entry, ext_table->specification);
					parse_sys_addrspace_mapping_entry(iointsrc_entry);
				}
				break;

			case __x86_MPS_ExtTbl_Entry_BusHierDesc: {
				const __arch_x86_MPS_bus_hier_desc_entry_t *const bushier_entry = (void*) ext_generic_entry;
				print_bus_hierarchy_desc_entry(bushier_entry, ext_table->specification);
				parse_bus_hierarchy_desc_entry(bushier_entry);
			}
			break;

			case __x86_MPS_ExtTbl_Entry_CompatBusAddr: {
				const __arch_x86_MPS_compat_bus_addrspace_modifier_t *const busaddrspace_entry = (void*) ext_generic_entry;
				print_compat_bus_addrspace_modifier_entry(busaddrspace_entry, ext_table->specification);
				parse_compat_bus_addrspace_modifier_entry(busaddrspace_entry);
			}
			break;

			default:
				boot_printf_warning(BOOT_PRF_PREFIX(iMPSv) "WARNING: Unrecognized the extended entry type 0x%x at index #%u." __CONSOLE_ENDL,
										  ext_table->specification, ext_entry_type, entry_idx);
				break;

			} /* switch */

			ext_entry_table += ext_generic_entry->entry_length;

		} /* for */

		curr_ext_entry_type++;

	} /* while */

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "DONE: Completed the enumeration of the MPS extended configuration table. " __CONSOLE_ENDL,
							  ext_table->specification);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_mps_enumerate_default_configuration
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Create a default MP configuration based on the MPS default configuration code @defconf_code.
 **************************************************************************************************************/

extern void
__arch_x86_mps_enumerate_default_configuration (const int defconf_code)
{
	debug_printf_function_trace("defconf_code=%d", defconf_code);

	/*
	 * As per the MPSv1.1/4:
	 * The MP specification defines several default MP system configurations. The purpose of these
	 * defaults is to simplify BIOS design. If a system conforms to one of the default configurations, the
	 * BIOS will not need to provide the MP configuration table. The operating system will have the
	 * default MP configuration table predefined internally.
	 *
	 * The system must meet the following basic criteria under default MP configuration:

	 * 1. The system supports two processors.
	 * 2. Both processors must execute the common Intel® architecture instruction set.
	 * 3. The local APICs are located at base memory address 0FEE0_0000h.
	 * 4. The local APIC IDs are assigned consecutively by hardware starting from zero.
	 * 5. An I/O APIC is present at base memory address 0FEC0_0000h.
	 * 6. Either PIC Mode or Virtual Wire Mode is implemented as the power-on default interrupt mode.
	 */

	__arch_x86_MPS_mpc_processor_entry_t	def_processor	= { .entry_type = __x86_MPCTbl_Entry_Processor, };
	__arch_x86_MPS_mpc_bus_entry_t			def_bus			= { .entry_type = __x86_MPCTbl_Entry_Bus, };
	__arch_x86_MPS_mpc_ioapic_entry_t		def_ioapic		= { .entry_type = __x86_MPCTbl_Entry_IOAPIC, };
	__arch_x86_MPS_mpc_iointsrc_entry_t		def_iointsrc	= { .entry_type = __x86_MPCTbl_Entry_BusINTSrc, };
	__arch_x86_MPS_mpc_lintsrc_entry_t		def_lintsrc		= { .entry_type = __x86_MPCTbl_Entry_SysINTSrc, };

	__sys_system_parameters.architecture_parameters.local_apic_physaddr = __x86_MPS_LAPIC_DEFAULT_PHYSADDR;

	/* Construct the two default processor entries. */
	mps_construct_default_processor_entry(defconf_code, &def_processor);

	/* Construct one or two default bus entries. */
	mps_construct_default_bus_entry(defconf_code, &def_bus);

	/* Construct the default I/O APIC entry. */
	mps_construct_default_ioapic_entry(defconf_code, &def_ioapic);

	/* Construct the default I/O interrupt source entry. */
	mps_construct_default_iointsrc_entry(defconf_code, &def_iointsrc);

	/* Construct the default local interrupt source entry. */
	mps_construct_default_local_intsrc_entry(defconf_code, &def_lintsrc);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_processor_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS Processor entry @cpu_entry and add a processor descriptor to the kernel.
 **************************************************************************************************************/

static void
parse_processor_entry (const __arch_x86_MPS_mpc_processor_entry_t* entry, __arch_x86_cpu_t *const cpu,
							  const __arch_x86_MPS_conftable_header_t *const mp_conftable)
{
	debug_printf_function_trace("entry=%p,cpu=%p,mp_conftable=%p", entry, cpu, mp_conftable);

	function_precondition ( entry != NULL );
	function_precondition ( cpu != NULL );
	function_precondition ( cpu->local_apic != NULL );
	function_precondition ( mp_conftable != NULL );

	function_precondition ( (!(entry->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_BP) && cpu != NULL)
									|| (entry->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_BP) );

	cpu->enabled = entry->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_EN;
	cpu->role = (entry->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_BP) ? __arch_x86_CPU_BSP : __arch_x86_CPU_AP;

	cpu->local_apic->apic_Version = entry->lapic_version;
	cpu->local_apic->apic_ID = entry->lapic_id;

	cpu->information.version.stepping_id = __x86_MPS_PROCESSOR_STEPPING(entry->cpu_signature);
	cpu->information.version.family_id = __x86_MPS_PROCESSOR_FAMILY(entry->cpu_signature);
	cpu->information.version.model_id = __x86_MPS_PROCESSOR_MODEL(entry->cpu_signature);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_bus_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS Bus entry @bus_entry and add a bus descriptor to the kernel.
 **************************************************************************************************************/

static void
parse_bus_entry (const __arch_x86_MPS_mpc_bus_entry_t* entry, __arch_x86_bus_t *const bus)
{
	debug_printf_function_trace("entry=%p,bus=%p", entry, bus);

	/* From Intel MPS v1.1/4:
	 * Bus entries identify the kinds of buses in the system. Because there may be more than one bus in a
	 * system, each bus is assigned a unique bus ID number by the BIOS. The bus ID number is used by
	 * the operating system to associate interrupt lines with specific buses.
	*/

	function_precondition ( entry != NULL );
	function_precondition ( bus != NULL );

//	bus->id		= entry->bus_id;
//	bus->type	= entry->bus_type;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_ioapic_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse an I/O APIC entry @ioapic_entry and add a I/O APIC descriptor to the kernel.
 **************************************************************************************************************/

static void
parse_ioapic_entry (const __arch_x86_MPS_mpc_ioapic_entry_t* entry, __arch_x86_ioapic_t *const ioapic)
{
	debug_printf_function_trace("entry=%p,ioapic=%p", entry, ioapic);

	function_precondition ( entry != NULL );
	function_precondition ( ioapic != NULL );

	ioapic->ioapic_id			= entry->ioapic_id;
	ioapic->ioapic_version	= entry->ioapic_version;
	ioapic->ioapic_flags		= entry->ioapic_flags;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_iointsrc_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS I/O Interrupt Source entry @iointsrc_entry and add an I/O interrupt source
 *                 descriptor to the kernel.
 **************************************************************************************************************/

static void
parse_iointsrc_entry (const __arch_x86_MPS_mpc_iointsrc_entry_t* entry, __arch_x86_interrupt_t *const intr)
{
	debug_printf_function_trace("entry=%p,intr=%p", entry, intr);

	/* From Intel MPS v1.1/4:
	 * These entries indicate which interrupt source is connected to each I/O APIC interrupt input. There
	 * is one entry for each I/O APIC interrupt input that is connected.
	 */

	function_precondition ( entry != NULL );
	function_precondition ( intr != NULL );

//	const uint8_t polarity = entry->intr_flags & x86_MPS_IOINTR_FLAGS_PO_MASK;
//	const uint8_t trigger = entry->intr_flags & x86_MPS_IOINTR_FLAGS_EL_MASK;

}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_local_intsrc_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS local Interrupt Source entry @lintsrc_entry and add a local interrupt source
 *                 descriptor to the kernel.
 **************************************************************************************************************/

static void
parse_local_intsrc_entry (const __arch_x86_MPS_mpc_lintsrc_entry_t* entry, __arch_x86_interrupt_t *const intr)
{
	debug_printf_function_trace("entry=%p,intr=%p", entry, intr);

	function_precondition ( entry != NULL );
	function_precondition ( intr != NULL );

//	const uint8_t polarity = entry->intr_flags & x86_MPS_LINTR_FLAGS_PO_MASK;
//	const uint8_t trigger = entry->intr_flags & x86_MPS_LINTR_FLAGS_EL_MASK;

	/* From Intel MPS v1.1/4:
	 * These configuration table entries tell what interrupt source is connected to each local interrupt
	 * input of each local APIC.
	 */
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_sys_addrspace_mapping_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS System Address Space Mapping entry @ext_entry and add the mapping to the kernel.
 **************************************************************************************************************/

static void
parse_sys_addrspace_mapping_entry (const __arch_x86_MPS_sys_addrspace_mapping_entry_t* ext_entry)
{
	debug_printf_function_trace("ext_entry=%p", ext_entry);

	function_precondition ( ext_entry != NULL );

	/* From Intel MPS v1.1/4:
	 * System Address Space Mapping entries define the system addresses that are visible on a particular
	 * bus. Each bus defined in the Base Table can have any number of System Address Space Mapping
	 * entries included in the Extended Table. Thus, individual buses can be configured to support
	 * different address ranges, thereby decreasing the amount of bus traffic on a given bus and increasing
	 * the overall system performance. Each consecutive address range that is usable by the operating
	 * system to access devices on a given bus has a System Address Space Mapping entry.
	 */
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_bus_hierarchy_desc_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS Bus Hierarchy Descriptor entry @ext_entry.
 **************************************************************************************************************/

static void
parse_bus_hierarchy_desc_entry (const __arch_x86_MPS_bus_hier_desc_entry_t* ext_entry)
{
	debug_printf_function_trace("ext_entry=%p", ext_entry);

	function_precondition ( ext_entry != NULL );

	/* From Intel MPS v1.1/4:
	 * Bus Hierarchy Descriptor entries define how I/O buses are connected relative to each
	 * other in a system with more than one I/O bus. Bus Hierarchy Descriptors are used to supplement
	 * System Address Mapping entries to describe how addresses propagate to particular buses in
	 * systems where address decoding cannot be completely described by System Address Space
	 * Mapping entries alone. Entries of this type are required for each bus that is connected to the
	 * system hierarchically below another I/O bus.
	 */
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : parse_compat_bus_addrspace_modifier_entry
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Parse a MPS Compatibility Address Space Modifier entry @ext_entry.
 **************************************************************************************************************/

static void
parse_compat_bus_addrspace_modifier_entry (const __arch_x86_MPS_compat_bus_addrspace_modifier_t* ext_entry)
{
	debug_printf_function_trace("ext_entry=%p", ext_entry);

	function_precondition ( ext_entry != NULL );

	/* From Intel MPS v1.1/4:
	 * The Compatibility Bus Address Space Modifier defines a set of predefined address ranges that
	 * should either be added or removed from the supported address map ranges for a given bus. This
	 * entry type is used in combination with System Address Space Mapping entries to complete the
	 * description of memory and I/O ranges that are visible on a bus that incorporates support for ISA
	 * device compatibility.
	 */
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : mps_map_bios_area / mps_unmap_bios_area
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Map / unmap specific BIOS data areas (e.g. EBDA) into the kernel address space.
 **************************************************************************************************************/

static inline void
mps_map_bios_area (phys_addr_t physaddr, size_t len)
{
	__arch_x86_map_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
											  physaddr, len, PG_F_RO | PG_F_NX | PG_F_V, NULL);
}

static inline void
mps_unmap_bios_area (phys_addr_t physaddr, size_t len)
{
	__arch_x86_unmap_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace), physaddr, len);
	__arch_x86_flush_tlb_globally();
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : mps_map_bios_area / mps_unmap_bios_area
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Return the real-mode segmented pointer of the BIOS EBDA located at physical address 0x40E.
 **************************************************************************************************************/

static inline phys_addr_t
bios_ebda_physptr (void)
{
	const uint32_t *const biosmem = __x86_mm_phys_to_virt_addr(0x40E);
	/* Extract the real-mode segmented pointer located in the 4K EBDA at physical address 0x40E */
	const phys_addr_t ebda = (*(unsigned short*)biosmem) << 4;
	return ebda;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : mps_checksum
 * ------------------------------------------------------------------------------------------------------------
 * Description   : Simple checksum algorithm as per Intel MPS v1.1/4 being performed on various MPS table such
 *                 as the MP Floating Pointer Structure to verify its integrity.
 **************************************************************************************************************/

static int
mps_checksum (const void *const _p, size_t len)
{
	const uint8_t* p = _p;
	int cksum = 0;

	while ( len-- > 0 )
		cksum += *p++;

	return cksum & 0xFF;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : mps_construct_default_processor_entry
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Construct a default processor entry that complies with MP default configuration code @defconf_code.
 **********************************************************************************************************************/

static void
mps_construct_default_processor_entry (const int defconf_code, __arch_x86_MPS_mpc_processor_entry_t *const p_def_cpu_entry)
{
	debug_printf_function_trace("defconf_code=%d,p_def_cpu_entry=%p", defconf_code, p_def_cpu_entry);

	function_precondition ( p_def_cpu_entry != NULL );

#if 0
	__arch_x86_MPS_mpc_processor_entry_t default_cpu_entry = {
		.lapic_version	= defconf_code > 4 ? x86_MPS_APIC_INTEGRATED : x86_MPS_APIC_DISCRETE_82489DX,
		.cpu_flags		= x86_MPS_PROCESSOR_FLAGS_EN,
		.cpu_signature	= 0,	/* TODO: update real value */
		.feature_flags	= 0,	/* TODO: update real value */
		.__reserved0	= 0,
		.__reserved1	= 0,
	};

	p_def_cpu_entry = default_cpu_entry;

	def_cpu_entry->lapic_id = 0;
	parse_processor_entry(def_cpu_entry, NULL); /* TODO: Pass real cpu object */

	def_cpu_entry->lapic_id = 1;
	parse_processor_entry(def_cpu_entry, NULL); /* TODO: Pass real cpu object */
#endif
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mps_construct_default_bus_entry
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Construct a default bus entry that complies with MP default configuration code @defconf_code.
 ******************************************************************************************************************/

static void
mps_construct_default_bus_entry (const int defconf_code, __arch_x86_MPS_mpc_bus_entry_t *const def_bus_entry)
{
	debug_printf_function_trace("defconf_code=%d,def_bus_entry=%p", defconf_code, def_bus_entry);

	function_precondition ( def_bus_entry != NULL );

	const char *const spaces = "      ";

	memcpy(def_bus_entry->bus_type, spaces, sizeof(spaces));
	def_bus_entry->bus_id = 0;

	/* Refer to MPSv1.1/4 Table 5-1: Default Configurations */

	switch ( defconf_code ) {

	case 1:
	case 5:
		memcpy(def_bus_entry->bus_type, __x86_MPS_BUS_TYPE_ISA, sizeof(__x86_MPS_BUS_TYPE_ISA));
		break;

	case 4:
	case 7:
		memcpy(def_bus_entry->bus_type, __x86_MPS_BUS_TYPE_MCA, sizeof(__x86_MPS_BUS_TYPE_MCA));
		break;

	case 2:
	case 3:
	case 6:
		memcpy(def_bus_entry->bus_type, __x86_MPS_BUS_TYPE_EISA, sizeof(__x86_MPS_BUS_TYPE_EISA));
		break;

	} /* switch */

	parse_bus_entry(def_bus_entry, NULL);	/* TODO: Pass real bus object */

	memcpy(def_bus_entry->bus_type, spaces, sizeof(spaces));
	if ( defconf_code >= 5 && defconf_code <= 7 )
		memcpy(def_bus_entry->bus_type, __x86_MPS_BUS_TYPE_PCI, sizeof(__x86_MPS_BUS_TYPE_PCI));

	parse_bus_entry(def_bus_entry, NULL);	/* TODO: Pass real bus object */
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function Name : mps_construct_default_ioapic_entry
 * --------------------------------------------------------------------------------------------------------------------
 * Description   : Construct a default I/O APIC entry that complies with MP default configuration code @defconf_code.
 **********************************************************************************************************************/

static void
mps_construct_default_ioapic_entry (const int defconf_code, __arch_x86_MPS_mpc_ioapic_entry_t *const def_ioapic_entry)
{
	debug_printf_function_trace("defconf_code=%d,def_ioapic_entry=%p", defconf_code, def_ioapic_entry);

	function_precondition ( def_ioapic_entry != NULL );

	def_ioapic_entry->ioapic_mmio_physaddr = __x86_MPS_IOAPIC_DEFAULT_PHYSADDR;
	parse_ioapic_entry(def_ioapic_entry, NULL);	/* TODO: Pass real I/O APIC object */
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mps_construct_default_iointsrc_entry
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Construct a default I/O interrupt source entry that complies with MP default configuration code
 *                 @defconf_code.
 ******************************************************************************************************************/

static void
mps_construct_default_iointsrc_entry (const int defconf_code, __arch_x86_MPS_mpc_iointsrc_entry_t *const def_iointsrc_entry)
{
	debug_printf_function_trace("defconf_code=%d,def_iointsrc_entry=%p", defconf_code, def_iointsrc_entry);

	function_precondition ( def_iointsrc_entry != NULL );

	def_iointsrc_entry->intr_type		= __x86_MPS_IOINTR_INT;
	def_iointsrc_entry->src_bus_id	= 0;
	def_iointsrc_entry->intr_flags 	=
		(__x86_MPS_LINTR_POLARITY_BUS << __x86_MPS_LINTR_POLARITY_SHIFT) |
		(__x86_MPS_LINTR_TRIGGER_BUS << __x86_MPS_LINTR_TRIGGER_SHIFT);

	/*
	 * Refer to Intel MPSv1.1/4 - Table 5-2: Default Configuration Interrupt Assignments
	 * for the interrupt source mapping.
	 */

	/* IRQ0 */
	if ( defconf_code != 2 ) {	/* IRQ0 under default configuration #2 is not connected */
		def_iointsrc_entry->src_bus_irq			= 0;
		def_iointsrc_entry->dest_ioapic_intin	= 2;	/* IRQ0 routed to INTIN2 */
		/* Parse the I/O Interrupt entry and add to the system */
		parse_iointsrc_entry(def_iointsrc_entry, NULL);	/* TODO: pass real iointsrc entry */
	}

	/* IRQ1-IRQ15 */
	for ( unsigned int irq = 1; irq < 16; ++irq ) {
		if ( irq == 2 || (defconf_code == 2 && irq == 13) )
			continue;	/* IRQ2 is never connected and IRQ13 under defconf #2 is not connected */
		def_iointsrc_entry->src_bus_irq = irq;
		def_iointsrc_entry->dest_ioapic_intin = irq;
		/* Parse the I/O Interrupt entry and add to the system */
		parse_iointsrc_entry(def_iointsrc_entry, NULL);	/* TODO: pass real iointsrc entry */
	}

	def_iointsrc_entry->intr_type				= __x86_MPS_IOINTR_EXTINT;
	def_iointsrc_entry->src_bus_irq			= 0;
	def_iointsrc_entry->dest_ioapic_intin	= 0;
	/* Parse the I/O Interrupt entry and add to the system */
	parse_iointsrc_entry(def_iointsrc_entry, NULL);	/* TODO: pass real iointsrc entry */
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : mps_construct_default_local_intsrc_entry
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Construct two default local interrupt source entries that complies with MP default configuration
 *                 code @defconf_code.
 ******************************************************************************************************************/

static void
mps_construct_default_local_intsrc_entry (const int defconf_code, __arch_x86_MPS_mpc_lintsrc_entry_t *const def_lintsrc_entry)
{
	debug_printf_function_trace("defconf_code=%d,def_lintsrc_entry=%p", defconf_code, def_lintsrc_entry);

	function_precondition ( def_lintsrc_entry != NULL );

	def_lintsrc_entry->src_bus_id		= 0;
	def_lintsrc_entry->src_bus_irq	= 0;
	def_lintsrc_entry->intr_flags		=
		(__x86_MPS_LINTR_POLARITY_BUS << __x86_MPS_LINTR_POLARITY_SHIFT) |
		(__x86_MPS_LINTR_TRIGGER_BUS << __x86_MPS_LINTR_TRIGGER_SHIFT);
	def_lintsrc_entry->dest_lapic_id	= 0xFF;

	def_lintsrc_entry->intr_type			= __x86_MPS_LINTR_EXTINT;
	def_lintsrc_entry->dest_lapic_intin	= 0;
	parse_local_intsrc_entry(def_lintsrc_entry, NULL);	/* TODO: pass real lintsrc object */

	def_lintsrc_entry->intr_type			= __x86_MPS_LINTR_NMI;
	def_lintsrc_entry->dest_lapic_intin	= 1;
	parse_local_intsrc_entry(def_lintsrc_entry, NULL);	/* TODO: pass real lintsrc object */
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : attach_processor
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Parse a processor specification @spec from the MPS table, construct a HAL CPU object representing
 *                 that processor and attach it to the system. The processor is kept as offline and will be later
 *                 brought up during the kernel initialization.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @spec      - The entry specification from the MPS table (for printing purposes).
 *                 @entry_idx - The index in the MPS table of the entry specification @spec.
 ********************************************************************************************************************/

static status_t
attach_processor (const __arch_x86_MPS_mpc_processor_entry_t *const spec, const unsigned int entry_idx,
						const __arch_x86_MPS_conftable_header_t *const mp_conftable)
{
	debug_printf_function_trace("spec=%p,entry_idx=%u,mp_conftable=%p", spec, entry_idx, mp_conftable);

	function_precondition ( spec != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	/* The bootstrap (BSP) processor is handled specially. */
	if ( spec->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_BP ) {

		object_rename(__arch_x86_boot_cpu, "BSP");

		/* attach the local APIC to the BSP processor. */
		__arch_x86_lapic_t *const bsp_lapic =
			__arch_x86_lapic_allocate("x86-boot-lapic", __sys_kzmem, mp_conftable->lapic_mmio_physaddr, Size_4KiB, true,
												__arch_x86_boot_cpu, /*cookie*/ NULL);

		if ( unlikely ( _isErrorOrNull(bsp_lapic) ) ) {
			boot_printf_error(BOOT_iMPS_ERROR_MESSAGE_SKIP(bsp_lapic, "Could not initialize the local APIC of BSP processor ‘%s’ at index %u: %s",
									cpu_name(__arch_x86_boot_cpu), entry_idx, _error_description(bsp_lapic)));
			return status;
		}

		__arch_x86_boot_cpu->local_apic = bsp_lapic;

		/* the processor object for the BSP CPU is statically allocated. */
		parse_processor_entry(spec, __arch_x86_boot_cpu, mp_conftable);

		return SUCCESS;
	}

	/*
	 * Create a new Application Processor (AP) CPU object.
	 */

	__arch_x86_cpu_t *const ap_cpu_object =
		__arch_x86_cpu_allocate("AP", __sys_kzmem, entry_idx, __sys_machine, /*cookie*/ NULL);

	if ( unlikely ( _isErrorOrNull(ap_cpu_object) ) ) {
		boot_printf_error(BOOT_iMPS_ERROR_MESSAGE_SKIP(ap_cpu_object, "Could not allocate a new Application Processor (AP) entry at index %u: %s",
																	  entry_idx, _error_description(ap_cpu_object)));
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	/*
	 * Create a new local APIC object for the new AP CPU object here as it is required
	 * to wake up the application processor during AP MP bootstrap procedure.
	 */

	__arch_x86_lapic_t *const ap_lapic_object =
		__arch_x86_lapic_allocate("x86-lapic", __sys_kzmem, mp_conftable->lapic_mmio_physaddr, Size_4KiB, false,
											ap_cpu_object, /*cookie*/ NULL);

	if ( unlikely ( _isErrorOrNull(ap_lapic_object) ) ) {
		boot_printf_error(BOOT_iMPS_ERROR_MESSAGE_SKIP(ap_lapic_object, "Could not allocate a new local APIC for processor ‘%s’ at index %u: %s",
								cpu_name(ap_cpu_object), entry_idx, _error_description(ap_lapic_object)));
		__arch_x86_cpu_delete(ap_cpu_object);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	/* attach the local APIC to the new processor object. */
	ap_cpu_object->local_apic = ap_lapic_object;

	boot_printf_debug(BOOT_PRF_PREFIX(iMPS) "[DEBUG]: Created a new local APIC object ‘%s’ based at physical address %pa for the system processor ‘%s’ index %u." __CONSOLE_ENDL,
							__x86_apic_name(ap_lapic_object), __arch_x86_lapic_mmio_physaddr(ap_lapic_object), cpu_name(ap_cpu_object), cpu_index(ap_cpu_object));

	/*
	 * Parse the processor's MPS configuration and add the AP CPU to the system.
	 */

	parse_processor_entry(spec, ap_cpu_object, mp_conftable);
	/* Add the processor to the system. */
	status = __sys_add_cpu(ap_cpu_object);

	if ( unlikely ( status != SUCCESS ) ) {
		boot_printf_error(BOOT_iMPS_ERROR_MESSAGE_SKIP(status, "Could not add the processor entry ‘%s’ to the system at index %u",
								cpu_name(ap_cpu_object), entry_idx));
		__arch_x86_cpu_delete(ap_cpu_object);
		return status;
	}

	boot_printf_debug(BOOT_PRF_PREFIX(iMPS) "[DEBUG]: Created a new processor object ‘%s’ as a system processor at index %u." __CONSOLE_ENDL,
							cpu_name(ap_cpu_object), cpu_index(ap_cpu_object));

	/* The following is commented out because at this stage the AP local APIC is not mapped in
	 * and so access to its MMIO will cause a Page Fault (#PF) exception. */
#if 0
	const uint32_t lapic_version = __arch_x86_APIC_read(lapic_object, __x86_APIC_REG_IOAPICVER);

	boot_printf_debug(BOOT_PRF_PREFIX(iMPS) "[DEBUG]: Local APIC ‘%s’ (of CPU ‘%s’ - index %u): Version: %lXh (Version: %Xh, Maximum Redirection Entries: %u)." __CONSOLE_ENDL,
							object_name(lapic_object), cpu_name(lapic_object), cpu_index(ap_cpu_object),
							lapic_version, __x86_APIC_VERSION_FROM_IOAPICVER(lapic_version), __x86_APIC_MAXREDIRE_FROM_IOAPICVER(lapic_version));
#endif

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : attach_bus
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Parse a bus specification @spec from the MPS table, construct a HAL bus object representing
 *                 that bus and attach it to the system.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @spec      - The entry specification from the MPS table (for printing purposes).
 *                 @entry_idx - The index in the MPS table of the entry specification @spec.
 ********************************************************************************************************************/

static status_t
attach_bus (const __arch_x86_MPS_mpc_bus_entry_t *const spec, const unsigned int entry_idx)
{
	debug_printf_function_trace("spec=%p,entry_idx=%u", spec, entry_idx);
	function_precondition ( spec != NULL );
	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : attach_ioapic
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Parse an I/O APIC specification @spec from the MPS table, construct a HAL bus object representing
 *                 that I/O APIC and attach it to the system (at later stage of cpu_init the I/O APIC will also be
 *                 attached to the relevant CPUs.)
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @spec      - The entry specification from the MPS table (for printing purposes).
 *                 @entry_idx - The index in the MPS table of the entry specification @spec.
 ********************************************************************************************************************/

static status_t
attach_ioapic (const __arch_x86_MPS_mpc_ioapic_entry_t *const spec, const unsigned int entry_idx)
{
	debug_printf_function_trace("spec=%p,entry_idx=%u", spec, entry_idx);

	function_precondition ( spec != NULL );

	__arch_x86_ioapic_t* ioapic = NULL;
	status_t status = __sys_Status_ERROR_General_Fault;

	const unsigned int nr_hwirqs = __x86_IOAPIC_MAX_REDIRECTION_ENTRIES_FROM_IOAPICVER(spec->ioapic_version) + 1;

	ioapic = __arch_x86_ioapic_allocate("x86-ioapic", __sys_kzmem, spec->ioapic_mmio_physaddr, Size_1KiB, 0, nr_hwirqs, true,
													static_cast(object*,__sys_machine), NULL);

	if ( unlikely ( _isErrorOrNull(ioapic) ) ) {
		boot_printf_error(BOOT_iMPS_ERROR_MESSAGE_SKIP(ioapic, "Could not allocate new I/O APIC entry at index %u", entry_idx));
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	boot_printf_debug(BOOT_PRF_PREFIX(iMPS) "[DEBUG]: Created new I/O APIC object ‘%s’." __CONSOLE_ENDL, object_name(ioapic));

	parse_ioapic_entry(spec, ioapic);
	status = __arch_x86_add_ioapic(ioapic);

	if ( unlikely ( status != SUCCESS ) ) {
		__arch_x86_ioapic_delete(ioapic);
		return status;
	}

	assert ( ioapic != NULL );

	const uint32_t ioapic_version = __arch_x86_ioapic_read(ioapic, __x86_IOAPIC_REG_IOAPICVER);

	if ( unlikely ( ioapic_version == 0xffffffff ) ) {
		boot_printf_error(BOOT_iMPS_ERROR_MESSAGE("Could not read the version of the I/O APIC entry at index %u", entry_idx));
		define_function_error(__x86_status_X_APIC_Invalid_Version, "Could not read the version of the I/O APIC");
		return function_error_reference(__x86_status_X_APIC_Invalid_Version);
	}

	boot_printf_debug(BOOT_PRF_PREFIX(iMPS) "[DEBUG]: I/O APIC ‘%s’ (of CPU ‘%s’ - index %u): Version: %lXh (Version: %Xh, Maximum Redirection Entries: %u)." __CONSOLE_ENDL,
							object_name(ioapic), cpu_name(__arch_x86_boot_cpu), cpu_index((cpu_t *) __arch_x86_boot_cpu),
							ioapic_version, __x86_IOAPIC_VERSION_FROM_IOAPICVER(ioapic_version), __x86_IOAPIC_MAX_REDIRECTION_ENTRIES_FROM_IOAPICVER(ioapic_version));

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : attach_io_interrupt_source
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Parse an I/O interrupt source specification @spec from the MPS table, construct a HAL bus object
 *                 representing that I/O interrupt source and attach it to the system.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @spec      - The entry specification from the MPS table (for printing purposes).
 *                 @entry_idx - The index in the MPS table of the entry specification @spec.
 ********************************************************************************************************************/

static status_t
attach_io_interrupt_source (const __arch_x86_MPS_mpc_iointsrc_entry_t *const spec, const unsigned int entry_idx)
{
	debug_printf_function_trace("spec=%p,entry_idx=%u", spec, entry_idx);
	function_precondition ( spec != NULL );
	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : attach_local_interrupt_source
 * ------------------------------------------------------------------------------------------------------------------
 * Description   : Parse a local interrupt source specification @spec from the MPS table, construct a HAL bus object
 *                 representing that local interrupt source and attach it to the system.
 * ------------------------------------------------------------------------------------------------------------------
 * Parameters    : @spec      - The entry specification from the MPS table (for printing purposes).
 *                 @entry_idx - The index in the MPS table of the entry specification @spec.
 ********************************************************************************************************************/

static status_t
attach_local_interrupt_source (const __arch_x86_MPS_mpc_lintsrc_entry_t* spec, const unsigned int entry_idx)
{
	debug_printf_function_trace("spec=%p,entry_idx=%u", spec, entry_idx);
	function_precondition ( spec != NULL );
	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_processor_entry
 * Description   : Print the details of a processor entry.
 ********************************************************************************************************************/

static inline void
print_processor_entry (const __arch_x86_MPS_mpc_processor_entry_t* cpu_entry, const uint8_t spec)
{
	function_precondition ( cpu_entry != NULL );
	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found %s Processor entry: [Family/model/stepping: %Xh/%Xh/%Xh, Features: %lXh, APIC ID/Ver: %.2Xh/%.2Xh]%s " __CONSOLE_ENDL,
							  spec, (cpu_entry->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_BP) ? "BSP" : "AP",
							  __x86_MPS_PROCESSOR_FAMILY(cpu_entry->cpu_signature), __x86_MPS_PROCESSOR_MODEL(cpu_entry->cpu_signature),
							  __x86_MPS_PROCESSOR_STEPPING(cpu_entry->cpu_signature), cpu_entry->feature_flags, cpu_entry->lapic_id,
							  cpu_entry->lapic_version, (cpu_entry->cpu_flags & __x86_MPS_PROCESSOR_FLAGS_EN) ? "" : " (DISABLED)");
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_bus_entry
 * Description   : Print the details of a bus entry.
 ********************************************************************************************************************/

static inline void
print_bus_entry (const __arch_x86_MPS_mpc_bus_entry_t* bus_entry, const uint8_t spec)
{
	function_precondition ( bus_entry != NULL );
	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found Bus entry: [ID: %Xh, Type: %.6s]" __CONSOLE_ENDL,
							  spec, bus_entry->bus_id, bus_entry->bus_type);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_ioapic_entry
 * Description   : Print the details of an I/O APIC entry.
 ********************************************************************************************************************/

static inline void
print_ioapic_entry (const __arch_x86_MPS_mpc_ioapic_entry_t* ioapic_entry, const uint8_t spec)
{
	function_precondition ( ioapic_entry != NULL );
	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found I/O APIC entry: [ID: %Xh, Version: %Xh, Base Address: %'pas]%s " __CONSOLE_ENDL,
							  spec, ioapic_entry->ioapic_id, ioapic_entry->ioapic_version, ioapic_entry->ioapic_mmio_physaddr,
							  (ioapic_entry->ioapic_flags & __x86_MPS_IOAPIC_FLAGS_EN) ? "" : " (DISABLED)");
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_iointsrc_entry
 * Description   : Print the details of an I/O Interrupt Source entry.
 ********************************************************************************************************************/

static inline void
print_iointsrc_entry (const __arch_x86_MPS_mpc_iointsrc_entry_t* iointsrc_entry, const uint8_t spec)
{
	function_precondition ( iointsrc_entry != NULL );

	const uint8_t polarity = iointsrc_entry->intr_flags & __x86_MPS_IOINTR_FLAGS_PO_MASK;
	const uint8_t trigger = iointsrc_entry->intr_flags & __x86_MPS_IOINTR_FLAGS_EL_MASK;

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found I/O IRQ entry: [Type: %s, Pol/Trig: %s/%s, Src Bus ID/IRQ: %Xh/%Xh, Dest I/O APIC ID/INT#: %Xh/%u]" __CONSOLE_ENDL,
							  spec, (iointsrc_entry->intr_type <= __x86_MPS_IOINTR_EXTINT) ? MPS_IRQ_Type_to_String[iointsrc_entry->intr_type] : "Invalid",
							  (polarity <= __x86_MPS_IOINTR_POLARITY_ACTLOW) ? MPS_IRQ_Polarity_to_String[polarity] : "Invalid",
							  (trigger <= __x86_MPS_IOINTR_TRIGGER_LEVEL) ? MPS_IRQ_Trigger_to_String[trigger] : "Invalid",
							  iointsrc_entry->src_bus_id, iointsrc_entry->src_bus_irq, iointsrc_entry->dest_ioapic_id, iointsrc_entry->dest_ioapic_intin);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_local_intsrc_entry
 * Description   : Print the details of a local Interrupt Source entry.
 ********************************************************************************************************************/

static inline void
print_local_intsrc_entry (const __arch_x86_MPS_mpc_lintsrc_entry_t* lintsrc_entry, const uint8_t spec)
{
	function_precondition ( lintsrc_entry != NULL );

	const uint8_t polarity = lintsrc_entry->intr_flags & __x86_MPS_LINTR_FLAGS_PO_MASK;
	const uint8_t trigger = lintsrc_entry->intr_flags & __x86_MPS_LINTR_FLAGS_EL_MASK;

	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found local IRQ entry: [Type: %s, Pol/Trig: %s/%s, Src Bus ID/IRQ: %Xh/%Xh, Dest I/O APIC ID/INT#: %Xh/%u]" __CONSOLE_ENDL,
							  spec, (lintsrc_entry->intr_type <= __x86_MPS_LINTR_EXTINT) ? MPS_IRQ_Type_to_String[lintsrc_entry->intr_type] : "Invalid",
							  (polarity <= __x86_MPS_IOINTR_POLARITY_ACTLOW) ? MPS_IRQ_Polarity_to_String[polarity] : "Invalid",
							  (trigger <= __x86_MPS_IOINTR_TRIGGER_LEVEL) ? MPS_IRQ_Trigger_to_String[trigger] : "Invalid",
							  lintsrc_entry->src_bus_id, lintsrc_entry->src_bus_irq, lintsrc_entry->dest_lapic_id, lintsrc_entry->dest_lapic_intin);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_sys_addrspace_mapping_entry
 * Description   : Print the details of a System Address Space Maping entry.
 ********************************************************************************************************************/

static inline void
print_sys_addrspace_mapping_entry (const __arch_x86_MPS_sys_addrspace_mapping_entry_t* addrspace_entry, const uint8_t spec)
{
	function_precondition ( addrspace_entry != NULL );
	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found System Address Space Mapping entry: [BUS ID: %Xh, Type: %s, Address: %'pas, Length: %zu]" __CONSOLE_ENDL,
							  spec, addrspace_entry->bus_id, (addrspace_entry->address_type <= __x86_MPS_ADDRTYPE_PREFETCH)
							  ? MPS_AddrType_to_String[addrspace_entry->address_type] : "Invalid", addrspace_entry->address_base, addrspace_entry->address_length);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_bus_hierarchy_desc_entry
 * Description   : Print the details of a Bus Hierarchy Description entry.
 ********************************************************************************************************************/

static inline void
print_bus_hierarchy_desc_entry (const __arch_x86_MPS_bus_hier_desc_entry_t* bushier_entry, const uint8_t spec)
{
	function_precondition ( bushier_entry != NULL );
	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found Bus Hierarchy Descriptor entry: [BUS ID: %Xh, Bus Info Mask: %Xh, Parent Bus ID: %Xh]" __CONSOLE_ENDL,
							  spec, bushier_entry->bus_id, bushier_entry->bus_info, bushier_entry->parent_bus);
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : print_compat_bus_addrspace_modifier_entry
 * Description   : Print the details of a Compatibility Address Space Modifier entry.
 ********************************************************************************************************************/

static inline void
print_compat_bus_addrspace_modifier_entry (const __arch_x86_MPS_compat_bus_addrspace_modifier_t* busaddrspace_entry, const uint8_t spec)
{
	function_precondition ( busaddrspace_entry != NULL );
	boot_printf_verbose(BOOT_PRF_PREFIX(iMPSv) "Found Compatibility Bus Address Space Modifier entry: [Bus ID: %Xh, Modifier: %Xh, Range List: %lXh]" __CONSOLE_ENDL,
							  spec, busaddrspace_entry->bus_id, busaddrspace_entry->address_modifier, busaddrspace_entry->predefined_range_list);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
