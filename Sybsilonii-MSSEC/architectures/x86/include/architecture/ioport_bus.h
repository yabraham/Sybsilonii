
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ioport_bus.h                                                                    **
 **  Description: This is the implementation of the x86 I/O port bus class used to communicate    **
 **               with devices over the x86's I/O port bus space.                                 **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_IOPORT_BUS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_IOPORT_BUS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <cache.h>
#include <sysconfig.h>
#include <architecture/types.h>
#include <classes/address_domain.h>
#include <architecture/primitives/ioport.h>
#include <architecture/machine/timer.h>
#include <architecture/compiler/builtins/registers.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct __arch_x86_ioport_bus - The abstraction for a x86-specific CPU.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_ioport_bus {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const bus_t	_baseclass_;	/* __arch_x86_ioport_bus : bus (__arch_x86_ioport_bus is a bus) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_ioport_bus_t;

#define __arch_x86_hal_to_ioport_bus(_obj)		(upcast(__arch_x86_ioport_bus_t,__arch_x86_class_IOPort_Bus,(_obj)))
#define __arch_x86_object_is_ioport_bus(_obj)	(dynamic_cast(__arch_x86_ioport_bus_t,__arch_x86_class_IOPort_Bus,(_obj)) != NULL)

typedef struct __arch_x86_oca_ioport_bus_construction_arguments {
	__oca_bus_construction_arguments_t	bca;
} __arch_x86_oca_ioport_bus_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const __arch_x86_ioport_bus_t *const __arch_x86_class_IOPort_Bus;
/* ------------------------------------------------------------------------------------------------- */

#define __arch_x86_bus_address_to_ioport(_addr)	((__arch_x86_ioport_t) { .port = (_addr) })

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************************************
 * Function Name : __arch_x86_ioport_bus_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_ioport_bus_t*
__arch_x86_ioport_bus_allocate (const_string name, const memory_allocator_t* A, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_ioport_bus_initialize
 * Description   : Initialize an x86 CPU @ioport_bus named @name.
 *******************************************************************************************************/

static inline __arch_x86_ioport_bus_t*
__arch_x86_ioport_bus_initialize (__arch_x86_ioport_bus_t* ioport_bus, const char* name, const memory_allocator_t* A OPTIONAL,
											 void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************************************
 * Function Name : __arch_x86_ioport_bus_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_ioport_bus_t*
__arch_x86_ioport_bus_allocate (const_string name, const memory_allocator_t *const A, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,parent=%p,cookie=%p", name, A, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_CPU, __arch_x86_class_CPU) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_ioport_bus_construction_arguments_t x86iopbca = {
		.bca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	__arch_x86_ioport_bus_t *const ioport_bus = new (__arch_x86_class_IOPort_Bus, A, &status, &x86iopbca);

	return likely ( ioport_bus != NULL ) ? ioport_bus : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_ioport_bus_initialize
 * Description   : Initialize an x86 CPU @ioport_bus named @name.
 *******************************************************************************************************/

static inline __arch_x86_ioport_bus_t*
__arch_x86_ioport_bus_initialize (__arch_x86_ioport_bus_t* ioport_bus, const char* name, const memory_allocator_t* A,
											 void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("ioport_bus=%p,name=%p,A=%p,parent=%p,cookie=%p", ioport_bus, name, A, parent, cookie);

	function_precondition ( ioport_bus != NULL );
	function_precondition ( name != NULL );

	if ( A == NULL )
		A = __sys_kmem;

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_ioport_bus_construction_arguments_t x86iopbca = {
		.bca = {
			.dca = {
				.oca = {
					.name = name,
					.parent = parent,
					.cookie = cookie,
				},
			},
		},
	};

	ioport_bus = init (ioport_bus, __arch_x86_class_IOPort_Bus, &status, &x86iopbca);

	return likely ( ioport_bus != NULL ) ? ioport_bus : _MkError(status);
}

/*******************************************************************************************************
 * Function Name : __arch_x86_ioport_bus_delete
 * Description   : Remove a CPU object allocated with `__arch_x86_ioport_bus_allocate' and release associated
 *                 resource back to the system.
 *******************************************************************************************************/

static inline void
__arch_x86_ioport_bus_delete (__arch_x86_ioport_bus_t *const ioport_bus)
{
	delete(ioport_bus);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_IOPORT_BUS_H__ */

