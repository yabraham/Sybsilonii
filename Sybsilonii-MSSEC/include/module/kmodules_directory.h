
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    module/kmodules_directory.h                                                     **
 **  Description: Kernel modules directory querying and manipulating.                             **
 **  ___________________________________________________________________________________________  **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_MODULE_KERNEL_MODULES_DIRECTORY_H__ )
#define __SYBSILONII_MODULE_KERNEL_MODULES_DIRECTORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#if !defined __HOST__
#	include <types.h>
#	include <module/kmod_header.h>
#	include <module/kmod_module.h>
#	include <library/containers/map.h>
#	include <library/formats/elf.h>
#	include <boot/kernel_bootstrap_parameters.h>
#	include <kernel/kernel_address_space.h>
#	include <compiler/stdkeywords.h>
#	include <utilities/function_macros.h>
#endif /* !__HOST__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define __KMODULE_DIRECTORY_MODNAME_LEN	64
#define __KMODULE_DIRECTORY_MODDESC_LEN	128

typedef struct kernel_modules_directory_entry {
	uint64_t		kmod_image_offset;
	uint64_t		kmod_image_size;
	uint8_t		kmod_name [__KMODULE_DIRECTORY_MODNAME_LEN];
	uint8_t		kmod_description [__KMODULE_DIRECTORY_MODDESC_LEN];
} kernel_modules_directory_entry_t;

_Static_assert_struct_layout(kernel_modules_directory_entry_t, kmod_image_offset, 0);
_Static_assert_struct_layout(kernel_modules_directory_entry_t, kmod_image_size, member_sizeof(kernel_modules_directory_entry_t, kmod_image_offset));
_Static_assert_struct_layout(kernel_modules_directory_entry_t, kmod_name, member_sizeof(kernel_modules_directory_entry_t, kmod_image_offset)
																											+ member_sizeof(kernel_modules_directory_entry_t, kmod_image_size));
_Static_assert_struct_layout(kernel_modules_directory_entry_t, kmod_description, member_sizeof(kernel_modules_directory_entry_t, kmod_image_offset)
																											+ member_sizeof(kernel_modules_directory_entry_t, kmod_image_size)
																											+ member_sizeof(kernel_modules_directory_entry_t, kmod_name));

_Static_assert_struct_sizeof(kernel_modules_directory_entry_t, member_sizeof(kernel_modules_directory_entry_t, kmod_image_offset)
																							+ member_sizeof(kernel_modules_directory_entry_t, kmod_image_size)
																							+ member_sizeof(kernel_modules_directory_entry_t, kmod_name)
																							+ member_sizeof(kernel_modules_directory_entry_t, kmod_description));

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MODULE_KERNEL_MODULES_DIRECTORY_H__ */
