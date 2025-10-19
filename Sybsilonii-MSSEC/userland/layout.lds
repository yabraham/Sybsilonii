
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    userland/layout.lds                                                             **
 **  Description: Linker script for the OS-builtin userspace objects.                             **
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

#ifndef MERGED_SUBDIRS_LIBNAME
#	error ERROR: Subdirectory objects relocatable library name macro (MERGED_SUBDIRS_LIBNAME) is not defined.
#endif

#ifndef MERGED_SUBDIRS_RELOCATABLE
#	error ERROR: Subdirectory objects relocatable library name macro (MERGED_SUBDIRS_RELOCATABLE) is not defined.
#endif

#ifndef __linker_DEFINE_CURRENT_SUBDIRECTORY_AS_LINKER_SECTIONS
#	error ERROR: Linker macro __linker_DEFINE_CURRENT_SUBDIRECTORY_AS_LINKER_SECTIONS is not defined.
#endif

SECTIONS
{
	.text : {
		OUTPUT_DIR/init.o(.text .rodata)
		OUTPUT_DIR/address_space.o(.text .rodata)
		OUTPUT_DIR/thread.o(.text .rodata)
	}

	.userland.directory : {
		OUTPUT_DIR/directory.o(.rodata)
	}

	.userland.objects : {
		OUTPUT_DIR/userland.o(.userland.objects)
	}
}

/* ### Sof (EOF) ################################################################################# */
