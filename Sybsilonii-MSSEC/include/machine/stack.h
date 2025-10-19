
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    stack.h                                                                         **
 **  Description: Control structures and parameters for calling procedure stack.                  **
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

#if !defined ( __SYBSILONII_MACHINE_STACK_H__ )
#define __SYBSILONII_MACHINE_STACK_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __ASSEMBLY__
#	include <system/configuration.h>
#	include <architecture/check_arch.h>
#	include <memory-management/mm_physical_page_descriptor.h>
#	include <machine/stack.h>
#endif /* !__ASSEMBLY__ */

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __ASSEMBLY__

typedef struct machine_stack_descriptor {
	void					*	stack_pointer;
	phys_addr_t				stack_physical_address;
	size_t					stack_size;
	mm_physpageblk_t	*	stack_page_descriptor;
} machine_stack_descriptor_t;

#ifdef __ARCH_64BIT__
_Static_assert((sizeof(void*))								== 8,			"Expected the size of pointer to void (void*) to be of 8 bytes");
_Static_assert((sizeof(phys_addr_t))						== 8,			"Expected the size of physical address (phys_addr_t) to be of 8 bytes");
_Static_assert((sizeof(size_t))								== 8,			"Expected the size of size_t to be of 8 bytes");
//_Static_assert((sizeof(machine_stack_descriptor_t))	== 3 * 8,	"Expected the layout of machine_stack_descriptor_t to be a packed struct of 24 bytes");
#elif defined __ARCH_32BIT__
_Static_assert((sizeof(void*)) 								== 4,			"Expected the size of pointer to void (void*) to be of 8 bytes");
_Static_assert((sizeof(phys_addr_t))						== 4,			"Expected the size of physical address (phys_addr_t) to be of 8 bytes");
_Static_assert((sizeof(size_t))								== 4,			"Expected the size of size_t to be of 8 bytes");
//_Static_assert((sizeof(machine_stack_descriptor_t))	== 3 * 4,	"Expected the layout of machine_stack_descriptor_t to be a packed struct of 12 bytes");
#else /* !__ARCH_64BIT__ && !__ARCH_32BIT__ */
#	error Could not determine target architecture word length.
#endif /* __ARCH_64BIT__ */

#endif /* !__ASSEMBLY__ */

#define 	__MACHINE_STACK_DESC_OFFSET_stack_pointer						0
#ifdef __ARCH_64BIT__
#	define 	__MACHINE_STACK_DESC_OFFSET_stack_physical_address		8
#	define 	__MACHINE_STACK_DESC_OFFSET_stack_size						16
#	define 	__MACHINE_STACK_DESC_OFFSET_stack_page_descriptor		24
#elif defined __ARCH_32BIT__
#	define 	__MACHINE_STACK_DESC_OFFSET_stack_physical_address		4
#	define 	__MACHINE_STACK_DESC_OFFSET_stack_size						8
#	define 	__MACHINE_STACK_DESC_OFFSET_stack_page_descriptor		12
#else /* !__ARCH_64BIT__ && !__ARCH_32BIT__ */
#	error Could not determine target architecture word length.
#endif /* __ARCH_64_BIT__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MACHINE_STACK_H__ */
