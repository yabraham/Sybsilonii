
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    x86/machine/drivercall/layout.lds                                               **
 **  Description: Linker script for the x86 drivercall mechanism and handling functionality.      **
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

SECTIONS
{
	.drivercalls.text : {
		OUTPUT_DIR/drivercall_entry.o(.text .rodata)
		OUTPUT_DIR/drivercall_handling.o(.text .rodata)
		OUTPUT_DIR/drivercall_exit.o(.text .rotdata)
	}
	.drivercalls.data : {
		OUTPUT_DIR/drivercall_entry.o(.data .bss)
		OUTPUT_DIR/drivercall_handling.o(.data .bss)
		OUTPUT_DIR/drivercall_exit.o(.data .bss)
	}
}

/* ### Sof (EOF) ################################################################################# */
