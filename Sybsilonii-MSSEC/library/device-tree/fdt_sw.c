
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    device-tree/fdt_sw.c                                                            **
 **  Description: Facilitates sequential writing, allowing the construction of new FDTs from scr- **
 **               -atch in a linear fashion.                                                      **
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

/* --------------------------------------------------------------------------------------------------- */

#if !defined __HOST__
#	include <types.h>
#	include <string.h>
#endif /* !__HOST__ */
#include <device-tree/fdt.h>
#include <device-tree/libfdt.h>
#include <system.h>
#include "libfdt_internal.h"

/* --------------------------------------------------------------------------------------------------- */

#define FDT_SW_PROBE(fdt) 									\
	{ 																\
		int err; 												\
		if ( (err = __fdt_sw_probe(fdt)) != 0 ) 		\
			return err;											\
	}

#define FDT_SW_PROBE_MEMRSV(fdt) 								\
	{ 																		\
		int err; 														\
		if ( (err = __fdt_sw_probe_memrsv(fdt)) != 0 ) 		\
			return err; 												\
	}

#define FDT_SW_PROBE_STRUCT(fdt) 								\
	{ 																		\
		int err; 														\
		if ( (err = __fdt_sw_probe_struct(fdt)) != 0 ) 		\
			return err; 												\
	}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void* __fdt_grab_space (void* fdt, size_t len);
static int __fdt_find_add_string (void* fdt, const char* s, int* allocated);
static void __fdt_del_last_string (void* fdt, const char* s);
static int __fdt_add_string (void* fdt, const char* s);
static int __fdt_sw_probe (void* fdt);
static int __fdt_sw_probe_memrsv (void* fdt);
static int __fdt_sw_probe_struct (void* fdt);
static inline uint32_t sw_flags(void* fdt);
static void* __fdt_grab_space (void* fdt, size_t len);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern int
fdt_create_with_flags (void* buf, int bufsize, uint32_t flags)
{
	const int hdrsize = FDT_ALIGN(sizeof(struct fdt_header),
				      sizeof(struct fdt_reserve_entry));
	void* fdt = buf;

	if ( bufsize < hdrsize )
		return -FDT_ERR_NOSPACE;

	if ( flags & ~FDT_CREATE_FLAGS_ALL )
		return -FDT_ERR_BADFLAGS;

	memset(buf, 0, bufsize);

	/*
	 * magic and last_comp_version keep intermediate state during the fdt
	 * creation process, which is replaced with the proper FDT format by
	 * fdt_finish().
	 *
	 * flags should be accessed with sw_flags().
	 */
	fdt_set_magic(fdt, FDT_SW_MAGIC);
	fdt_set_version(fdt, FDT_LAST_SUPPORTED_VERSION);
	fdt_set_last_comp_version(fdt, flags);

	fdt_set_totalsize(fdt,  bufsize);

	fdt_set_off_mem_rsvmap(fdt, hdrsize);
	fdt_set_off_dt_struct(fdt, fdt_off_mem_rsvmap(fdt));
	fdt_set_off_dt_strings(fdt, 0);

	return 0;
}

extern int
fdt_create (void* buf, int bufsize)
{
	return fdt_create_with_flags(buf, bufsize, 0);
}

extern int
fdt_resize (void* fdt, void* buf, int bufsize)
{
	size_t headsize, tailsize;
	char* oldtail, *newtail;

	FDT_SW_PROBE(fdt);

	if ( bufsize < 0 )
		return -FDT_ERR_NOSPACE;

	headsize = fdt_off_dt_struct(fdt) + fdt_size_dt_struct(fdt);
	tailsize = fdt_size_dt_strings(fdt);

	if ( headsize + tailsize > fdt_totalsize(fdt) )
		return -FDT_ERR_INTERNAL;

	if ( (headsize + tailsize) > (unsigned)bufsize )
		return -FDT_ERR_NOSPACE;

	oldtail = (char *)fdt + fdt_totalsize(fdt) - tailsize;
	newtail = (char *)buf + bufsize - tailsize;

	/* Two cases to avoid clobbering data if the old and new
	 * buffers partially overlap */
	if ( buf <= fdt ) {
		memmove(buf, fdt, headsize);
		memmove(newtail, oldtail, tailsize);
	} else {
		memmove(newtail, oldtail, tailsize);
		memmove(buf, fdt, headsize);
	}

	fdt_set_totalsize(buf, bufsize);
	if ( fdt_off_dt_strings(buf) )
		fdt_set_off_dt_strings(buf, bufsize);

	return 0;
}

extern int
fdt_add_reservemap_entry (void* fdt, uint64_t addr, uint64_t size)
{
	struct fdt_reserve_entry* re;
	int offset;

	FDT_SW_PROBE_MEMRSV(fdt);

	offset = fdt_off_dt_struct(fdt);
	if ( (offset + sizeof(*re)) > fdt_totalsize(fdt) )
		return -FDT_ERR_NOSPACE;

	re = (struct fdt_reserve_entry *)((char *)fdt + offset);
	re->address = cpu_to_fdt64(addr);
	re->size = cpu_to_fdt64(size);

	fdt_set_off_dt_struct(fdt, offset + sizeof(*re));

	return 0;
}

extern int
fdt_finish_reservemap (void* fdt)
{
	int err = fdt_add_reservemap_entry(fdt, 0, 0);

	if ( err )
		return err;

	fdt_set_off_dt_strings(fdt, fdt_totalsize(fdt));
	return 0;
}

extern int
fdt_begin_node (void* fdt, const char* name)
{
	FDT_SW_PROBE_STRUCT(fdt);

	unsigned int namelen = strlen(name) + 1;
	fdt_node_header_t* nh = __fdt_grab_space(fdt, sizeof(*nh) + FDT_TAGALIGN(namelen));

	if ( nh == NULL )
		return -FDT_ERR_NOSPACE;

	nh->tag = cpu_to_fdt32(FDT_BEGIN_NODE);
	memcpy(nh->name, name, namelen);

	return 0;
}

extern int
fdt_end_node (void* fdt)
{
	FDT_SW_PROBE_STRUCT(fdt);

	fdt32_t* en = __fdt_grab_space(fdt, FDT_TAGSIZE);

	if ( en == NULL)
		return -FDT_ERR_NOSPACE;

	*en = cpu_to_fdt32(FDT_END_NODE);

	return 0;
}

extern int
fdt_property_placeholder (void* fdt, const char* name, int len, void **valp)
{
	struct fdt_property* prop;
	int nameoff;
	int allocated;

	FDT_SW_PROBE_STRUCT(fdt);

	/* String de-duplication can be slow, _NO_NAME_DEDUP skips it */
	if ( sw_flags(fdt) & FDT_CREATE_FLAG_NO_NAME_DEDUP ) {
		allocated = 1;
		nameoff = __fdt_add_string(fdt, name);
	} else {
		nameoff = __fdt_find_add_string(fdt, name, &allocated);
	}
	if ( nameoff == 0 )
		return -FDT_ERR_NOSPACE;

	prop = __fdt_grab_space(fdt, sizeof(*prop) + FDT_TAGALIGN(len));
	if ( prop == NULL ) {
		if ( allocated )
			__fdt_del_last_string(fdt, name);
		return -FDT_ERR_NOSPACE;
	}

	prop->tag = cpu_to_fdt32(FDT_PROP);
	prop->nameoff = cpu_to_fdt32(nameoff);
	prop->len = cpu_to_fdt32(len);
	*valp = prop->data;
	return 0;
}

extern int
fdt_property (void* fdt, const char* name, const void* val, int len)
{
	void* ptr;
	int ret;

	ret = fdt_property_placeholder(fdt, name, len, &ptr);
	if ( ret )
		return ret;
	memcpy(ptr, val, len);
	return 0;
}

extern int
fdt_finish (void* fdt)
{
	char* p = (char *) fdt;

	FDT_SW_PROBE_STRUCT(fdt);

	/* Add terminator */
	fdt32_t* end = __fdt_grab_space(fdt, sizeof(*end));

	if ( end == NULL )
		return -FDT_ERR_NOSPACE;

	*end = cpu_to_fdt32(FDT_END);

	/* Relocate the string table */
	int oldstroffset = fdt_totalsize(fdt) - fdt_size_dt_strings(fdt);
	int newstroffset = fdt_off_dt_struct(fdt) + fdt_size_dt_struct(fdt);

	memmove(p + newstroffset, p + oldstroffset, fdt_size_dt_strings(fdt));
	fdt_set_off_dt_strings(fdt, newstroffset);

	int offset = 0;
	int nextoffset;
	uint32_t tag;

	/* Walk the structure, correcting string offsets */
	while ( (tag = fdt_next_tag(fdt, offset, &nextoffset)) != FDT_END ) {
		if ( tag == FDT_PROP ) {
			fdt_property_t* prop = __fdt_offset_ptr_w(fdt, offset);
			int nameoff;

			nameoff = fdt32_to_cpu(prop->nameoff);
			nameoff += fdt_size_dt_strings(fdt);
			prop->nameoff = cpu_to_fdt32(nameoff);
		}
		offset = nextoffset;
	}
	if ( nextoffset < 0 )
		return nextoffset;

	/* Finally, adjust the header */
	fdt_set_totalsize(fdt, newstroffset + fdt_size_dt_strings(fdt));

	/* And fix up fields that were keeping intermediate state. */
	fdt_set_last_comp_version(fdt, FDT_LAST_COMPATIBLE_VERSION);
	fdt_set_magic(fdt, FDT_MAGIC);

	return 0;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int
__fdt_add_string (void* fdt, const char* s)
{
	char* strtab = (char *)fdt + fdt_totalsize(fdt);
	unsigned int strtabsize = fdt_size_dt_strings(fdt);
	unsigned int len = strlen(s) + 1;
	unsigned int struct_top, offset;

	offset = strtabsize + len;
	struct_top = fdt_off_dt_struct(fdt) + fdt_size_dt_struct(fdt);
	if ( fdt_totalsize(fdt) - offset < struct_top )
		return 0; /* no more room :( */

	memcpy(strtab - offset, s, len);
	fdt_set_size_dt_strings(fdt, strtabsize + len);
	return -offset;
}

/* Must only be used to roll back in case of error */
static void
__fdt_del_last_string (void* fdt, const char* s)
{
	int strtabsize = fdt_size_dt_strings(fdt);
	int len = strlen(s) + 1;

	fdt_set_size_dt_strings(fdt, strtabsize - len);
}

static int
__fdt_find_add_string (void* fdt, const char* s, int* allocated)
{
	char* strtab = (char *) fdt + fdt_totalsize(fdt);
	int strtabsize = fdt_size_dt_strings(fdt);
	const char* p;

	*allocated = 0;

	p = __fdt_find_string(strtab - strtabsize, strtabsize, s);
	if ( p )
		return p - strtab;

	*allocated = 1;

	return __fdt_add_string(fdt, s);
}

static int
__fdt_sw_probe (void* fdt)
{
	if ( fdt_magic(fdt) == FDT_MAGIC )
		return -FDT_ERR_BADSTATE;
	else if ( fdt_magic(fdt) != FDT_SW_MAGIC )
		return -FDT_ERR_BADMAGIC;

	return 0;
}

/* 'memrsv' state:	Initial state after fdt_create()
 *
 * Allowed functions:
 *	fdt_add_reservemap_entry()
 *	fdt_finish_reservemap()		[moves to 'struct' state]
 */
static int
__fdt_sw_probe_memrsv (void* fdt)
{
	int err = __fdt_sw_probe(fdt);
	if ( err )
		return err;

	if ( fdt_off_dt_strings(fdt) != 0 )
		return -FDT_ERR_BADSTATE;
	return 0;
}

/* 'struct' state:	Enter this state after fdt_finish_reservemap()
 *
 * Allowed functions:
 *	fdt_begin_node()
 *	fdt_end_node()
 *	fdt_property*()
 *	fdt_finish()			[moves to 'complete' state]
 */
static int
__fdt_sw_probe_struct (void* fdt)
{
	int err = __fdt_sw_probe(fdt);
	if ( err )
		return err;

	if ( fdt_off_dt_strings(fdt) != fdt_totalsize(fdt) )
		return -FDT_ERR_BADSTATE;
	return 0;
}

static inline uint32_t
sw_flags(void* fdt)
{
	/* assert: (fdt_magic(fdt) == FDT_SW_MAGIC) */
	return fdt_last_comp_version(fdt);
}

/* 'complete' state:	Enter this state after fdt_finish()
 *
 * Allowed functions: none
 */

static void*
__fdt_grab_space (void* fdt, size_t len)
{
	unsigned int offset = fdt_size_dt_struct(fdt);
	unsigned int spaceleft;

	spaceleft = fdt_totalsize(fdt) - fdt_off_dt_struct(fdt)
		- fdt_size_dt_strings(fdt);

	if ( (offset + len < offset) || (offset + len > spaceleft) )
		return NULL;

	fdt_set_size_dt_struct(fdt, offset + len);
	return __fdt_offset_ptr_w(fdt, offset);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
