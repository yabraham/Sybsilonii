
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : kernel/start.c                                                                 **
 **  Description : Main entry point for the kernel after basic execution environment has been     **
 **                set up by the bootstrap code.                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The __kernel_Start function establishes the kernel run-time environment and brings up the    **
 **  system: Initializing the architectural operating environment, configuring and bringing up    **
 **  the host processors, setting up the kernel address space, initializing the kernel OS data    **
 **  structures, system objects and low-level kernel subsystems, setting up the interrupt hardwa- **
 **  re and handling functionality, initializing the system timer, loading device and bus drivers **
 **  and perform peripheral devices enumeration, configuration and initialization and finally st- **
 **  arts up the user interfaces.                                                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in UTF-8 Unicode (ISO 10646) character set with tabstop set to 3.      **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* --------------------------------------------------------------------------------------------------- */

#include <system/configuration.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/system/Startup.h>
#include <memory-management/mm_init.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <memory-management/translation.h>
#include <memory-management/mm_percpu_memory.h>
#include <power-management.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/objects.h>
#include <kernel/kernel_symbols_table.h>
#include <kernel/interrupt.h>
#include <time/time_management_init.h>
#include <ksymbols.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <kernel/namespace.h>
#include <system/namespace.h>
#include <driver/namespace.h>
#include <memory.h>
#include <machine/interrupt_handling.h>
#include <classes/thread.h>
#include <kernel/scheduler.h>
#include <kernel/debugging.h>
#include <utilities/alignment.h>
#include <boot/boot_print.h>
#include <init/kframeunwind_init.h>
#include <init/kernel_init.h>
#include <init/machine_init.h>
#include <init/cpus_init.h>
#include <init/environment_init.h>
#include <thread.h>
#include <system/address_space.h>
#include <driver/address_space.h>
#include <uprogram.h>
#include <locale/symbols.h>
#include <kernel/devices.h>
#include <utilities/humanize_number.h>
#include <compiler.h>
#include <ctype.h>
#include <stacktrace.h>
#include <system/version.h>
#include <system/system_description.h>
#include <system/system_devices_tree.h>

/* --------------------------------------------------------------------------------------------------- */

#define __SPLASH_MIN_WIDTH 114

#ifdef DEBUG
#	define DEBUG_SUFFIX	" [DBG]"
#else /* !DEBUG */
#	define DEBUG_SUFFIX	""
#endif /* DEBUG */

extern void null_proc(void) {}

extern bootmemory_allocator_t __sys_mm_bootmemory_allocator;
extern const virt_addr_t __sys_boot_stack_virtual_pointer;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern int printf (const char *fmt, ...);
extern int puts (const char* str);

static int compute_splash_width (void);
static void print_general_information (int width);

static inline void announce_architecture_information (void);
static inline void announce_memory_information (void);
static inline void announce_architecture_facilities (void);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                    _                      ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░  THE KERNEL COMMON STARTING POINT  ░░░▒▒▓█  |                                       //
 //  V                                                      V                     ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __kernel_Start
 * Description   : This is the main entry point to the kernel.
 * Parameters    : @boot_params - The bootstrap parameters block.                                ░░░▒▒▓█
 *******************************************************************************************************/

extern _Noreturn void
__kernel_Start (const bootstrap_parameters_t *const boot_params)
{
	debug_printf_function_trace("boot_params=%p", boot_params);

	function_precondition ( boot_params != NULL );
	function_precondition ( boot_params->sysconfig != NULL );

	__sys_disable_interrupts();

	ON_FUNCTION_TRACE(puts(__CONSOLE_ENDL));

	puts(__CONSOLE_ANSI_SEQ_RESET);

	system_configuration_t *const sysconfig = boot_params->sysconfig;

	const int splash_width = compute_splash_width();

	/* ___________________________________________________________________________________________________________
	 * Print the splash screen.
	 */

#define RESET		__CONSOLE_ANSI_SEQ_RESET
#define BKG			__CONSOLE_ANSI_SEQ_C_BKG_BLUE
#define LOGO		__CONSOLE_ANSI_SEQ_C_BRWHITE
#define TITLE1		BKG __CONSOLE_ANSI_SEQ_C_BRWHITE
#define TITLE2		__CONSOLE_ANSI_SEQ_C_BKG_WHITE __CONSOLE_ANSI_SEQ_C_BRBLACK
#define FOOTNOTE	BKG __CONSOLE_ANSI_SEQ_C_BRWHITE

	printf("\r" RESET " " BKG "%*c" RESET "\r " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "           -------    -------.             " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "         -- ooOOo `--' ooOOoo -.           " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "        -  oOOOOOOo. .oOOOOOOo -           " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "     ---. -OOOOOOOOo oOOOOOOOoo .---       " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "   --      oOOOOOOOo oOOOOOOOoo     --.    " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "   - -oOOOo oOOOOOOO  oOOOOOOOo  oOOo  -   " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "  | .oOOOOOo oOOOOo    oOOOOo  oOOOOOo  |  " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "  . oOOOOOOOo      oooo       oOOOOOOOo .  " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "  | oOOOOOOOOo  ooOOOOOOoo   OOOOOOOOOo |  " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "  . .OOOOOOOo  oOOOOOOOOOOo  OOOOOOOOo .   " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "  `- ooOOOOo oOOOOOOOOOOOOOo  oOOOOOo -/   " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "   `- oOOOo .OOOOOOOOOOOOOOOo. --  ---     " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "     ----  oOOOOOOOOOOOOOOOOOOo  .-  " TITLE1 " _______       __    _____ __ __" BKG "             __ __" RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "       -  oOOOOOOOOOOOOOOOOOOOOo -   " TITLE2 "|    ___" TITLE2 "|" TITLE1 "__ __" TITLE2 "|  |" TITLE1 "__" TITLE2 "|   __(__)  " TITLE2 "|" TITLE1 "_____ _____" TITLE2 "(__)__)" BKG "   " RESET __CONSOLE_ENDL " ", splash_width, ' ');
	printf(BKG "%*c" RESET "\r " BKG LOGO "       - .OOOOOOOOOOOOOOOOOOOOOOo \\  " TITLE2 "|" TITLE2 "___    |  |  |  _  |__   |  |  |  _  |     |  |  " TITLE2 "|" BKG LOGO " - MSSEC " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "       -  oOOOOOOOOOOOOOOOOOOOOO. /  " TITLE2 "|" TITLE2 "_______|___  |_____|_____|__|__|_____|__|__|__|__" TITLE2 "|" BKG "  " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "        `  ooooooOOOOOOOOOOoooo  /           " TITLE2 "(" TITLE2 "_____" TITLE2 "|" BKG FOOTNOTE " ● Management Software System for Embedded Computers (MSSEC)  " RESET __CONSOLE_ENDL, splash_width, ' ');
	printf(RESET " " BKG "%*c" RESET "\r " BKG LOGO "         `------  ---------  ---'           " RESET __CONSOLE_ENDL, splash_width, ' ');

	printf(RESET " " BKG "%*c" RESET "\r " RESET __CONSOLE_ENDL, splash_width, ' ');

#undef RESET
#undef BKG
#undef LOGO
#undef TITLE1
#undef TITLE2
#undef FOOTNOTE

#define _COPYRIGHT_YEARS "2015-2024"

	puts(__CONSOLE_ANSI_SEQ_RESET);

#define __copyright_string_plain_fmt		" Sybsilonii-MSSEC operating system version %s (%.17s)%.6s Copyright " __encoding_symbol_COPYRIGHT " " _COPYRIGHT_YEARS " Yaniv.Abraham at yahoo.com  "
#define __copyright_string_colored_fmt		__CONSOLE_ANSI_SEQ_C_BKG_WHITE __CONSOLE_ANSI_SEQ_C_BLUE " Sybsilonii-MSSEC operating system version %s (%.17s)%.6s Copyright " __encoding_symbol_COPYRIGHT " " _COPYRIGHT_YEARS " Yaniv.Abraham at yahoo.com  "

#define __buildinfo_TOOLCHAIN_LIMIT	35
#define __buildinfo_string_plain_fmt		" Built (#%u)" DEBUG_SUFFIX " on %.37s with %.*s by %.15s@%.25s  "
#define __buildinfo_string_colored_fmt		__CONSOLE_ANSI_SEQ_C_BKG_WHITE __CONSOLE_ANSI_SEQ_C_BLACK " Built (#%u)" DEBUG_SUFFIX " on %.37s with %.*s by %.15s@%.25s  "

#define __disclaimar_string_plain_fmt		" This software is protected by copyright. Consult the LICENSE file and the LICENSES/ subdirectory for license information.  "
#define __disclaimar_string_colored_fmt	__CONSOLE_ANSI_SEQ_C_BKG_WHITE __CONSOLE_ANSI_SEQ_C_BLACK " This software is protected by copyright. Consult the LICENSE file and the LICENSES/ subdirectory for license information.  "

	print_general_information(splash_width);

	/* ___________________________________________________________________________________________________________
	 * System bringup start here...
	 */

	memset(&__sys_system_parameters, 0, sizeof(__sys_system_parameters));

	extern system_logger_t __sys_system_logger;

	__sys_system_resources.system_logger = &__sys_system_logger;
	__sys_system_resources.system_logger->log_level = BOOTLOG_LEVEL_VERBOSE;

	status_t status = __sys_Status_ERROR_General_Fault;

	if ( __sys_system_resources.system_logger->log_level == BOOTLOG_LEVEL_QUIET )
		puts("Starting the kernel... ");

#define BREAK_ON_ERROR(func_call)																\
		status = func_call;																			\
		if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) )		\
			break;

#ifdef CONFIG_KERNEL_DEBUGGING_DWARF
	/* Initialize debugging information used by exception handlers. */
	__init_debugging_DWARF_exception_context(sysconfig);
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF */

	do {

		__sys_disable_interrupts();

		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing system information... ");
		/* Initialize the system information common to all subsystems. */
		BREAK_ON_ERROR ( initialize_system_information(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: System information was initialized succssfully." __CONSOLE_ENDL);

		/* Initialize the boot CPU kernel stack. */
		BREAK_ON_ERROR ( __arch_setup_boot_stack(sysconfig) );

		/* Initialize the system static objects. */
		BREAK_ON_ERROR ( initialize_kernel_static_objects(sysconfig) );

		/* Set up the physical memory map. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Setting up the physical memory map... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( __arch_setup_physical_memory_map(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Physical memory map set up successfully." __CONSOLE_ENDL);

		/* Set up the virtual memory map if supported by the underlying architecture. */
		BREAK_ON_ERROR ( __arch_setup_virtual_memory_map(sysconfig) );

		extern void init_system_memory_parameters (const system_configuration_t *);
		init_system_memory_parameters(sysconfig);

		/* Set up the kernel's own address space. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Establishing the kernel address space... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( __sys_establish_kernel_address_space(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Kernel address space was established." __CONSOLE_ENDL);

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Set up the bootstrap memory allocator. */
		extern status_t setup_bootstrap_memory_allocator (const system_configuration_t*);
		boot_puts_debug("MM: Setting up the bootstrap memory allocator... ");
		BREAK_ON_ERROR ( setup_bootstrap_memory_allocator(sysconfig) );
		boot_puts_debug("MM: DONE: Bootstrap memory allocator was set up.");

		/* Initialize the system devices tree */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the system devices tree... ");
		BREAK_ON_ERROR ( __sys_init_system_devices_tree(sysconfig) );
		boot_puts_debug("DONE: System devices tree was initialized successfully.");

		boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Initialize the global system description. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the global system description... ");
		BREAK_ON_ERROR ( __sys_init_global_system_description(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The global system description was set up successfully.");

#ifdef CONFIG_KERNEL_SYMBOLS
		/* Initialize the kernel symbols table. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initialize the kernel symbols table... ");
		BREAK_ON_ERROR ( initialize_kernel_symbols_table(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The kernel symbols table was up successfully.");

		/* Initialize the kernel symbols directory. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initialize the kernel symbols directory... ");
		BREAK_ON_ERROR ( initialize_kernel_symbols_directory(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The kernel symbols directory was up successfully.");

#endif /* CONFIG_KERNEL_SYMBOLS */

		/* Initialize the kernel call frame unwind mechanisms. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initialize the kernel call frame unwind mechanisms... ");
		BREAK_ON_ERROR ( initialize_kernel_frame_unwind_handling(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The kernel call frame unwind was up successfully.");

		/* Probe the boot CPU about information such as vendor and model. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Performing early architecture-specific initialization... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( arch_early_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Early architecture-specific initialization completed successfully.");

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Initialize the global system parameters common to all subsystems. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the host machine... ");
		BREAK_ON_ERROR ( initialize_machine(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Machine was initialized successfully.");

		/* Perform platform-specific early stage initialization */
#ifdef PLATFORM
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Perform platform-specific early initialization... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( platform_early_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Platform-specific early initialization completed successfully." __CONSOLE_ENDL);
#endif

		/* Print some information to the console */
		announce_architecture_information();
		announce_memory_information();

		boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Bootstrap the memory management subsystem. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing memory management subsystem... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( memory_management_initialize(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Memory management subsystem initialized successfully." __CONSOLE_ENDL);

		/* Initialize the generic kernel memory allocator ‘kmemallocator’. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the kernel memory allocators... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( kernel_memory_allocator_initialize(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The kernel memory allocators initialized successfully." __CONSOLE_ENDL);

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Initialize the global system resources common to all subsystems. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing global system resources... ");
		BREAK_ON_ERROR ( initialize_system_resources(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Global system resources initialized succssfully.");

		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the kernel sectional symbols tables... ");
		BREAK_ON_ERROR ( initialize_kernel_section_symbols_table(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Kernel sectional symbols tables initialized successfully.");

		/* Set up the drivers shared address space. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the drivers address space... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( __sys_initialize_drivers_address_space(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Drivers address space initialized successfully." __CONSOLE_ENDL);

		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initialize the kernel namespace... ");
		BREAK_ON_ERROR ( initialize_kernel_namespace(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The kernel namespace initialized successfully.");

		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initialize the system namespace... ");
		BREAK_ON_ERROR ( initialize_system_namespace(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The system namespace initialized successfully.");

		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initialize the drivers namespace... ");
		BREAK_ON_ERROR ( initialize_drivers_namespace(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The drivers namespace initialized successfully.");

#ifdef CONFIG_KERNEL_MODULES
		/* Scan the list of loadable kernel modules (LKM) in the kernel system imaqge and
		 * prepare them for loading and execution by perform address binding and relocation. */
		BREAK_ON_ERROR ( __sys_init_kernel_modules_objects(sysconfig) );
#endif /* CONFIG_KERNEL_MODULES */

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Initialize and start up the interrupt allocation and management subsystem. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the interrupt management subsystem... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( __sys_interrupt_subsystem_initialize(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The interrupt management subsystem initialized successfully.");

		boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* System bring up --
		 * Perform kernel architecture-specific initialization to initialize the system */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Perfoming architecture-specific initialization... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( arch_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The architecture-specific initialization completed successfully.");

		/* Perform platform-specific initialization to initialize the system */
#ifdef PLATFORM
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Perfoming platform-specific initialization... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( platform_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The platform-specific initialization completed successfully.");
#endif

		__sys_NR_CPUs = __sys_system_parameters.nr_lCPUs;
		assert ( __sys_machine != NULL );
		__sys_machine->nr_lCPUs = __sys_system_parameters.nr_lCPUs;

		boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		announce_architecture_facilities();

		boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Initialize and start up the time management subsystem and the kernel timer queues. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the time management subsystem... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( time_management_initialize(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The time management subsystem initialized successfully." __CONSOLE_ENDL);

		/* Initialize the CPU thread schedulers and runqueues. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the scheduling subsystem... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( __sys_Scheduling_subsystem_initialize(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The scheduling subsystem initialized successfully." __CONSOLE_ENDL);

		boot_puts_normal(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Perform common CPU initialization to all online CPUs in the system. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing system CPUs... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( cpus_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The system CPUs initialized successfully." __CONSOLE_ENDL);

		/* Initialize and start up the power management subsystem and enable power management events. */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Initializing the power management subsystem... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( power_management_initialize(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: The power management subsystem initialized successfully." __CONSOLE_ENDL);

		/* Perform kernel architecture-specific post-bootstrap initialization */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Performing late architecture initialization procedure... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( arch_late_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Late architecture initialization completed successfully." __CONSOLE_ENDL);

		/* Perform platform-specific initialization to initialize the system */
#ifdef PLATFORM
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Performing late platform initialization procedure... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( platform_late_init(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: Late platform initialization completed successfully." __CONSOLE_ENDL);
#endif

		/* Set up the system address space. */
		BREAK_ON_ERROR ( __sys_init_system_address_space(sysconfig) );

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Set up the driverland address space. */
		BREAK_ON_ERROR ( __sys_init_kernel_device_driver_modules(sysconfig) );

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		/* Probe the busses for peripheral devices, after all built-in device drivers
		 * have been loaded and able to probe their devices.
		 */
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "Probing the system for attached peripheral devices... " __CONSOLE_ENDL);
		BREAK_ON_ERROR ( discover_system_devices(sysconfig) );
		boot_puts_debug(BOOT_PRF_PREFIX(sys) "DONE: System probing for attached peripheral devices completed." __CONSOLE_ENDL);

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		BREAK_ON_ERROR ( __sys_start_userland_programs(sysconfig) );

		boot_puts_verbose(__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

		BREAK_ON_ERROR ( __sys_kernel_init_complete(sysconfig) );

		status = SUCCESS;

	} while (0);

#undef BREAK_ON_ERROR

	/* ___________________________________________________________________________________________________________
	 * ... and ends here.
	 */

	puts(__CONSOLE_ANSI_SEQ_RESET);

	if ( unlikely ( status != SUCCESS ) ) {
		boot_puts_error(__CONSOLE_ENDL ".___________________________________________________________________________________________________." __CONSOLE_ENDL);

#define _FAILURE_SUBJECT " (!) Operating system initialization has failed: "

		if ( _status_is_associate_subsystem(status) )
			boot_printf_error(_FAILURE_SUBJECT "Subsystem: " __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET ". Error: %s [" __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET"]." __CONSOLE_ENDL,
				_error_subsystem_name(status), _error_description(status), _error_code_name(status));
		else
			boot_printf_error(_FAILURE_SUBJECT "%s [" __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET "]." __CONSOLE_ENDL,
				_error_description(status), _error_code_name(status));

		boot_puts_error("     (See the kernel boot messages above for more information).\n" __CONSOLE_ENDL);

//		*(volatile unsigned long*)0xb8000 = 0x2f4b2f4fLU;
		__cpu_halt_disable_interrupts();

		for(;;)
			__cpu_pause();

	} else {
		if ( __sys_logger->log_level == BOOTLOG_LEVEL_QUIET )
			puts("OK. " __CONSOLE_ENDL);
	}

	/* ______________________________________________________________________________________________________________
	 * System thread has been spawned. Now pass control to it. Never returns.
	 * From this point on any code execution is encapsulated in (well-defined) threads,
	 * i.e. every code execution is associated with at least one thread and its own runtime stack.
	 * (Multiprocessors' system threads are spawned by ‘__kernel_Main_trampoline’ in ‘kernel/main/trampoline.c’)
	 */
	__thread_execute(__sys_syskthread);

	/* the system thread should never return. */

	boot_printf_critical(".----------------------------------------------------------------------------------------------------------------------------------." __CONSOLE_ENDL
								" (!!!) System critical failure: " __CONSOLE_ANSI_SEQ_UNDERLINE "%s" __CONSOLE_ANSI_SEQ_RESET " [" __CONSOLE_ANSI_SEQ_BOLD "%s" __CONSOLE_ANSI_SEQ_RESET "].\n" __CONSOLE_ENDL,
								"System thread of the boot CPU failed to spawn or failed during execution",
								_error_code_name(__sys_Status_ERROR_General_Fault));

	__cpu_halt_disable_interrupts();

	for(;;)
		__cpu_pause();
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : print_general_information
 * Description   : Print general system and software information on the start of the boot.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @width - The width of the console on which to print.
 *******************************************************************************************************/

static void print_general_information (int width)
{
	char copyright[200];
	char buildinfo[200];
	char disclaimer[200];

	snprintf(copyright, sizeof(copyright), __copyright_string_colored_fmt, __Sybsilonii_version, __Sybsilonii_release_date, DEBUG_SUFFIX);
	strip_string_consecutive_whitespaces(copyright);

	snprintf(buildinfo, sizeof(buildinfo), __buildinfo_string_colored_fmt, __Sybsilonii_build_seqnum, __Sybsilonii_build_date,
				isspace(__Sybsilonii_build_toolchain[__buildinfo_TOOLCHAIN_LIMIT - 1])
					? __buildinfo_TOOLCHAIN_LIMIT - 1 : __buildinfo_TOOLCHAIN_LIMIT, __Sybsilonii_build_toolchain,
				__Sybsilonii_build_user, __Sybsilonii_build_hostname);
	strip_string_consecutive_whitespaces(buildinfo);

	snprintf(disclaimer, sizeof(disclaimer), __disclaimar_string_colored_fmt);

	puts("\r " __CONSOLE_ANSI_SEQ_C_BKG_WHITE __CONSOLE_ANSI_SEQ_C_BLACK " ");
	for ( int i = 2; i < width; ++i )
		puts("-");
	puts(" " __CONSOLE_ANSI_SEQ_RESET "\n");

	printf(__CONSOLE_ANSI_SEQ_RESET "\r " __CONSOLE_ANSI_SEQ_C_BKG_WHITE "%*c" __CONSOLE_ANSI_SEQ_RESET " ", width, ' ');
	printf(__CONSOLE_ANSI_SEQ_RESET "\r %s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL " ", copyright);

	printf(__CONSOLE_ANSI_SEQ_RESET "\r " __CONSOLE_ANSI_SEQ_C_BKG_WHITE "%*c" __CONSOLE_ANSI_SEQ_RESET " ", width, ' ');
	printf(__CONSOLE_ANSI_SEQ_RESET "\r %s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL " ", buildinfo);

	printf(__CONSOLE_ANSI_SEQ_RESET "\r " __CONSOLE_ANSI_SEQ_C_BKG_WHITE "%*c" __CONSOLE_ANSI_SEQ_C_BLACK "■  " __CONSOLE_ANSI_SEQ_RESET " ", width - 3, ' ');
	printf(__CONSOLE_ANSI_SEQ_RESET "\r %s" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL " ", disclaimer);

	puts("\r " __CONSOLE_ANSI_SEQ_C_BKG_WHITE __CONSOLE_ANSI_SEQ_C_BLACK " ");

	for ( int i = 2; i < width; ++i )
		puts("-");

	puts(" " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL "\n");
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : announce_architecture_information
 * Description   : Print information about the underlying architecture, such CPU vendor and model.
 *******************************************************************************************************/

static inline void
announce_architecture_information (void)
{
	const cpu_t *const boot_cpu = __sys_boot_cpu;

	boot_printf_normal(__CONSOLE_ANSI_SEQ_RESET
		"System: " __CONSOLE_ANSI_SEQ_BOLD "The processor architecture is %s" __CONSOLE_ANSI_SEQ_RESET " model "
		__CONSOLE_ANSI_SEQ_BOLD "%s" __encoding_symbol_REGISTERED " CPU %s",
		__sys_system_parameters.architecture_descriptive_name, cpu_vendor_name(boot_cpu), cpu_model_name(boot_cpu)
	);

	const frequency_t nominal_frequency_rating = cpu_get_nominal_frequency_rating(__sys_boot_cpu);
	const frequency_t minimum_frequency_rating = cpu_get_minimum_frequency_rating(__sys_boot_cpu);
	const frequency_t maximum_frequency_rating = cpu_get_maximum_frequency_rating(__sys_boot_cpu);

	char fmted_freq_str[32];

	if ( nominal_frequency_rating > 0 )
		boot_printf_normal(" @ %s",
			__snprintf_frequency_with_suffix(nominal_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else if ( minimum_frequency_rating > 0 && maximum_frequency_rating > 0 )
		boot_printf_normal(" @ %s/%s",
			__snprintf_frequency_with_suffix(minimum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true),
			__snprintf_frequency_with_suffix(maximum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else if ( minimum_frequency_rating > 0 && maximum_frequency_rating <= 0 )
		boot_printf_normal(" @ %s",
			__snprintf_frequency_with_suffix(minimum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));
	else if ( minimum_frequency_rating <= 0 && maximum_frequency_rating > 0 )
		boot_printf_normal(" @ %s",
			__snprintf_frequency_with_suffix(maximum_frequency_rating, fmted_freq_str, sizeof(fmted_freq_str), true));

	boot_printf_normal(__CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : announce_memory_information
 * Description   : Print information about the memory, such as total size and available memory size.
 *******************************************************************************************************/

static inline void
announce_memory_information (void)
{
	char total_memory_size[32], free_memory_size[32];

	snprintf_humanize_size_short(total_memory_size, sizeof(total_memory_size) - 1, __sys_system_parameters.Memory_Size, "B", 1024, ",");
	snprintf_humanize_size_short(free_memory_size, sizeof(free_memory_size) - 1, __sys_system_parameters.Free_Memory_Size, "B", 1024, ",");

	boot_printf_normal(__CONSOLE_ANSI_SEQ_RESET "Memory: " __CONSOLE_ANSI_SEQ_BOLD
		"Detected a total of %'zu bytes (%s) of System RAM" __CONSOLE_ANSI_SEQ_RESET " of which "
		__CONSOLE_ANSI_SEQ_BOLD "%'zu bytes (%s) are free" __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,
		__sys_system_parameters.Memory_Size, total_memory_size, __sys_system_parameters.Free_Memory_Size, free_memory_size
	);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : announce_architecture_facilities
 * Description   : Print the major features of the underlying architecture.
 *******************************************************************************************************/

static inline void
announce_architecture_facilities (void)
{
	/* Hardware Multithreading */
	if ( __sys_system_parameters.arch_Support_Multiprocessors && __sys_system_parameters.nr_lCPUs > 1 )
		boot_puts_normal(BOOT_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_BOLD
		__encoding_symbol_BULLETIN_BIG " This system supports multiprocessing and hardware simultaneous multithreading." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	/* Memory protection and isolation */
	if ( __sys_system_parameters.arch_Support_MemoryProtection )
		boot_puts_normal(BOOT_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_BOLD __encoding_symbol_BULLETIN_BIG " This system supports hardware memory protection and isolation." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
	else
		boot_puts_normal(BOOT_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_BOLD __encoding_symbol_BULLETIN_BIG " This system lacks memory protection and isolation hardware." __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);
}

static int
compute_splash_width (void)
{
	char copyright[200];
	char buildinfo[200];
	char disclaimer[200];

	int copyright_strlen =
		snprintf(copyright, sizeof(copyright), __copyright_string_plain_fmt, __Sybsilonii_version, __Sybsilonii_release_date, DEBUG_SUFFIX);

	int buildinfo_strlen = snprintf(buildinfo, sizeof(buildinfo), __buildinfo_string_plain_fmt,
											  __Sybsilonii_build_seqnum, __Sybsilonii_build_date,
											  isspace(__Sybsilonii_build_toolchain[__buildinfo_TOOLCHAIN_LIMIT - 1])
											  		? __buildinfo_TOOLCHAIN_LIMIT - 1 : __buildinfo_TOOLCHAIN_LIMIT, __Sybsilonii_build_toolchain,
											  __Sybsilonii_build_user, __Sybsilonii_build_hostname);

	int disclaimer_strlen = snprintf(disclaimer, sizeof(disclaimer), __disclaimar_string_plain_fmt);

	return max(max(max(copyright_strlen, buildinfo_strlen), disclaimer_strlen), __SPLASH_MIN_WIDTH);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
