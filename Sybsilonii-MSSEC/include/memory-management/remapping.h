
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    include/memory-management/remapping.h                                           **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_MEMORY_MANAGEMENT_REMAPPING_H__ )
#define __SYBSILONII_MEMORY_MANAGEMENT_REMAPPING_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <memory-management/mm_types.h>
#include <architecture/memory-management/mm_page_descriptor.h>
#include <architecture/memory-management/translation.h>
#include <architecture/memory-management/page_table.h>
#include <debugging/function_invariants.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_remap_virtual_address
 * Description   : Change virtual address translation and map it to a different physical address.
 *******************************************************************************************************/

static inline status_t mm_remap_virtual_address (address_space_t* addrspace, const void* virtaddr, phys_addr_t physaddr, size_t size,
																 mm_page_permissions_t permissions, mm_page_attributes_t attributes);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mm_remap_physical_address
 * Description   : Change the attributes and permissions of a phyiscal address mapping.
 *******************************************************************************************************/

static inline status_t mm_remap_physical_address (address_space_t* addrspace, phys_addr_t physaddr, size_t size,
																  mm_page_permissions_t permissions, mm_page_attributes_t attributes);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : FUNCTION_NAME
 * Description   : DESCRIPTION OF FUNCTION_NAME AND ITS PURPOSE
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @PARAM1 - DESCRIPTION OF PARAM1
 *                 ...     - ...
 *                 @PARAM2 - DESCRIPTION OF PARAMn
 * Return        : DESCRIPTION OF OUTPUT
 * -----------------------------------------------------------------------------------------------------
 * Notes         : ADD YOUR NOTES HERE
 *******************************************************************************************************/

static inline status_t mm_remap_virtaddress_uncached (address_space_t* addrspace, const void* virtaddr, size_t size);
static inline status_t mm_remap_physaddress_uncached (address_space_t* addrspace, phys_addr_t physaddr, size_t size);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
mm_remap_virtual_address (address_space_t* addrspace, const void* virtaddr, const phys_addr_t physaddr, const size_t size,
								  const mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	debug_printf_function_trace("addrspace=%p,virtaddr=%p,physaddr=%pa,size=%lu,permissions=0x%lx,attributes=0x%lx",
		addrspace, virtaddr, physaddr, size, permissions, attributes);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	status_t status =  __sys_Status_ERROR_Feature_Not_Supported;

#ifdef __ARCH_HAS_REMAP_VIRTADDR_SUPPORT__
	status = __arch_mm_remap_virtual_address(addrspace, virtaddr, physaddr, size, permissions, attributes);
#endif /* __ARCH_HAS_REMAP_VIRTADDR_SUPPORT__ */

	debug_printf_trace("(virtaddr=%p,size=%zu) remapped into (physaddr=%pa,addrspace=%p,permissions=0x%lx,attributes=0x%lx)",
		virtaddr, size, physaddr, addrspace, permissions, attributes);

	return status;
}

static inline status_t
mm_remap_physical_address (address_space_t* addrspace, const phys_addr_t physaddr, const size_t size,
									const mm_page_permissions_t permissions, const mm_page_attributes_t attributes)
{
	debug_printf_function_trace("addrspace=%p,physaddr=%pa,size=%lu,permissions=0x%lx,attributes=0x%lx",
		addrspace, physaddr, size, permissions, attributes);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	status_t status =  __sys_Status_ERROR_Feature_Not_Supported;

#ifdef __ARCH_HAS_REMAP_PHYSADDR_SUPPORT__
	status = __arch_mm_remap_physical_address(addrspace, physaddr, size, permissions, attributes);
#endif /* __ARCH_HAS_REMAP_PHYSADDR_SUPPORT__ */

	debug_printf_trace("(virtaddr=%p,size=%zu) remapped into (physaddr=%pa,addrspace=%p,permissions=0x%lx,attributes=0x%lx)",
		virtaddr, size, physaddr, addrspace, permissions, attributes);

	return status;
}

static inline status_t
mm_remap_virtaddress_uncached (address_space_t* addrspace, const void* virtaddr, const size_t size)
{
	debug_printf_function_trace("addrspace=%p,virtaddr=%p,size=%lu", addrspace, virtaddr, size);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	status_t status =  __sys_Status_ERROR_Feature_Not_Supported;

#ifdef __ARCH_HAS_REMAP_VIRTADDR_SUPPORT__
	status = __arch_mm_remap_virtual_address(addrspace, virtaddr, physaddr, size, permissions, attributes);
#endif /* __ARCH_HAS_REMAP_VIRTADDR_SUPPORT__ */

	debug_printf_trace("(virtaddr=%p,size=%zu) remapped into uncached (physaddr=%pa,addrspace=%p)",
		virtaddr, size, physaddr, addrspace, permissions, attributes);

	return status;
}

static inline status_t
mm_remap_physaddress_uncached (address_space_t* addrspace, const phys_addr_t physaddr, const size_t size)
{
	debug_printf_function_trace("addrspace=%p,physaddr=%pa,size=%lu", addrspace, physaddr, size);

	function_precondition ( addrspace != NULL );
	function_precondition ( size > 0 );

	status_t status =  __sys_Status_ERROR_Feature_Not_Supported;

#ifdef __ARCH_HAS_REMAP_PHYSADDR_SUPPORT__
	status = __arch_mm_remap_physical_address(addrspace, physaddr, size, permissions, attributes);
#endif /* __ARCH_HAS_REMAP_PHYSADDR_SUPPORT__ */

	debug_printf_trace("(virtaddr=%p,size=%zu) remapped into uncached (physaddr=%pa,addrspace=%p)",
		virtaddr, size, physaddr, addrspace, permissions, attributes);

	return status;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MEMORY_MANAGEMENT_REMAPPING_H__ */
