
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    driver/kdrv_header.h                                                            **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo>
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
#if !defined ( __SYBSILONII_KDRIVER_HEADER_H__ )
#define __SYBSILONII_KDRIVER_HEADER_H__ __FILE__

#if !defined(__KDRV__) && !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel loadable driver and should NOT be compiled as any other type!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <driver/kdrv_types.h>
#include <module/kmod_header.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

#define _kdrv_KERNEL_DRIVER_HEADER_NAME(_kdrv)	__kdrv_lkm_header_ ## _kdrv
#define __kdrv_KERNEL_DRIVER_HEADER(_kdrv)		_kdrv_KERNEL_DRIVER_HEADER_NAME(_kdrv)

#define __kdrv_DRIVER_VERSION_MAJOR(_modver)	((_modver) >> 16)
#define __kdrv_DRIVER_VERSION_MINOR(_modver)	(((_modver) >> 8) & 0xff)
#define __kdrv_DRIVER_VERSION_PATCH(_modver)	((_modver) & 0xff)

typedef __kmod_kernel_module_header_t __kdrv_kernel_driver_header_t;

#define driver_version		module_version
#define driver_signature	module_signature
#define driver_entry			kmod_entry
#define driver_init			kmod_init
#define driver_exit			kmod_exit
#define driver_name			module_name
#define driver_description	module_description

#define __kdrv_header_mk_driver_entry(_entry)	__kmod_header_mk_module_entry(_entry)
#define __kdrv_header_mk_driver_init(_init)		__kmod_header_mk_module_init(_init)
#define __kdrv_header_mk_driver_exit(_exit)		__kmod_header_mk_module_exit(_exit)

#define __kdrv_header_mk_module_signature(b00,b01,b02,b03,b04,b05,b06,b07,b08,b09,b10,b11,b12,b13,b14,b15)	\
	__kmod_header_mk_module_signature(b00,b01,b02,b03,b04,b05,b06,b07,b08,b09,b10,b11,b12,b13,b14,b15)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KDRIVER_HEADER_H__ */
