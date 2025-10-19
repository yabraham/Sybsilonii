
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    device-tree/fdt.c                                                               **
 **  Description: Contains foundational functions for handling FDT blobs, including validation    **
 **               and basic operations like header checks and memory relocation.                  **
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

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int __check_off (uint32_t hdrsize, uint32_t totalsize, uint32_t off);
static int __check_block (uint32_t hdrsize, uint32_t totalsize, uint32_t base, uint32_t size);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Minimal sanity check for a read-only tree. __fdt_ro_probe() checks
 * that the given buffer contains what appears to be a flattened
 * device tree with sane information in its header.
 */
extern int32_t
__fdt_ro_probe (const void *fdt)
{
	uint32_t totalsize = fdt_totalsize(fdt);

	/* The device tree must be at an 8-byte aligned address */
	if ( (uintptr_t)fdt & 7 )
		return -FDT_ERR_ALIGNMENT;

	if ( fdt_magic(fdt) == FDT_MAGIC ) {
		/* Complete tree */
		if ( fdt_version(fdt) < FDT_FIRST_SUPPORTED_VERSION )
			return -FDT_ERR_BADVERSION;
		if (fdt_last_comp_version(fdt) >
				FDT_LAST_SUPPORTED_VERSION)
			return -FDT_ERR_BADVERSION;
	} else if ( fdt_magic(fdt) == FDT_SW_MAGIC ) {
		/* Unfinished sequential-write blob */
		if ( fdt_size_dt_struct(fdt) == 0 )
			return -FDT_ERR_BADSTATE;
	} else {
		return -FDT_ERR_BADMAGIC;
	}

	if ( totalsize < (uint32_t)((int32_t)~0) )
		return totalsize;
	else
		return -FDT_ERR_TRUNCATED;
}

extern size_t
 __fdt_header_size (uint32_t version)
{
	if ( version <= 1 ) 			return FDT_V1_SIZE;
	else if ( version <= 2 ) 	return FDT_V2_SIZE;
	else if ( version <= 3 ) 	return FDT_V3_SIZE;
	else if ( version <= 16 )	return FDT_V16_SIZE;
	return FDT_V17_SIZE;
}

extern size_t
fdt_header_size (const void *fdt)
{
	return __fdt_header_size(fdt_version(fdt));
}

extern int
fdt_check_header (const void *fdt)
{
	size_t hdrsize;

	/* The device tree must be at an 8-byte aligned address */
	if ( (uintptr_t)fdt & 7 )
		return -FDT_ERR_ALIGNMENT;

	if ( fdt_magic(fdt) != FDT_MAGIC )
		return -FDT_ERR_BADMAGIC;
	if ( (fdt_version(fdt) < FDT_FIRST_SUPPORTED_VERSION )
	    || (fdt_last_comp_version(fdt) > FDT_LAST_SUPPORTED_VERSION))
		return -FDT_ERR_BADVERSION;
	if ( fdt_version(fdt) < fdt_last_comp_version(fdt) )
		return -FDT_ERR_BADVERSION;

	hdrsize = fdt_header_size(fdt);
	if ( (fdt_totalsize(fdt) < hdrsize) || (fdt_totalsize(fdt) > INT_MAX) )
		return -FDT_ERR_TRUNCATED;

	/* Bounds check memrsv block */
	if ( !__check_off(hdrsize, fdt_totalsize(fdt), fdt_off_mem_rsvmap(fdt)) )
		return -FDT_ERR_TRUNCATED;

	/* Bounds check structure block */
	if ( fdt_version(fdt) < 17 ) {
		if ( !__check_off(hdrsize, fdt_totalsize(fdt), fdt_off_dt_struct(fdt)) )
			return -FDT_ERR_TRUNCATED;
	} else {
		if ( !__check_block(hdrsize, fdt_totalsize(fdt),
								  fdt_off_dt_struct(fdt),
								  fdt_size_dt_struct(fdt)) )
			return -FDT_ERR_TRUNCATED;
	}

	/* Bounds check strings block */
	if ( !__check_block(hdrsize, fdt_totalsize(fdt),
							  fdt_off_dt_strings(fdt),
							  fdt_size_dt_strings(fdt)) )
		return -FDT_ERR_TRUNCATED;

	return 0;
}

extern const void*
fdt_offset_ptr (const void* fdt, int offset, unsigned int len)
{
	unsigned int uoffset = offset;
	unsigned int absoffset = offset + fdt_off_dt_struct(fdt);

	if ( offset < 0 )
		return NULL;

	if ( (absoffset < uoffset )
	    || ((absoffset + len) < absoffset)
	    || (absoffset + len) > fdt_totalsize(fdt))
		return NULL;

	if ( fdt_version(fdt) >= 0x11 )
		if ( ((uoffset + len) < uoffset )
		    || ((offset + len) > fdt_size_dt_struct(fdt)))
			return NULL;

	return __fdt_offset_ptr(fdt, offset);
}

extern uint32_t
fdt_next_tag (const void* fdt, int startoffset, int* nextoffset)
{
	const fdt32_t *tagp, *lenp;
	uint32_t tag, len, sum;
	int offset = startoffset;
	const char *p;

	*nextoffset = -FDT_ERR_TRUNCATED;
	tagp = fdt_offset_ptr(fdt, offset, FDT_TAGSIZE);

	if ( !tagp )
		return FDT_END; /* premature end */

	tag = fdt32_to_cpu(*tagp);
	offset += FDT_TAGSIZE;

	*nextoffset = -FDT_ERR_BADSTRUCTURE;

	switch (tag) {

	case FDT_BEGIN_NODE:
		/* skip name */
		do {
			p = fdt_offset_ptr(fdt, offset++, 1);
		} while ( p && (*p != '\0') );
		if ( !p )
			return FDT_END; /* premature end */
		break;

	case FDT_PROP:
		lenp = fdt_offset_ptr(fdt, offset, sizeof(*lenp));

		if ( !lenp )
			return FDT_END; /* premature end */

		len = fdt32_to_cpu(*lenp);
		sum = len + offset;

		if ( (INT_MAX <= sum || sum < (uint32_t) offset) )
			return FDT_END; /* premature end */

		/* skip-name offset, length and value */
		offset += sizeof(fdt_property_t) - FDT_TAGSIZE + len;

		if ( fdt_version(fdt) < 0x10 && len >= 8 && ((offset - len) % 8) != 0 )
			offset += 4;
		break;

	case FDT_END:
	case FDT_END_NODE:
	case FDT_NOP:
		break;

	default:
		return FDT_END;
	}

	if ( !fdt_offset_ptr(fdt, startoffset, offset - startoffset) )
		return FDT_END; /* premature end */

	*nextoffset = FDT_TAGALIGN(offset);

	return tag;
}

extern int
__fdt_check_node_offset (const void* fdt, int offset)
{
	if (((offset < 0) || (offset % FDT_TAGSIZE))) return -FDT_ERR_BADOFFSET;
	if ( fdt_next_tag(fdt, offset, &offset) != FDT_BEGIN_NODE ) return -FDT_ERR_BADOFFSET;
	return offset;
}

extern int
__fdt_check_prop_offset (const void* fdt, int offset)
{
	if (((offset < 0) || (offset % FDT_TAGSIZE))) return -FDT_ERR_BADOFFSET;
	if (fdt_next_tag(fdt, offset, &offset) != FDT_PROP) return -FDT_ERR_BADOFFSET;
	return offset;
}

extern int
fdt_next_node (const void* fdt, int offset, int* depth)
{
	int nextoffset = 0;
	uint32_t tag;

	if ( offset >= 0 )
		if ( (nextoffset = __fdt_check_node_offset(fdt, offset)) < 0 )
			return nextoffset;

	do {

		offset = nextoffset;
		tag = fdt_next_tag(fdt, offset, &nextoffset);

		switch (tag) {

		case FDT_PROP:
		case FDT_NOP:
			break;

		case FDT_BEGIN_NODE:
			if ( depth )
				(*depth)++;
			break;

		case FDT_END_NODE:
			if ( depth && ((--(*depth)) < 0) )
				return nextoffset;
			break;

		case FDT_END:
			if ( (nextoffset >= 0 )
			    || ((nextoffset == -FDT_ERR_TRUNCATED) && !depth))
				return -FDT_ERR_NOTFOUND;
			else
				return nextoffset;
		}

	} while ( tag != FDT_BEGIN_NODE );

	return offset;
}

extern int
fdt_first_subnode (const void* fdt, int offset)
{
	int depth = 0;

	offset = fdt_next_node(fdt, offset, &depth);
	if ( offset < 0 || depth != 1 )
		return -FDT_ERR_NOTFOUND;

	return offset;
}

extern int
fdt_next_subnode (const void* fdt, int offset)
{
	int depth = 1;

	/*
	 * With respect to the parent, the depth of the next subnode will be
	 * the same as the last.
	 */
	do {
		offset = fdt_next_node(fdt, offset, &depth);
		if ( offset < 0 || depth < 1 )
			return -FDT_ERR_NOTFOUND;
	} while ( depth > 1 );

	return offset;
}

extern const char*
__fdt_find_string_len (const char* strtab, int tabsize, const char* s, int slen)
{
	const char *last = strtab + tabsize - (slen + 1);
	const char *p;

	for ( p = strtab; p <= last; p++ )
		if ( memcmp(p, s, slen) == 0 && p[slen] == '\0' )
			return p;

	return NULL;
}

extern int
fdt_move (const void* fdt, void* buf, int bufsize)
{
	if ( bufsize < 0 )
		return -FDT_ERR_NOSPACE;

	FDT_RO_PROBE(fdt);

	if ( fdt_totalsize(fdt) > (unsigned int)bufsize )
		return -FDT_ERR_NOSPACE;

	memmove(buf, fdt, fdt_totalsize(fdt));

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
__check_off (uint32_t hdrsize, uint32_t totalsize, uint32_t off)
{
	return (off >= hdrsize) && (off <= totalsize);
}

static int
__check_block (uint32_t hdrsize, uint32_t totalsize, uint32_t base, uint32_t size)
{
	if ( !__check_off(hdrsize, totalsize, base) ) 			return 0; /* block start out of bounds */
	if ( (base + size) < base )									return 0; /* overflow */
	if ( !__check_off(hdrsize, totalsize, base + size) )	return 0; /* block end out of bounds */
	return 1;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
