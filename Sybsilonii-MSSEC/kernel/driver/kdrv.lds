
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kdrv.lds                                                                        **
 **  Description: Linker script for linking a loadable kernel driver module (LKM).                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

#include <linker_script.h>

#ifndef PAGE_SIZE
#	error ERROR: The architecture page size (PAGE_SIZE) is not defined.
#endif

#ifndef OUTPUT_DIR
#	error ERROR: Output directiory (OUTPUT_DIR) is not defined.
#endif

#ifndef PAGE_SIZE
#	define PAGE_SIZE CONFIG_MACHINE_PAGE_SIZE
#endif

PHDRS
{
	header PT_LOAD;
	text PT_LOAD;
	data PT_LOAD;
}

SECTIONS
{
	.header : {
		KDRV_HDR_OBJ(*)
	} : header

	.text ALIGN(PAGE_SIZE) : {
		*(.text .text.*)
		*(.rodata .rodata.*)
	} : text

	.data ALIGN(PAGE_SIZE) : {
		*(.data .data.*)
	} : data

	.bss : {
		*(.bss .bss.*)
	} : data
}

/* ### Sof (EOF) ################################################################################# */
