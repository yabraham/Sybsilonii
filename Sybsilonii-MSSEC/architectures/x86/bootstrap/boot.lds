
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    boot.lds                                                                        **
 **  Description: Linker script for linking the x86 BIOS bootstrapping code.                      **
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

#ifdef CONFIG_BOOTSTRAP_START_PHYSADDR
#	define START_ADDR	CONFIG_BOOTSTRAP_START_PHYSADDR
#else
#	define START_ADDR	0x1000
#endif	/* CONFIG_BOOTSTRAP_START_PHYSADDR */

#ifdef CONFIG_SYSTEM_SECTOR_SIZE
#	define SECTOR_SIZE	(CONFIG_SYSTEM_SECTOR_SIZE / 1024)
#else
#	define SECTOR_SIZE	512
#endif	/* CONFIG_SYSTEM_SECTOR_SIZE */

#define STACK_SIZE	0x800

OUTPUT_FORMAT("elf32-i386", "elf32-i386", "elf32-i386")	/* endianness: default, big, little */
OUTPUT_ARCH(i386)
STARTUP(OUTPUT_DIR/Startup.o)
ENTRY(__Start)

/*
 * boot.lds Linker script to setup the ELF bootstrap binaries
 *  for 32bit/64bit x86 platforms.
 */

PHDRS
{
	text PT_LOAD;
	data PT_LOAD;
	image PT_LOAD;
}

SECTIONS
{
	__bootstrap_image_start__ = .;

	.bootstrap.init : AT (0) {
		*(.startup)
	} : text

	__bootstrap_text_lma__ = LOADADDR(.bootstrap.text);	/* VMA != LMA */
	.bootstrap.text (START_ADDR + SIZEOF(.bootstrap.init)) : AT (ADDR(.bootstrap.init) + SIZEOF(.bootstrap.init))
	{
		*(.bootstrap.text)
		*(.bootstrap.rodata)
	} :text

	.bootstrap.data :
	{
		*(.bootstrap.data)
	} :data

	__MBR_partition_table_lma__ = LOADADDR(.MBR_partition_table);	/* VMA != LMA */
	.MBR_partition_table : AT (0x1BE) {
		*(.MBR_partition_table)	/* The MBR partitions table */
	}

	__GPT_partition_table_lma__ = LOADADDR(.GPT_partition_table);	/* VMA != LMA */
	.GPT_partition_table : AT (0x1BE) {
		*(.GPT_partition_table)	/* The GUID partitions table */
	}

	.BIOS_boot_signature : AT (0x1FE) {
		/* The magic word checked by BIOS to detect bootable device */
		*(.BIOS_bootsector_signature)
	}

	. = ALIGN(0x100);
	__realmode_text_start__ = . ;

	.realmode.text : AT (__realmode_text_start__)
	{
		*(.realmode.text)
		*(.realmode.biossrvc.text)
		OUTPUT_DIR/boot_realmode_init.o(.text)
	} : text

	.realmode.rodata :
	{
		*(.realmode.rodata)
		*(.realmode.biossrvc.rodata)
		OUTPUT_DIR/boot_realmode_init.o(.rodata)
	} : text

	.realmode.data :
	{
		*(.realmode.data)
		*(.realmode.biossrvc.data)
		OUTPUT_DIR/boot_realmode_init.o(.data)
	} : data

	.realmode.bss :
	{
		__realmode_bss_start__ = .;
		*(.realmode.bss)
		OUTPUT_DIR/boot_realmode_init.o(.bss)
		. = ALIGN(8);
		__realmode_bss_end__ = .;
	} : data

	.text ALIGN(16):
	{
		__text_start__ = .;
		OUTPUT_DIR/protected_mode_boot.o(.text)
		*(.text)
		__text_end__ = .;
	} : text

	.rodata :
	{
		*(.rodata .rodata.*)
	} : text

	.data : {
		__data_start__ = .;
		*(.data)
		__data_end__ = .;
	} : data

	.bss :
	{
	__bss_start__ = .;
		*(.bss)
		. = ALIGN(8);
	__bss_end__ = .;
	} : data

	__bootstrap_image_end__ = .;
	__bootstrap_image_n_sectors__ = ((__bootstrap_image_end__ - __bootstrap_image_start__) / SECTOR_SIZE) + 1;

	. = . + STACK_SIZE;
	__realmode_stack__ = .;
	.realmode_stack : { LONG(0xfffff); }

	. = __realmode_stack__ + STACK_SIZE;
	__protected_mode_stack__ = .;
	.protected_mode_stack : { LONG(0xfffff); }

	.kernel_parameters :
	{
		__kernel_parameters_start__ = .;
		OUTPUT_DIR/parameters.o
		__kernel_parameters_end__ = .;
	} : data

/*	. = ALIGN(16);*/
	. = ALIGN(SECTOR_SIZE);	/* ensure the kernel image is aligned to a SECTOR_SIZE boundary */

	.system_image :
	{
		__system_image_start__ = .;
		OUTPUT_DIR/system_image.o
		__system_image_end__ = .;
	} : image

	__image_end__ = .;
	__image_n_sectors__ = ((__image_end__ - __bootstrap_image_start__) / SECTOR_SIZE) + 1;

	.note	(NOLOAD)	: {
		*(.note)
		*(.note.*)
	} : data
}

/* ### Sof (EOF) ################################################################################# */
