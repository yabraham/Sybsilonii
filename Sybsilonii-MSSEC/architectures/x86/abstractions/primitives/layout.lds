
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    context_switch/layout.lds                                                       **
 **  Description: Linker script for the context switch setup in the kernel image.                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

#include <system/configuration.h>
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

#ifndef __linker_DEFINE_CURRENT_SUBDIRECTORY_AS_LINKER_SECTIONS
#	error ERROR: Linker macro __linker_DEFINE_CURRENT_SUBDIRECTORY_AS_LINKER_SECTIONS is not defined.
#endif

#ifndef CONFIG_MACHINE_PAGE_SIZE
#	error ERROR: The kernel start address (CONFIG_MACHINE_PAGE_SIZE) is not defined in the configuration file.
#endif

#define PAGE_SIZE CONFIG_MACHINE_PAGE_SIZE

SECTIONS
{
	.core.text : {
		OUTPUT_DIR/context_switch.o(.text .rodata)
		OUTPUT_DIR/thread.o(.text .rodata)
	}
	.core.data : {
		OUTPUT_DIR/context_switch.o(.data .bss)
		OUTPUT_DIR/thread.o(.data .bss)
	}
}

/* ### Sof (EOF) ################################################################################# */
