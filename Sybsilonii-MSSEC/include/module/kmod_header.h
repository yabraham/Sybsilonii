
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kmodule/kmod_header.h                                                           **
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
#if !defined ( __SYBSILONII_KMODULE_HEADER_H__ )
#define __SYBSILONII_KMODULE_HEADER_H__ __FILE__

#if !defined(__KMOD__) && !defined(__KDRV__) && !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as any other module type.
#endif

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __HOST__
#	include <types.h>
#	include <module/kmod_types.h>
#	include <utilities/function_macros.h>
#	include <system/version.h>
#endif /* !__HOST__ */

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define _kmod_KERNEL_MODULE_HEADER_NAME(_kmod)	__kmod_lkm_header_ ## _kmod
#define __kmod_KERNEL_MODULE_HEADER(_kmod)		_kmod_KERNEL_MODULE_HEADER_NAME(_kmod)

#define __kmod_MODULE_VERSION_MAJOR(_modver)	((_modver) >> 16)
#define __kmod_MODULE_VERSION_MINOR(_modver)	(((_modver) >> 8) & 0xff)
#define __kmod_MODULE_VERSION_PATCH(_modver)	((_modver) & 0xff)

#define __kmod_MODULE_NAME_LENGTH			64
#define __kmod_MODULE_DESCRIPTION_LENGTH	128

/*
 * struct __kmod_kernel_module_header - The header of a kernel module.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __kmod_kernel_module_header {
	uint32_t	module_version;							/* version of the module */
	uint8_t	module_signature [sizeof(uuid_t)];	/* digitial signature */
	uint64_t kmod_entry;			/* the module's entry point (after initialization) */
	uint64_t	kmod_init;			/* the module's load and initialization point */
	uint64_t	kmod_exit;			/* the module's exit point (unload and deinitialization) */
	uint8_t	module_name [__kmod_MODULE_NAME_LENGTH];	/* the name of the module */
	uint8_t	module_description [__kmod_MODULE_DESCRIPTION_LENGTH];	/* textual description of the module */
} __kmod_kernel_module_header_t;

#define __kmod_header_mk_module_entry(_entry)	((uint64_t) (_entry))
#define __kmod_header_mk_module_init(_init)		((uint64_t) (_init))
#define __kmod_header_mk_module_exit(_exit)		((uint64_t) (_exit))

#define __kmod_header_mk_module_signature(b00,b01,b02,b03,b04,b05,b06,b07,b08,b09,b10,b11,b12,b13,b14,b15) \
	{	0x ## b00,	\
		0x ## b01,	\
		0x ## b02,	\
		0x ## b03,	\
		0x ## b04,	\
		0x ## b05,	\
		0x ## b06,	\
		0x ## b07,	\
		0x ## b08,	\
		0x ## b09,	\
		0x ## b10,	\
		0x ## b11,	\
		0x ## b12,	\
		0x ## b13,	\
		0x ## b14,	\
		0x ## b15,	\
	}

#if 0
_Static_assert_struct_layout(__kmod_kernel_module_header_t, module_version, 0);
_Static_assert_struct_layout(__kmod_kernel_module_header_t, module_signature, member_sizeof(__kmod_kernel_module_header_t, module_version));
_Static_assert_struct_layout(__kmod_kernel_module_header_t, kmod_entry, member_sizeof(__kmod_kernel_module_header_t, module_version)
																								+ member_sizeof(__kmod_kernel_module_header_t, module_signature));
_Static_assert_struct_layout(__kmod_kernel_module_header_t, kmod_init, member_sizeof(__kmod_kernel_module_header_t, module_version)
																								+ member_sizeof(__kmod_kernel_module_header_t, module_signature)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_entry));
_Static_assert_struct_layout(__kmod_kernel_module_header_t, kmod_exit, member_sizeof(__kmod_kernel_module_header_t, module_version)
																								+ member_sizeof(__kmod_kernel_module_header_t, module_signature)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_entry)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_init));
_Static_assert_struct_layout(__kmod_kernel_module_header_t, module_name, member_sizeof(__kmod_kernel_module_header_t, module_version)
																								+ member_sizeof(__kmod_kernel_module_header_t, module_signature)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_entry)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_init)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_exit));
_Static_assert_struct_layout(__kmod_kernel_module_header_t, module_description, member_sizeof(__kmod_kernel_module_header_t, module_version)
																								+ member_sizeof(__kmod_kernel_module_header_t, module_signature)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_entry)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_init)
																								+ member_sizeof(__kmod_kernel_module_header_t, kmod_exit)
																								+ member_sizeof(__kmod_kernel_module_header_t, module_name));
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_KMODULE_HEADER_H__ */
