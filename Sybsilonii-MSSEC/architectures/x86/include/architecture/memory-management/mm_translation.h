
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    architectures/x86/memory-management/mm_translation.h                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
 **  ___________________________________________________________________________________________  **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MM_TRANSLATION_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MM_TRANSLATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <architecture/memory-management/mm_address_mapping.h>
#include <architecture/memory-management/mm_page_table.h>
#include <architecture/memory-management/mm_page_flags.h>

/* ---------------------------------------------------------------------------------------------------- */

#ifdef __arch_virt_to_phys_addr
#	error The macro '__arch_virt_to_phys_addr' is already defined!
#endif
#ifdef __arch_phys_to_virt_addr
#	error The macro '__arch_phys_to_virt_addr' is already defined!
#endif

/* translation between directly-mapped virtual and physical kernel addresses */
#define __x86_mm_virt_to_phys_addr(virt_addr)	\
	((phys_addr_t)(CONFIG_KERNEL_START_PHYSADDR + ((virt_addr_t)(virt_addr) - CONFIG_KERNEL_START_ADDR)))

#define __x86_mm_phys_to_virt_addr(phys_addr)	\
	((void*)(CONFIG_KERNEL_START_ADDR + ((unsigned long)(phys_addr) - CONFIG_KERNEL_START_PHYSADDR)))

#define __arch_mm_virt_to_phys_addr __x86_mm_virt_to_phys_addr
#define __arch_mm_phys_to_virt_addr __x86_mm_phys_to_virt_addr

#define __arch_mm_virtual_to_physical_address	__arch_x86_mm_virtual_to_physical_address
#define __arch_mm_physical_to_virtual_address	__arch_x86_mm_physical_to_virtual_address

#if !defined __ASSEMBLY__

static inline unsigned long __arch_x86_page_permissions_attribs_to_x86_flags (mm_page_permissions_t permissions, mm_page_attributes_t attributes);
static inline void __arch_x86_flags_to_page_permissions_attributes (unsigned long long flags, mm_page_permissions_t* OUT out_permissions, mm_page_attributes_t* OUT out_attributes);

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : __arch_x86_perms_attribs_to_x86_flags
 * Description   : Convert the common architecture-independent page permissions and attributes to
 *                 the x86-specific flags to that are used to program the MMU as required.
 **************************************************************************************************/

static inline unsigned long
__arch_x86_page_permissions_attribs_to_x86_flags (mm_page_permissions_t permissions, mm_page_attributes_t attributes)
{
	debugv_printf_function_trace("permissions=0x%lx,attributes=0x%lx", permissions, attributes);

	unsigned long flags = 0;

	if ( __mm_page_has_permissions_mask(permissions, mm_page_access_Writable) )		flags |= PG_F_RW;
	else if ( __mm_page_has_permissions_mask(permissions, mm_page_access_Readable) )	flags |= PG_F_RO;
	if ( !(__mm_page_has_permissions_mask(permissions, mm_page_access_Executable)) )	flags |= PG_F_NX;

	if (	  __mm_page_has_permissions_mask(permissions, mm_page_access_Userland)
		  || __mm_page_has_permissions_mask(permissions, mm_page_access_Driver) )	flags |= PG_F_USR;

	if ( __mm_page_has_attributes_mask(attributes, mm_page_attribute_Uncached) )	flags |= PG_F_NC | PG_F_WT;
	if ( __mm_page_has_attributes_mask(attributes, mm_page_attribute_Global) )		flags |= PG_F_G;

	return flags;
}

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : __arch_x86_flags_to_page_permissions_attributes
 * Description   : Convert the x86-specific page entry flags into common architecture-independent
 *                 page permissions and attributes.
 *                 Basically, the opposite of `__arch_x86_page_permissions_attribs_to_x86_flags'.
 **************************************************************************************************/

static inline void
__arch_x86_flags_to_page_permissions_attributes (unsigned long long flags,
																 mm_page_permissions_t* OUT out_permissions, mm_page_attributes_t* OUT out_attributes)
{
	debugv_printf_function_trace("flags=0x%llx,out_permissions=%p,out_attributes=%p", flags, out_permissions, out_attributes);

	mm_page_permissions_t permissions = __mm_PAGE_PERMISSIONS_INIT;
	mm_page_attributes_t attributes = __mm_PAGE_ATTRIBUTES_INIT;

	*out_permissions = permissions;
	*out_attributes = attributes;

	if ( !(flags & PG_F_V) )
		return;

	/* Permissions */

	__mm_page_add_permissions_mask(permissions, mm_page_access_Readable);

	if ( flags & PG_F_RW )
		__mm_page_add_permissions_mask(permissions, mm_page_access_Writable);
	if ( !(flags & PG_F_NX) )
		__mm_page_add_permissions_mask(permissions, mm_page_access_Executable);
	if ( flags & PG_F_USR )
		__mm_page_add_permissions_mask(permissions, mm_page_access_Driver | mm_page_access_Userland);

	/* Attributes */

	if ( flags & PG_F_NC )
		__mm_page_add_attributes_mask(attributes, mm_page_attribute_Uncached);
	else {
/*		if ( flags & PG_F_WT )
			__mm_page_add_attributes_mask(attributes, mm_page_attribute_Cache_WriteThrough); */
		__mm_page_add_attributes_mask(attributes, mm_page_attribute_Cacheable);
	}

	if ( flags & PG_F_G )
		__mm_page_add_attributes_mask(attributes, mm_page_attribute_Global);

}

static inline phys_addr_t
__arch_x86_mm_virtual_to_physical_address (const virt_addr_t virt_addr, const address_space_t *const addr_space)
{
	debugv_printf_function_trace("virt_addr=%p,addr_space=%p", virt_addr, addr_space);

	phys_addr_t entry = 0ull;
	status_t status = __arch_x86_get_virtual_address_entry(addr_space, virt_addr, &entry);

	if ( status != SUCCESS )
		return (phys_addr_t) ~0ull;

	return PGE_ADDR(entry);
}

static inline virt_addr_t
__arch_x86_mm_physical_to_virtual_address (const phys_addr_t phys_addr, const address_space_t *const addr_space)
{
	debugv_printf_function_trace("phys_addr=%pa,addr_space=%p", phys_addr, addr_space);
	return (virt_addr_t) NULL;
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MM_TRANSLATION_H__ */
