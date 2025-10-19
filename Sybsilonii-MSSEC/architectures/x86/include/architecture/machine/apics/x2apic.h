
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    x2apic.h                                                                        **
 **  Description: Representation of x86-64 x2APIC chip.                                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The key enhancements provided by the x2APIC architecture over xAPIC are the following:       **
 **  • Support for two modes of operation to provide backward compatibility and extensibility for **
 **    future platform innovations:                                                               **
 **    — In xAPIC compatibility mode, APIC registers are accessed through memory mapped interface **
 **      to a 4KiB-Byte page, identical to the xAPIC architecture.                                **
 **    — In x2APIC mode, APIC registers are accessed through Model Specific Register (MSR) inter- **
 **      -faces. In this mode, the x2APIC architecture provides significantly increased processor **
 **      addressability and some enhancements on interrupt delivery.                              **
 ** • Increased range of processor addressability in x2APIC mode:                                 **
 **   — Physical xAPIC ID field increases from 8 bits to 32 bits, allowing for interrupt process- **
 **     -or addressability up to 4G-1 processors in physical destination mode.  A processor impl- **
 **     -ementation of x2APIC architecture can support fewer than 32-bits in a software transpar- **
 **     -ent fashion.                                                                             **
 **   — Logical xAPIC ID field increases from 8 bits to 32 bits. The 32-bit logical x2APIC ID is  **
 **     partitioned into two sub-fields: a 16-bit cluster ID and a 16-bit logical ID within the   **
 **     cluster. Consequently, ((2^20) -16) processors can be addressed in logical destination    **
 **     mode. Processor implementations can support fewer than 16 bits in the cluster ID sub-fie- **
 **     -ld and logical ID sub-field in a software agnostic fashion.                              **
 ** • More efficient MSR interface to access APIC registers. — To enhance inter-processor and se- **
 **   -lf directed interrupt delivery as well as the ability to virtualize the local x2APIC, the  **
 **   APIC register set can be accessed only through MSR based interfaces in the x2APIC mode. The **
 **   Memory Mapped IO (MMIO) interface used by xAPIC is not supported in the x2APIC mode.        **
 ** • The semantics for accessing APIC registers have been revised to simplify the programming of **
 **   frequently-used APIC registers by system software. Specifically the software semantics for  **
 **   using the Interrupt Command Register (ICR) and End Of Interrupt (EOI) registers have been   **
 **   modified to allow for more efficient delivery and dispatching of interrupts.                **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_X2APIC_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_X2APIC_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#if !defined __ASSEMBLY__
#	include <types.h>
#	include <architecture/machine/apic.h>
#	include <architecture/machine/apics/apic_mask.h>
#	include <architecture/machine/msr.h>
#	include <memory-management/address_spaces/device_address_space.h>
#endif /* !__ASSEMBLY__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define __arch_x86_x2APIC_REG_ID					0x020		/* Local APIC ID Register (R/W) */
#define __arch_x86_x2APIC_REG_VERSION			0x030		/* Local APIC Version Register (RO) */
#define __arch_x86_x2APIC_REG_TPR				0x080		/* Task Priority Register (TPR) (R/W) */
#define __arch_x86_x2APIC_REG_APR				0x090		/* Arbitration Priority Register (APR) (RO) */
#define __arch_x86_x2APIC_REG_PPR				0x0a0		/* Processor Priority Register (PPR) (RO) */
#define __arch_x86_x2APIC_REG_EOI				0x0b0		/* EOI Register (WO) */
#define __arch_x86_x2APIC_REG_RRD				0x0c0		/* Remote Read Register (RRD) (RO) */
#define __arch_x86_x2APIC_REG_LDR				0x0d0		/* Logical Destination Register (RW) */
#define __arch_x86_x2APIC_REG_SIVR				0x0f0		/* Spurious Interrupt Vector Register (RW) */
#define __arch_x86_x2APIC_REG_ISR0				0x100		/* In-Service Register (ISR); bits 31:0 (RO) */
#define __arch_x86_x2APIC_REG_ISR1				0x110		/* In-Service Register (ISR); bits 63:32 (RO) */
#define __arch_x86_x2APIC_REG_ISR2				0x120		/* In-Service Register (ISR); bits 95:64 (RO) */
#define __arch_x86_x2APIC_REG_ISR3				0x130		/* In-Service Register (ISR); bits 127:96 (RO) */
#define __arch_x86_x2APIC_REG_ISR4				0x140		/* In-Service Register (ISR); bits 159:128 (RO) */
#define __arch_x86_x2APIC_REG_ISR5				0x150		/* In-Service Register (ISR); bits 191:160 (RO) */
#define __arch_x86_x2APIC_REG_ISR6				0x160		/* In-Service Register (ISR); bits 223:192 (RO) */
#define __arch_x86_x2APIC_REG_ISR7				0x170		/* In-Service Register (ISR); bits 255:224 (RO) */
#define __arch_x86_x2APIC_REG_TMR0				0x180		/* Trigger Mode Register (TMR); bits 31:0 (RO) */
#define __arch_x86_x2APIC_REG_TMR1				0x190		/* Trigger Mode Register (TMR); bits 63:32 (RO) */
#define __arch_x86_x2APIC_REG_TMR2				0x1a0		/* Trigger Mode Register (TMR); bits 95:64 (RO) */
#define __arch_x86_x2APIC_REG_TMR3				0x1b0		/* Trigger Mode Register (TMR); bits 127:96 (RO) */
#define __arch_x86_x2APIC_REG_TMR4				0x1c0		/* Trigger Mode Register (TMR); bits 159:128 (RO) */
#define __arch_x86_x2APIC_REG_TMR5				0x1d0		/* Trigger Mode Register (TMR); bits 191:160 (RO) */
#define __arch_x86_x2APIC_REG_TMR6				0x1e0		/* Trigger Mode Register (TMR); bits 223:192 (RO) */
#define __arch_x86_x2APIC_REG_TMR7				0x1f0		/* Trigger Mode Register (TMR); bits 255:224 (RO) */
#define __arch_x86_x2APIC_REG_IRR0				0x200		/* Interrupt Request Register (IRR); bits 31:0 (RO) */
#define __arch_x86_x2APIC_REG_IRR1				0x210		/* Interrupt Request Register (IRR); bits 63:32 (RO) */
#define __arch_x86_x2APIC_REG_IRR2				0x220		/* Interrupt Request Register (IRR); bits 95:64 (RO) */
#define __arch_x86_x2APIC_REG_IRR3				0x230		/* Interrupt Request Register (IRR); bits 127:96 (RO) */
#define __arch_x86_x2APIC_REG_IRR4				0x240		/* Interrupt Request Register (IRR); bits 159:128 (RO) */
#define __arch_x86_x2APIC_REG_IRR5				0x250		/* Interrupt Request Register (IRR); bits 191:160 (RO) */
#define __arch_x86_x2APIC_REG_IRR6				0x260		/* Interrupt Request Register (IRR); bits 223:192 (RO) */
#define __arch_x86_x2APIC_REG_IRR7				0x270		/* Interrupt Request Register (IRR); bits 255:224 (RO) */
#define __arch_x86_x2APIC_REG_ESR				0x280		/* Error Status Register (RO) */
#define __arch_x86_x2APIC_REG_LVT_CMCI			0x2f0		/* LVT CMCI Register (RW) */
#define __arch_x86_x2APIC_REG_ICRL				0x300		/* Interrupt Command Register (ICR); bits 0-31 (RW) */
#define __arch_x86_x2APIC_REG_ICRH				0x310		/* Interrupt Command Register (ICR); bits 32-63 (RW) */
#define __arch_x86_x2APIC_REG_LVT_TIMER		0x320		/* LVT Timer Register (RW) */
#define __arch_x86_x2APIC_REG_LVT_THERMS		0x330		/* LVT Thermal Sensor Register (RW) */
#define __arch_x86_x2APIC_REG_LVT_PMC			0x340		/* LVT Performance Monitoring Counters Register (RW) */
#define __arch_x86_x2APIC_REG_LVT_LINT0		0x350		/* LVT LINT0 Register (RW) */
#define __arch_x86_x2APIC_REG_LVT_LINT1		0x360		/* LVT LINT1 Register (RW) */
#define __arch_x86_x2APIC_REG_LVT_ERROR		0x370		/* LVT Error Register (RW) */
#define __arch_x86_x2APIC_REG_INITIAL_COUNT	0x380		/* Initial Count Register (for Timer) (RW) */
#define __arch_x86_x2APIC_REG_CURRENT_COUNT	0x390		/* Current Count Register (for Timer) (RO) */
#define __arch_x86_x2APIC_REG_DIVCFG			0x3e0		/* Divide Configuration Register (for Timer) (RW) */

#ifdef __x86_64__
#	define __arch_x86_x2APIC_INTEGRATED(ver)	1
#else
#	define __arch_x86_x2APIC_INTEGRATED(ver)	((ver) & 0xF0U)
#endif /* __x86_64__ */
#define __arch_x86_x2APIC_ICR_DEST(reg)		((reg) << 24)
#define __arch_x86_x2APIC_ICR_GET_DEST(reg)	(((reg) >> 24) & 0xFF)

#define __arch_x86_x2APIC_ID_MASK			(0xF << 24)
#define __arch_x86_x2APIC_PHYSICAL_ID(id)	(((id) & __arch_x86_x2APIC_ID_MASK) >> 24)
#define __arch_x86_x2APIC_LOGICAL_ID(id)	(((id) >> 24) & 0xFF)
#define __arch_x86_x2APIC_VERSION_MASK		(0xFF00FF)
#define __arch_x86_x2APIC_VERSION(id)		((id) & 0xFF)

#define __arch_x86_x2APIC_SPURIOUS_VECTOR(vec)	((vec) & 0xFF)
#define __arch_x86_x2APIC_ENABLED					(1U << 8)
#define __arch_x86_x2APIC_FOCUS_DISABLED			(1U << 9)
#define __arch_x86_x2APIC_EOI_SUPRESS_BROADCAST	(1U << 12)

#define __arch_x86_x2APIC_LVT_VECTOR(vec)					((vec) & 0xFF)
#define __arch_x86_x2APIC_LVT_TIMER_MODE(mode)			(((mode) & 0x3) << 17)
#define 	__arch_x86_x2APIC_TIMER_MODE_ONESHOT			0
#define 	__arch_x86_x2APIC_TIMER_MODE_PERIODIC			(0x1)
#define 	__arch_x86_x2APIC_TIMER_MODE_DEADLINE			(0x2)
#define __arch_x86_x2APIC_LVT_DELIVERY_STATUS_PENDING	(1U << 12)
#define __arch_x86_x2APIC_LVT_MASK							(1U << 16)

#define __arch_x86_x2APIC_ESR_MASK	0xff

#ifndef __ASSEMBLY__

/*
 * struct __arch_x86_x2apic - The abstraction for a x86-64 x2APIC interrupt controller.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_x2apic {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __arch_x86_apic_t _baseclass_;	/* __arch_x86_x2apic : __arch_x86_apic (__arch_x86_x2apic is a __arch_x86_apic) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	unsigned int	apic_Version;
	unsigned int	apic_ID;

	__arch_x86_cpu_t	*	cpu;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_x2apic_t;

#define __arch_x86_hal_to_x2apic(_obj)		(upcast(__arch_x86_x2apic_t,__arch_x86_class_x2APIC,(_obj)))
#define __arch_x86_object_is_x2apic(_obj)	(dynamic_cast(__arch_x86_x2apic_t,__arch_x86_class_x2APIC,(_obj)) != NULL)

typedef struct __arch_x86_oca_x2apic_construction_arguments {
	__arch_x86_oca_apic_construction_arguments_t	x86aca;
	unsigned int											x2apic_irq_base;
} __arch_x86_oca_x2apic_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __arch_x86_class_x2APIC;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_x2apic_command {

	__x86_x2apic_Command_RESET					= (0x5U << 8),		/* INIT IPI */
	__x86_x2apic_Command_INIT					= (0x5U << 8),		/* RESET IPI */
	__x86_x2apic_Command_STARTUP				= (0x6U << 8),		/* STARTUP IPI */
	__x86_x2apic_Command_SMI					= (0x2U << 8),
	__x86_x2apic_Command_NMI					= (0x4U << 8),
	__x86_x2apic_Command_Delivery_Status	= (1U << 12),		/* Delivery Status */
	__x86_x2apic_Command_Assert_INT			= (1U << 14),		/* Assert interrupt */
	__x86_x2apic_Command_Deassert_INT		= 0x00000,			/* De-Assert interrupt */
	__x86_x2apic_Command_Level_Sensitive	= (1U << 15),		/* Level triggered */
	__x86_x2apic_Command_Edge_Triggered		= 0x00000,			/* Edge triggered */
	__x86_x2apic_Command_Self					= (0x1U << 18),	/* Send to to self */
	__x86_x2apic_Command_Broadcast_All		= (0x2 << 18),		/* Broadcast: Send to all APICs, including self */
	__x86_x2apic_Command_Broadcast			= (0x3 << 18),		/* Broadcast: Send to all APICs, excluding self */
	__x86_x2apic_Command_State_Pending		= (1U << 12),		/* Send is pending */
	__x86_x2apic_Command_State_Idle			= 0x00000,			/* Idle */
	__x86_x2apic_Command_Physical				= 0x00000,			/* Physical destination */
	__x86_x2apic_Command_Logical				= (1U << 11),		/* Logical destination */
	__x86_x2apic_Command_Fixed					= 0x00000,

} __arch_x86_x2apic_command_t;

/* __________________________________________________________________________
 * The layout of the local x2APIC register.
 */

typedef union { /* APIC ID Register - 0x20 */
	struct {
		uint32_t  __reserved0		: 24;
		uint32_t physical_apic_id	: 4;
		uint32_t __reserved1			: 4;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_id_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_id_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_id_reg_t, sizeof(uint32_t));

typedef union { /* APIC Version Register - 0x30 */
	struct {
		uint32_t	version		: 8;
		uint32_t	__reserved0	: 8;
		uint32_t	max_lvt		: 8;
		uint32_t	__reserved1	: 8;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_version_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_version_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_version_reg_t, sizeof(uint32_t));

typedef union { /* Task Priority Register - 0x80 */
	struct {
		uint32_t	priority		: 8;
		uint32_t	__reserved0	: 24;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_TPR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_TPR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_TPR_reg_t, sizeof(uint32_t));

typedef union { /* Arbitration Priority Register */
	struct {
		uint32_t	priority		: 8;
		uint32_t	__reserved0	: 24;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_APR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_APR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_APR_reg_t, sizeof(uint32_t));

typedef union { /* Processor Priority Register */
	struct {
		uint32_t	priority		: 8;
		uint32_t	__reserved0	: 24;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_PPR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_PPR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_PPR_reg_t, sizeof(uint32_t));

typedef union { /* End Of Interrupt Register - 0xB0 */
	uint32_t	eoi;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_EOI_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_EOI_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_EOI_reg_t, sizeof(uint32_t));

typedef union { /* Logical Destination Register - 0xD0 */
	struct {
		uint32_t	__reserved0				: 24;
		uint32_t	logical_destination	: 8;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LDR_reg_t;

_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LDR_reg_t, sizeof(uint32_t));

typedef union { /* Spurious Interrupt Vector Register - 0xF0 */
	struct {
		uint32_t	spurious_vector	: 8;
		uint32_t	apic_enabled		: 1;
		uint32_t	focus_cpu			: 1;
		uint32_t	__reserved0			: 22;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_SIVR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_SIVR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_SIVR_reg_t, sizeof(uint32_t));

typedef union { /* In Service Register - 0x100 */
	uint32_t	bitmap;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_ISR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_ISR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_ISR_reg_t, sizeof(uint32_t));

typedef union { /* Trigger Mode Register - 0x180 */
	uint32_t	bitmap;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_TMR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_TMR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_TMR_reg_t, sizeof(uint32_t));

typedef union { /* Interrupt Request Register - 0x200 */
	uint32_t	bitmap;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_IRR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_IRR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_IRR_reg_t, sizeof(uint32_t));

typedef union { /* Error Status Register - 0x280 */
	struct {
		uint32_t	send_cs_error					: 1;
		uint32_t	receive_cs_error				: 1;
		uint32_t	send_accept_error				: 1;
		uint32_t	receive_accept_error			: 1;
		uint32_t	__reserved0						: 1;
		uint32_t	send_illegal_vector			: 1;
		uint32_t	receive_illegal_vector		: 1;
		uint32_t	illegal_register_address	: 1;
		uint32_t	__reserved1						: 24;
	} bits;
	uint32_t	errors;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_ESR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_ESR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_ESR_reg_t, sizeof(uint32_t));

typedef union { /* Interrupt Command Register 1 - 0x300-0x310 */
	struct {
		uint32_t		vector					: 8;
		uint32_t		delivery_mode			: 3;
		uint32_t		destination_mode		: 1;
		uint32_t		delivery_status		: 1;
		uint32_t		__reserved0				: 1;
		uint32_t		level						: 1;
		uint32_t		trigger					: 1;
		uint32_t		__reserved1				: 2;
		uint32_t		shorthand				: 2;
		uint32_t		__reserved2				: 12;
		uint32_t 	__reserved3				: 24;
		union {
			uint8_t	physical_destination	: 8;
			uint8_t	logical_destination	: 8;
		};
	};
	struct {
		uint32_t		low;
		uint32_t 	high;
	};
	uint64_t			reg_value;
} __arch_x86_x2apic_APIC_ICR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_ICR_reg_t, low, 0);
_Static_assert_struct_layout(__arch_x86_x2apic_APIC_ICR_reg_t, reg_value, 0);
_Static_assert_struct_layout(__arch_x86_x2apic_APIC_ICR_reg_t, high, sizeof(uint32_t));
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_ICR_reg_t, 2 * sizeof(uint32_t));

typedef union { /* LVT - Timer - 0x320 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	__reserved0			: 4;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved1			: 3;
		uint32_t	mask					: 1;
		uint32_t	timer_mode			: 1;
		uint32_t	__reserved2			: 14;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LVT_Timer_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_LVT_Timer_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LVT_Timer_reg_t, sizeof(uint32_t));

typedef union { /* LVT - Thermal Sensor - 0x330 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved1			: 3;
		uint32_t	mask					: 1;
		uint32_t	__reserved2			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LVT_Thermal_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_LVT_Thermal_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LVT_Thermal_reg_t, sizeof(uint32_t));

typedef union { /* LVT - Performance Counter - 0x340 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved1			: 3;
		uint32_t	mask					: 1;
		uint32_t	__reserved2			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LVT_PMC_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_LVT_PMC_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LVT_PMC_reg_t, sizeof(uint32_t));

typedef union { /* LVT - LINT0 - 0x350 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	polarity				: 1;
		uint32_t	remote_irr			: 1;
		uint32_t	trigger				: 1;
		uint32_t	mask					: 1;
		uint32_t	__reserved1			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LVT_LINT0_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_LVT_LINT0_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LVT_LINT0_reg_t, sizeof(uint32_t));

typedef union { /* LVT - LINT1 - 0x360 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	delivery_mode		: 3;
		uint32_t	__reserved0			: 1;
		uint32_t	delivery_status	: 1;
		uint32_t	polarity				: 1;
		uint32_t	remote_irr			: 1;
		uint32_t	trigger				: 1;
		uint32_t	mask					: 1;
		uint32_t	__reserved1			: 15;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LVT_LINT1_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_LVT_LINT1_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LVT_LINT1_reg_t, sizeof(uint32_t));

typedef union { /* LVT - Error - 0x370 */
	struct {
		uint32_t	vector				: 8;
		uint32_t	__reserved_1		: 4;
		uint32_t	delivery_status	: 1;
		uint32_t	__reserved_2		: 3;
		uint32_t	mask					: 1;
		uint32_t	__reserved_3		: 15;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_LVT_Error_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_LVT_Error_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_LVT_Error_reg_t, sizeof(uint32_t));

typedef union { /* Timer Initial Count Register - 0x380 */
	uint32_t	initial_count;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_Timer_ICR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_Timer_ICR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_Timer_ICR_reg_t, sizeof(uint32_t));

typedef union { /* Timer Current Count Register - 0x390 */
	uint32_t	current_count;
	uint32_t	reg_value;
} __arch_x86_x2apic_APIC_Timer_CCR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_Timer_CCR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_Timer_CCR_reg_t, sizeof(uint32_t));

typedef union { /* Timer Divide Configuration Register - 0x3E0 */
	struct {
		uint32_t	divisor		:  4;
		uint32_t	__reserved0	: 28;
	};
	uint32_t		reg_value;
} __arch_x86_x2apic_APIC_Timer_DCR_reg_t;

_Static_assert_struct_layout(__arch_x86_x2apic_APIC_Timer_DCR_reg_t, reg_value, 0);
_Static_assert_struct_sizeof(__arch_x86_x2apic_APIC_Timer_DCR_reg_t, sizeof(uint32_t));

/* Divide Configuration Register (DCR) - see __arch_x86_x2apic_init_DCR() below */
typedef enum __arch_x86_x2apic_dcr {
	__x86_x2apic_DCR_divide_by_1		= 0xB,
	__x86_x2apic_DCR_divide_by_2		= 0,
	__x86_x2apic_DCR_divide_by_4		= 0x1,
	__x86_x2apic_DCR_divide_by_8		= 0x2,
	__x86_x2apic_DCR_divide_by_16		= 0x3,
	__x86_x2apic_DCR_divide_by_32		= 0x8,
	__x86_x2apic_DCR_divide_by_64		= 0x9,
	__x86_x2apic_DCR_divide_by_128	= 0xA,
} __arch_x86_x2apic_dcr_t;

typedef enum __x86_x2apic_status_code {
	__x86_Status_X_x2apic_INIT_Assert_Failed			= 1,
	__x86_Status_X_x2apic_INIT_Deassert_Failed,
	__x86_Status_X_x2apic_STARTUP_Assert_Failed,
	__x86_Status_X_x2apic_STARTUP_Deassert_Failed,
	__x86_Status_X_x2apic_IPI_Assert_Failed,
	__x86_Status_X_x2apic_IPI_Deassert_Failed,
	__x86_Status_X_x2apic_ICR_Timeout,
} __x86_x2apic_status_code_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new Local APIC object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new Local APIC object.
 * Return        : The newly created Local APIC object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_x2apic_t*
__arch_x86_x2apic_allocate (const char* name, const memory_allocator_t* A, bool start, void* parent OPTIONAL, void* cookie OPTIONAL);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_initialize
 * Description   : Initialize a local x2APIC @x2apic named @name.
 *******************************************************************************************************/

static inline __arch_x86_x2apic_t*
__arch_x86_x2apic_initialize (__arch_x86_x2apic_t* x2apic, const char* name, const memory_allocator_t* A OPTIONAL,
										bool start, void* parent OPTIONAL, void* cookie OPTIONAL);

/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Delete a Local_APIC object and release associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x2apic - The Local_APIC object to delete.
 *******************************************************************************************************/

static inline void __arch_x86_x2apic_delete (__arch_x86_x2apic_t *const x2apic);

/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_enable
 * -----------------------------------------------------------------------------------------------------
 * Description   : Enable a Local_APIC device and resume reception of IRQs from that APIC.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x2apic - The Local_APIC object to enable.
 *******************************************************************************************************/

static inline void __arch_x86_x2apic_enable (__arch_x86_x2apic_t *const x2apic);

/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_disable
 * -----------------------------------------------------------------------------------------------------
 * Description   : Stop a Local_APIC device and suspended reception of IRQs from that APIC.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x2apic - The Local_APIC object to stop.
 *******************************************************************************************************/

static inline void __arch_x86_x2apic_disable (__arch_x86_x2apic_t *const x2apic);

/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_to_apic
 * Description   : Upcast a Local_APIC object to a superclass APIC.
 *******************************************************************************************************/

static inline __arch_x86_apic_t* __arch_x86_x2apic_to_apic (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_read
 * Description   : Read from a specific register @x2apic_reg of te local x2APIC register address space.
 ********************************************************************************************************/

static inline uint32_t __arch_x86_x2apic_read (const __arch_x86_x2apic_t* x2apici, unsigned int x2apic_reg);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_write
 * Description   : Write to a specific register @x2apic_reg of the local x2APIC register address space.
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_write (const __arch_x86_x2apic_t* x2apic, unsigned int x2apic_reg, uint32_t value);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_EOI
 * Description   : Acknowledge an interrupt request to the local x2APIC @x2apic.
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_EOI (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_get_id
 * Description   : Return the APIC ID associated with a Local APIC object @x2apic.
 ********************************************************************************************************/

static inline unsigned int __arch_x86_x2apic_get_id (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_set_id
 * Description   : Set the APIC ID associated with a Local APIC object @x2apic to @id.
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_set_id (__arch_x86_x2apic_t* x2apic, unsigned int id);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_LDR / __arch_x86_x2apic_read_LDR
 * Description    : Initialize / read a local x2APIC's Logical Destination ID Register (LDR).
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_LDR (const __arch_x86_x2apic_t* x2apic, uint32_t ldr);
static inline __arch_x86_x2apic_APIC_LDR_reg_t __arch_x86_x2apic_read_LDR (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_DCR / __arch_x86_x2apic_read_DCR
 * Description    : Initialize / read a local x2APIC's Divide Configuration Register (DCR).
 ********************************************************************************************************/

enum { __x86_Status_X_x2apic_Invalid_DCR_value, };
static inline status_t __arch_x86_x2apic_init_DCR (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_dcr_t dcr);
static inline __arch_x86_x2apic_dcr_t __arch_x86_x2apic_read_DCR (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_x2apic_init_SIVR / __arch_x86_x2apic_read_SIVR / __arch_x86_x2apic_write_SIVR
 * Description    : Initialize / read / write a local x2APIC's Spurious Interrupt Vector Register (SIVR)
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_SIVR (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_SIVR_reg_t sivr);
static inline __arch_x86_x2apic_APIC_SIVR_reg_t __arch_x86_x2apic_read_SIVR (const __arch_x86_x2apic_t* x2apic);
static inline void __arch_x86_x2apic_write_SIVR (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_SIVR_reg_t sivr);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_x2apic_read_ISR
 * Description    : Read a specific local x2APIC's In-Service Register (ISR)
 ********************************************************************************************************/

static inline __arch_x86_x2apic_APIC_ISR_reg_t __arch_x86_x2apic_read_ISR (const __arch_x86_x2apic_t* x2apic, unsigned int index);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_x2apic_read_TMR
 * Description    : Read a specific local x2APIC's Trigger Mode Register (TMR)
 ********************************************************************************************************/

static inline __arch_x86_x2apic_APIC_TMR_reg_t __arch_x86_x2apic_read_TMR (const __arch_x86_x2apic_t* x2apic, unsigned int index);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_x2apic_read_IRR
 * Description    : Read a specific local x2APIC's Interrupt Request Register (IRR)
 ********************************************************************************************************/

static inline __arch_x86_x2apic_APIC_IRR_reg_t __arch_x86_x2apic_read_IRR (const __arch_x86_x2apic_t* x2apic, unsigned int index);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name: __arch_x86_x2apic_read_ESR
 * Description    : Read a specific local x2APIC's Error Status Register (ESR)
 ********************************************************************************************************/

static inline __arch_x86_x2apic_APIC_ESR_reg_t __arch_x86_x2apic_read_ESR (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_init_task_priority / __arch_x86_x2apic_read_task_priority
 * Description   : Initialize / read a local x2APIC's Task-Priority Register (TPR).
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_task_priority (const __arch_x86_x2apic_t* x2apic, unsigned char _class, unsigned char _subclass);
static inline __arch_x86_x2apic_APIC_TPR_reg_t __arch_x86_x2apic_read_task_priority (const __arch_x86_x2apic_t *const x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_processor_priority / __arch_x86_x2apic_read_processor_priority
 * Description   : Initialize / read a local x2APIC's Processor Priority Register (PPR)
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_processor_priority (const __arch_x86_x2apic_t* x2apic, unsigned char _class, unsigned char _subclass);
static inline __arch_x86_x2apic_APIC_PPR_reg_t __arch_x86_x2apic_read_processor_priority (const __arch_x86_x2apic_t* x2apic);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_arbitration_priority / __arch_x86_x2apic_read_arbitration_priority
 * Description   : Initialize / read a local x2APIC's Arbitration Priority Register (APR)
 ***********************************************************************************************************/

static inline void __arch_x86_x2apic_init_arbitration_priority (const __arch_x86_x2apic_t* x2apic, unsigned char _class, unsigned char _subclass);
static inline __arch_x86_x2apic_APIC_APR_reg_t __arch_x86_x2apic_read_arbitration_priority (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_lvt_timer / __arch_x86_x2apic_read_lvt_timer
 * Description   : Initialize a local x2APIC's Local Vector Table (LVT) timer
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_lvt_timer (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_LVT_Timer_reg_t timer);
static inline __arch_x86_x2apic_APIC_LVT_Timer_reg_t __arch_x86_x2apic_read_lvt_timer (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_lvt_lint0 / __arch_x86_x2apic_read_lvt_lint0
 * Description   : Initialize a local x2APIC's Local Vector Table (LVT) Local Interrupt 0 (LINT0)
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_lvt_lint0 (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_LVT_LINT0_reg_t lint0);
static inline __arch_x86_x2apic_APIC_LVT_LINT0_reg_t __arch_x86_x2apic_read_lvt_lint0 (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function names : __arch_x86_x2apic_init_lvt_lint1 / __arch_x86_x2apic_read_lvt_lint1
 * Description   : Initialize a local x2APIC's Local Vector Table (LVT) Local Interrupt 1 (LINT1)
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_lvt_lint1 (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_LVT_LINT1_reg_t lint1);
static inline __arch_x86_x2apic_APIC_LVT_LINT1_reg_t __arch_x86_x2apic_read_lvt_lint1 (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_init_pmc / __arch_x86_x2apic_read_PMC
 * Description   : Initialize / read a local x2APIC's LVT Performance Monitoring Counters (PMC)
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_LVT_PMC (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_LVT_PMC_reg_t pmc);
static inline __arch_x86_x2apic_APIC_LVT_PMC_reg_t __arch_x86_x2apic_read_LVT_PMC (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_init_lvt_thermal_sensor / __arch_x86_x2apic_read_lvt_thermal_sensor
 * Description   : Initialize / read a local x2APIC's LVT Thermal Sensor register
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_lvt_thermal_sensor (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_LVT_Thermal_reg_t tm);
static inline __arch_x86_x2apic_APIC_LVT_Thermal_reg_t __arch_x86_x2apic_read_lvt_thermal_sensor (const __arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_init_lvt_error / __arch_x86_x2apic_read_lvt_error
 * Description   : Initialize / read a local x2APIC's LVT Error register
 ********************************************************************************************************/

static inline void __arch_x86_x2apic_init_lvt_error (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_LVT_Error_reg_t error);
static inline __arch_x86_x2apic_APIC_LVT_Error_reg_t __arch_x86_x2apic_read_lvt_error (const __arch_x86_x2apic_t* x2apic);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_x2apic_init_timer_inital_counter / __arch_x86_x2apic_timer_read_initial_counter
 * Description   : Initialize / read a local x2APIC's LVT Timer Initial Counter register (ICR)
 ***********************************************************************************************************/

static inline void __arch_x86_x2apic_init_timer_inital_counter (const __arch_x86_x2apic_t* x2apic, uint32_t value);
static inline __arch_x86_x2apic_APIC_Timer_ICR_reg_t __arch_x86_x2apic_timer_read_initial_counter (const __arch_x86_x2apic_t* x2apic);

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function name : __arch_x86_x2apic_timer_read_current_counter
 * Description   : Read a local x2APIC's LVT Timer Current Counter register (CCR)
 ************************************************************************************************************/

static inline __arch_x86_x2apic_APIC_Timer_CCR_reg_t __arch_x86_x2apic_timer_read_current_counter (const __arch_x86_x2apic_t* x2apic);
static inline uint32_t __arch_x86_x2apic_timer_current_counter (const __arch_x86_x2apic_t *const x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_start
 * Description   : Start the given local x2APIC @x2apic after it was properly initialized.
 ********************************************************************************************************/

enum { __x86_Status_X_x2apic_APIC_disabled, };
extern status_t __arch_x86_x2apic_start (__arch_x86_x2apic_t* x2apic);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_Send_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to a neighbor processor.
 ********************************************************************************************************/

extern status_t __arch_x86_x2apic_send_ipi (const __arch_x86_x2apic_t* x2apic, const __arch_x86_x2apic_t* target, unsigned int vector, unsigned int mode);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_broadcast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to -all- neighbor x2APICs (processors.)
 ********************************************************************************************************/

extern status_t __arch_x86_x2apic_broadcast_ipi (const __arch_x86_x2apic_t* x2apic, unsigned int vector, unsigned int mode, bool include_self);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_ipi_multicast
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to a group @mask of neighbor x2APICs.
 ********************************************************************************************************/

extern status_t __arch_x86_x2apic_multicast_ipi (const __arch_x86_x2apic_t* x2apic, const __x86_apic_mask_t* mask, unsigned int vector, unsigned int mode);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_ipi_INIT / STARTUP
 * Description   : Trigger an INIT / STARTUP IPI to a specific Local APIC (processor) @target.
 ********************************************************************************************************/

extern status_t __arch_x86_x2apic_send_ipi_INIT (const __arch_x86_x2apic_t* x2apic, const __arch_x86_x2apic_t* target);
extern status_t __arch_x86_x2apic_send_ipi_STARTUP (const __arch_x86_x2apic_t* x2apic, const __arch_x86_x2apic_t* target, unsigned int vector);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_poll_ICR_idle
 * Description   : Wait for the delivery status of @x2apic to become up to @timeout_usec microseconds.
 ********************************************************************************************************/

extern status_t __arch_x86_x2apic_poll_ICR_idle (const __arch_x86_x2apic_t* x2apic, unsigned long timeout_usec);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_x2apic_EOI_cpu
 * Description   : Acknowledge an interrupt request to the local x2APIC of cpu @cpu.
 * Notes         : This function is mainly exist for calling from assembly ISR entry points.
 ********************************************************************************************************/

extern void __arch_x86_x2apic_EOI_cpu (const __arch_x86_cpu_t* cpu);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new (CPU-) local x2APIC object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new local x2APIC object.
 * Return        : The newly created local x2APIC object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline __arch_x86_x2apic_t *
__arch_x86_x2apic_allocate (const char* name, const memory_allocator_t *const A, bool start,
									 void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,start=%d,parent=%p,cookie=%p", name, A, start, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_x2apic_construction_arguments_t x2aca = {
		.x86aca = {
			.icca = {
				.dca = {
					.oca = {
						.name = name,
						.parent = parent,
						.cookie = cookie,
					},
					.dev_mmio_segtab = NULL,
					.dev_nr_mmio_segs = 0,
				},
				.base_hwirq = 0,
				.nr_hwirqs = 0,
			},
		},
	};

	__arch_x86_x2apic_t* x2apic = new (__arch_x86_class_x2APIC, A, &status, &x2aca);

	if ( unlikely ( x2apic == NULL ) )
		x2apic = _MkError(status);

	return x2apic;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_x2apic_initialize
 * Description   : Initialize a (CPU-) local x2APIC @x2apic named @name.
 *******************************************************************************************************/

static inline __arch_x86_x2apic_t *
__arch_x86_x2apic_initialize (__arch_x86_x2apic_t* x2apic, const char* name, const memory_allocator_t* A OPTIONAL,
									  bool start, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("x2apic=%p,name=%p,A=%p,start=%d,parent=%p,cookie=%p", x2apic, name, A, start, parent, cookie);

	function_precondition ( x2apic != NULL );
	function_precondition ( name != NULL );

	if ( A == NULL )
		A = __sys_kmem;

	status_t status = __sys_Status_ERROR_General_Fault;

	__arch_x86_oca_x2apic_construction_arguments_t x2aca = {
		.x86aca = {
			.icca = {
				.dca = {
					.oca = {
						.name = name,
						.parent = parent,
						.cookie = cookie,
					},
					.dev_mmio_segtab = NULL,
					.dev_nr_mmio_segs = 0,
				},
				.base_hwirq = 0,
				.nr_hwirqs = 0,
			},
		},
	};

	x2apic = init (x2apic, __arch_x86_class_x2APIC, &status, &x2aca);

	if ( unlikely ( x2apic == NULL ) )
		x2apic = _MkError(status);

	return x2apic;
}

static inline void
__arch_x86_x2apic_delete (__arch_x86_x2apic_t *const x2apic)
{
	delete(x2apic);
}

static inline __arch_x86_apic_t *
__arch_x86_x2apic_to_apic(const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return __x86_hal_to_apic(x2apic);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  Accessor and control functions implementation   |                                           //
 //  V                                                  V                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__arch_x86_x2apic_enable (__arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );

	__arch_x86_x2apic_APIC_SIVR_reg_t regval_sivr = __arch_x86_x2apic_read_SIVR(x2apic);
	regval_sivr.apic_enabled = 1;
	__arch_x86_x2apic_write_SIVR(x2apic, regval_sivr);
}

static inline void
__arch_x86_x2apic_disable (__arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );

	__arch_x86_x2apic_APIC_SIVR_reg_t regval_sivr = __arch_x86_x2apic_read_SIVR(x2apic);
	regval_sivr.apic_enabled = 0;
	__arch_x86_x2apic_write_SIVR(x2apic, regval_sivr);
}

static inline uint32_t
__arch_x86_x2apic_read (const __arch_x86_x2apic_t *const x2apic, unsigned int x2apic_reg)
{
	debug_printf_function_trace("x2apic=%p,x2apic_reg=0x%lx", x2apic, x2apic_reg);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return __arch_x86_read_msr(__arch_x86_MSR_IA32_x2APIC_BASE + x2apic_reg);
}

static inline void
__arch_x86_x2apic_write (const __arch_x86_x2apic_t *const x2apic, unsigned int x2apic_reg, uint32_t value)
{
	debug_printf_function_trace("x2apic=%p,x2apic_reg=0x%lx,value=0x%lx", x2apic, x2apic_reg, value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_write_msr(__arch_x86_MSR_IA32_x2APIC_BASE + x2apic_reg, value);
}

static inline void
__arch_x86_x2apic_EOI (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_EOI, 0);
}

static inline unsigned int
__arch_x86_x2apic_get_id (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return __arch_x86_x2APIC_ICR_GET_DEST(__arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_ID));
}

static inline void
__arch_x86_x2apic_set_id (__arch_x86_x2apic_t *const x2apic, unsigned int id)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_ID, id);
	x2apic->apic_ID = id;
}

static inline status_t
__arch_x86_x2apic_init_DCR (const __arch_x86_x2apic_t* const x2apic, __arch_x86_x2apic_dcr_t dcr)
{
	debug_printf_function_trace("x2apic=%p,dcr=%u", x2apic, dcr);

	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );

	switch (dcr) {

	case __x86_x2apic_DCR_divide_by_1:
	case __x86_x2apic_DCR_divide_by_2:
	case __x86_x2apic_DCR_divide_by_4:
	case __x86_x2apic_DCR_divide_by_8:
	case __x86_x2apic_DCR_divide_by_16:
	case __x86_x2apic_DCR_divide_by_32:
	case __x86_x2apic_DCR_divide_by_64:
	case __x86_x2apic_DCR_divide_by_128:
		break;

	default: {
		define_function_error(__x86_Status_X_x2apic_Invalid_DCR_value, "Invalid APIC DCR value");
		return function_error_reference(__x86_Status_X_x2apic_Invalid_DCR_value);
		}

	} /* switch */

	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_DIVCFG, dcr);

	return SUCCESS;
}

static inline __arch_x86_x2apic_dcr_t
__arch_x86_x2apic_read_DCR (const __arch_x86_x2apic_t* const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_DIVCFG);
}

static inline void
__arch_x86_x2apic_init_SIVR (const __arch_x86_x2apic_t* const x2apic, __arch_x86_x2apic_APIC_SIVR_reg_t sivr)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, sivr.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_SIVR, sivr.reg_value);
}

static inline __arch_x86_x2apic_APIC_SIVR_reg_t
__arch_x86_x2apic_read_SIVR (const __arch_x86_x2apic_t* const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_SIVR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_SIVR),
	};
}

static inline void
__arch_x86_x2apic_write_SIVR (const __arch_x86_x2apic_t* x2apic, __arch_x86_x2apic_APIC_SIVR_reg_t sivr)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_SIVR, sivr.reg_value);
}

static inline __arch_x86_x2apic_APIC_ISR_reg_t
__arch_x86_x2apic_read_ISR (const __arch_x86_x2apic_t* const x2apic, unsigned int index)
{
	debug_printf_function_trace("x2apic=%p,index=%u", x2apic, index);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	function_precondition ( index <= 7 );
	return (__arch_x86_x2apic_APIC_ISR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_ISR0 + index * 0x10),
	};
}

static inline __arch_x86_x2apic_APIC_TMR_reg_t
__arch_x86_x2apic_read_TMR (const __arch_x86_x2apic_t* const x2apic, unsigned int index)
{
	debug_printf_function_trace("x2apic=%p,index=%u", x2apic, index);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	function_precondition ( index <= 7 );
	return (__arch_x86_x2apic_APIC_TMR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_TMR0 + index * 0x10),
	};
}

static inline __arch_x86_x2apic_APIC_IRR_reg_t
__arch_x86_x2apic_read_IRR (const __arch_x86_x2apic_t* const x2apic, unsigned int index)
{
	debug_printf_function_trace("x2apic=%p,index=%u", x2apic, index);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	function_precondition ( index <= 7 );
	return (__arch_x86_x2apic_APIC_IRR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_IRR0 + index * 0x10),
	};
}

static inline __arch_x86_x2apic_APIC_ESR_reg_t
__arch_x86_x2apic_read_ESR (const __arch_x86_x2apic_t* const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_ESR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_ESR),
	};
}

static inline void
__arch_x86_x2apic_init_task_priority (const __arch_x86_x2apic_t *const x2apic, uint8_t _class, uint8_t _subclass)
{
	debug_printf_function_trace("x2apic=%p,class=%u,subclass=%u", x2apic, _class, _subclass);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_TPR, (_class << 4) | _subclass);
}

static inline __arch_x86_x2apic_APIC_TPR_reg_t
__arch_x86_x2apic_read_task_priority (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_TPR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_TPR),
	};
}

static inline void
__arch_x86_x2apic_init_processor_priority (const __arch_x86_x2apic_t *const x2apic, uint8_t _class, uint8_t _subclass)
{
	debug_printf_function_trace("x2apic=%p,class=%u,subclass=%u", x2apic, _class, _subclass);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_PPR, (_class << 4) | _subclass);
}

static inline __arch_x86_x2apic_APIC_PPR_reg_t
__arch_x86_x2apic_read_processor_priority (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_PPR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_PPR),
	};
}

static inline void
__arch_x86_x2apic_init_arbitration_priority (const __arch_x86_x2apic_t *const x2apic, uint8_t _class, uint8_t _subclass)
{
	debug_printf_function_trace("x2apic=%p,class=%u,subclass=%u", x2apic, _class, _subclass);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_APR, (_class << 4) | _subclass);
}

static inline __arch_x86_x2apic_APIC_APR_reg_t
__arch_x86_x2apic_read_arbitration_priority (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_APR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_APR),
	};
}

static inline void
__arch_x86_x2apic_init_lvt_timer (const __arch_x86_x2apic_t *const x2apic, __arch_x86_x2apic_APIC_LVT_Timer_reg_t timer)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, timer.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LVT_TIMER, timer.reg_value);
}

static inline __arch_x86_x2apic_APIC_LVT_Timer_reg_t
__arch_x86_x2apic_read_lvt_timer (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LVT_Timer_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LVT_TIMER),
	};
}

static inline void
__arch_x86_x2apic_init_lvt_lint0 (const __arch_x86_x2apic_t *const x2apic, __arch_x86_x2apic_APIC_LVT_LINT0_reg_t lint0)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, lint0.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LVT_TIMER, lint0.reg_value);
}

static inline
__arch_x86_x2apic_APIC_LVT_LINT0_reg_t __arch_x86_x2apic_read_lvt_lint0 (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LVT_LINT0_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LVT_LINT0),
	};
}

static inline void
__arch_x86_x2apic_init_lvt_lint1 (const __arch_x86_x2apic_t *const x2apic, __arch_x86_x2apic_APIC_LVT_LINT1_reg_t lint1)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, lint1.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LVT_TIMER, lint1.reg_value);
}

static inline
__arch_x86_x2apic_APIC_LVT_LINT1_reg_t __arch_x86_x2apic_read_lvt_lint1 (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LVT_LINT1_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LVT_LINT1),
	};
}

static inline void
__arch_x86_x2apic_init_LVT_PMC (const __arch_x86_x2apic_t *const x2apic, __arch_x86_x2apic_APIC_LVT_PMC_reg_t pmc)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, pmc.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LVT_PMC, pmc.reg_value);
}

static inline
__arch_x86_x2apic_APIC_LVT_PMC_reg_t __arch_x86_x2apic_read_LVT_PMC (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LVT_PMC_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LVT_PMC),
	};
}

static inline void
__arch_x86_x2apic_init_lvt_thermal_sensor (const __arch_x86_x2apic_t *const x2apic, __arch_x86_x2apic_APIC_LVT_Thermal_reg_t tms)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, tms.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LVT_THERMS, tms.reg_value);
}

static inline
__arch_x86_x2apic_APIC_LVT_Thermal_reg_t __arch_x86_x2apic_read_lvt_thermal_sensor (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LVT_Thermal_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LVT_THERMS),
	};
}

static inline void
__arch_x86_x2apic_init_lvt_error (const __arch_x86_x2apic_t *const x2apic, __arch_x86_x2apic_APIC_LVT_Error_reg_t error)
{
	debug_printf_function_trace("x2apic=%p,value=%u", x2apic, error.reg_value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LVT_ERROR, error.reg_value);
}

static inline
__arch_x86_x2apic_APIC_LVT_Error_reg_t __arch_x86_x2apic_read_lvt_error (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LVT_Error_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LVT_ERROR),
	};
}

static inline void
__arch_x86_x2apic_init_LDR (const __arch_x86_x2apic_t *const x2apic, uint32_t ldr)
{
	debug_printf_function_trace("x2apic=%p,ldr=%lu", x2apic, ldr);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_LDR, ldr);
}

static inline __arch_x86_x2apic_APIC_LDR_reg_t
__arch_x86_x2apic_read_LDR (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_LDR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_LDR),
	};
}

static inline void
__arch_x86_x2apic_init_timer_inital_counter (const __arch_x86_x2apic_t *const x2apic, uint32_t value)
{
	debug_printf_function_trace("x2apic=%p,value=%lu", x2apic, value);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	__arch_x86_x2apic_write(x2apic, __arch_x86_x2APIC_REG_INITIAL_COUNT, value);
}

static inline __arch_x86_x2apic_APIC_Timer_ICR_reg_t
__arch_x86_x2apic_timer_read_initial_counter (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_Timer_ICR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_INITIAL_COUNT),
	};
}

static inline uint32_t
__arch_x86_x2apic_timer_current_counter (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	const __arch_x86_x2apic_APIC_Timer_CCR_reg_t reg = __arch_x86_x2apic_timer_read_current_counter(x2apic);
	return reg.current_count;
}

static inline __arch_x86_x2apic_APIC_Timer_CCR_reg_t
__arch_x86_x2apic_timer_read_current_counter (const __arch_x86_x2apic_t *const x2apic)
{
	debug_printf_function_trace("x2apic=%p", x2apic);
	function_precondition ( __ooc_check_upcast(__arch_x86_class_x2APIC, x2apic) );
	return (__arch_x86_x2apic_APIC_Timer_CCR_reg_t) {
		.reg_value = __arch_x86_x2apic_read(x2apic, __arch_x86_x2APIC_REG_CURRENT_COUNT),
	};
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_X2APIC_H__ */
