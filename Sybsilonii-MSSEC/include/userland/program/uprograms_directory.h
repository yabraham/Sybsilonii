
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    module/uprograms_directory.h                                                    **
 **  Description: Userland programs directory querying and manipulating.                          **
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

/* --------------------------------------------------------------------------------------------------- */

#if !defined ( __SYBSILONII_USERLAND_UPROGRAM_USERSPACE_PROGRAMS_DIRECTORY_H__ )
#define __SYBSILONII_USERLAND_UPROGRAM_USERSPACE_PROGRAMS_DIRECTORY_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define __UPROGRAM_DIRECTORY_MODNAME_LEN	64
#define __UPROGRAM_DIRECTORY_MODDESC_LEN	128

typedef struct kernel_uprograms_directory_entry {
	uint64_t		uprog_image_offset;
	uint64_t		uprog_image_size;
	uint8_t		uprog_name [__UPROGRAM_DIRECTORY_MODNAME_LEN];
	uint8_t		uprog_description [__UPROGRAM_DIRECTORY_MODDESC_LEN];
} kernel_uprograms_directory_entry_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if 0

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : kernel_uprograms_directory_init
 * Description   : Initialize the kernel uprograms directory @uprogsdir.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @uprogsdir - The kernel uprograms directory to initialize.
 *               : @name     - The name to assign to the uprograms directory @uprogsdir.
 *               : @symstab  - The associated uprograms table.
 *               : @addrs    - The associated module addresses table.
 * Return        : Pointer to the module named @sym_name if found, otherwise NULL.
 *******************************************************************************************************/

extern status_t kernel_uprograms_directory_init (kernel_uprograms_directory_t* uprogdir, const char* name,
																  kernel_uprograms_table_t* symstab, uprogs_uprograms_address_directory_entry_t* symaddrs);

/* _____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : uprogsdir_lookup_module_by_name
 * Description   : Return a reference to the kernel module (uprog) name @name in the kernel uprograms directory @uprogsdir.
 * ----------------------------------------------------------------------------------------------------------------------
 * Parameters    : @sym_name - The module name to search for.
 *               : @uprogsdir - The uprograms directory to look for the module name @name.
 * Return        : Pointer to the module named @sym_name if found, otherwise NULL.
 ************************************************************************************************************************/

extern module_t* uprogsdir_lookup_module_by_name (const char* uprog_name, const kernel_uprograms_directory_t* uprogsdir);

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : uprogsdir_lookup_module_by_address
 * Description   : Return a reference to the kernel module (uprog) in the kernel uprograms directory its address.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @uprog_address - The address associated with the module to search for.
 *               : @uprogsdir     - The uprograms directory to look for the module.
 * Return        : Pointer to the module at address @uprog_address if found, otherwise NULL.
 ******************************************************************************************************************/

extern module_t* uprogsdir_lookup_module_by_address (virt_addr_t uprog_address, const kernel_uprograms_directory_t* uprogsdir);

#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_USERLAND_UPROGRAM_USERSPACE_PROGRAMS_DIRECTORY_H__ */
