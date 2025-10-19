
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    device-tree/fdt_status.c                                                        **
 **  Description: Flat Device Tree (FDT) error status mapping for FDT error codes.                **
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
 */

/* --------------------------------------------------------------------------------------------------- */

#if !defined __HOST__
#	include <types.h>
#	include <string.h>
#endif /* !__HOST__ */
#include <device-tree/fdt.h>
#include <device-tree/libfdt.h>
#include <system.h>
#include <device-tree/fdt_status.h>
#include <error-handling/error.h>
#include "libfdt_internal.h"

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static const define_subsystem_error(FDT, FDT_ERR_NOTFOUND, "FDT node or property could not be found");
const status_t __subsys_FDT_Status_NotFound = subsystem_error_reference(FDT, FDT_ERR_NOTFOUND);

static const define_subsystem_error(FDT, FDT_ERR_EXISTS, "FDT node or property already Exists");
const status_t __subsys_FDT_Status_Already_Exists = subsystem_error_reference(FDT, FDT_ERR_EXISTS);

static const define_subsystem_error(FDT, FDT_ERR_NOSPACE, "No space available in the FDT tree");
const status_t __subsys_FDT_Status_No_Space = subsystem_error_reference(FDT, FDT_ERR_NOSPACE);

static const define_subsystem_error(FDT, FDT_ERR_BADOFFSET, "Bad FDT offset");
const status_t __subsys_FDT_Status_Bad_Offset = subsystem_error_reference(FDT, FDT_ERR_BADOFFSET);

static const define_subsystem_error(FDT, FDT_ERR_BADPATH, "Bad FDT path");
const status_t __subsys_FDT_Status_Bad_Path = subsystem_error_reference(FDT, FDT_ERR_BADPATH);

static const define_subsystem_error(FDT, FDT_ERR_BADPHANDLE, "Bad FDT PHandle");
const status_t __subsys_FDT_Status_Bad_PHandle = subsystem_error_reference(FDT, FDT_ERR_BADPHANDLE);

static const define_subsystem_error(FDT, FDT_ERR_BADSTATE, "FDT is in a bad state");
const status_t __subsys_FDT_Status_Bad_State = subsystem_error_reference(FDT, FDT_ERR_BADSTATE);

static const define_subsystem_error(FDT, FDT_ERR_TRUNCATED, "FDT is truncated");
const status_t __subsys_FDT_Status_Truncated = subsystem_error_reference(FDT, FDT_ERR_TRUNCATED);

static const define_subsystem_error(FDT, FDT_ERR_BADMAGIC, "Bad FDT header magic");
const status_t __subsys_FDT_Status_Bad_Magic = subsystem_error_reference(FDT, FDT_ERR_BADMAGIC);

static const define_subsystem_error(FDT, FDT_ERR_BADVERSION, "Bad FDT version");
const status_t __subsys_FDT_Status_Bad_Verion = subsystem_error_reference(FDT, FDT_ERR_BADVERSION);

static const define_subsystem_error(FDT, FDT_ERR_BADSTRUCTURE, "Bad DT structure");
const status_t __subsys_FDT_Status_Bad_Structure = subsystem_error_reference(FDT, FDT_ERR_BADSTRUCTURE);

static const define_subsystem_error(FDT, FDT_ERR_BADLAYOUT, "Bad DT layout");
const status_t __subsys_FDT_Status_Bad_Layout = subsystem_error_reference(FDT, FDT_ERR_BADLAYOUT);

static const define_subsystem_error(FDT, FDT_ERR_INTERNAL, "FDT Internal Error");
const status_t __subsys_FDT_Status_Internal_Error = subsystem_error_reference(FDT, FDT_ERR_INTERNAL);

static const define_subsystem_error(FDT, FDT_ERR_BADNCELLS, "Bad DT # Cells");
const status_t __subsys_FDT_Status_Bad_NCells = subsystem_error_reference(FDT, FDT_ERR_BADNCELLS);

static const define_subsystem_error(FDT, FDT_ERR_BADVALUE, "Bad DT value");
const status_t __subsys_FDT_Status_Bad_Value = subsystem_error_reference(FDT, FDT_ERR_BADVALUE);

static const define_subsystem_error(FDT, FDT_ERR_BADOVERLAY, "Bad DT overlay");
const status_t __subsys_FDT_Status_Bad_Overlay = subsystem_error_reference(FDT, FDT_ERR_BADOVERLAY);

static const define_subsystem_error(FDT, FDT_ERR_NOPHANDLES, "No DT PHandles");
const status_t __subsys_FDT_Status_No_PHandles = subsystem_error_reference(FDT, FDT_ERR_NOPHANDLES);

static const define_subsystem_error(FDT, __subsys_FDT_Status_Code_Unknown, "Unknown FDT error");
const status_t __subsys_FDT_Status_Unknown = subsystem_error_reference(FDT, __subsys_FDT_Status_Code_Unknown);

/*
 * Conversion table from FDT error status to Sybsilonii subsystem error status.
 */

const status_t __subsys_FDT_Status_Map[] = {

	[FDT_OK]						= SUCCESS,
	[FDT_ERR_NOTFOUND]		= subsystem_error_reference(FDT, FDT_ERR_NOTFOUND),
	[FDT_ERR_EXISTS]			= subsystem_error_reference(FDT, FDT_ERR_EXISTS),
	[FDT_ERR_NOSPACE]			= subsystem_error_reference(FDT, FDT_ERR_NOSPACE),
	[FDT_ERR_BADOFFSET]		= subsystem_error_reference(FDT, FDT_ERR_BADOFFSET),
	[FDT_ERR_BADPATH]			= subsystem_error_reference(FDT, FDT_ERR_BADPATH),
	[FDT_ERR_BADPHANDLE]		= subsystem_error_reference(FDT, FDT_ERR_BADPHANDLE),
	[FDT_ERR_BADSTATE]		= subsystem_error_reference(FDT, FDT_ERR_BADSTATE),
	[FDT_ERR_TRUNCATED]		= subsystem_error_reference(FDT, FDT_ERR_TRUNCATED),
	[FDT_ERR_BADMAGIC]		= subsystem_error_reference(FDT, FDT_ERR_BADMAGIC),
	[FDT_ERR_BADVERSION]		= subsystem_error_reference(FDT, FDT_ERR_BADVERSION),
	[FDT_ERR_BADSTRUCTURE]	= subsystem_error_reference(FDT, FDT_ERR_BADSTRUCTURE),
	[FDT_ERR_BADLAYOUT]		= subsystem_error_reference(FDT, FDT_ERR_BADLAYOUT),
	[FDT_ERR_INTERNAL]		= subsystem_error_reference(FDT, FDT_ERR_INTERNAL),
	[FDT_ERR_BADNCELLS]		= subsystem_error_reference(FDT, FDT_ERR_BADNCELLS),
	[FDT_ERR_BADVALUE]		= subsystem_error_reference(FDT, FDT_ERR_BADVALUE),
	[FDT_ERR_BADOVERLAY]		= subsystem_error_reference(FDT, FDT_ERR_BADOVERLAY),
	[FDT_ERR_NOPHANDLES]		= subsystem_error_reference(FDT, FDT_ERR_NOPHANDLES),
	[__subsys_FDT_Status_Code_Unknown]	= subsystem_error_reference(FDT, __subsys_FDT_Status_Code_Unknown),

};	/* __subsys_FDT_Status_Conversion_Table */

const unsigned int __subsys_FDT_Status_Map_length = array_capacity(__subsys_FDT_Status_Map);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
