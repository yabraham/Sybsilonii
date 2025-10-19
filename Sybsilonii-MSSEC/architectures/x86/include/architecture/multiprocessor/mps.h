
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    multiprocessor/mps.h                                                            **
 **  Description: x86 multiple processor initialization and configuration code following the      **
 **               Intel(R) Multiprocessor Specification (MPS) specifications v1.1 and v1.4.       **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The MultiProcessor Specification, known as the "MP specification," defines an enhancement to **
 **  the standard to which PC manufacturers design DOS-compatible systems.                        **
 **  MP-capable operating systems will be able to run without special customization on multiproc- **
 **  cssor systems that comply with this specification. End users who purchase a compliant multi- **
 **  processor system will be able to run their choice of operating systems.                      **
 **  The MP specification covers PC/AT-compatible MP platform designs based on Intel(R) processor **
 **  architectures and Advanced Programmable Interrupt Controller (APIC) architectures.           **
 **  (from "Intel MultiProcessor Specification" v1.4 May 1997).                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    MultiProcessor Specification version v1.1 and v1.4.                                        **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MP_iMPS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MP_iMPS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine/cpuid.h>
#include <system/parameters.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define BOOT_PRINTF_PREFIX_mpboot					"MPBOOT"
#define BOOT_PRINTF_PREFIX_CONTINUATION_mpboot	"      "

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __x86_MPS_FLOATING_POINTER_SIGNATURE	(('_' << 24) | ('P' << 16) | ('M' << 8) | '_')	/* _MP_ (0x5f504d5f) */
#define __x86_MPS_CONFIG_TABLE_SIGNATURE		(('P' << 24) | ('M' << 16) | ('C' << 8) | 'P')	/* PCMP (0x504d4350) */

#define __x86_MPS_IOAPIC_DEFAULT_PHYSADDR	0xFEC00000	/* 00FEC_0000h */
#define __x86_MPS_LAPIC_DEFAULT_PHYSADDR	0xFEE00000	/* 0FEE0_0000h */

#if !defined __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 Floating Pointer Structure.
 * ------------------------------------------------------------------------------------------------------
 * In MPS system the MP floating pointer structure is located within the physical address space.
 * The operating system (we) search the lower 1MiB in the physical address space for this
 * MP floating pointer by searching for its signature (_MP_).
 */
typedef struct __arch_x86_MPS_floating_pointer {
	unsigned char	signature[4];		/* _MP_ */
	uint32_t			physaddr;			/* The physical address of the MPS configuration table */
/* The physical address pointer field contains the address of the beginning of the MP configuration
 * table. If it is nonzero, the MP configuration table can be accessed at the physical address provided
 * in the pointer structure. This field must be all zeros if the MP configuration table does not exist. */
	uint8_t			length; 				/* The length of the floating pointer structure in paragraphs (16bytes) */
	uint8_t			specification; 	/* The version number of the MPS supported: 01h (v1.1) and 04h (v1.4) */
	uint8_t			checksum; 			/* The checksum of the complete structure. All bytes must add up to zero. */
/* According to the Intel MPS v1.1/4 the MP feature information byte 1 specifies the MP system default
 * configuration type. If nonzero, the system configuration conforms to one of the default configurations.
 * The default configurations, specified in Chapter 5 of the Intel MPS v1.4 doc, may only be used to
 * describe systems that always have two processors installed. */
	uint8_t			feature_byte1; 	/* MP System Configuration Type */
	uint8_t			feature_byte2; 	/* Bits 0-6: Reserved for future MP definitions. Bit 7: IMCR */
/* Bit 7 of MP feature information byte 2, the IMCR present bit, is used by the operating system to
 * determine whether PIC Mode or Virtual Wire Mode is implemented by the system. */
	uint8_t			feature_byte3; 	/* Reserved for future MP definitions */
	uint8_t			feature_byte4; 	/* Reserved for future MP definitions */
	uint8_t			feature_byte5; 	/* Reserved for future MP definitions */
} __arch_x86_MPS_floating_pointer_t;

#define __x86_MPS_FEATURE2_IMCR	(1 << 7)

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 MP Configuration Table Header.
 * ------------------------------------------------------------------------------------------------------
 * The MP base configuration table contains a variable number of variable length entries follow the header
 * of the MP configuration table. The first byte of each entry identifies the entry type. Each entry type has
 * a known, fixed length. The total length of the MP configuration table depends upon the configuration of the
 * system. Software must step through each entry in the base table until it reaches ENTRY COUNT. The entries
 * are sorted on ENTRY TYPE in ascending order.
 */
typedef struct __arch_x86_MPS_conftable_header {
	unsigned char	signature[4];			/* PCMP */
	uint16_t			length;					/* The length of the base configuration table in bytes including header */
	uint8_t			specification; 		/* The version number of the MPS supported: 01h (v1.1) and 04h (v1.4) */
	uint8_t			checksum; 				/* The checksum of the complete base configuration table. All bytes must add up to zero. */
	unsigned char	oem_id[8];				/* A string identifying the manufacturer of the system hardware */
	unsigned char	product_id[12];		/* A String identifying the product family */
	uint32_t			oem_table_pointer;	/* A physical address pointer to an OEM-defined configuration table. Optional. */
	uint16_t			oem_table_size;		/* The size of the OEM table in bytes. */
	uint16_t			entry_count;			/* The number of entries in the configuration table */
	uint32_t			lapic_mmio_physaddr;	/* The base address by which each processor accesses its local APIC */
	uint16_t			extended_table_len;
	uint8_t			extended_table_checksum;
	const uint8_t	__reserved;
} __arch_x86_MPS_conftable_header_t;

/*
 * The entry type encoding in the MP configuration table.
 * NOTE: The order of the enum dictates the order of parsing (see function __x86_mps_parse_config_table).
 */
typedef enum __x86_MPCTbl_Entry_Type {
	__x86_MPCTbl_Entry_Processor	= 0,	/* Processor */
	__x86_MPCTbl_Entry_Bus			= 1,	/* Bus */
	__x86_MPCTbl_Entry_IOAPIC		= 2,	/* I/O APIC */
	__x86_MPCTbl_Entry_BusINTSrc	= 3,	/* Bus interrupt source */
	__x86_MPCTbl_Entry_SysINTSrc	= 4,	/* System interrupt source */
} __x86_MPCTbl_Entry_Type_t;

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 MP Configuration Table Processor Entry.
 */
typedef struct __arch_x86_MPS_mpc_processor_entry {
	uint8_t		entry_type;			/* 0 identifies a Processor entry */
	uint8_t		lapic_id;			/* The local APIC ID for a particular processor */
	uint8_t		lapic_version;		/* Bits[0:7] of the local APIC's version register */
	uint8_t		cpu_flags;			/* Bit[0] is CPU_FLAGS[EN] and bit[1] is CPU_FLAGS[BP] */
	uint32_t		cpu_signature;		/* Bits[0:4] for Stepping, bits[5:9] for Model, bits[10:14] for Family */
	uint32_t		feature_flags;		/* The feature definition flags for the processor as returned by CPUID */
	const uint32_t	__reserved0;
	const uint32_t	__reserved1;
} __arch_x86_MPS_mpc_processor_entry_t;

static inline bool __x86_mps_is_procssor_entry_valid(const __arch_x86_MPS_mpc_processor_entry_t* cpu)
{
	function_precondition ( cpu != NULL );
	const uint32_t cpu_signature = cpu->cpu_signature & 0xfff;
	return !(cpu_signature == 0 || cpu_signature == 0x0fff);
}

#endif /* !__ASSEMBLY__ */

#define __x86_MPS_PROCESSOR_FLAGS_EN	0x1
#define __x86_MPS_PROCESSOR_FLAGS_BP	0x2

#define __x86_MPS_PROCESSOR_ENABLED_MASK		0x1
#define __x86_MPS_PROCESSOR_BSP_MASK			0x2
#define __x86_MPS_PROCESSOR_STEPPING_MASK		0x000F
#define __x86_MPS_PROCESSOR_STEPPING_SHIFT	0
#define __x86_MPS_PROCESSOR_MODEL_MASK			0x00F0
#define __x86_MPS_PROCESSOR_MODEL_SHIFT		4
#define __x86_MPS_PROCESSOR_FAMILY_MASK		0x0F00
#define __x86_MPS_PROCESSOR_FAMILY_SHIFT		8

#define __x86_MPS_PROCESSOR_STEPPING(cpu_signature)	\
	(((cpu_signature) & __x86_MPS_PROCESSOR_STEPPING_MASK) >> __x86_MPS_PROCESSOR_STEPPING_SHIFT)
#define __x86_MPS_PROCESSOR_MODEL(cpu_signature)		\
	(((cpu_signature) & __x86_MPS_PROCESSOR_MODEL_MASK) >> __x86_MPS_PROCESSOR_MODEL_SHIFT)
#define __x86_MPS_PROCESSOR_FAMILY(cpu_signature)	\
	(((cpu_signature) & __x86_MPS_PROCESSOR_FAMILY_MASK) >> __x86_MPS_PROCESSOR_FAMILY_SHIFT)

#define __x86_MPS_APIC_INTEGRATED			1
#define __x86_MPS_APIC_DISCRETE_82489DX	2

#if !defined __ASSEMBLY__

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 MP Configuration Table Bus Entry.
 */
typedef struct __arch_x86_MPS_mpc_bus_entry {
	uint8_t			entry_type;		/* 1 identifies a Bus entry */
	uint8_t			bus_id;			/* An integer identifying the bus entry, starting from zero */
	unsigned char	bus_type[6];	/* A 6-character ASCII string identifying the bus type */
} __arch_x86_MPS_mpc_bus_entry_t;

#endif /* !__ASSEMBLY__ */

#define __x86_MPS_BUS_TYPE_CBUS		"CBUS"		/* Corollary CBus */
#define __x86_MPS_BUS_TYPE_CBUSII	"CBUSII"		/* Corollary CBus II */
#define __x86_MPS_BUS_TYPE_EISA		"EISA"		/* Enhanced ISA */
#define __x86_MPS_BUS_TYPE_FUTURE	"FUTURE"		/* IEEE FutureBus */
#define __x86_MPS_BUS_TYPE_INTERN	"INTERN"		/* Internal bus */
#define __x86_MPS_BUS_TYPE_ISA		"ISA"			/* Industry Standard Architecture (ISA) */
#define __x86_MPS_BUS_TYPE_MBI		"MBI"			/* Multibus I */
#define __x86_MPS_BUS_TYPE_MBII		"MBII"		/* Multibus II */
#define __x86_MPS_BUS_TYPE_MCA		"MCA"			/* Micro-Channel Architecture */
#define __x86_MPS_BUS_TYPE_MPI		"MPI"			/* MPI */
#define __x86_MPS_BUS_TYPE_MPSA		"MPSA"		/* MPSA */
#define __x86_MPS_BUS_TYPE_NUBUS		"NUBUS"		/* Apple Macintosh NuBus */
#define __x86_MPS_BUS_TYPE_PCI		"PCI"			/* Peripheral Component Interconnect (PCI) */
#define __x86_MPS_BUS_TYPE_PCMCIA	"PCMCIA"		/* PC Memory Card International Association (PCMCIA) */
#define __x86_MPS_BUS_TYPE_TC			"TC"			/* DEC TurboChannel */
#define __x86_MPS_BUS_TYPE_VL			"VL"			/* VESA Local Bus */
#define __x86_MPS_BUS_TYPE_VME		"VME"			/* VMEBus */
#define __x86_MPS_BUS_TYPE_XPRESS	"XPRESS"		/* Express System Bus */

#if !defined __ASSEMBLY__

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 MP Configuration Table I/O APIC Entry.
 */
typedef struct __arch_x86_MPS_mpc_ioapic_entry {
	uint8_t		entry_type;					/* 2 identifies an I/O APIC entry */
	uint8_t		ioapic_id;					/* An integer identifying the I/O APIC */
	uint8_t		ioapic_version;			/* Bits[0:7] of the I/O APIC's version register */
	uint8_t		ioapic_flags;				/* Bit[0] is IOAPIC_FLAGS[EN] */
	uint32_t		ioapic_mmio_physaddr;	/* The memory-mapped physical address of the I/O APIC */
} __arch_x86_MPS_mpc_ioapic_entry_t;

#endif /* __ASSEMBLY__ */

#define __x86_MPS_IOAPIC_FLAGS_EN	0x1

#if !defined __ASSEMBLY__

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 MP Configuration Table I/O Interrupt Assignment Entry.
 * ------------------------------------------------------------------------------------------------------
 * These entries indicate which interrupt source is connected to each I/O APIC interrupt input. There
 * is one entry for each I/O APIC interrupt input that is connected.
 */
typedef struct __arch_x86_MPS_mpc_iointsrc_entry {
	uint8_t	entry_type;				/* 3 identifies an I/O Interrupt entry */
	uint8_t	intr_type;
	uint16_t	intr_flags;				/* Bits[0:1] is IOINTR_FLAGS[PO] and bits[2:3] is IOINTR_FLAGS[EL] */
	uint8_t	src_bus_id;				/* Identifies the bus the interrupt signal originates from */
	uint8_t	src_bus_irq;			/* Identifies the interrupt signal from the source bus */
	uint8_t	dest_ioapic_id;		/* Identifies the I/O APIC the interrupt signal is connected to */
	uint8_t	dest_ioapic_intin;	/* Identifies the INTINn pin  the interrupt signal is connected to */
} __arch_x86_MPS_mpc_iointsrc_entry_t;

#endif /* !__ASSEMBLY__ */

#define __x86_MPS_IOINTR_FLAGS_PO_MASK	0x03
#define __x86_MPS_IOINTR_FLAGS_EL_MASK	0x0C

#define __x86_MPS_IOINTR_INT			0
#define __x86_MPS_IOINTR_NMI			1
#define __x86_MPS_IOINTR_SMI			2
#define __x86_MPS_IOINTR_EXTINT		3

#define __x86_MPS_IOINTR_POLARITY_BUS		0
#define __x86_MPS_IOINTR_POLARITY_ACTHI	1
#define __x86_MPS_IOINTR_POLARITY_ACTLOW	3

#define __x86_MPS_IOINTR_TRIGGER_BUS		0
#define __x86_MPS_IOINTR_TRIGGER_EDGE		1
#define __x86_MPS_IOINTR_TRIGGER_LEVEL		3

#if !defined __ASSEMBLY__

enum {
	__x86_MPS_IOIntr_Type_INT		= __x86_MPS_IOINTR_INT,		/* Vectored interrupt; vector is supplied by APIC redirection table */
	__x86_MPS_IOIntr_Type_NMI		= __x86_MPS_IOINTR_NMI,		/* Non-Maskable Interrupt (NMI) */
	__x86_MPS_IOIntr_Type_SMI		= __x86_MPS_IOINTR_SMI,		/* System Management Interrupt (SMI) */
	__x86_MPS_IOIntr_Type_ExtINT	= __x86_MPS_IOINTR_EXTINT,	/* Vector interrupt; vector is supplied by external PIC */
};

enum {
	__x86_MPS_IOIntr_Polar_Conform	= __x86_MPS_IOINTR_EXTINT,				/* Conforms to bus specifications */
	__x86_MPS_IOIntr_Polar_ActHigh	= __x86_MPS_IOINTR_POLARITY_ACTHI,	/* Active High */
	__x86_MPS_IOIntr_Polar_Reserved	= 2,	/* Reserved */
	__x86_MPS_IOIntr_Polar_ActLow		= __x86_MPS_IOINTR_POLARITY_ACTLOW,	/* Active Low */
};

enum {
	__x86_MPS_IOIntr_TrigMode_Conform	= __x86_MPS_IOINTR_TRIGGER_BUS,		/* Conforms to bus specifications */
	__x86_MPS_IOIntr_TirgMode_Edge		= __x86_MPS_IOINTR_TRIGGER_EDGE,		/* Edge-triggered */
	__x86_MPS_IOIntr_TrigMode_Reserved	= 2,	/* Reserved */
	__x86_MPS_IOIntr_TrigMode_Level		= __x86_MPS_IOINTR_TRIGGER_LEVEL,	/* Level-triggered (aka level-sensitive) */
};

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.1 and 1.4 MP Configuration Table Local Interrupt Assignment Entry.
 * ------------------------------------------------------------------------------------------------------
 * These entries indicate which interrupt source is connected to each I/O APIC interrupt input. There
 * is one entry for each I/O APIC interrupt input that is connected.
 */
typedef struct __arch_x86_MPS_mpc_lintsrc_entry {
	uint8_t	entry_type;			/* 4 identifies an I/O Interrupt entry */
	uint8_t	intr_type;
	uint16_t	intr_flags;			/* Bits[0:1] is LINTR_FLAGS[PO] and bit[2:3] is LINTR_FLAGS[EL] */
	uint8_t	src_bus_id;			/* Identifies the bus the interrupt signal originates from */
	uint8_t	src_bus_irq;		/* Identifies the interrupt signal from the source bus */
	uint8_t	dest_lapic_id;		/* Identifies the local APIC the interrupt signal is connected to */
	uint8_t	dest_lapic_intin;	/* Identifies the LINTINn pin  the interrupt signal is connected to */
} __arch_x86_MPS_mpc_lintsrc_entry_t;

#endif /* !__ASSEMBLY__ */

#define __x86_MPS_LINTR_FLAGS_PO_MASK		0x03
#define __x86_MPS_LINTR_FLAGS_EL_MASK		0x0C

#define __x86_MPS_LINTR_INT			0
#define __x86_MPS_LINTR_NMI			1
#define __x86_MPS_LINTR_SMI			2
#define __x86_MPS_LINTR_EXTINT		3

#define __x86_MPS_LINTR_POLARITY_BUS		0
#define __x86_MPS_LINTR_POLARITY_ACTHI		1
#define __x86_MPS_LINTR_POLARITY_ACTLOW	3
#define __x86_MPS_LINTR_POLARITY_MASK		0x3
#define __x86_MPS_LINTR_POLARITY_SHIFT		0

#define __x86_MPS_LINTR_TRIGGER_BUS			0
#define __x86_MPS_LINTR_TRIGGER_EDGE		1
#define __x86_MPS_LINTR_TRIGGER_LEVEL		3
#define __x86_MPS_LINTR_TRIGGER_MASK		0x3
#define __x86_MPS_LINTR_TRIGGER_SHIFT		2

#if !defined __ASSEMBLY__

enum {
	__x86_MPS_LIntr_Type_INT		= __x86_MPS_LINTR_INT,	/* Vectored interrupt; vector is supplied by APIC redirection table */
	__x86_MPS_LIntr_Type_NMI		= __x86_MPS_LINTR_NMI,	/* Non-Maskable Interrupt (NMI) */
	__x86_MPS_LIntr_Type_SMI		= __x86_MPS_LINTR_SMI,	/* System Management Interrupt (SMI) */
	__x86_MPS_LIntr_Type_ExtINT	= __x86_MPS_LINTR_EXTINT,	/* Vector interrupt; vector is supplied by external PIC */
};

enum {
	__x86_MPS_LIntr_Polar_Conform		= __x86_MPS_LINTR_POLARITY_BUS,		/* Conforms to bus specifications */
	__x86_MPS_LIntr_Polar_ActHigh		= __x86_MPS_LINTR_POLARITY_ACTHI,	/* Active High */
	__x86_MPS_LIntr_Polar_Reserved	= 2,	/* Reserved */
	__x86_MPS_LIntr_Polar_ActLow		= __x86_MPS_LINTR_POLARITY_ACTLOW,	/* Active Low */
};

enum {
	__x86_MPS_LIntr_TrigMode_Conform		= __x86_MPS_LINTR_TRIGGER_BUS,	/* Conforms to bus specifications */
	__x86_MPS_LIntr_TirgMode_Edge			= __x86_MPS_LINTR_TRIGGER_EDGE,	/* Edge-triggered */
	__x86_MPS_LIntr_TrigMode_Reserved	= 2,	/* Reserved */
	__x86_MPS_LIntr_TrigMode_Level		= __x86_MPS_LINTR_TRIGGER_LEVEL,	/* Level-triggered (aka level-sensitive) */
};

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.4 Extended MP Configuration Table Entries.
 * ------------------------------------------------------------------------------------------------------
 * A variable number of variable-length entries are located in memory, immediately following entries
 * in the base section of the MP configuration table. These entries compose the extended section of
 * the MP configuration table.
 */
typedef struct __arch_x86_MPS_extconftbl_entry {
	uint8_t		entry_type;			/* identifies the relevant entry (e.g. 128 for address mapping) */
	uint8_t		entry_length;		/* The length in bytes of data pointed to by @entry_data */
	uint8_t	*	entry_data;			/* The pointer to the entry data */
} __arch_x86_MPS_extconftbl_entry_t;

/*
 * The entry type encoding in the MP extended configuration table.
 * NOTE: The order of the enum dictates the order of parsing (see function __x86_mps_parse_extended_config_table).
 */
typedef enum __x86_MPCTbl_Ext_Entry_Type {
	__x86_MPS_ExtTbl_Entry_AddrSpcMapping	= 128,	/* System visible memory or I/O space on a bus */
	__x86_MPS_ExtTbl_Entry_BusHierDesc		= 129,	/* I/O bus interconnection */
	__x86_MPS_ExtTbl_Entry_CompatBusAddr	= 130		/* Predefined address ranges that modify memory or I/O space */
} __x86_MPCTbl_Ext_Entry_Type_t;

typedef struct __arch_x86_MPS_extconftable_header {
	__arch_x86_MPS_extconftbl_entry_t	*	base;
	uint8_t											length;
	uint8_t											specification;
} __arch_x86_MPS_extconftbl_header_t;

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.4 Extended MP Configuration System Address Space Mapping Entry.
 * -----------------------------------------------------------------------------------------------------------
 * System Address Space Mapping entries define the system addresses that are visible on a particular
 * bus. Each bus defined in the Base Table can have any number of System Address Space Mapping
 * entries included in the Extended Table. Thus, individual buses can be configured to support
 * different address ranges, thereby decreasing the amount of bus traffic on a given bus and increasing
 * the overall system performance. Each consecutive address range that is usable by the operating
 * system to access devices on a given bus has a System Address Space Mapping entry
 * If any main memory address is mapped to a software visible bus, such as PCI, it must be explicitly
 * declared using a System Address Space Mapping entry.
 * In the case of a bus that is directly connected to the main system bus, system address space records
 * and compatibility base address modifiers must be provided as needed to fully describe the complete
 * set of addresses that are mapped to that bus.
 * NOTE: System Address Mappings are unidirectional in nature. They only describe system addresses that
 * propagate to the target bus from any given processor. For DMA support on the target bus, all memory
 * addresses that contain real memory should be accessible directly by either the bus or by a bus-specific
 * DMA controller. For buses with fewer than 32-bit address lines, all real memory at addresses that the
 * bus can generate must be accessible for DMA.
 */
typedef struct __arch_x86_MPS_sys_addrspace_mapping_entry {
	uint8_t		entry_type;			/* 128 identifies System Address Space Mapping entry */
	uint8_t		entry_length;		/* 20 bytes long */
	uint8_t		bus_id;				/* The BUS ID for the bus where the system address space is mapped */
	uint8_t		address_type;		/* 0 - I/O, 1 - Memory, 2 - Prefetch */
	uint32_t		address_base;		/* Base address */
	uint32_t		address_length;	/* Number of addresses visible to the bus */
} __arch_x86_MPS_sys_addrspace_mapping_entry_t;

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.4 Extended MP Configuration Bus Hierarchy Descriptor Entry.
 * ------------------------------------------------------------------------------------------------------
 * Bus Hierarchy Descriptor entries define how I/O buses are connected relative to each
 * other in a system with more than one I/O bus. Bus Hierarchy Descriptors are used to supplement
 * System Address Mapping entries to describe how addresses propagate to particular buses in
 * systems where address decoding cannot be completely described by System Address Space
 * Mapping entries alone. Entries of this type are required for each bus that is connected to the
 * system hierarchically below another I/O bus.
 * The Bus Hierarchy entry provides information about where in a hierarchical connection scheme a
 * given bus is connected and the type of address decoding performed for that bus.
 */
typedef struct __arch_x86_MPS_bus_hier_desc_entry {
	uint8_t		entry_type;			/* 129 identifies System Bus Hierarchy Descriptors entry */
	uint8_t		entry_length;		/* 8 bytes long */
	uint8_t		bus_id;				/* The BUS ID if the bus */
	uint8_t		bus_info;			/* Subtractive Decode Bus */
	uint8_t		parent_bus;			/* The parent bus ID */
	uint8_t		__reserved[3];		/* Reserved */
} __arch_x86_MPS_bus_hier_desc_entry_t;

/*
 * Intel(R) Multiprocessor Specification (MPS) 1.4 Extended MP Configuration Compatibility Bus Address Space Modifier Entry.
 * ------------------------------------------------------------------------------------------------------
 * The Compatibility Bus Address Space Modifier defines a set of predefined address ranges that
 *should either be added or removed from the supported address map ranges for a given bus. This
 * entry type is used in combination with System Address Space Mapping entries to complete the
 * description of memory and I/O ranges that are visible on a bus that incorporates support for ISA
 * device compatibility.
 */
typedef struct __arch_x86_MPS_compat_bus_addrspace_modifier {
	uint8_t		entry_type;					/* 130 identifies Compatibility Bus Address Space Modifier entry */
	uint8_t		entry_length;				/* 8 bytes long */
	uint8_t		bus_id;						/* The bus ID for the address space mappings to be modified */
	uint8_t		address_modifier;			/* Bit[0] is ADDRESS_MODIFIER[PR] */
	uint32_t		predefined_range_list;	/* Indication of the list of predefined address space ranges to be modified */
} __arch_x86_MPS_compat_bus_addrspace_modifier_t;

enum {
	__x86_MPS_CompatBusAddrspace_Mod_ISA		= 0,	/* ISA Compatibility I/O range */
	__x86_MPS_CompatBusAddrspace_Mod_VGA		= 1,	/* VGA Compatibility I/O range */
};

#endif /* !__ASSEMBLY__ */

#define __x86_MPS_ADDRTYPE_IO			0
#define __x86_MPS_ADDRTYPE_MEMORY	1
#define __x86_MPS_ADDRTYPE_PREFETCH	2

#define __x86_MPS_DEFAULT_NR_CPUS				2
#define __x86_MPS_DEFAULT_LAPIC_BASE_ADDR		0xFEE00000
#define __x86_MPS_DEFAULT_LAPID_ID_START		0
#define __x86_MPS_DEFAULT_IOAPID_BASE_ADDR	0xFEC00000

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if !defined __ASSEMBLY__

extern bool __arch_x86_MPS_probe (const system_configuration_t *const sysconfig);

extern const __arch_x86_MPS_floating_pointer_t*
	__arch_x86_mps_search_floating_pointer (phys_addr_t base_physaddr, size_t len, bool heuristic, phys_addr_t* mpsflp_physaddr);

extern void __arch_x86_mps_enumerate_config_table (const __arch_x86_MPS_conftable_header_t* table);
extern void __arch_x86_mps_enumerate_extended_config_table (const __arch_x86_MPS_extconftbl_header_t* table);
extern void __arch_x86_mps_enumerate_default_configuration (int defconf_code);

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MP_iMPS_H__ */
