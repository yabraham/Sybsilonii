
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mpboot.lds                                                                      **
 **  Description: Linker script for linking the x86 MP bootstrap and trampoline code.             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           **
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

#include <system/configuration.h>
#include <architecture/system/physmemmap.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <linker_script.h>

OUTPUT_FORMAT("elf32-i386", "elf32-i386", "elf32-i386")	/* endianness: default, big, little */
OUTPUT_ARCH(i386)
ENTRY(__arch_x86_mp_bootstrap_startup)

#if ARCH == x86_64
#	define PARAMETERS_OBJECT_FILE	parameters_x86_64.o
#elif (ARCH == x86_32) || (ARCH == i386)
#	define PARAMETERS_OBJECT_FILE	parameters_i386.o
#else
#	error Could not detect the target x86 architecture (should be either x86_64 or x86_32/i386)
#endif

/*
 * mpboot.lds - Linker script to setup the ELF MP bootstrap binaries
 *  for 32bit/64bit x86 platforms.
 */

SECTIONS
{
	.mpboot.startup ALIGN(PAGE_SIZE) :
	{
		*(*.startup)
	}

	.mpboot.params ALIGN(16) :
	{
		/* MP parameters (such as where the trampoline is located) are passed as a data block with a
		 * defined layout (C struct) to the applicaton processors (APs) from the bootstrap processor (BSP).
		 */
		OUTPUT_DIR/PARAMETERS_OBJECT_FILE(.rodata)
	}

	.mpboot.text :
	{
		*(.text)
		*(.rodata)
	}

	/DISCARD/ :
	{
		/* The MP trampoline is treated as read-only by the APs. */
		*(.data)
		*(.bss)
	}
}

/* ### Sof (EOF) ################################################################################# */
