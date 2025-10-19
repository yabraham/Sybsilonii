
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    device-tree/fdt_rw.c                                                            **
 **  Description: Provides read-write capabilities, enabling modifications such as adding or del- **
 **               -eting nodes and properties within an FDT.                                      **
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

static int __fdt_resize_property (void* fdt, int nodeoffset, const char* name, int namelen,
											 int len, fdt_property_t** prop);
static int __fdt_add_property (void* fdt, int nodeoffset, const char *name, int namelen,
										 int len, fdt_property_t** prop);
static inline unsigned int __fdt_data_size (void* fdt);
static int __fdt_splice (void* fdt, void* splicepoint, int oldlen, int newlen);
static int __fdt_splice_mem_rsv (void* fdt, fdt_reserve_entry_t* p, int oldn, int newn);
static int __fdt_splice_struct (void* fdt, void* p, int oldlen, int newlen);
static int __fdt_splice_string (void* fdt, int newlen);
static int __fdt_find_add_string (void* fdt, const char* s, int slen, int* allocated);
static int __fdt_blocks_misordered (const void* fdt, int mem_rsv_size, int struct_size);
static void __fdt_del_last_string (void* fdt, const char *s);
static int __fdt_rw_probe (void* fdt);
static void __fdt_packblocks (const char *old, char *new, int mem_rsv_size,
										int struct_size, int strings_size);

#define FDT_RW_CHECK_HEADER(fdt)									\
	{ 																		\
		int err_; 														\
		if ((err_ = __fdt_rw_check_header(fdt)) != 0) 		\
			return err_; 												\
	}

#define FDT_RW_PROBE(fdt) 								\
	{ 															\
		int err; 											\
		if ( (err = __fdt_rw_probe(fdt)) != 0 ) 	\
			return err; 									\
	}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern int
fdt_add_mem_rsv (void* fdt, uint64_t address, uint64_t size)
{
	fdt_reserve_entry_t* re;
	int err;

	FDT_RW_PROBE(fdt);

	re = __fdt_mem_rsv_w(fdt, fdt_num_mem_rsv(fdt));
	err = __fdt_splice_mem_rsv(fdt, re, 0, 1);
	if ( err )
		return err;

	re->address = cpu_to_fdt64(address);
	re->size = cpu_to_fdt64(size);

	return 0;
}

extern int
fdt_del_mem_rsv (void* fdt, int n)
{
	fdt_reserve_entry_t* re = __fdt_mem_rsv_w(fdt, n);

	FDT_RW_PROBE(fdt);

	if ( n >= fdt_num_mem_rsv(fdt) )
		return -FDT_ERR_NOTFOUND;

	return __fdt_splice_mem_rsv(fdt, re, 1, 0);
}

extern int
fdt_set_name (void* fdt, int nodeoffset, const char *name)
{
	char *namep;
	int oldlen, newlen;
	int err;

	FDT_RW_PROBE(fdt);

	namep = (char *)(uintptr_t) fdt_get_name(fdt, nodeoffset, &oldlen);

	if ( namep == NULL )
		return oldlen;

	newlen = strlen(name);

	err = __fdt_splice_struct(fdt, namep, FDT_TAGALIGN(oldlen + 1),
									  FDT_TAGALIGN(newlen + 1));
	if ( err )
		return err;

	memcpy(namep, name, newlen + 1);

	return 0;
}

extern int
fdt_setprop_placeholder_namelen (void* fdt, int nodeoffset, const char *name,
											int namelen, int len, void* *prop_data)
{
	fdt_property_t* prop;
	int err;

	FDT_RW_PROBE(fdt);

	err = __fdt_resize_property(fdt, nodeoffset, name, namelen, len, &prop);
	if ( err == -FDT_ERR_NOTFOUND )
		err = __fdt_add_property(fdt, nodeoffset, name, namelen, len, &prop);
	if ( err )
		return err;

	*prop_data = prop->data;

	return 0;
}

extern int
fdt_setprop_namelen (void* fdt, int nodeoffset, const char *name,
							int namelen, const void* val, int len)
{
	void* prop_data;
	int err;

	err = fdt_setprop_placeholder_namelen(fdt, nodeoffset, name, namelen,
					      len, &prop_data);
	if ( err )
		return err;

	if ( len )
		memcpy(prop_data, val, len);
	return 0;
}

extern int
fdt_appendprop (void* fdt, int nodeoffset, const char *name, const void* val, int len)
{
	fdt_property_t *prop;
	int err, oldlen, newlen;

	FDT_RW_PROBE(fdt);

	prop = fdt_get_property_w(fdt, nodeoffset, name, &oldlen);

	if ( prop ) {
		newlen = len + oldlen;
		err = __fdt_splice_struct(fdt, prop->data,
										  FDT_TAGALIGN(oldlen), FDT_TAGALIGN(newlen));
		if ( err )
			return err;
		prop->len = cpu_to_fdt32(newlen);
		memcpy(prop->data + oldlen, val, len);
	} else {
		err = __fdt_add_property(fdt, nodeoffset, name, strlen(name), len, &prop);
		if ( err )
			return err;
		memcpy(prop->data, val, len);
	}

	return 0;
}

extern int
fdt_delprop (void* fdt, int nodeoffset, const char *name)
{
	fdt_property_t* prop;
	int len, proplen;

	FDT_RW_PROBE(fdt);

	prop = fdt_get_property_w(fdt, nodeoffset, name, &len);
	if ( !prop )
		return len;

	proplen = sizeof(*prop) + FDT_TAGALIGN(len);

	return __fdt_splice_struct(fdt, prop, proplen, 0);
}

extern int 
fdt_add_subnode_namelen (void* fdt, int parentoffset, const char *name, int namelen)
{
	fdt_node_header_t* nh;
	int offset, nextoffset;
	int nodelen;
	int err;
	uint32_t tag;
	fdt32_t *endtag;

	FDT_RW_PROBE(fdt);

	offset = fdt_subnode_offset_namelen(fdt, parentoffset, name, namelen);

	if ( offset >= 0 )
		return -FDT_ERR_EXISTS;
	else if ( offset != -FDT_ERR_NOTFOUND )
		return offset;

	/* Try to place the new node after the parent's properties */
	tag = fdt_next_tag(fdt, parentoffset, &nextoffset);
	/* the fdt_subnode_offset_namelen() should ensure this never hits */
	if ( tag != FDT_BEGIN_NODE )
		return -FDT_ERR_INTERNAL;
	do {
		offset = nextoffset;
		tag = fdt_next_tag(fdt, offset, &nextoffset);
	} while ( (tag == FDT_PROP) || (tag == FDT_NOP) );

	nh = __fdt_offset_ptr_w(fdt, offset);
	nodelen = sizeof(*nh) + FDT_TAGALIGN(namelen + 1) + FDT_TAGSIZE;

	err = __fdt_splice_struct(fdt, nh, 0, nodelen);
	if ( err )
		return err;

	nh->tag = cpu_to_fdt32(FDT_BEGIN_NODE);

	memset(nh->name, 0, FDT_TAGALIGN(namelen + 1));
	memcpy(nh->name, name, namelen);

	endtag = (fdt32_t *)((char *)nh + nodelen - FDT_TAGSIZE);
	*endtag = cpu_to_fdt32(FDT_END_NODE);

	return offset;
}

extern int 
fdt_add_subnode (void* fdt, int parentoffset, const char *name)
{
	return fdt_add_subnode_namelen(fdt, parentoffset, name, strlen(name));
}

extern int
fdt_del_node (void* fdt, int nodeoffset)
{
	int endoffset;

	FDT_RW_PROBE(fdt);

	endoffset = __fdt_node_end_offset(fdt, nodeoffset);
	if ( endoffset < 0 )
		return endoffset;

	return __fdt_splice_struct(fdt, __fdt_offset_ptr_w(fdt, nodeoffset),
										endoffset - nodeoffset, 0);
}

extern int
fdt_open_into (const void* fdt, void* buf, int bufsize)
{
	int err;
	int mem_rsv_size, struct_size;
	int newsize;
	const char *fdtstart = fdt;
	const char *fdtend = fdtstart + fdt_totalsize(fdt);
	char *tmp;

	FDT_RO_PROBE(fdt);

	mem_rsv_size = (fdt_num_mem_rsv(fdt) + 1) * sizeof(fdt_reserve_entry_t);

	if ( fdt_version(fdt) >= 17 ) {
		struct_size = fdt_size_dt_struct(fdt);
	} else if ( fdt_version(fdt) == 16 ) {
		struct_size = 0;
		while ( fdt_next_tag(fdt, struct_size, &struct_size) != FDT_END );
		if ( struct_size < 0 )
			return struct_size;
	} else {
		return -FDT_ERR_BADVERSION;
	}

	if ( !__fdt_blocks_misordered(fdt, mem_rsv_size, struct_size) ) {
		/* no further work necessary */
		err = fdt_move(fdt, buf, bufsize);
		if ( err )
			return err;
		fdt_set_version(buf, 17);
		fdt_set_size_dt_struct(buf, struct_size);
		fdt_set_totalsize(buf, bufsize);
		return 0;
	}

	/* Need to reorder */
	newsize = FDT_ALIGN(sizeof(fdt_header_t), 8) + mem_rsv_size
								+ struct_size + fdt_size_dt_strings(fdt);

	if ( bufsize < newsize )
		return -FDT_ERR_NOSPACE;

	/* First attempt to build converted tree at beginning of buffer */
	tmp = buf;
	/* But if that overlaps with the old tree... */
	if ( ((tmp + newsize) > fdtstart) && (tmp < fdtend) ) {
		/* Try right after the old tree instead */
		tmp = (char *)(uintptr_t)fdtend;
		if ( (tmp + newsize) > ((char *)buf + bufsize) )
			return -FDT_ERR_NOSPACE;
	}

	__fdt_packblocks(fdt, tmp, mem_rsv_size, struct_size, fdt_size_dt_strings(fdt));
	memmove(buf, tmp, newsize);

	fdt_set_magic(buf, FDT_MAGIC);
	fdt_set_totalsize(buf, bufsize);
	fdt_set_version(buf, 17);
	fdt_set_last_comp_version(buf, 16);
	fdt_set_boot_cpuid_phys(buf, fdt_boot_cpuid_phys(fdt));

	return 0;
}

extern int
fdt_pack (void* fdt)
{
	int mem_rsv_size;

	FDT_RW_PROBE(fdt);

	mem_rsv_size = (fdt_num_mem_rsv(fdt) + 1) * sizeof(fdt_reserve_entry_t);
	__fdt_packblocks(fdt, fdt, mem_rsv_size, fdt_size_dt_struct(fdt), fdt_size_dt_strings(fdt));
	fdt_set_totalsize(fdt, __fdt_data_size(fdt));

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
__fdt_resize_property (void* fdt, int nodeoffset, const char *name, int namelen,
							  int len, fdt_property_t** prop)
{
	int oldlen;
	int err;

	*prop = fdt_get_property_namelen_w(fdt, nodeoffset, name, namelen,
												  &oldlen);
	if ( *prop == NULL )
		return oldlen;

	if ((err = __fdt_splice_struct(fdt, (*prop)->data, FDT_TAGALIGN(oldlen),
											 FDT_TAGALIGN(len))))
		return err;

	(*prop)->len = cpu_to_fdt32(len);

	return 0;
}

static int
__fdt_add_property (void* fdt, int nodeoffset, const char *name, int namelen,
						  int len, fdt_property_t** prop)
{
	int proplen;
	int nextoffset;
	int namestroff;
	int err;
	int allocated;

	if ( (nextoffset = __fdt_check_node_offset(fdt, nodeoffset)) < 0 )
		return nextoffset;

	namestroff = __fdt_find_add_string(fdt, name, namelen, &allocated);
	if ( namestroff < 0 )
		return namestroff;

	*prop = __fdt_offset_ptr_w(fdt, nextoffset);
	proplen = sizeof(**prop) + FDT_TAGALIGN(len);

	err = __fdt_splice_struct(fdt, *prop, 0, proplen);
	if ( err ) {
		/* Delete the string if we failed to add it */
		if ( allocated )
			__fdt_del_last_string(fdt, name);
		return err;
	}

	(*prop)->tag = cpu_to_fdt32(FDT_PROP);
	(*prop)->nameoff = cpu_to_fdt32(namestroff);
	(*prop)->len = cpu_to_fdt32(len);

	return 0;
}

static inline unsigned int
__fdt_data_size (void* fdt)
{
	return fdt_off_dt_strings(fdt) + fdt_size_dt_strings(fdt);
}

static int
__fdt_splice (void* fdt, void* splicepoint, int oldlen, int newlen)
{
	char* p = splicepoint;
	unsigned int dsize = __fdt_data_size(fdt);
	size_t soff = p - (char *) fdt;

	if ( (oldlen < 0) || (soff + oldlen < soff) || (soff + oldlen > dsize) )
		return -FDT_ERR_BADOFFSET;
	if ( (p < (char *)fdt) || (dsize + newlen < (unsigned)oldlen) )
		return -FDT_ERR_BADOFFSET;
	if ( dsize - oldlen + newlen > fdt_totalsize(fdt) )
		return -FDT_ERR_NOSPACE;

	memmove(p + newlen, p + oldlen, ((char *)fdt + dsize) - (p + oldlen));

	return 0;
}

static int
__fdt_splice_mem_rsv (void* fdt, fdt_reserve_entry_t* p, int oldn, int newn)
{
	int delta = (newn - oldn) * sizeof(*p);
	int err;

	err = __fdt_splice(fdt, p, oldn * sizeof(*p), newn * sizeof(*p));
	if ( err )
		return err;

	fdt_set_off_dt_struct(fdt, fdt_off_dt_struct(fdt) + delta);
	fdt_set_off_dt_strings(fdt, fdt_off_dt_strings(fdt) + delta);

	return 0;
}

static int
__fdt_splice_struct (void* fdt, void* p, int oldlen, int newlen)
{
	int delta = newlen - oldlen;
	int err;

	if ( (err = __fdt_splice(fdt, p, oldlen, newlen)) )
		return err;

	fdt_set_size_dt_struct(fdt, fdt_size_dt_struct(fdt) + delta);
	fdt_set_off_dt_strings(fdt, fdt_off_dt_strings(fdt) + delta);

	return 0;
}

/* Must only be used to roll back in case of error */
static void
__fdt_del_last_string (void* fdt, const char *s)
{
	int newlen = strlen(s) + 1;
	fdt_set_size_dt_strings(fdt, fdt_size_dt_strings(fdt) - newlen);
}

static int
__fdt_splice_string (void* fdt, int newlen)
{
	void* p = (char *) fdt + fdt_off_dt_strings(fdt) + fdt_size_dt_strings(fdt);
	int err;

	if ( (err = __fdt_splice(fdt, p, 0, newlen)) )
		return err;

	fdt_set_size_dt_strings(fdt, fdt_size_dt_strings(fdt) + newlen);

	return 0;
}

/**
 * __fdt_find_add_string() - Find or allocate a string
 *
 * @fdt: pointer to the device tree to check/adjust
 * @s: string to find/add
 * @allocated: Set to 0 if the string was found, 1 if not found and so
 *	allocated.
 * @return offset of string in the string table (whether found or added)
 */
static int
__fdt_find_add_string (void* fdt, const char *s, int slen, int *allocated)
{
	char *strtab = (char *)fdt + fdt_off_dt_strings(fdt);
	const char *p;
	char *new;
	int err;

	*allocated = 0;

	p = __fdt_find_string_len(strtab, fdt_size_dt_strings(fdt), s, slen);
	if ( p )
		/* found it */
		return (p - strtab);

	new = strtab + fdt_size_dt_strings(fdt);
	err = __fdt_splice_string(fdt, slen + 1);
	if ( err )
		return err;

	*allocated = 1;

	memcpy(new, s, slen);
	new[slen] = '\0';

	return (new - strtab);
}


static int
__fdt_blocks_misordered (const void* fdt, int mem_rsv_size, int struct_size)
{
	return (fdt_off_mem_rsvmap(fdt) < FDT_ALIGN(sizeof(fdt_header_t), 8))
		|| (fdt_off_dt_struct(fdt) < (fdt_off_mem_rsvmap(fdt) + mem_rsv_size))
		|| (fdt_off_dt_strings(fdt) < (fdt_off_dt_struct(fdt) + struct_size))
		|| (fdt_totalsize(fdt) < (fdt_off_dt_strings(fdt) + fdt_size_dt_strings(fdt)));
}

static int
__fdt_rw_probe (void* fdt)
{
	FDT_RO_PROBE(fdt);

	if ( fdt_version(fdt) < 17 )
		return -FDT_ERR_BADVERSION;
	if ( __fdt_blocks_misordered(fdt, sizeof(fdt_reserve_entry_t), fdt_size_dt_struct(fdt)) )
		return -FDT_ERR_BADLAYOUT;
	if ( fdt_version(fdt) > 17 )
		fdt_set_version(fdt, 17);

	return 0;
}

static void
__fdt_packblocks (const char *old, char *new, int mem_rsv_size,
						int struct_size, int strings_size)
{
	int mem_rsv_off = FDT_ALIGN(sizeof(fdt_header_t), 8);
	int struct_off = mem_rsv_off + mem_rsv_size;
	int strings_off = struct_off + struct_size;

	memmove(new + mem_rsv_off, old + fdt_off_mem_rsvmap(old), mem_rsv_size);
	fdt_set_off_mem_rsvmap(new, mem_rsv_off);

	memmove(new + struct_off, old + fdt_off_dt_struct(old), struct_size);
	fdt_set_off_dt_struct(new, struct_off);
	fdt_set_size_dt_struct(new, struct_size);

	memmove(new + strings_off, old + fdt_off_dt_strings(old), strings_size);
	fdt_set_off_dt_strings(new, strings_off);
	fdt_set_size_dt_strings(new, fdt_size_dt_strings(old));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
