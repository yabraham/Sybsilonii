
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : init/init.c                                                                    **
 **  Description : Main entry point for the kernel after basic execution environment has been     **
 **                set up by the bootstrap code.                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#undef STANDALONE

#include <types.h>
#include <system/configuration.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/primitives/ioport.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <architecture/memory-management.h>
#include <architecture/kernel/page_tables.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cpu/cpu_init.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/multiprocessor/ap-startup.h>
#include <architecture/machine/acpi.h>
#include <architecture/multiprocessor/mps.h>
#include <architecture/multiprocessor/smp.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <kernel/kernel_address_space.h>
#include <kernel/objects.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <interrupt.h>
#include <subsystems.h>
#include <architecture/kernel/stack.h>
#include <library/algorithms/binary_search.h>
#include <architecture/cpu_vendors.h>
#include <architecture/machine/exceptions.h>
#ifdef CONFIG_SUBSYSTEM_ACPI
#	include <subsystems/acpi.h>
#	include <architecture/multiprocessor/acpi.h>
#endif /* CONFIG_SUBSYSTEM_ACPI */
#ifdef CONFIG_SUBSYSTEM_SMBIOS
#	include <subsystems/smbios.h>
#endif /* CONFIG_SUBSYSTEM_SMBIOS */
#include <boot/boot_print.h>
#include <error-handling/status_information_stackable.h>
#include <architecture/multiprocessor/ipi.h>
#include <system.h>
#include <memory.h>
#include <time.h>
#include <classes/timer.h>
#include <locale/symbols.h>
#include "debug/include/UART.h"
#include "debug/include/printf.h"
#include "debug/include/wprintf.h"

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR
#	error ERROR: The kernel start physical address (CONFIG_KERNEL_BOOT_PAGE_TABLE_PHYSADDR) is not defined in the configuration file.
#endif
#ifndef CONFIG_BOOTSTRAP_PAGE_TABLE_SIZE
#	error ERROR: The system boot initial page table size (CONFIG_BOOTSTRAP_PAGE_TABLE_SIZE) is not defined in the configuration file.
#endif

#ifndef CONFIG_ARCH_x86_i8254_TIMER_FREQUENCY
#	define CONFIG_ARCH_x86_i8254_TIMER_FREQUENCY	1193182
#endif

#define PIC8259_MASTER_CTRL_IOPORT	__arch_x86_IO_PIC1_i8259_ICW1		/* Master 8259 PIC control register address */
#define PIC8259_MASTER_DATA_IOPORT	__arch_x86_IO_PIC1_i8259_ICW234	/* Master 8259 PIC data register address */
#define PIC8259_SLAVE_CTRL_IOPORT	__arch_x86_IO_PIC2_i8259_ICW1		/* Slave 8259 PIC control register address */
#define PIC8259_SLAVE_DATA_IOPORT	__arch_x86_IO_PIC2_i8259_ICW234	/* Slave 8259 PIC data register address */

#define BIOS_E820_RAM					1
#define BIOS_E820_RESERVED				2
#define BIOS_E820_ACPI					3
#define BIOS_E820_NVS					4
#define BIOS_E820_UNUSABLE				5
#define BIOS_E820_PMEM					7
#define BIOS_E820_PRAM					12
#define BIOS_E820_RESERVED_KERNEL	128

#define __BULLETIN_PREFIX __encoding_symbol_BULLETIN_SMALL " "

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void setup_physical_memory_map (const BIOS_MemoryMap_table_t* bios_mem_map, system_configuration_t *const sysconfig);
static void sanitize_BIOS_memory_map (BIOS_MemoryMap_table_t* mem_map);
static void print_BIOS_memory_map (const BIOS_MemoryMap_table_t* mem_map, const char* title);

static const char* MemoryMap_SMAP_type_to_string (unsigned long type);

static status_t early_probe_bootcpu (const system_configuration_t* sysconfig);
static status_t early_detect_bootcpu_core_clock_frequency (const system_configuration_t* sysconfig);

static status_t __arch_x86_system_init_early_timers (system_configuration_t *const sysconfig);
#ifdef CONFIG_SUBSYSTEM_SMBIOS
static status_t init_SMBIOS_subsystem (system_configuration_t *const sysconfig);
#endif /* CONFIG_SUBSYSTEM_SMBIOS */
#ifdef CONFIG_SUBSYSTEM_ACPI
static status_t init_ACPI_subsystem (system_configuration_t* sysconfig);
#endif /* CONFIG_SUBSYSTEM_ACPI */

/* ______________________________________________________________________
 * x86 architecture-specific boot-time initialization.
 */

extern status_t
__x86_arch_init (system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	/* Verify that the current cpu pointer is valid and that the current CPU is the BSP. */
	assert ( __arch_x86_current_cpu == __arch_x86_boot_cpu );

	__arch_x86_disable_interrupts();

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		/* _____________________________________________________________________________________________________
		 * Initialize the mc146818 RTC and the i8254 timers before the more accurate local APIC is available.
		 */
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_system_init_early_timers(sysconfig), status, );

		/* _____________________________________________________________________________________________________
		 * Initialize the System Management BIOS (SMBIOS) if enabled and available.
		 */
#ifdef CONFIG_SUBSYSTEM_SMBIOS
#	ifdef BOOT_PRINTOUT_BLOCK_SEPARATOR
		boot_puts_normal(BOOT_PRINTOUT_BLOCK_SEPARATOR);
#	endif /* BOOT_PRINTOUT_BLOCK_SEPARATOR */
		status = init_SMBIOS_subsystem(sysconfig);
#endif /* CONFIG_SUBSYSTEM_SMBIOS */

		/* _____________________________________________________________________________________________________
		 * Probe the x86 system for ACPI (Advanced Configuration and Power Interface)
		 * and initialize the ACPI subsystem for device enumeration, configuration and initialization.
		 */
#ifdef CONFIG_SUBSYSTEM_ACPI

#	ifdef BOOT_PRINTOUT_BLOCK_SEPARATOR
		boot_puts_normal(BOOT_PRINTOUT_BLOCK_SEPARATOR);
#	endif /* BOOT_PRINTOUT_BLOCK_SEPARATOR */

		if ( __sys_system_parameters.architecture_parameters.arch_Support_ACPI ) {

			BREAK_ON_FUNCTION_ERROR ( subsystem_ACPI_initialize(sysconfig), status, ); /* Continue with the ACPI subsystem and the ACPICA framework initialization. */

			if ( status == SUCCESS ) {

				BREAK_ON_FUNCTION_ERROR ( init_ACPI_subsystem(sysconfig), status, ); /* Scan and parse the ACPI namespace. */

				bool acpi_mp_support = false;
				if ( __arch_x86_probe_ACPI_MultiProcessing(sysconfig, &acpi_mp_support) == SUCCESS ) /* Discover application processors (APs) information held in the ACPI. */
						__sys_system_parameters.arch_Support_Multiprocessors = acpi_mp_support;

			} else
				__sys_system_parameters.architecture_parameters.arch_Support_ACPI = false;

	} else {
		boot_printf_normal("\r" BOOT_PRF_PREFIX(ACPI) "Could not locate a valid RSDP. The ACPI subsystem will be disabled. " __CONSOLE_ENDL);
	} /* arch_Support_ACPI  */

#endif /* CONFIG_SUBSYSTEM_ACPI */

		/* _____________________________________________________________________________________________________
		 * Bring up the application processors (AP) on multiprocessor system.
		 */
#ifdef CONFIG_SYSTEM_MULTIPROCESSOR

		/*
		 * In case ACPI subsystem did not detect support for multiprocessor hardware,
		 * then fallback and try detecting multiprocessor support via the Intel® iMPSv1.1/4 instead.
		 */
		if (
#ifdef CONFIG_SUBSYSTEM_ACPI
				!__sys_system_parameters.architecture_parameters.arch_Support_ACPI &&
#endif /* CONFIG_SUBSYSTEM_ACPI */
				!__sys_system_parameters.arch_Support_Multiprocessors ) {

#	ifdef BOOT_PRINTOUT_BLOCK_SEPARATOR
			boot_puts_normal(BOOT_PRINTOUT_BLOCK_SEPARATOR);
#	endif /* BOOT_PRINTOUT_BLOCK_SEPARATOR */

			__sys_system_parameters.architecture_parameters.arch_Support_iMPS = false;

			/*
			 * Probe the x86 system for a multiprocessor configuration:
			 * Adhering to the Intel® MPS v1.1/4 protocol, the operating system's first task is to
			 * determine whether the system conforms to the MP specification.
			 */
			if ( __arch_x86_MPS_probe(sysconfig) ) {
				__sys_system_parameters.architecture_parameters.arch_Support_iMPS = true;
				if ( __sys_system_parameters.nr_lCPUs > 1 )
					__sys_system_parameters.arch_Support_Multiprocessors = true;
			}
		}	/* __sys_system_parameters.arch_Support_Multiprocessors */

		/*
		 * In case the host x86 system is a multiprocessor, start all the Application Processor (AP) CPUs
		 * that are available in the system, bringing them online and preparing them for handling work.
		 */
		if ( __sys_system_parameters.arch_Support_Multiprocessors && __sys_system_parameters.nr_lCPUs > 1 ) {
			boot_print_activating_system_processors(BOOTLOG_LEVEL_NORMAL, __CONSOLE_ENDL BOOT_PRF_PREFIX(sys) "MPBOOT: ");
			BREAK_ON_FUNCTION_ERROR ( __arch_x86_mp_init_smp_environment(sysconfig), status, );
			BREAK_ON_FUNCTION_ERROR ( __arch_x86_mp_start_cpus(sysconfig), status, );
			boot_print_system_processors_activated(BOOTLOG_LEVEL_NORMAL, BOOT_PRF_PREFIX(sys) "MPBOOT: Completed: ");
		} /* arch_Support_Multiprocessors */

#endif /* CONFIG_SYSTEM_MULTIPROCESSOR */

		status = SUCCESS;

	} while (0);

	return status;
}

extern status_t
__x86_arch_early_init (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( sysconfig->boot_parameters->architecture != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

	cpu_clear_powered_down(__arch_x86_boot_cpu);

	__arch_x86_disable_interrupts();

	/* Set up the console */
	UART_Init(UART_CONSOLE_COMPORT, SIO_CONSOLE_BAUDRATE);

	/* Disable both the Master and Slave 8259 PICs at least temporarily (until the local APIC is started). */
	__arch_x86_write_io_port_byte(PIC8259_SLAVE_DATA_IOPORT, 0xff);
	__arch_x86_write_io_port_byte(PIC8259_MASTER_DATA_IOPORT, 0xff);

	/* Disable the PC speaker. */
	__arch_x86_write_io_port_byte(__arch_x86_IO_PC_SPEAKER_CTRL, __arch_x86_read_io_port_byte(__arch_x86_IO_PC_SPEAKER_CTRL) | 0x1);

	early_probe_bootcpu(sysconfig);

	status = __arch_x86_cpu_early_initialize_model_specific(__arch_x86_boot_cpu);
	if ( unlikely ( status != SUCCESS ) )
		return status;

#ifdef CONFIG_SUBSYSTEM_ACPI
	__sys_system_parameters.architecture_parameters.arch_Support_ACPI = false;
	status = subsystem_ACPI_early_initialize(sysconfig); /* Start early ACPI subsystem and the ACPICA framework initialization. */
	if ( likely ( status == SUCCESS ) )
		__sys_system_parameters.architecture_parameters.arch_Support_ACPI = true;
#else /* !CONFIG_SUBSYSTEM_ACPI */
	boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
#endif /* CONFIG_SUBSYSTEM_ACPI */

	function_postcondition ( sysconfig->boot_parameters != NULL );
	function_postcondition ( sysconfig->boot_parameters->architecture != NULL );

	return SUCCESS;
}

/* ______________________________________________________________________
 * x86 architecture-specific post-boot-time initialization.
 */
extern status_t
__x86_arch_late_init (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

#ifdef CONFIG_SUBSYSTEM_ACPI
	if ( __sys_system_parameters.architecture_parameters.arch_Support_ACPI )
		subsystem_ACPI_late_initialize(sysconfig); /* Finish the ACPI subsystem and the ACPICA framework initialization. */
#else /* !CONFIG_SUBSYSTEM_ACPI */
	boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
#endif /* CONFIG_SUBSYSTEM_ACPI */

	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_setup_physical_memory_map
 * Parameters    : @sysconfig - The system configuration tables.
 * Description   : x86 architecture-specific physical memory map setup
 ****************************************************************************************************/

extern status_t
__arch_x86_setup_physical_memory_map (system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( sysconfig->boot_parameters->architecture != NULL );

	sanitize_BIOS_memory_map(&sysconfig->boot_parameters->architecture->BIOS_MemoryMap_Table);

	print_BIOS_memory_map(&sysconfig->boot_parameters->architecture->BIOS_MemoryMap_Table,
								 "System physical memory map provided by the BIOS firmware:" __CONSOLE_ENDL);

	/* Set up the architecture-agnostic physical memory map. */
	setup_physical_memory_map(&sysconfig->boot_parameters->architecture->BIOS_MemoryMap_Table, sysconfig);

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                                          //
 //  |  BIOS e820 memory map table manipulation functions |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : sanitize_BIOS_memory_map
 * Description   : Scan the memory map from BIOS and remove duplications, regions that are partially
 *                 contained in others, etc.
 ****************************************************************************************************/

static void
sanitize_BIOS_memory_map (BIOS_MemoryMap_table_t *const mem_map)
{
	debug_printf_function_trace("mem_map=%p", mem_map);
	function_precondition ( mem_map != NULL );
	/* TODO: add sanitation code here */
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : print_BIOS_memory_map
 * Description   : Print the BIOS memory map to the console.
 ****************************************************************************************************/

static void
print_BIOS_memory_map (const BIOS_MemoryMap_table_t *const mem_map, const char* title)
{
	function_precondition ( mem_map != NULL );

	uint64_t max_addr_value = 0;
	uint64_t max_size_value = 0;
	unsigned int uniform_type_length = 0;

	/*
	 * Go over all entries and calculate the widest column that will make printing them properly aligned
	 */
	for ( size_t index = 0; index < mem_map->size; ++index ) {
		const uint64_t	base_addr = mem_map->map[index].base;
		const uint64_t	mem_size = mem_map->map[index].size;
		const unsigned int type_len = strnlen(MemoryMap_SMAP_type_to_string(mem_map->map[index].type), 32);
		if ( max_addr_value < base_addr ) max_addr_value = base_addr;
		if ( max_size_value < mem_size ) max_size_value = mem_size;
		if ( uniform_type_length < type_len ) uniform_type_length = type_len;
	}

	const unsigned int uniform_addr_cols = number_of_hex_digits(max_addr_value);
	const unsigned int uniform_size_cols = number_of_dec_digits(max_size_value);
	const unsigned int uniform_index_cols = number_of_dec_digits(mem_map->size - 1 /* (start from 0) */);
#if defined(__x86_64__) || defined(CONFIG_MACHINE_X86_PAE)
#	define PHYSADDR_LEN	16
#else
#	define PHYSADDR_LEN	8
#endif /* __x86_64 || CONFIG_MACHINE_X86_PAE */

	boot_puts_normal(title);

	for ( size_t index = 0; index < mem_map->size; ++index ) {

		const uint64_t	base_addr = mem_map->map[index].base;
		const uint64_t	mem_size = mem_map->map[index].size;

		char size_bytes[128];
		uint64toats(mem_size, size_bytes, sizeof(size_bytes));

		boot_printf_normal(" " __BULLETIN_PREFIX "Physical Region #%*u: %*.*llxh-%-*.*llxh (%*s bytes) [%-*s]" __CONSOLE_ENDL,
								 uniform_index_cols, index + 1,
								 uniform_addr_cols, PHYSADDR_LEN, base_addr,
								 uniform_addr_cols, PHYSADDR_LEN, base_addr + mem_size - 1,
								 uniform_size_cols, size_bytes, uniform_type_length,
								 MemoryMap_SMAP_type_to_string(mem_map->map[index].type));
	}
	boot_puts_normal(__CONSOLE_ENDL);

#undef PHYSADDR_LEN
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : MemoryMap_SMAP_type_to_string
 * Description   : Generate a fixed description string for each BIOS e8200 memory region type.
 ****************************************************************************************************/

static const char*
MemoryMap_SMAP_type_to_string (unsigned long type)
{
	switch ( type ) {
	case BIOS_E820_RESERVED_KERNEL:
	case BIOS_E820_RAM:			return "System RAM";
	case BIOS_E820_ACPI:			return "ACPI Tables";
	case BIOS_E820_NVS:			return "ACPI Nonvolatile Storage";
	case BIOS_E820_UNUSABLE:	return "Unusable memory";
	case BIOS_E820_PRAM:			return "Persistent Memory (legacy)";
	case BIOS_E820_PMEM:			return "Persistent Memory";
	default:							return "Reserved";
	} /* switch */
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                         _                                                                   //
 //  |  Physical memory mapping  |                                                                  //
 //  V                           V                                                                  //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Physical memory map:
 * .---------------------------------------------------------------------------.
 * |                                 Kernel dynamic allocation memory          |
 * |---------------------------------------------------------------------------|
 * |                                 Kernel page tables                        |
 * |===========================================================================|
 * | 0x00100000-           (  ???KB) Kernel image (code, data, bss)            |
 * |===========================================================================|
 * | 0x000F0000-0x000FFFFF (   64KB) BIOS ROM                                  |
 * | 0x000C8000-0x000EFFFF (  160KB) ROM area                                  |
 * | 0x000C0000-0x000C7FFF (   64KB) Video ROM                                 |
 * | 0x000B8000-0x000BFFFF (   32KB) Text mode video RAM                       |
 * | 0x000B0000-0x000B7FFF (   32KB) Unused                                    |
 * | 0x000A0000-0x000AFFFF (   64KB) VGA graphics video RAM                    |
 * | 0x00090000-0x0009FFFF (   64KB) DMA buffer                                |
 * | 0x00050000-0x0008FFFF (  256KB) Kernel stack                              |
 * | 0x0004F000-0x0004FFFF (    4KB) Kernel stack guard page                   |
 * | 0x00001000-0x0004EFFF (   312B) Reserved for ISA DMA operations           |
 * | 0x00000000-0x00000FFF (    4KB) Guard page for NULL dereference detection |
 * .---------------------------------------------------------------------------. */

static void
setup_physical_memory_map (const BIOS_MemoryMap_table_t *const bios_mem_map, system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("bios_mem_map=%p,sysconfig=%p", bios_mem_map, sysconfig);

	function_precondition ( bios_mem_map != NULL );
	function_precondition ( sysconfig != NULL );
	function_precondition ( sysconfig->boot_parameters != NULL );
	function_precondition ( sysconfig->boot_parameters->Physical_MemoryMap_Table != NULL );

	size_t physmem_idx = 0;

	for ( size_t index = 0; index < bios_mem_map->size; ++index ) {

		uint64_t	base_addr		= bios_mem_map->map[index].base;
		const uint64_t	mem_size	= bios_mem_map->map[index].size;
		const uint32_t type		= bios_mem_map->map[index].type;

		if ( mem_size == 0 )
			continue;

		sysconfig->boot_parameters->Physical_MemoryMap_Table[physmem_idx].base_addr	= base_addr;
		sysconfig->boot_parameters->Physical_MemoryMap_Table[physmem_idx].size			= mem_size;
		if ( type == BIOS_E820_RAM || type == BIOS_E820_RESERVED_KERNEL )
			sysconfig->boot_parameters->Physical_MemoryMap_Table[physmem_idx].type		= mm_PhysMem_Type_RAM;
		else
			sysconfig->boot_parameters->Physical_MemoryMap_Table[physmem_idx].type		= mm_PhysMem_Type_MMIO;

		physmem_idx++;
	}

	sysconfig->boot_parameters->nr_physmem_regions = physmem_idx;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                    _                                                        //
 //  |  UART Serial Communication Services  |                                                       //
 //  V                                      V                                                       //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern void
UART_Init (int com_port, unsigned long baudrate)
{
	const uint8_t com_params = 0x3;	/* 8N1: 8bit, no-parity, 1 stop bit	*/

	__x86_ioport_outb(UART_LINE_CTRL_REG_OF(com_port), com_params);

	const unsigned int lcr = __x86_ioport_inb(UART_LINE_CTRL_REG_OF(com_port));
	__x86_ioport_outb(UART_LINE_CTRL_REG_OF(com_port), lcr | SIO_DLAB);	/* configure communication parameters */

	if ( baudrate == 0 )
		baudrate = SIO_CONSOLE_BAUDRATE;

	/* configure the required baud rate */
	const unsigned int divisor = 115200 / baudrate;
	__x86_ioport_outb(UART_DIVISOR_L_REG_OF(com_port), divisor & 0xff);
	__x86_ioport_outb(UART_DIVISOR_H_REG_OF(com_port), (divisor >> 8) & 0xff);

	__x86_ioport_outb(UART_LINE_CTRL_REG_OF(com_port), lcr & ~SIO_DLAB);	/* configure communication parameters */
}

extern void
UART_SendCharacter (char c, int com_port)
{
	unsigned int timeout = SIO_TIMEOUT;
	/* wait for the transmitter to become ready */
	while ( !(__x86_ioport_inb(UART_LINE_STATUS_REG_OF(com_port)) & 0x20) && timeout-- > 0 );
	/* transmit the character */
	__x86_ioport_outb(__x86_mk_IOPORT(com_port), c);
}

extern void
UART_SendMessage (const char *msg, int com_port)
{
	for ( int i = 0; msg[i] != '\0'; ++i )
		UART_SendCharacter(msg[i], com_port);
}

extern bool
UART_HasCharacter (int com_port)
{
	unsigned char status = __x86_ioport_inb(UART_LINE_STATUS_REG_OF(com_port));
	return (status & 0x1) == 0;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                         _                                   //
 //  |  Basic CPU and system devices probing and initialization  |                                  //
 //  V                                                           V                                  //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : early_detect_bootcpu_core_clock_frequency
 * Description   : Probe the BSP CPU during early kernel boot phase.
 ****************************************************************************************************/

static status_t
early_probe_bootcpu (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	/* Must be the BSP running this code */
	assert ( __arch_x86_current_cpu == __arch_x86_boot_cpu );

	status_t status = __arch_x86_probe_and_parse_CPUID_information(__arch_x86_boot_cpu);
	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	if ( cpu_get_nominal_frequency_rating(__arch_x86_boot_cpu) == 0 )	 {
		status = early_detect_bootcpu_core_clock_frequency(sysconfig);
		if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
			return status;
	}

	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : early_detect_bootcpu_core_clock_frequency
 * Description   : Estimate the core clock frequency of the BSP CPU during early kernel boot phase.
 ****************************************************************************************************/

static status_t
early_detect_bootcpu_core_clock_frequency (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	/* Must be the BSP running this code */
	assert ( __arch_x86_current_cpu == __arch_x86_boot_cpu );

	/* Set up the i8254 PIT's counter no. 0 to 16bit counter width, LSB first, one-shot. */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_MODE_012,
		__arch_x86_i8253_SELCOUNTER_0 | __arch_x86_i8254_16BIT | __arch_x86_i8254_MODE_ONESHOT);

	/* . First I/O Write sets the least significant byte (LSB)
	 * . Second I/O Write sets the most significant byte (MSB) */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_COUNTER_0, 0);
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_COUNTER_0, 0);

	const volatile unsigned long long initial_timestamp = __arch_x86_read_timestamp_counter();
	for ( register volatile unsigned long iter = 0; iter < 1000000; ++iter );
	const volatile unsigned long long end_timestamp = __arch_x86_read_timestamp_counter();

	assert ( end_timestamp > initial_timestamp );

	/* Select the counter 0 and latch it for reading */
	__x86_ioport_outb(__arch_x86_IO_TIMER_i8253_MODE_012, __arch_x86_i8253_SELCOUNTER_0 | __arch_x86_i8254_LATCH);

	/* Read the counter's initial value:
	 * . First I/O Read contains the least significant byte (LSB)
	 * . Second I/O Read contains the most significant byte (MSB) */
	const unsigned char counter_l = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_0);
	const unsigned char counter_h = __x86_ioport_inb(__arch_x86_IO_TIMER_i8253_COUNTER_0);
	const unsigned int counter = (counter_h << 8) | counter_l;

	const unsigned long long timestamp_diff =											  /* wrap around */
		end_timestamp >= initial_timestamp ? end_timestamp - initial_timestamp : ~0ULL - initial_timestamp + end_timestamp;

	const unsigned long long cpu_core_nominal_frequency =
		(timestamp_diff * CONFIG_ARCH_x86_i8254_TIMER_FREQUENCY) / (0xFFFF /*16bit*/ - counter);

	cpu_set_nominal_frequency_rating(__arch_x86_boot_cpu, cpu_core_nominal_frequency);

	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_system_init_early_timers
 * Description   : Initialize the early system timers (e.g. i8245 PIT and mc146818 RTC) for support
 *                 of timing services during boot and before the local APIC is ready.
 ****************************************************************************************************/

static status_t
__arch_x86_system_init_early_timers (system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	status_t status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

#define _(_expr) 															\
	if ( ((status = (status_t) (_expr)) != SUCCESS) )			\
		break;

		/*
		 * Initialize and start the Programmable Interval Timer (PIT) i8254 timer.
		 */

		boot_printf_normal(BOOT_PRF_PREFIX(timer) "Initializing the system PIT i8254-type timer... ");

		_fnerr_QUIT_ON_ERROR ( __arch_x86_PIT_i8254_initialize(__arch_x86_PIT_timer, "PIT.i8254.timer", &status, CONFIG_ARCH_x86_i8254_TIMER_FREQUENCY,
																				 static_cast(object*,__sys_machine), NULL),
									  break, status, error_stage );

		/* Add the Programmable Interval Timer (PIT) i8254 timer to the system devices tree. */
		_fnerr_QUIT_ON_ERROR ( __sys_add_device_to_system(__arch_x86_PIT_timer), break, status, error_stage );

		if ( __sys_logger->log_level >= BOOTLOG_LEVEL_NORMAL )
			boot_printf_normal("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE "base_frequency: %'luHz" __CONSOLE_ANSI_SEQ_RESET ")." __CONSOLE_ENDL,
				__arch_x86_PIT_timer->base_frequency);
		else
			boot_printf_normal("OK" __CONSOLE_ENDL);

		/*
		 * Calibrate the Boot CPU internal Time-Stamp Counter (TSC) timer.
		 */

		boot_printf_normal(BOOT_PRF_PREFIX(timer) "Initializing the bootstrap CPU internal Time-Stamp Counter (TSC) timer... ");

		_fnerr_QUIT_ON_ERROR_specific (
			__arch_x86_current_cpu->tsc_timer = (void *)
				__arch_x86_CPU_TSC_timer_allocate("BSP_CPU.TSC.timer", __sys_kzmem, &status, __arch_x86_current_cpu, NULL),
			break, status, error_stage, __sys_Status_ERROR_Out_Of_Memory );

#if 0
		/* The boot CPU's Timestamp Counter (TSC) timer will be added to the system devices tree as a child
		 * device node later in the boot process when its CPU gets added to the system devices tree. */
		_fnerr_QUIT_ON_ERROR (__sys_add_device_to_system(__arch_x86_current_cpu->tsc_timer), break, status, error_stage );
#endif

		if ( __sys_logger->log_level >= BOOTLOG_LEVEL_NORMAL )
			boot_printf_normal("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE "frequency: %'luHz" __CONSOLE_ANSI_SEQ_RESET ")." __CONSOLE_ENDL,
				upcast(timer_t,__class_Timer,__arch_x86_current_cpu->tsc_timer)->tmr_tick_interval);
		else
			boot_printf_normal("OK" __CONSOLE_ENDL);

		/*
		 * Initialize and start the Real-Time Clock (RTC) mc146818 timer.
		 */

		boot_printf_normal(BOOT_PRF_PREFIX(timer) "Initializing the system Real-time Clock (RTC) mc146818-type timer... ");

		_fnerr_QUIT_ON_ERROR ( __arch_x86_RTC_mc146818_initialize(__arch_x86_RTC_timer, "RTC.mc146818.timer", &status, __arch_x86_mc146818_Timebase_1MHz,
																					 __arch_x86_mc146818_INT_Rate_16Hz, 0, static_cast(object*,__sys_machine), NULL),
									  break, status, error_stage );

		/* Add the system real-time clock mc146818-type timer to the system devices tree. */
		_fnerr_QUIT_ON_ERROR ( __sys_add_device_to_system(__arch_x86_RTC_timer), break, status, error_stage );

		if ( __sys_logger->log_level >= BOOTLOG_LEVEL_NORMAL )
			boot_printf_normal("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE "timebase_frequency: %'luHz" __CONSOLE_ANSI_SEQ_RESET ", "
					__CONSOLE_ANSI_SEQ_UNDERLINE "int_rate: %'luHz" __CONSOLE_ANSI_SEQ_RESET ")." __CONSOLE_ENDL,
				__x86_RTC_mc146818_tmbase2frequency(__arch_x86_RTC_timer->timebase_frequency),
				__x86_RTC_mc146818_intrate2frequency(__arch_x86_RTC_timer->interrupt_rate));
		else
			boot_printf_normal("OK" __CONSOLE_ENDL);

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {

		boot_printf_error("Failed! (%s)" __CONSOLE_ENDL "\n", _error_description(status));

		_fnerr_ROLLBACK_ON_ERROR_6 (error_stage,
			__sys_remove_device_from_system(__arch_x86_RTC_timer),
			deinit(__arch_x86_RTC_timer),
			__sys_remove_device_from_system(__arch_x86_current_cpu->tsc_timer),
			(kmemfree(__arch_x86_current_cpu->tsc_timer), __arch_x86_current_cpu->tsc_timer = NULL),
			__sys_remove_device_from_system(__arch_x86_PIT_timer);
			deinit(__arch_x86_PIT_timer),
		)

		return status;
	}

	return SUCCESS;
}

#ifdef CONFIG_SUBSYSTEM_SMBIOS

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : init_SMBIOS_subsystem
 * Description   : Initialize the System Management BIOS (SMBIOS) on supported systems.
 ****************************************************************************************************/

static status_t
init_SMBIOS_subsystem (system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	status_t status = subsystem_SMBIOS_initialize(&__sys_subsystems_information.SMBIOS.smbios_descriptor);
	if ( status != SUCCESS )
		return status;

	status = subsystem_SMBIOS_enumerate(&__sys_subsystems_information.SMBIOS.smbios_descriptor,
													&__sys_subsystems_information.SMBIOS.smbios_information);
	if ( status != SUCCESS )
		return status;

	if ( __sys_logger->log_level >= BOOTLOG_LEVEL_VERBOSE ) {
			__subsystem_SMBIOS_print_collective_information(&__sys_subsystems_information.SMBIOS.smbios_descriptor,
																		&__sys_subsystems_information.SMBIOS.smbios_information);
	}

	subsystem_SMBIOS_shutdown(&__sys_subsystems_information.SMBIOS.smbios_descriptor);

	return status;
}

#endif /* CONFIG_SUBSYSTEM_SMBIOS */

#ifdef CONFIG_SUBSYSTEM_ACPI

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : init_ACPI_subsystem
 * Description   : Start and initialize the ACPI subsystem and the ACPICA framework on supported platforms.
 ***********************************************************************************************************/

static status_t
init_ACPI_subsystem (system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	/* Update the ACPI firmware about the interrupt model the system is using. */
	unsigned long apic_model = __subsystem_ACPI_IRQ_MODEL_APIC;
	status_t status = __acpi_evaluate_object_integer(&__sys_subsystems_information.ACPI.acpi_descriptor, NULL,
																	 "\\_PIC", NULL, 0, &apic_model);

	if ( unlikely ( status != SUCCESS && status != __subsys_ACPI_Status_AE_NOT_FOUND ) )
		return status;

	return __arch_x86_probe_ACPI_System(sysconfig);
}

#endif /* CONFIG_SUBSYSTEM_ACPI */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
