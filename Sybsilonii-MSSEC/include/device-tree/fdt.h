
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    device-tree/fdt.h                                                               **
 **  Description: Defines the core FDT structures, constants, and macros, such as fdt_header,     **
 **               fdt_node_header, and various FDT tags.                                          **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The OpenFirmware device tree is a data structure used to describe the hardware components of **
 **  a computer system in a hierarchical, platform-independent way. Originally defined as part of **
 **  the OpenFirmware standard developed by Sun Microsystems (later adopted by IEEE as            **
 **  [IEEE 1275]), it provides a flexible and extensible representation of the system’s devices,  **
 **  including CPUs, memory, buses, and peripherals. Each node in the device tree represents a    **
 **  hardware component and may contain child nodes representing subcomponents or attached devi-  **
 **  -ces, along with “properties” — key-value pairs describing configuration or capabilities (s- **
 **  -uch as addresses, interrupt numbers, or device types).                                      **
 **                                                                                               **
 **  The device tree plays a crucial role during system boot, particularly in embedded systems    **
 **  and non-x86 platforms (such as PowerPC and ARM), where x86 traditional BIOS or ACPI mechan-  **
 *   -sms are not available. In those platforms, at boot time, the firmware populates the device  **
 **  tree and passes it to the operating system kernel, allowing the kernel to configure and ini- **
 *   -tialize hardware without relying on hardcoded knowledge of the platform. This makes device  **
 **  trees especially useful for supporting a wide range of hardware platforms with a single ker- **
 **  -nel image. The structure and format of the device tree have been standardized in formats    **
 **  like the Device Tree Source (DTS) and compiled Device Tree Blob (DTB), and are also used by  **
 **  modern Linux systems, even outside OpenFirmware environments.                                **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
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
 * Copyright (C) 2006 David Gibson, IBM Corporation.
 * Copyright 2012 Kim Phillips, Freescale Semiconductor.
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
 *
 * libfdt - Flat Device Tree manipulation
 *
 * libfdt is dual licensed: you can use it either under the terms of
 * the GPL, or the BSD license, at your option.
 *
 *  a) This library is free software; you can redistribute it and/or
 *     modify it under the terms of the GNU General Public License as
 *     published by the Free Software Foundation; either version 2 of the
 *     License, or (at your option) any later version.
 *
 *     This library is distributed in the hope that it will be useful,
 *     but WITHOUT ANY WARRANTY; without even the implied warranty of
 *     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *     GNU General Public License for more details.
 *
 *     You should have received a copy of the GNU General Public
 *     License along with this library; if not, write to the Free
 *     Software Foundation, Inc., 51 Franklin St, Fifth Floor, Boston,
 *     MA 02110-1301 USA
 *
 * Alternatively,
 *
 *  b) Redistribution and use in source and binary forms, with or
 *     without modification, are permitted provided that the following
 *     conditions are met:
 *
 *     1. Redistributions of source code must retain the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer.
 *     2. Redistributions in binary form must reproduce the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer in the documentation and/or other materials
 *        provided with the distribution.
 *
 *     THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
 *     CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
 *     INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 *     MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 *     DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 *     CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *     SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 *     NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 *     LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 *     HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 *     CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 *     OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 *     EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_OPENFIRMWARE_FDT_H__ )
#define __SYBSILONII_OPENFIRMWARE_FDT_H__ __FILE__

#ifndef __ASSEMBLY__

#if !defined __HOST__
#	include <types.h>
#else
#	include <stdint.h>
#endif
#include <utilities/byte_ordering.h>
#include <string.h>

typedef uint16_t fdt16_t;
typedef uint32_t fdt32_t;
typedef uint64_t fdt64_t;

static inline uint16_t fdt16_to_cpu (fdt16_t x) { return (uint16_t) be16_to_cpu(x); }
static inline fdt16_t cpu_to_fdt16 (uint16_t x) { return (fdt16_t) cpu_to_be16(x); }

static inline uint32_t fdt32_to_cpu (fdt32_t x) { return (uint32_t) be32_to_cpu(x); }
static inline fdt32_t cpu_to_fdt32 (uint32_t x) { return (fdt32_t) cpu_to_be32(x); }

static inline uint64_t fdt64_to_cpu (fdt64_t x) { return (uint64_t) be64_to_cpu(x); }
static inline fdt64_t cpu_to_fdt64 (uint64_t x) { return (fdt64_t) cpu_to_be64(x); }

#define cpu_to_fdt(x) \
	_Generic((x), 																							\
		int16_t		: (int16_t) cpu_to_fdt16(x),	uint16_t		: cpu_to_fdt16(x),		\
		int32_t 		: (int32_t) cpu_to_fdt32(x),	uint32_t 	: cpu_to_fdt32(x),		\
		int64_t		: (int64_t) cpu_to_fdt64(x),	uint64_t		: cpu_to_fdt64(x))

#define fdt_to_cpu(x) \
	_Generic((x), 																							\
		int16_t		: (int16_t) fdt16_to_cpu(x),	uint16_t		: fdt16_to_cpu(x),		\
		int32_t 		: (int32_t) fdt32_to_cpu(x),	uint32_t 	: fdt32_to_cpu(x),		\
		int64_t		: (int64_t) fdt64_to_cpu(x),	uint64_t		: fdt64_to_cpu(x))

#define FDT_ROOT_NODE 0

typedef struct fdt_header {
	fdt32_t magic;					 /* magic word FDT_MAGIC */
	fdt32_t totalsize;			 /* total size of DT block */
	fdt32_t off_dt_struct;		 /* offset to structure */
	fdt32_t off_dt_strings;		 /* offset to strings */
	fdt32_t off_mem_rsvmap;		 /* offset to memory reserve map */
	fdt32_t version;				 /* format version */
	fdt32_t last_comp_version;	 /* last compatible version */
	/* version 2 fields below */
	fdt32_t boot_cpuid_phys;	 /* Which physical CPU id we're booting on */
	/* version 3 fields below */
	fdt32_t size_dt_strings;	 /* size of the strings block */
	/* version 17 fields below */
	fdt32_t size_dt_struct;		 /* size of the structure block */
} fdt_header_t;

typedef struct fdt_reserve_entry {
	fdt64_t address;
	fdt64_t size;
} fdt_reserve_entry_t;

typedef struct fdt_node_header {
	fdt32_t	tag;
	char		name[];
} fdt_node_header_t;

typedef struct fdt_property {
	fdt32_t	tag;
	fdt32_t	len;
	fdt32_t	nameoff;
	char		data[];
} fdt_property_t;

typedef struct fdt {
	fdt_header_t * fdt;
} fdt_t;

#endif /* !__ASSEMBLY */

#define FDT_MAGIC		0xd00dfeed	/* 4: version, 4: total size */
#define FDT_TAGSIZE	sizeof(fdt32_t)

#define FDT_BEGIN_NODE	0x1	/* Start node: full name */
#define FDT_END_NODE		0x2	/* End node */
#define FDT_PROP			0x3	/* Property: name off, size, content */
#define FDT_NOP			0x4	/* nop */
#define FDT_END			0x9

#define FDT_V1_SIZE	(sizeof(fdt32_t) * 7)
#define FDT_V2_SIZE	(FDT_V1_SIZE + sizeof(fdt32_t))
#define FDT_V3_SIZE	(FDT_V2_SIZE + sizeof(fdt32_t))
#define FDT_V16_SIZE	FDT_V3_SIZE
#define FDT_V17_SIZE	(FDT_V16_SIZE + sizeof(fdt32_t))

#define FDT_FIRST_SUPPORTED_VERSION	0x02
#define FDT_LAST_SUPPORTED_VERSION	0x11

/**********************************************************************/
/* Low-level functions (you probably don't need these)                */
/**********************************************************************/

extern const void* fdt_offset_ptr (const void* fdt, int offset, unsigned int checklen);

static inline void* fdt_offset_ptr_w (void* fdt, int offset, unsigned int checklen)
{
	return (void *) (uintptr_t ) fdt_offset_ptr(fdt, offset, checklen);
}

extern uint32_t fdt_next_tag (const void* fdt, int offset, int* nextoffset);

/**********************************************************************/
/* Traversal functions                                                */
/**********************************************************************/

int fdt_next_node (const void* fdt, int offset, int* depth);

/**
 * fdt_first_subnode() - get offset of first direct subnode
 *
 * @fdt:	FDT blob
 * @offset:	Offset of node to check
 * @return offset of first subnode, or -FDT_ERR_NOTFOUND if there is none
 */
int fdt_first_subnode (const void* fdt, int offset);

/**
 * fdt_next_subnode() - get offset of next direct subnode
 *
 * After first calling fdt_first_subnode(), call this function repeatedly to
 * get direct subnodes of a parent node.
 *
 * @fdt:	FDT blob
 * @offset:	Offset of previous subnode
 * @return offset of next subnode, or -FDT_ERR_NOTFOUND if there are no more
 * subnodes
 */
int fdt_next_subnode (const void* fdt, int offset);

/**
 * fdt_for_each_subnode - iterate over all subnodes of a parent
 *
 * @node:	child node (int, lvalue)
 * @fdt:	FDT blob (const void *)
 * @parent:	parent node (int)
 *
 * This is actually a wrapper around a for loop and would be used like so:
 *
 *	fdt_for_each_subnode(node, fdt, parent) {
 *		Use node
 *		...
 *	}
 *
 *	if ((node < 0) && (node != -FDT_ERR_NOT_FOUND)) {
 *		Error handling
 *	}
 *
 * Note that this is implemented as a macro and @node is used as
 * iterator in the loop. The parent variable be constant or even a
 * literal.
 *
 */
#define fdt_for_each_subnode(node, fdt, parent)		\
	for ( node = fdt_first_subnode(fdt, parent);		\
	      node >= 0;											\
	      node = fdt_next_subnode(fdt, node) )

/**********************************************************************/
/* General functions                                                  */
/**********************************************************************/
#define fdt_get_header(fdt, field)	(fdt32_to_cpu(((const fdt_header_t *)(fdt))->field))
#define fdt_magic(fdt)					(fdt_get_header(fdt, magic))
#define fdt_totalsize(fdt)				(fdt_get_header(fdt, totalsize))
#define fdt_off_dt_struct(fdt)		(fdt_get_header(fdt, off_dt_struct))
#define fdt_off_dt_strings(fdt)		(fdt_get_header(fdt, off_dt_strings))
#define fdt_off_mem_rsvmap(fdt)		(fdt_get_header(fdt, off_mem_rsvmap))
#define fdt_version(fdt)				(fdt_get_header(fdt, version))
#define fdt_last_comp_version(fdt)	(fdt_get_header(fdt, last_comp_version))
#define fdt_boot_cpuid_phys(fdt)		(fdt_get_header(fdt, boot_cpuid_phys))
#define fdt_size_dt_strings(fdt)		(fdt_get_header(fdt, size_dt_strings))
#define fdt_size_dt_struct(fdt)		(fdt_get_header(fdt, size_dt_struct))

#define __define_fdt_set_hdr_function(name)								\
	static inline void fdt_set_##name (void* fdt, uint32_t val)		\
	{																					\
		fdt_header_t* fdth = fdt;												\
		fdth->name = cpu_to_fdt32(val);										\
	}

__define_fdt_set_hdr_function(magic)
__define_fdt_set_hdr_function(totalsize)
__define_fdt_set_hdr_function(off_dt_struct)
__define_fdt_set_hdr_function(off_dt_strings)
__define_fdt_set_hdr_function(off_mem_rsvmap)
__define_fdt_set_hdr_function(version)
__define_fdt_set_hdr_function(last_comp_version)
__define_fdt_set_hdr_function(boot_cpuid_phys)
__define_fdt_set_hdr_function(size_dt_strings)
__define_fdt_set_hdr_function(size_dt_struct)

#undef __define_fdt_set_hdr_function

#ifdef __HOST__
#	define __check_for_addition_overflow
#	define __check_for_multiplication_overflow
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_OPENFIRMWARE_FDT_H__ */
