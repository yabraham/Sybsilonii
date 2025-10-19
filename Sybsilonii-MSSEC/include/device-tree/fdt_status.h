
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    device-tree/fdt_status.h                                                        **
 **  Description: Status objects for system devices tree.                                         **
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

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_DEVICE_TREE_FDT_STATUS_H__ )
#define __SYBSILONII_DEVICE_TREE_FDT_STATUS_H__ __FILE__

#include <types.h>
#include <error-handling/error.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

enum {
	__subsys_FDT_Status_Code_NotFound			= FDT_ERR_NOTFOUND,
	__subsys_FDT_Status_Code_Already_Exists	= FDT_ERR_EXISTS,
	__subsys_FDT_Status_Code_No_Space			= FDT_ERR_NOSPACE,
	__subsys_FDT_Status_Code_Bad_Offset			= FDT_ERR_BADOFFSET,
	__subsys_FDT_Status_Code_Bad_Path			= FDT_ERR_BADPATH,
	__subsys_FDT_Status_Code_Bad_PHandle		= FDT_ERR_BADPHANDLE,
	__subsys_FDT_Status_Code_Bad_State			= FDT_ERR_BADSTATE,
	__subsys_FDT_Status_Code_Truncated			= FDT_ERR_TRUNCATED,
	__subsys_FDT_Status_Code_Bad_Magic			= FDT_ERR_BADMAGIC,
	__subsys_FDT_Status_Code_Bad_Version		= FDT_ERR_BADVERSION,
	__subsys_FDT_Status_Code_Bad_Structure		= FDT_ERR_BADSTRUCTURE,
	__subsys_FDT_Status_Code_Bad_Layout			= FDT_ERR_BADLAYOUT,
	__subsys_FDT_Status_Code_Internal_Error	= FDT_ERR_INTERNAL,
	__subsys_FDT_Status_Code_Bad_NCells			= FDT_ERR_BADNCELLS,
	__subsys_FDT_Status_Code_Bad_Value			= FDT_ERR_BADVALUE,
	__subsys_FDT_Status_Code_Bad_Overlay		= FDT_ERR_BADOVERLAY,
	__subsys_FDT_Status_Code_No_PHandles		= FDT_ERR_NOPHANDLES,
	__subsys_FDT_Status_Code_Unknown,
};

/* Mapping between ACPI status to Sybsilonii subsystem error status. */
extern const status_t __subsys_FDT_Status_Map[];
extern const unsigned int __subsys_FDT_Status_Map_length;

#define __subsys_FDT_Status(_fdt_status)																				\
	(((_fdt_status) < (int)__subsys_FDT_Status_Map_length) ? __subsys_FDT_Status_Map[_fdt_status]	\
		: __subsys_FDT_Status_Map[__subsys_FDT_Status_Code_Unknown])

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DEVICE_TREE_FDT_STATUS_H__ */
