
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kddf_mmio.h                                                                     **
 **  Description: Mapping physical memory address of Memory-Mapped I/O (MMIO) into the virtual    **
 **               address space for device driver access.                                         **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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
#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_MMIO_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_MMIO_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <architecture/memory-management/kddf_mmio.h>
#include <compiler/builtins/mmio.h>
#include <memory-management/mm_address_mapping.h>
#include <memory-management/translation.h>
#include <memory-management/address_spaces/device_address_space.h>
#include <primitives/io.h>
#include <system/byte_ordering.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************
 * Function Name : kddf_mmio_map
 * ----------------------------------------------------------------------------------------------
 * Description   : Map an Memory-Mapped I/O address space into the CPU address space, bypassing
 *                 the cache hierarchy, so that direct access to the I/O device is possible via
 *                 the standard memory operations (e.g. load and store).
 ************************************************************************************************/

static inline status_t kddf_mmio_map (device_address_t devaddr, size_t size, mm_page_permissions_t permissions,
												  virtual_address_t* out_vaddr, address_space_t* addrspace);

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : kddf_mmio_unmap
 * Description   : Remove a mapped Memory-Mapped I/O address space from the CPU address space.
 **********************************************************************************************/

static inline void kddf_mmio_unmap (virtual_address_t address, size_t size, address_space_t* addrspace);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : kddf_mmio_device_map
 * --------------------------------------------------------------------------------------------------
 * Description   : Map a device memory-mapped I/O space (registers, internal memory, etc.) into the
 *                 CPU address space, either bypassing the cache hierarchy, so that direct access
 *                 to the I/O device is possible via the standard memory operations (e.g. load
 *                 and store) or programming a (hardware) cache coherency unit so that all loads
 *                 and stores will be coherent across all CPUs.
 ****************************************************************************************************/

static inline kddf_mmio_device_map (const device_address_space_t* src_addrspace, address_space_t* map_into_addrspace);

/* ____________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************
 * Function Name : kddf_mmio_device_unmap
 * Description   : Remove a device memory-mapped I/O space from the CPU address space.
 **********************************************************************************************/

static inline void kddf_mmio_device_unmap (device_address_space_t* address_space, address_space_t* unmap_from_addrspace);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
kddf_mmio_map (device_address_t devaddr, size_t size, mm_page_permissions_t permissions,
					virtual_address_t* out_vaddr, address_space_t* addrspace)
{
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_MMIO_H__ */
