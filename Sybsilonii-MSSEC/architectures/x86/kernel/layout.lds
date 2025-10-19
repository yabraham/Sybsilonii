
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    layout.lds                                                                      **
 **  Description: Linker script for linking the relocatable kernel object.                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

#include <system/configuration.h>
#include <architecture/boot/bootaddrs.h>
#include <linker_macros.ldsm>

#ifndef OUTPUT_DIR
#	error ERROR: Output directiory (OUTPUT_DIR) is not defined.
#endif

#ifndef OUTPUT_BASEDIR
#	error ERROR: Base output directiory (OUTPUT_BASEDIR) is not defined.
#endif

#ifndef SUBDIR_OBJS_LIB
#	error ERROR: Subdirectory objects library name macro (SUBDIR_OBJS_LIB) is not defined.
#endif

#ifndef SUBDIR_OBJS_RELOCATABLE
#	error ERROR: Subdirectory objects relocatable library name macro (SUBDIR_OBJS_RELOCATABLE) is not defined.
#endif

#ifndef CONFIG_MACHINE_PAGE_SIZE
#	error ERROR: The kernel start address (CONFIG_MACHINE_PAGE_SIZE) is not defined in the configuration file.
#endif

#ifndef __linker_DEFINE_CURRENT_SUBDIRECTORY_AS_LINKER_SECTIONS
#	error ERROR: Linker macro __linker_DEFINE_CURRENT_SUBDIRECTORY_AS_LINKER_SECTIONS is not defined.
#endif

#define PAGE_SIZE CONFIG_MACHINE_PAGE_SIZE

#ifdef __x86_64__
OUTPUT_FORMAT("elf64-x86-64", "elf64-x86-64", "elf64-x86-64")	/* endianness: default, big, little */
OUTPUT_ARCH(i386:x86-64)
STARTUP(OUTPUT_DIR/init/kernel_lm64bit_entry.o)
#elif defined(__x86_32__) || defined(__i386__)
OUTPUT_FORMAT("elf32-i386", "elf32-i386", "elf32-i386")	/* endianness: default, big, little */
OUTPUT_ARCH(i386)
STARTUP(OUTPUT_DIR/init/kernel_pm32bit_entry.o)
#else
#	error ERROR: Could not determine the target x86 architecture (either "__x86_64__" for x86-64 or "__x86_32__"/"__i386__" for x86/ia32)
#endif

/*
 * A side node:
 * This linker script does NOT determine the layout (i.e. positions) of the sections here as the linker
 * produces a relocatable object with this linker script, and the final kernel image is postponed until
 * after the relocatable (this) stage. This script merely aggregates the objects into the relevant sections.
 * Refer to the `kernel/final.lds' linker script file in for the memory layout of the final kernel image.
 */

SECTIONS
{
	.parameters : { OUTPUT_DIR/kernel/bootstrap/bootstrap_parameters.o(.data .bss); }

/*
	__linker_DEFINE_SUBDIRECTORY_AS_LINKER_SECTIONS(.hal, abstractions, SUBDIR_OBJS_RELOCATABLE)
	__linker_DEFINE_SUBDIRECTORY_AS_LINKER_SECTIONS(.machine, machine, SUBDIR_OBJS_RELOCATABLE)
*/

#ifdef PLATFORM
	.platform_init : {
#		include "init/scripts/platform_init.lds.inc"
	}
#endif /* PLATFORM */

	__linker_DEFINE_SUBDIRECTORY_AS_LINKER_SECTIONS(.system, machine/thread, entry/system_thread_entry.o)
	__linker_DEFINE_SUBDIRECTORY_AS_LINKER_SECTIONS(.system, machine/thread, exit/system_thread_exit.o)

	__linker_DEFINE_SUBDIRECTORY_AS_LINKER_SECTIONS(.drivers, machine/thread, entry/driver_thread_entry.o)
	__linker_DEFINE_SUBDIRECTORY_AS_LINKER_SECTIONS(.drivers, machine/thread, exit/driver_thread_exit.o)
}

/* ### Sof (EOF) ################################################################################# */
