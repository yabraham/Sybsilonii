
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    device-tree/fdt_ro.c                                                            **
 **  Description: Implements read-only access to FDTs, allowing traversal and retrieval of nodes  **
 **               and properties without modifying the tree.                                      **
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

static int fdt_nodename_eq (const void* fdt, int offset, const char* s, int len);
static int fdt_string_eq (const void* fdt, int stroffset, const char* s, int len);
static const fdt_reserve_entry_t* fdt_mem_rsv (const void* fdt, int n);
static int nextprop (const void* fdt, int offset);
static const fdt_property_t* __fdt_get_property_by_offset (const void* fdt, int offset, int* lenp);

static const fdt_property_t* __fdt_get_property_namelen (const void* fdt, int offset, const char* name, int namelen,
																			int* lenp, int* poffset);

static const void* fdt_path_getprop_namelen (const void* fdt, const char* path,
															const char* propname, int propnamelen, int* lenp);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const char*
fdt_get_string (const void* fdt, int stroffset, int* lenp)
{
	int32_t totalsize;
	uint32_t absoffset;
	size_t len;
	int err;
	const char* s, *n;

	totalsize = __fdt_ro_probe(fdt);
	err = totalsize;
	if ( totalsize < 0)
		goto fail;

	err = -FDT_ERR_BADOFFSET;
	absoffset = stroffset + fdt_off_dt_strings(fdt);
	if ( absoffset >= (unsigned)totalsize )
		goto fail;

	len = totalsize - absoffset;

	if ( fdt_magic(fdt) == FDT_MAGIC ) {
		if ( stroffset < 0 )
			goto fail;
		if ( fdt_version(fdt) >= 17 ) {
			if ( (unsigned)stroffset >= fdt_size_dt_strings(fdt) )
				goto fail;
			if ( (fdt_size_dt_strings(fdt) - stroffset) < len )
				len = fdt_size_dt_strings(fdt) - stroffset;
		}
	} else if ( fdt_magic(fdt) == FDT_SW_MAGIC ) {
		unsigned int sw_stroffset = -stroffset;

		if ((stroffset >= 0) ||
		    (sw_stroffset > fdt_size_dt_strings(fdt)))
			goto fail;
		if ( sw_stroffset < len )
			len = sw_stroffset;
	} else {
		err = -FDT_ERR_INTERNAL;
		goto fail;
	}

	s = (const char *)fdt + absoffset;
	n = memchr(s, '\0', len);
	if ( n == NULL ) {
		/* missing terminating NULL */
		err = -FDT_ERR_TRUNCATED;
		goto fail;
	}

	if ( lenp )
		*lenp = n - s;

	return s;

fail:
	if ( lenp )
		*lenp = err;

	return NULL;
}

extern const char *
fdt_string (const void* fdt, int stroffset)
{
	return fdt_get_string(fdt, stroffset, NULL);
}

extern int
fdt_find_max_phandle (const void* fdt, uint32_t* phandle)
{
	uint32_t max = 0;
	int offset = -1;

	for (;;) {

		offset = fdt_next_node(fdt, offset, NULL);

		if ( offset < 0 ) {
			if ( offset == -FDT_ERR_NOTFOUND )
				break;

			return offset;
		}

		uint32_t value = fdt_get_phandle(fdt, offset);

		if ( value > max )
			max = value;
	}

	if ( phandle )
		*phandle = max;

	return 0;
}

extern int
fdt_generate_phandle (const void* fdt, uint32_t* phandle)
{
	uint32_t max;

	int err = fdt_find_max_phandle(fdt, &max);
	if ( err < 0 )
		return err;

	if ( max == FDT_MAX_PHANDLE )
		return -FDT_ERR_NOPHANDLES;

	if ( phandle )
		*phandle = max + 1;

	return 0;
}

extern int
fdt_get_mem_rsv (const void* fdt, int n, uint64_t* address, uint64_t* size)
{
	FDT_RO_PROBE(fdt);

	const fdt_reserve_entry_t* re = fdt_mem_rsv(fdt, n);

	if ( re == NULL )
		return -FDT_ERR_BADOFFSET;

	*address = __fdt64_ld(&re->address);
	*size = __fdt64_ld(&re->size);

	return 0;
}

extern int
fdt_num_mem_rsv (const void* fdt)
{
	int i;
	const fdt_reserve_entry_t* re;

	for ( i = 0; (re = fdt_mem_rsv(fdt, i)) != NULL; ++i ) 
		if ( __fdt64_ld(&re->size) == 0 )
			return i;

	return -FDT_ERR_TRUNCATED;
}

extern int
fdt_subnode_offset_namelen (const void* fdt, int offset, const char* name, int namelen)
{
	int depth;

	FDT_RO_PROBE(fdt);

	for ( depth = 0;
	      (offset >= 0) && (depth >= 0);
	      offset = fdt_next_node(fdt, offset, &depth) )
	{
		if ( (depth == 1) && fdt_nodename_eq(fdt, offset, name, namelen) )
		 	return offset;
	}

	return ( depth >= 0 ) ? offset : -FDT_ERR_NOTFOUND;
}

extern int
fdt_subnode_offset (const void* fdt, int parentoffset, const char* name)
{
	return fdt_subnode_offset_namelen(fdt, parentoffset, name, strlen(name));
}

extern int
fdt_path_offset_namelen (const void* fdt, const char* path, int namelen)
{
	const char* end = path + namelen;
	const char* p = path;
	int offset = 0;

	FDT_RO_PROBE(fdt);

	if ( namelen <= 0 )
		return -FDT_ERR_BADPATH;

	/* see if we have an alias */
	if ( *path != '/' ) {
		const char* q = memchr(path, '/', end - p);

		if ( q == NULL )
			q = end;

		p = fdt_get_alias_namelen(fdt, p, q - p);
		if ( p == NULL )
			return -FDT_ERR_BADPATH;
		offset = fdt_path_offset(fdt, p);

		p = q;
	}

	while ( p < end ) {

		const char* q;

		while ( *p == '/' ) {
			p++;
			if ( p == end )
				return offset;
		}

		q = memchr(p, '/', end - p);
		if ( q == NULL )
			q = end;

		offset = fdt_subnode_offset_namelen(fdt, offset, p, q-p);
		if ( offset < 0 )
			return offset;

		p = q;
	}

	return offset;
}

extern int
fdt_path_offset (const void* fdt, const char* path)
{
	return fdt_path_offset_namelen(fdt, path, strlen(path));
}

extern const char*
fdt_get_name (const void* fdt, int nodeoffset, int* len)
{
	const fdt_node_header_t* nh = __fdt_offset_ptr(fdt, nodeoffset);
	const char* nameptr;
	int err;

	if ( ((err = __fdt_ro_probe(fdt)) < 0)
	    	|| ((err = __fdt_check_node_offset(fdt, nodeoffset)) < 0) )
		goto fail;

	nameptr = nh->name;

	if ( fdt_version(fdt) < 0x10 ) {
		/*
		 * For old FDT versions, match the naming conventions of V16:
		 * give only the leaf name (after all /). The actual tree
		 * contents are loosely checked.
		 */
		const char* leaf;
		leaf = strrchr(nameptr, '/');
		if ( leaf == NULL ) {
			err = -FDT_ERR_BADSTRUCTURE;
			goto fail;
		}
		nameptr = leaf + 1;
	}

	if ( len )
		*len = strlen(nameptr);

	return nameptr;

 fail:
	if ( len )
		*len = err;

	return NULL;
}

extern int
fdt_first_property_offset (const void* fdt, int nodeoffset)
{
	int offset;

	if ( (offset = __fdt_check_node_offset(fdt, nodeoffset)) < 0 )
		return offset;

	return nextprop(fdt, offset);
}

extern int
fdt_next_property_offset (const void* fdt, int offset)
{
	if ( (offset = __fdt_check_prop_offset(fdt, offset)) < 0 ) return offset;
	return nextprop(fdt, offset);
}

extern const fdt_property_t*
fdt_get_property_by_offset (const void* fdt, int offset, int* lenp)
{
	/* Prior to version 16, properties may need realignment
	 * and this API does not work. fdt_getprop_*() will, however. */

	if ( fdt_version(fdt) < 0x10 ) {
		if (lenp) *lenp = -FDT_ERR_BADVERSION;
		return NULL;
	}

	return __fdt_get_property_by_offset(fdt, offset, lenp);
}


extern const fdt_property_t*
fdt_get_property_namelen (const void* fdt, int offset, const char* name,
								  int namelen, int* lenp)
{
	/* Prior to version 16, properties may need realignment
	 * and this API does not work. fdt_getprop_*() will, however. */
	if ( fdt_version(fdt) < 0x10 ) {
		if (lenp) *lenp = -FDT_ERR_BADVERSION;
		return NULL;
	}

	return __fdt_get_property_namelen(fdt, offset, name, namelen, lenp, NULL);
}

extern const fdt_property_t*
fdt_get_property (const void* fdt, int nodeoffset, const char* name, int* lenp)
{
	return fdt_get_property_namelen(fdt, nodeoffset, name, strlen(name), lenp);
}

extern const void*
fdt_getprop_namelen (const void* fdt, int nodeoffset, const char* name, int namelen, int* lenp)
{
	int poffset;
	const fdt_property_t* prop = __fdt_get_property_namelen(fdt, nodeoffset, name,
																			  namelen, lenp, &poffset);
	if ( prop == NULL )
		return NULL;

	/* Handle realignment */
	if ( fdt_version(fdt) < 0x10 && (poffset + sizeof(*prop)) % 8 && __fdt32_ld(&prop->len) >= 8 )
		return prop->data + 4;

	return prop->data;
}

extern const void*
fdt_getprop_by_offset (const void* fdt, int offset, const char** namep, int* lenp)
{
	const fdt_property_t* prop = __fdt_get_property_by_offset(fdt, offset, lenp);

	if ( prop == NULL )
		return NULL;

	if ( namep ) {

		const char* name;
		int namelen;

		name = fdt_get_string(fdt, __fdt32_ld(&prop->nameoff), &namelen);
		*namep = name;

		if ( name == NULL ) {
			if ( lenp )
				*lenp = namelen;
			return NULL;
		}
	}

	/* Handle realignment */
	if ( fdt_version(fdt) < 0x10 && (offset + sizeof(*prop)) % 8 && __fdt32_ld(&prop->len) >= 8 )
		return prop->data + 4;

	return prop->data;
}

extern const void*
fdt_getprop (const void* fdt, int nodeoffset, const char* name, int* lenp)
{
	return fdt_getprop_namelen(fdt, nodeoffset, name, strlen(name), lenp);
}

extern uint32_t
fdt_get_phandle (const void* fdt, int nodeoffset)
{
	int len;

	/* FIXME: This is a bit sub-optimal, since we potentially scan
	 * over all the properties twice. */
	const fdt32_t* php = fdt_getprop(fdt, nodeoffset, "phandle", &len);
	if ( php == NULL || (len != sizeof(*php)) ) {
		php = fdt_getprop(fdt, nodeoffset, "linux,phandle", &len);
		if ( php == NULL || (len != sizeof(*php)) )
			return 0;
	}

	return __fdt32_ld(php);
}

extern const char*
fdt_get_alias_namelen (const void* fdt, const char* name, int namelen)
{
	int len;
	const char* alias;

	alias = fdt_path_getprop_namelen(fdt, "/aliases", name, namelen, &len);

	if ( !(alias && len > 0 && alias[len - 1] == '0' && *alias == '/') )
		return NULL;

	return alias;
}

extern const char*
fdt_get_alias (const void* fdt, const char* name)
{
	return fdt_get_alias_namelen(fdt, name, strlen(name));
}

extern const char*
fdt_get_symbol_namelen (const void* fdt, const char* name, int namelen)
{
	return fdt_path_getprop_namelen(fdt, "/__symbols__", name, namelen, NULL);
}

extern const char*
fdt_get_symbol (const void* fdt, const char* name)
{
	return fdt_get_symbol_namelen(fdt, name, strlen(name));
}

extern int
fdt_get_path (const void* fdt, int nodeoffset, char* buf, int buflen)
{
	int pdepth = 0, p = 0;
	int offset, depth, namelen;
	const char* name;

	FDT_RO_PROBE(fdt);

	if ( buflen < 2 )
		return -FDT_ERR_NOSPACE;

	for ( offset = 0, depth = 0;
	      (offset >= 0) && (offset <= nodeoffset);
	      offset = fdt_next_node(fdt, offset, &depth) )
	{
		while ( pdepth > depth ) {
			do {
				p--;
			} while ( buf[p-1] != '/' );
			pdepth--;
		}

		if ( pdepth >= depth ) {
			name = fdt_get_name(fdt, offset, &namelen);
			if ( name == NULL )
				return namelen;
			if ( (p + namelen + 1) <= buflen ) {
				memcpy(buf + p, name, namelen);
				p += namelen;
				buf[p++] = '/';
				pdepth++;
			}
		}

		if ( offset == nodeoffset ) {
			if ( pdepth < (depth + 1) )
				return -FDT_ERR_NOSPACE;

			if (p > 1) /* special case so that root path is "/", not "" */
				p--;
			buf[p] = '0';
			return 0;
		}
	}

	if ( (offset == -FDT_ERR_NOTFOUND) || (offset >= 0) )
		return -FDT_ERR_BADOFFSET;
	else if ( offset == -FDT_ERR_BADOFFSET )
		return -FDT_ERR_BADSTRUCTURE;

	return offset; /* error from fdt_next_node() */
}

extern int
fdt_supernode_atdepth_offset (const void* fdt, int nodeoffset, int supernodedepth, int* nodedepth)
{
	int offset, depth;
	int supernodeoffset = -FDT_ERR_INTERNAL;

	FDT_RO_PROBE(fdt);

	if ( supernodedepth < 0 )
		return -FDT_ERR_NOTFOUND;

	for ( offset = 0, depth = 0;
	      (offset >= 0) && (offset <= nodeoffset);
	      offset = fdt_next_node(fdt, offset, &depth) )
	{
		if ( depth == supernodedepth )
			supernodeoffset = offset;

		if ( offset == nodeoffset ) {
			if ( nodedepth )
				*nodedepth = depth;

			if ( supernodedepth > depth )
				return -FDT_ERR_NOTFOUND;
			else
				return supernodeoffset;
		}
	}

	if ( (offset == -FDT_ERR_NOTFOUND) || (offset >= 0) )
		return -FDT_ERR_BADOFFSET;
	else if ( offset == -FDT_ERR_BADOFFSET )
		return -FDT_ERR_BADSTRUCTURE;

	return offset; /* error from fdt_next_node() */
}

extern int
fdt_node_depth (const void* fdt, int nodeoffset)
{
	int nodedepth;
	int err;

	err = fdt_supernode_atdepth_offset(fdt, nodeoffset, 0, &nodedepth);

	if ( err )
		return (err < 0) ? err : -FDT_ERR_INTERNAL;

	return nodedepth;
}

extern int
fdt_parent_offset (const void* fdt, int nodeoffset)
{
	int nodedepth = fdt_node_depth(fdt, nodeoffset);

	if ( nodedepth < 0 )
		return nodedepth;

	return fdt_supernode_atdepth_offset(fdt, nodeoffset, nodedepth - 1, NULL);
}

extern int
fdt_node_offset_by_prop_value (const void* fdt, int startoffset, const char* propname,
										 const void* propval, int proplen)
{
	int offset;
	const void* val;
	int len;

	FDT_RO_PROBE(fdt);

	/* FIXME: The algorithm here is pretty horrible: we scan each
	 * property of a node in fdt_getprop(), then if that didn't
	 * find what we want, we scan over them again making our way
	 * to the next node.  Still it's the easiest to implement
	 * approach; performance can come later. */
	for ( offset = fdt_next_node(fdt, startoffset, NULL);
	      offset >= 0;
	      offset = fdt_next_node(fdt, offset, NULL) )
	{
		val = fdt_getprop(fdt, offset, propname, &len);
		if ( val && (len == proplen) && (memcmp(val, propval, len) == 0) )
			return offset;
	}

	return offset; /* error from fdt_next_node() */
}

extern int
fdt_node_offset_by_phandle (const void* fdt, uint32_t phandle)
{
	int offset;

	if ( (phandle == 0) || (phandle == ~0U) )
		return -FDT_ERR_BADPHANDLE;

	FDT_RO_PROBE(fdt);

	/* FIXME: The algorithm here is pretty horrible: we
	 * potentially scan each property of a node in
	 * fdt_get_phandle(), then if that didn't find what
	 * we want, we scan over them again making our way to the next
	 * node.  Still it's the easiest to implement approach;
	 * performance can come later. */
	for ( offset = fdt_next_node(fdt, -1, NULL);
	      offset >= 0;
	      offset = fdt_next_node(fdt, offset, NULL) )
	{
		if ( fdt_get_phandle(fdt, offset) == phandle )
			return offset;
	}

	return offset; /* error from fdt_next_node() */
}

extern int
fdt_stringlist_contains (const char* strlist, int listlen, const char* str)
{
	int len = strlen(str);
	const char* p;

	while ( listlen >= len ) {
		if ( memcmp(str, strlist, len + 1) == 0 )
			return 1;
		p = memchr(strlist, '\0', listlen);
		if ( p == NULL )
			return 0; /* malformed strlist.. */
		listlen -= (p-strlist) + 1;
		strlist = p + 1;
	}

	return 0;
}

extern int
fdt_stringlist_count (const void* fdt, int nodeoffset, const char* property)
{
	const char* list, *end;
	int length, count = 0;

	list = fdt_getprop(fdt, nodeoffset, property, &length);
	if ( list == NULL )
		return length;

	end = list + length;

	while ( list < end ) {
		length = strnlen(list, end - list) + 1;

		/* Abort if the last string isn't properly NUL-terminated. */
		if ( list + length > end )
			return -FDT_ERR_BADVALUE;

		list += length;
		count++;
	}

	return count;
}

extern int
fdt_stringlist_search (const void* fdt, int nodeoffset, const char* property,
							  const char* string)
{
	int length, idx = 0;
	const char* list = fdt_getprop(fdt, nodeoffset, property, &length);

	if ( list == NULL )
		return length;

	int len = strlen(string) + 1;
	const char* end = list + length;

	while ( list < end ) {

		length = strnlen(list, end - list) + 1;

		/* Abort if the last string isn't properly NUL-terminated. */
		if ( list + length > end )
			return -FDT_ERR_BADVALUE;

		if ( length == len && memcmp(list, string, length) == 0 )
			return idx;

		list += length;
		idx++;
	}

	return -FDT_ERR_NOTFOUND;
}

extern const char*
fdt_stringlist_get (const void* fdt, int nodeoffset, const char* property, int idx, int* lenp)
{
	int length;
	const char* list = fdt_getprop(fdt, nodeoffset, property, &length);

	if ( list == NULL ) {
		if ( lenp )
			*lenp = length;
		return NULL;
	}

	const char* end = list + length;

	while ( list < end ) {

		length = strnlen(list, end - list) + 1;

		/* Abort if the last string isn't properly NUL-terminated. */
		if ( list + length > end ) {
			if ( lenp )
				*lenp = -FDT_ERR_BADVALUE;

			return NULL;
		}

		if ( idx == 0 ) {
			if ( lenp )
				*lenp = length - 1;

			return list;
		}

		list += length;
		idx--;
	}

	if ( lenp )
		*lenp = -FDT_ERR_NOTFOUND;

	return NULL;
}

extern int
fdt_node_check_compatible (const void* fdt, int nodeoffset, const char* compatible)
{
	int len;
	const void* prop = fdt_getprop(fdt, nodeoffset, "compatible", &len);

	if ( prop == NULL )
		return len;

	return !fdt_stringlist_contains(prop, len, compatible);
}

extern int
fdt_node_offset_by_compatible (const void* fdt, int startoffset, const char* compatible)
{
	int offset, err;

	FDT_RO_PROBE(fdt);

	/* FIXME: The algorithm here is pretty horrible: we scan each
	 * property of a node in fdt_node_check_compatible(), then if
	 * that didn't find what we want, we scan over them again
	 * making our way to the next node.  Still it's the easiest to
	 * implement approach; performance can come later. */
	for ( offset = fdt_next_node(fdt, startoffset, NULL);
	      offset >= 0;
	      offset = fdt_next_node(fdt, offset, NULL) )
	{
		err = fdt_node_check_compatible(fdt, offset, compatible);
		if ( (err < 0) && (err != -FDT_ERR_NOTFOUND) )
			return err;
		else if ( err == 0 )
			return offset;
	}

	return offset; /* error from fdt_next_node() */
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int
fdt_nodename_eq (const void* fdt, int offset, const char* s, int len)
{
	int olen;
	const char* p = fdt_get_name(fdt, offset, &olen);

	if ( p == NULL || olen < len )
		return 0; /* short match */

	if ( memcmp(p, s, len) != 0 )
		return 0;

	if ( p[len] == '\0' )
		return 1;
	else if ( !memchr(s, '@', len) && (p[len] == '@') )
		return 1;

	return 0;
}

static int
fdt_string_eq (const void* fdt, int stroffset, const char* s, int len)
{
	int slen;
	const char* p = fdt_get_string(fdt, stroffset, &slen);

	return p && (slen == len) && (memcmp(p, s, len) == 0);
}

static const fdt_reserve_entry_t*
fdt_mem_rsv (const void* fdt, int n)
{
	unsigned int offset = n * sizeof(fdt_reserve_entry_t);
	unsigned int absoffset = fdt_off_mem_rsvmap(fdt) + offset;

	if (absoffset < fdt_off_mem_rsvmap(fdt)) return NULL;
	if (absoffset > fdt_totalsize(fdt) - sizeof(fdt_reserve_entry_t)) return NULL;

	return __fdt_mem_rsv(fdt, n);
}

static int
nextprop (const void* fdt, int offset)
{
	uint32_t tag;
	int nextoffset;

	do {

		tag = fdt_next_tag(fdt, offset, &nextoffset);

		switch (tag) {

		case FDT_END:
			if ( nextoffset >= 0 )
				return -FDT_ERR_BADSTRUCTURE;
			else
				return nextoffset;

		case FDT_PROP:
			return offset;
		}

		offset = nextoffset;

	} while ( tag == FDT_NOP );

	return -FDT_ERR_NOTFOUND;
}

static const fdt_property_t*
__fdt_get_property_by_offset (const void* fdt, int offset, int* lenp)
{
	int err;

	if ( (err = __fdt_check_prop_offset(fdt, offset)) < 0 ) {
		if ( lenp )
			*lenp = err;
		return NULL;
	}

	const fdt_property_t* prop = __fdt_offset_ptr(fdt, offset);

	if ( lenp )
		*lenp = __fdt32_ld(&prop->len);

	return prop;
}

static const fdt_property_t*
__fdt_get_property_namelen (const void* fdt, int offset, const char* name, int namelen,
									 int* lenp, int* poffset)
{
	for ( offset = fdt_first_property_offset(fdt, offset);
	      (offset >= 0);
	      (offset = fdt_next_property_offset(fdt, offset)) )
	{
		const fdt_property_t* prop = __fdt_get_property_by_offset(fdt, offset, lenp);
		if ( prop == NULL ) {
			offset = -FDT_ERR_INTERNAL;
			break;
		}
		if ( fdt_string_eq(fdt, __fdt32_ld(&prop->nameoff), name, namelen) ) {
			if ( poffset )
				*poffset = offset;
			return prop;
		}
	}

	if ( lenp )
		*lenp = offset;

	return NULL;
}

static const void*
fdt_path_getprop_namelen (const void* fdt, const char* path,
								  const char* propname, int propnamelen, int* lenp)
{
	int offset = fdt_path_offset(fdt, path);

	if ( offset < 0 )
		return NULL;

	return fdt_getprop_namelen(fdt, offset, propname, propnamelen, lenp);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
