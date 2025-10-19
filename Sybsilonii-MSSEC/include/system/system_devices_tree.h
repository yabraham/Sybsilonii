
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system/system_devices_tree.h                                                    **
 **  Description: This is the system description definition which is a table with several system  **
 **               kernel information and details, along with user's executable callbacks that is  **
 **               mapped into the address space of every thread in userland.                      **
 **               The system description holds information and parameters that a user thread can  **
 **               query without the need to trap into the kernel via the system call mechanism.   **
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

#if !defined ( __SYBSILONII_SYSTEM_DEVICES_TREE_H__ )
#define __SYBSILONII_SYSTEM_DEVICES_TREE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <system/system_configuration.h>
#include <device-tree/fdt.h>
#include <device-tree/libfdt.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __sys_system_devices_tree {
	fdt_header_t		*	device_tree;
	size_t					capacity;
	mm_memory_segment_t	memory_segment;
} __sys_system_devices_tree_t;

extern __sys_system_devices_tree_t __sys_system_devices_tree;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_init_system_devices_tree
 * Description   : Initialize the system's devices tree (the kernel's “bookkeeping” of all available
 *                 devices, whether physical or virtual, in the system)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @systemconfig - The system configuration base.
 *                 @allocator    - The memory allocator to use for all allocations and deallocations.
 * Return        : Result of the device addition (SUCCESS if the device was successfully added,
 *                 or __sys_Status_ERROR_xxx in case of any error.
 *******************************************************************************************************/

extern status_t __sys_init_system_devices_tree (const system_configuration_t *const sysconfig);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_add_device_to_system
 * Description   : Add a device into the system's devices database (i.e. tree)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @device - The device (descriptor) to add to the system database.
 * Return        : Result of the device addition (SUCCESS if the device was successfully added,
 *                 or __sys_Status_ERROR_xxx in case of any error.
 *******************************************************************************************************/

extern status_t __sys_add_device_to_system (void* device);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_remove_device_from_system
 * Description   : Remove a device from the system's devices database (i.e. tree)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @device - The device (descriptor) to remove from the system database.
 * Return        : Result of the device removal (SUCCESS if the device was successfully removed,
 *                 or __sys_Status_ERROR_xxx in case of any error.
 *******************************************************************************************************/

extern status_t __sys_remove_device_from_system (void* device);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_DEVICES_TREE_H__ */
