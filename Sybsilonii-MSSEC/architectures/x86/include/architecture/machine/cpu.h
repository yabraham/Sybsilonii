
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpu.h                                                                           **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#ifndef __ASSEMBLY__
#	include <sysconfig.h>
#	include <types.h>
#	include <cache.h>
#	include <classes/cpu.h>
#	include <architecture/types.h>
#	include <architecture/vendors.h>
#	include <architecture/machine/processor.h>
#	include <architecture/machine/cpu/cpu_features.h>
#	include <architecture/machine/cpu/cpu_errata.h>
#	include <architecture/machine/cpu/cpu_information.h>
#	include <architecture/machine/execution_contexts.h>
#	include <architecture/multiprocessor/mps.h>
#	include <architecture/machine/timer.h>
#	include <architecture/kernel/stack.h>
#endif /* __ASSEMBLY__ */
#include <system/system_running_state.h>
#include <architecture/machine/msr.h>
#include <architecture/machine/cpuid.h>
#include <architecture/compiler/builtins/registers.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

typedef struct __arch_x86_ioapic __arch_x86_ioapic_t;
typedef struct __arch_x86_lapic __arch_x86_lapic_t;

typedef struct physical_memory_zone physical_memory_zone_t;
typedef struct __arch_x86_CPU_TSC_timer __arch_x86_CPU_TSC_timer_t;

typedef enum __arch_x86_CPU_type {
	__arch_x86_CPU_32bit 	= 1,
	__arch_x86_CPU_64bit,
	__arch_x86_CPU_Invalid,
} __arch_x86_CPU_type_t;

typedef enum __arch_x86_cpu_designation {
	__arch_x86_CPU_BSP	= 1,
	__arch_x86_CPU_AP,
} __arch_x86_cpu_designation_t;

typedef struct __x86_flags_register {
	const char mnemonic	[8];
	const char name		[26];
} __x86_flags_register_t;

extern const __x86_flags_register_t __x86_flags_description[];

/*
 * struct __arch_x86_cpu - The abstraction for a x86-specific CPU.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_cpu {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const cpu_t	__cacheline_aligned _baseclass_;		/* __arch_x86_cpu : cpu (__arch_x86_cpu is a cpu object) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned char	virtspace_addrwidth;	/* The width in bits of the virtual address space */
	unsigned char	physspace_addrwidth;	/* The width in bits of the physical address space */

	__arch_x86_cpu_designation_t	role;
	__arch_x86_cpu_information_t	information;

	__arch_x86_lapic_t	*	local_apic;

	__arch_x86_CPU_TSC_timer_t	*	tsc_timer;
	__arch_x86_timer_t			*	local_timer;

	struct {
		struct {
			void						*	virtual_address;
			phys_addr_t					physical_address;
		} pointer;
		size_t							size;
		physical_memory_zone_t	*	physmemzone;
	} stack;

	bool enabled;

	declare_static_x86cpu_features_mask	(features, __x86_cpu_NR_features);	/* The set of all CPU available features */
	declare_static_x86cpu_errata_mask	(errata, __x86_cpu_NR_errata);	/* The set of all known bugs that affect this CPU */

	__arch_x86_MPS_mpc_processor_entry_t	MPS_spec;	/* Intel MultiProcessor Specifications (iMPS1.1/4) */
//	__arch_x86_APIC_processor_entry_t		APIC_spec;

	/* In accordance with section 6.14.5 (Interrupt Stack Table) of the Intel 64 and IA-32 "System Programming Guide",
	 * the motivation for the IST mechanism is to provide a method for specific interrupts (such as NMI, double-fault,
	 * and machine-check) to always execute on a known good stack.
	 */
	struct {
		__arch_x86_exception_stack_t	*	general_exception_stack;		/* __arch_x86_IDT_IST_GENERAL */
		__arch_x86_exception_stack_t	*	MCE_exception_stack;				/* __arch_x86_IDT_IST_MCE */
		__arch_x86_exception_stack_t	*	NMI_exception_stack;				/* __arch_x86_IDT_IST_NMI */
		__arch_x86_exception_stack_t	*	doublefault_exception_stack;	/* __arch_x86_IDT_IST_DF */
		__arch_x86_exception_stack_t	*	debugger_exception_stack;		/* __arch_x86_IDT_IST_DB */
		__arch_x86_interrupt_stack_t	*	interrupt_stack;					/* __arch_x86_IDT_IST_INTERRUPT */
	} runtime_stacks;

	struct { /* Global Descriptors Table (GDT) */
		__arch_x86_gdt_descriptor_t			*	kernel_gdt_table;
		__arch_x86_gdt_descriptor_pointer_t	*	kernel_gdt_pointer;
		__arch_x86_idt_descriptor_t			(*	kernel_idt_table) [CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS];
		__arch_x86_idt_descriptor_pointer_t	*	kernel_idt_pointer;
	} system_descriptors;

	struct {	/* System memory segments */
		mm_memory_segment_t	*	kernel_idt_table_memseg;
	} memory_segments;

} __arch_x86_cpu_t;

_Static_assert ( array_capacity(*((__arch_x86_cpu_t*)0)->system_descriptors.kernel_idt_table) >= CONFIG_MACHINE_EXCEPTIONS_NR_VECTORS );

typedef __arch_x86_cpu_t arch_cpu_t;

__declare_static_percpu_type(__arch_x86_cpu_t*) __arch_x86_percpu_cpu_pointers_t;

#define __arch_x86_hal_to_cpu(_cpu)		(upcast(__arch_x86_cpu_t,__arch_x86_class_CPU,(_cpu)))
#define __arch_x86_object_is_cpu(_obj)	(dynamic_cast(__arch_x86_cpu_t,__arch_x86_class_CPU,(_obj)) != NULL)

typedef struct __arch_x86_oca_cpu_construction_arguments {
	__oca_cpu_construction_arguments_t	cca;
	__arch_x86_cpu_designation_t			cpu_role;
} __arch_x86_oca_cpu_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const __arch_x86_cpu_t *const __arch_x86_class_CPU;
#define __arch_class_CPU __arch_x86_class_CPU
/* ------------------------------------------------------------------------------------------------- */

static inline __arch_x86_cpu_t* __arch_x86_cpu_of (const void *cpu)
{
	return dynamic_cast(__arch_x86_cpu_t,__arch_x86_class_CPU,cpu);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************************************
 * Function Name : __arch_x86_cpu_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_cpu_t*
__arch_x86_cpu_allocate (const_string name, const memory_allocator_t* A,
								 unsigned long index, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_cpu_initialize
 * Description   : Initialize an x86 CPU @cpu named @name.
 *******************************************************************************************************/

static inline __arch_x86_cpu_t*
__arch_x86_cpu_initialize (__arch_x86_cpu_t* cpu, const char* name, const memory_allocator_t* A OPTIONAL, unsigned long index,
									void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_compare_cpus_by_family_model_id
 * Description   :
 **************************************************************************************************************/

extern int __arch_x86_compare_cpus_by_family_model_id (const void *const family_model_id1, const void *const family_model_id2);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_probe_cpu_capabilities
 * Description   : Detect the capapilities available on the given x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t __arch_x86_probe_cpu_capabilities (__arch_x86_cpu_t* x86cpu);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_update_microcode_firmware
 * Description   : Update the microcode firmware on the given x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t __arch_x86_update_microcode_firmware (__arch_x86_cpu_t* x86cpu);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_probe_and_parse_CPUID
 * Description   : Same as __arch_x86_probe_CPUID_information but encodes the information in the CPU object.
 ************************************************************************************************************/

static inline status_t __arch_x86_probe_and_parse_CPUID (__arch_x86_cpu_t* x86cpu);

/*******************************************************************************************************
 * Function Name : __arch_x86cpu_to_cpu
 * Description   : Upcast an x86 cpu object to the cpu_t superclass.
 *******************************************************************************************************/

static inline cpu_t* __arch_x86cpu_to_cpu (const __arch_x86_cpu_t* x86cpu);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_has_feature
 * Description   : Same as `__arch_x86_cpu_feature_is_available' but queries the CPU @x86cpu directly.
 ********************************************************************************************************/

static inline bool __arch_x86_cpu_has_feature (const __arch_x86_cpu_t* x86cpu, __x86_cpu_feature_t x86cpu_feature);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************************************
 * Function Name : __arch_x86_cpu_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_cpu_t*
__arch_x86_cpu_allocate (const_string name, const memory_allocator_t *const A,
								 const unsigned long index, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,index=%lu,parent=%p,cookie=%p", name, A, index, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_CPU, __arch_x86_class_CPU) );

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_cpu_construction_arguments_t x86cca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.cpu_index = index,
		},
		.cpu_role = __arch_x86_CPU_AP,
	};

	__arch_x86_cpu_t *const cpu = new (__arch_x86_class_CPU, A, &status, &x86cca);

	return likely ( cpu != NULL ) ? cpu : _MkError(status);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_cpu_initialize
 * Description   : Initialize an x86 CPU @cpu named @name.
 *******************************************************************************************************/

static inline __arch_x86_cpu_t*
__arch_x86_cpu_initialize (__arch_x86_cpu_t* cpu, const char* name, const memory_allocator_t* A, const unsigned long index,
									void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("cpu=%p,name=%p,A=%p,index=%lu,parent=%p,cookie=%p", cpu, name, A, index, parent, cookie);

	function_precondition ( cpu != NULL );
	function_precondition ( name != NULL );

	if ( A == NULL )
		A = __sys_kmem;

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_cpu_construction_arguments_t x86cca = {
		.cca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.cpu_index = index,
		},
		.cpu_role = __arch_x86_CPU_BSP,
	};

	cpu = init (cpu, __arch_x86_class_CPU, &status, &x86cca);

	return likely ( cpu != NULL ) ? cpu : _MkError(status);
}

/*******************************************************************************************************
 * Function Name : __arch_x86_cpu_delete
 * Description   : Remove a CPU object allocated with `__arch_x86_cpu_allocate' and release associated
 *                 resource back to the system.
 *******************************************************************************************************/

static inline void
__arch_x86_cpu_delete (__arch_x86_cpu_t *const cpu)
{
	delete(cpu);
}

static inline __arch_x86_cpu_designation_t
__arch_x86_cpu_role (const void *const cpu)
{
	return __arch_x86_cpu_of(cpu)->role;
}

static inline cpu_t*
__arch_x86cpu_to_cpu (const __arch_x86_cpu_t *const x86cpu)
{
	return upcast(cpu_t,__arch_x86_class_CPU,x86cpu);
}

static inline bool
__arch_x86_cpu_has_feature (const __arch_x86_cpu_t* x86cpu, __x86_cpu_feature_t x86cpu_feature)
{
	debug_printf_function_trace("x86cpu=%p,x86cpu_feature=%u", x86cpu, x86cpu_feature);
	function_precondition ( x86cpu != NULL );
	return __arch_x86_cpu_feature_is_available(&x86cpu->features, x86cpu_feature);
}

static inline status_t
__arch_x86_probe_and_parse_CPUID (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	status_t status = __arch_x86_probe_CPUID_information(&x86cpu->information.cpuid);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	__arch_x86_parse_CPUID_information(&x86cpu->information.cpuid, x86cpu);

	return SUCCESS;
}

#endif /* ! __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_H__ */
