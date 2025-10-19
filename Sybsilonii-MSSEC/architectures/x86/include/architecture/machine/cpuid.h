
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpuid.h                                                                         **
 **  Description: Supporting macros and functions for the x86 CPUID instruction.                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The CPUID instruction returns the processor identification and feature information in the    **
 **  %eax, %ebx, %ecx, and %edx registers, collectively contained `__arch_x86_CPUID_information', **
 **  a data struct for passing these values.                                                      **
 **  The results of CPUID instruction is dependent on the contents of the %eax register upon exe- **
 **  -cution (in some cases, the %ecx register as well).                                          **
 **  The function `__arch_x86_CPUID' is the generic C wrapper for the CPUID syscall.              **
 **                                                                                               **
 **  Two types of information are returned: basic and extended information.                       **
 **  The information returned by CPUID is classified by a leaf number and sometimes by a function **
 **  number as well. The CPUID is a processor supplementary instruction and it allows software to **
 **  discover details of the host processor. The kernel uses the CPUID to determine processor ty- **
 **  -pe and whether certian features and instructions are implemented.                           **
 **                                                                                               **
 **  Basic CPUID leaves:                                                                          **
 **   . Leaf 00h: Basic CPUID information.                                                        **
 **   . Leaf 01h: Version information: Type, Family, Model, and Stepping ID.                      **
 **   . Leaf 02h: Cache and TLB information as well as Prefetcher unit information.               **
 **   . Leaf 03h: Processor Serial Number (PSN).                                                  **
 **   . Leaf 04h: Deterministic Cache Parameters (DCP).                                           **
 **   . Leaf 05h: Implementation of MONITOR and MWAIT instructions.                               **
 **   . Leaf 06h: Thermal and power management.                                                   **
 **   . Leaf 07h: Structured Extended Feature Flags enumeration.                                  **
 **   . Leaf 09h: Direct Cache Access (DCA) information.                                          **
 **   . Leaf 0Ah: Architectural Performance Monitoring.                                           **
 **   . Leaf 0Bh: Extended Topology enumeration.                                                  **
 **   . Leaf 0Dh: Processor Extended State enumeration.                                           **
 **   . Leaf 0Fh: Intel Resource Directory Technologoy (RDT) Monitoring enumeration.              **
 **   . Leaf 0Fh: L3 Cache Intel RDT Monitoring Capability enumeration.                           **
 **   . Leaf 10h: Intel Resource Directory Technologoy (RDT) Allocation enumeration.              **
 **   . Leaf 10h: L3 Cache Allocation Technologoy enumeration.                                    **
 **   . Leaf 10h: L2 Cache Allocation Technologoy enumeration.                                    **
 **   . Leaf 10h: Memory Bandwidth Allocation enumeration.                                        **
 **   . Leaf 12h: Intel Software Guard eXtensions (SGX) Capability enumeration.                   **
 **   . Leaf 12h: Intel SGX Attributes enumeration.                                               **
 **   . Leaf 12h: Intel SGX Enclave Page Cache (EPC) enumeration.                                 **
 **   . Leaf 14h: Intel Processor Trace enumeration.                                              **
 **   . Leaf 15h: Timestamp Counter and Nominal Core Crystal Clock information.                   **
 **   . Leaf 16h: Processor Frequency information.                                                **
 **   . Leaf 17h: System-on-Chip Vendor Attribute enumeration.                                    **
 **                                                                                               **
 **  Extended CPUID leaves:                                                                       **
 **   . Leaf 80000000h    : Extended Function CPUID information.                                  **
 **   . Leaf 80000001h    : Extended Processor Signature and Feature bits.                        **
 **   . Leaf 80000002/3/4h: Processor brand strings.                                              **
 **   . Leaf 80000008h    : Linear/physical address size.                                         **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_CPUID_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_CPUID_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <sysconfig.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/cache.h>
#include <architecture/machine/tlb.h>
#ifndef __ASSEMBLY__
#	include <string.h>
#	include <error-handling/status_information.h>
#	include <utilities/function_macros.h>
#	include <debug/debug_trace_print.h>
#endif /* __ASSEMBLY__ */

/* ---------------------------------------------------------------------------------------------------- */

#ifndef __arch_x86_CPUID_VENDOR_LEN
#	define __arch_x86_CPUID_VENDOR_LEN	32
#endif
#ifndef __arch_x86_CPUID_MODEL_LEN
#	define __arch_x86_CPUID_MODEL_LEN	64
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef struct __arch_x86_cpu __arch_x86_cpu_t;

typedef struct __arch_x86_CPUID_information {
	uint32_t eax;
	uint32_t ebx;
	uint32_t ecx;
	uint32_t edx;
} __arch_x86_CPUID_information_t;

typedef struct __arch_x86_CPUID_family_model_map {
	const char	*	model_name[64];
} __arch_x86_CPUID_family_model_map_t;

typedef struct __arch_x86_CPUID_cache_information __arch_x86_CPUID_cache_information_t;
typedef struct __arch_x86_CPUID_tlb_information __arch_x86_CPUID_tlb_information_t;

#endif /* !__ASSEMBLY__ */

#define __x86_CPUID_INFO_OFFSET_eax	0
#define __x86_CPUID_INFO_OFFSET_ebx	4
#define __x86_CPUID_INFO_OFFSET_ecx	8
#define __x86_CPUID_INFO_OFFSET_edx	12

#define __arch_x86_CPUID_leaf_Basic_CPUID						0x00			/* Basic CPUID Information */
#define __arch_x86_CPUID_leaf_Version_Information			0x01			/* Version Information: Type, Family, Model, and Stepping ID */
#define __arch_x86_CPUID_leaf_Cache_and_TLB					0x02			/* Cache and TLB Information */
#define __arch_x86_CPUID_leaf_Processor_Serial_Number		0x03			/* Processor Serial Number (PSN) Information */
#define __arch_x86_CPUID_leaf_Deterministic_Cache_Params	0x04			/* Deterministic Cache Parameters */
#define __arch_x86_CPUID_leaf_MONITOR_MWAIT					0x05			/* MONITOR / MWAIT */
#define __arch_x86_CPUID_leaf_Thermal_and_Power				0x06			/* Thermal and Power Management */
#define __arch_x86_CPUID_leaf_Extended_Features				0x07			/* Structured Extended Feature Flags Enumeration */
#define __arch_x86_CPUID_leaf_Direct_Cache_Access			0x09			/* Direct Cache Access Information */
#define __arch_x86_CPUID_leaf_Performance_Monitor			0x0A			/* Architectural Performance Monitoring */
#define __arch_x86_CPUID_leaf_Extended_Topology				0x0B			/* Extended Topology Enumeration */
#define __arch_x86_CPUID_leaf_Extended_State					0x0D			/* Processor Extended State Enumeration */
#define __arch_x86_CPUID_leaf_RDT_Monitoring					0x0F			/* Intel Resource Directory Technologoy (RDT) Monitoring */
#define __arch_x86_CPUID_leaf_RDT_Monitoring_Capability	0x0F			/* L3 Cache Intel RDT Monitoring Capability */
#define __arch_x86_CPUID_leaf_RDT_Allocation					0x10			/* Intel Resource Directory Technologoy (RDT) Allocation */
#define __arch_x86_CPUID_leaf_L3_Cache_Alloc_Technology	0x10			/* L3 Cache Allocation Technologoy */
#define __arch_x86_CPUID_leaf_L2_Cache_Alloc_Technology	0x10			/* L2 Cache Allocation Technologoy */
#define __arch_x86_CPUID_leaf_Memory_Bandwidth_Alloc		0x10			/* Memory Bandwidth Allocation enumeration */
#define __arch_x86_CPUID_leaf_SGX_Capability					0x12			/* Intel Software Guard eXtensions (SGX) Capability */
#define __arch_x86_CPUID_leaf_SGX_Attribute					0x12			/* Intel Software Guard exTensions (SGX) Attribute enumeration */
#define __arch_x86_CPUID_leaf_SGX_EPC							0x12			/* Intel SGX (Enclave Page Cache) EPC enumeration */
#define __arch_x86_CPUID_leaf_Processor_Trace				0x14			/* Intel Processor Trace */
#define __arch_x86_CPUID_leaf_Timestamp_and_CoreClk		0x15			/* TimeStamp Counter and Nominal Core Crystal Clock Information */
#define __arch_x86_CPUID_leaf_Processor_Frequency			0x16			/* Processor Frequency Information */
#define __arch_x86_CPUID_leaf_SoC_Vendor_Attribute			0x17			/* System-On-Chip Vendor Attribute Enumeration */
#define __arch_x86_CPUID_leaf_Ext_CPUID_Function			0x80000000	/* Extended Function CPUID Information */
#define __arch_x86_CPUID_leaf_Ext_Sig_and_Feature			0x80000001	/* Extended Processor Signature and Feature Bits */
#define __arch_x86_CPUID_leaf_Processor_Brand_String_0	0x80000002	/* Processor Brand String 0x80000002 */
#define __arch_x86_CPUID_leaf_Processor_Brand_String_1	0x80000003	/* Processor Brand String 0x80000003 */
#define __arch_x86_CPUID_leaf_Processor_Brand_String_2	0x80000004	/* Processor Brand String 0x80000004 */
#define __arch_x86_CPUID_leaf_LinearPhysical_Addr_Size	0x80000008	/* Linear/Physical Address size */

#ifndef __ASSEMBLY__

typedef struct __arch_x86_cpu_CPUID_information __arch_x86_cpu_CPUID_information_t;
typedef int __arch_x86_CPUID_leaf_t;

/* Basic CPUID Information leaf 00h (__arch_x86_CPUID_leaf_Basic_CPUID) */
typedef struct __arch_x86_CPUID_basic_info {
	uint32_t max_CPUID_level;
	char		vendor_name	[__arch_x86_CPUID_VENDOR_LEN];
} __arch_x86_CPUID_basic_info_t;

/* Version Information leaf 01h (__arch_x86_CPUID_leaf_Version_Info) */
typedef struct __arch_x86_CPUID_version_info {
	uint8_t	processor_type_id;
	uint8_t	family_id;
	uint8_t	model_id;
	uint8_t	extended_family_id;
	uint8_t	extended_model_id;
	uint8_t	stepping_id;
	uint8_t	brand_index;
} __arch_x86_CPUID_version_info_t;

typedef enum __arch_x86_CPUID_processor_type {
	__arch_x86_Processor_Type_OEM			= 0x0,
	__arch_x86_Processor_Type_Overdrive	= 0x01,
	__arch_x86_Processor_Type_Dual		= 0x02,
} __arch_x86_CPUID_processor_type_t;

/* Feature Information leaf 01h (__arch_x86_CPUID_leaf_Version_Info) */
typedef struct __arch_x86_CPUID_features_info {

	uint8_t	clflush_line_size;
	uint8_t	max_logical_addr_ids;
	uint8_t	initial_APIC_id;

	union {
		struct {
			uint32_t	feature_SSE3_supported				: 1;	/* Streaming SIMD Extensions 3 (SSE3) */
			uint32_t	feature_PCLMULQDQ_supported		: 1;	/* processor supports the PCLMULQDQ instruction */
			uint32_t	feature_DTES64_supported			: 1;	/* processor supports DS area using 64-bit layout */
			uint32_t	feature_MONITOR_supported			: 1;	/* processor supports the MONITOR/MWAIT instructions */
			uint32_t	feature_DS_CPL_supported			: 1;	/* processor supports the extensions to the CPL Qualified Debug Store  */
			uint32_t	feature_VMX_supported				: 1;	/* Virtual Machine Extensions (VMX) */
			uint32_t	feature_SMX_supported				: 1;	/* Safer Mode Extensions (SMX) */
			uint32_t	feature_EIST_supported				: 1;	/* Enhanced Intel SpeedStep technology (EIST) */
			uint32_t	feature_TM2_supported				: 1;	/* Thermal Monitor 2 */
			uint32_t	feature_SSSE3_supported				: 1;	/* Supplemental Streaming SIMD Extensions 3 (SSSE3) */
			uint32_t	feature_CTX_ID_supported			: 1;	/* L1 Context ID */
			uint32_t	feature_SDBG_supported				: 1;	/* processor supports IA32_DEBUG_INTERFACE MSR for silicon debug */
			uint32_t	feature_FMA_supported				: 1;	/* processor supports FMA extensions using YMM state */
			uint32_t	feature_CMPXCHG16B_supported		: 1;	/* processor supports the CMPXCHG16B instruction */
			uint32_t	feature_XTPR_Update_supported		: 1;	/* processor supports changing IA32_MISC_ENABLE[bit 23] */
			uint32_t	feature_PDCM_supported				: 1;	/* Perfmon and Debug Capability (PDCM) */
			uint32_t	feature_PCIID_supported				: 1;	/* Process-context identifiers (PCIID) */
			uint32_t	feature_DCA_supported				: 1;	/* supports the ability to prefetch data from a memory mapped device */
			uint32_t	feature_SSE4_1_supported			: 1;	/* processor supports Streaming SIMD Extensions (SSE4.1) */
			uint32_t	feature_SSE4_2_supported			: 1;	/* processor supports Streaming SIMD Extensions (SSE4.2) */
			uint32_t	feature_xAPIC_supported				: 1;	/* processor supports x2APIC feature */
			uint32_t	feature_MOVEBE_supported			: 1;	/* processor supports the MOVEBE instruction */
			uint32_t	feature_POPCNT_supported			: 1;	/* processor supports the POPCNT instruction */
			uint32_t	feature_TSC_Deadline_supported	: 1;	/* local APIC timer supports one-shot operation using a TSC deadline value */
			uint32_t	feature_AESNI_supported				: 1;	/* processor supports the AESNI instruction extensions */
			uint32_t	feature_XSAVE_supported				: 1;	/* processor supports the XSAVE/XRSTOR/XSETBV/XGETBV instructions, and XCR0 */
			uint32_t	feature_OSXSAVE_supported			: 1;	/* OS has set CR4.OSXSAVE[bit 18] to enable XSETBV/XGETBV */
			uint32_t	feature_AVX_supported				: 1;	/* Advaned Vector eXtensions (AVX) instruction extensions */
			uint32_t	feature_F16C_supported				: 1;	/* that processor supports 16-bit floating-point conversion instructions */
			uint32_t	feature_RDRAND_supported			: 1;	/* processor supports RDRAND instruction */
		};
		uint32_t		features_information_mask_0;
	};

	union {
		struct {
			uint32_t	feature_FPU_supported			: 1;	/* The processor contains an x87 Floating Point Unit (FPU) On-chip */
			uint32_t	feature_VME_supported			: 1;	/* Virtual 8086 mode enhancements (VME) */
			uint32_t	feature_DE_supported				: 1;	/* Debugging Extensions: Support for I/O breakpoints */
			uint32_t	feature_PSE_supported			: 1;	/* Page Size Extension: Large pages of size 4 MByte are supported */
			uint32_t	feature_TSC_supported			: 1;	/* Time-Stamp Counter. The RDTSC instruction is supported */
			uint32_t	feature_MSR_supported			: 1;	/* Model Specific Registers (MSR) RDMSR and WRMSR instructions are supported */
			uint32_t	feature_PAE_supported			: 1;	/* Physical Address Extension */
			uint32_t	feature_MCE_supported			: 1;	/* Machine Check Exception: Exception 18 is defined for Machine Checks */
			uint32_t	feature_CX8_supported			: 1;	/* CMPXCHG8B instruction: The compare-and-exchange 8 bytes (64 bits) supported */
			uint32_t	feature_APIC_supported			: 1;	/* Advanced Programmable Interrupt Controller (APIC) On-Chip */
			uint32_t	feature_SEP_supported			: 1;	/* SYSENTER and SYSEXIT instructions are supported */
			uint32_t	feature_MTRR_supported			: 1;	/* Memory Type Range Registers (MTRR) are supported */
			uint32_t	feature_PGE_supported			: 1;	/* The global bit is supported in paging-structure entries */
			uint32_t	feature_MCA_supported			: 1;	/* Machine Check Architecture (MCA) */
			uint32_t	feature_CMOV_supported			: 1;	/* Conditional Move instructions (CMOV) */
			uint32_t	feature_PAT_supported			: 1;	/* Page Attribute Table (PAT) */
			uint32_t	feature_PSE36_supported			: 1;	/* 36-Bit Page Size Extension (PSE) */
			uint32_t	feature_PSN_supported			: 1;	/* Processor Serial Number: 96-bit processor identification number feature */
			uint32_t	feature_CLFLUSH_supported		: 1;	/* CLFLUSH instruction is supported */
			uint32_t	feature_DS_supported				: 1;	/* Debug Store */
			uint32_t	feature_ACPI_supported			: 1;	/* Thermal Monitor and Software Controlled Clock Facilities */
			uint32_t	feature_MMX_supported			: 1;	/* The processor supports the Intel MultiMedia eXtensions (MMX) technology */
			uint32_t	feature_FXSR_supported			: 1;	/* FXSAVE and FXRSTOR instructions are supported */
			uint32_t	feature_SSE_supported			: 1;	/* The processor supports the SSE extensions */
			uint32_t	feature_SSE2_supported			: 1;	/* The processor supports the SSE2 extensions */
			uint32_t	feature_SS_supported				: 1;	/* Self Snoop */
			uint32_t	feature_HTT_supported			: 1;	/* Hyper-Threading Technology: Max APIC IDs reserved field is Valid */
			uint32_t	feature_TM_supported				: 1;	/* The processor implements the thermal monitor automatic thermal control */
			uint32_t	feature_PBE_supported			: 1;	/* Pending Break Enable (PBE) */
		};
		uint32_t		features_information_mask_1;
	};

} __arch_x86_CPUID_features_info_t;

#endif /* !__ASSEMBLY__ */

/* Features in %ecx for level 1 */
#define __arch_x86_CPUID_bit_SSE3				0x00000001
#define __arch_x86_CPUID_bit_PCLMULQDQ			0x00000002
#define __arch_x86_CPUID_bit_DTES64				0x00000004
#define __arch_x86_CPUID_bit_MONITOR			0x00000008
#define __arch_x86_CPUID_bit_DSCPL				0x00000010
#define __arch_x86_CPUID_bit_VMX					0x00000020
#define __arch_x86_CPUID_bit_SMX					0x00000040
#define __arch_x86_CPUID_bit_EIST				0x00000080
#define __arch_x86_CPUID_bit_TM2					0x00000100
#define __arch_x86_CPUID_bit_SSSE3				0x00000200
#define __arch_x86_CPUID_bit_CTX_ID				0x00000400
#define __arch_x86_CPUID_bit_SDBG				0x00000800
#define __arch_x86_CPUID_bit_FMA					0x00001000
#define __arch_x86_CPUID_bit_CMPXCHG16B		0x00002000
#define __arch_x86_CPUID_bit_xTPR				0x00004000
#define __arch_x86_CPUID_bit_PDCM				0x00008000
#define __arch_x86_CPUID_bit_PCID				0x00020000
#define __arch_x86_CPUID_bit_DCA					0x00040000
#define __arch_x86_CPUID_bit_SSE4_1				0x00080000
#define __arch_x86_CPUID_bit_SSE4_2				0x00100000
#define __arch_x86_CPUID_bit_x2APIC				0x00200000
#define __arch_x86_CPUID_bit_MOVBE				0x00400000
#define __arch_x86_CPUID_bit_POPCNT				0x00800000
#define __arch_x86_CPUID_bit_TSCDeadline		0x01000000
#define __arch_x86_CPUID_bit_AESNI				0x02000000
#define __arch_x86_CPUID_bit_XSAVE				0x04000000
#define __arch_x86_CPUID_bit_OSXSAVE			0x08000000
#define __arch_x86_CPUID_bit_AVX					0x10000000
#define __arch_x86_CPUID_bit_F16C				0x20000000
#define __arch_x86_CPUID_bit_RDRAND				0x40000000

/* Features	in %edx for level 1 */
#define __arch_x86_CPUID_bit_FPU			0x00000001
#define __arch_x86_CPUID_bit_VME			0x00000002
#define __arch_x86_CPUID_bit_DE			0x00000004
#define __arch_x86_CPUID_bit_PSE			0x00000008
#define __arch_x86_CPUID_bit_TSC			0x00000010
#define __arch_x86_CPUID_bit_MSR			0x00000020
#define __arch_x86_CPUID_bit_PAE			0x00000040
#define __arch_x86_CPUID_bit_MCE			0x00000080
#define __arch_x86_CPUID_bit_CX8			0x00000100
#define __arch_x86_CPUID_bit_APIC		0x00000200
#define __arch_x86_CPUID_bit_SEP			0x00000800
#define __arch_x86_CPUID_bit_MTRR		0x00001000
#define __arch_x86_CPUID_bit_PGE			0x00002000
#define __arch_x86_CPUID_bit_MCA			0x00004000
#define __arch_x86_CPUID_bit_CMOV		0x00008000
#define __arch_x86_CPUID_bit_PAT			0x00010000
#define __arch_x86_CPUID_bit_PSE36		0x00020000
#define __arch_x86_CPUID_bit_PSN			0x00040000
#define __arch_x86_CPUID_bit_CLFLUSH	0x00080000
#define __arch_x86_CPUID_bit_DS			0x00200000
#define __arch_x86_CPUID_bit_ACPI		0x00400000
#define __arch_x86_CPUID_bit_MMX			0x00800000
#define __arch_x86_CPUID_bit_FXSR		0x01000000
#define __arch_x86_CPUID_bit_FXSAVE		__arch_x86_CPUID_bit_FXSR
#define __arch_x86_CPUID_bit_SSE			0x02000000
#define __arch_x86_CPUID_bit_SSE2		0x04000000
#define __arch_x86_CPUID_bit_SS			0x08000000
#define __arch_x86_CPUID_bit_HTT			0x10000000
#define __arch_x86_CPUID_bit_TM			0x20000000
#define __arch_x86_CPUID_bit_PBE			0x80000000

/* Features in %ebx for level 7 sub-leaf 0 */
#define __arch_x86_CPUID_bit_FSGSBASE    0x00000001
#define __arch_x86_CPUID_bit_SMEP        0x00000080
#define __arch_x86_CPUID_bit_ENH_MOVSB   0x00000200

#ifndef __ASSEMBLY__

/* Cache and TLB Information leaf 02h (__arch_x86_CPUID_leaf_Cache_and_TLB) */
typedef struct __arch_x86_CPUID_cache_and_tlb_info {

	union {
		struct {
			uint32_t	cache_and_tlb_info_0;
			uint32_t	cache_and_tlb_info_1;
			uint32_t	cache_and_tlb_info_2;
			uint32_t	cache_and_tlb_info_3;
		};
		uint8_t		descriptor_bytes	[16];
	};

} __arch_x86_CPUID_cache_and_tlb_info_t;

/* Cache and TLB Information leaf 02h (__arch_x86_CPUID_leaf_Cache_and_TLB) */
typedef struct __arch_x86_CPUID_cache_information {

	__arch_x86_cache_type_t		ci_type;

	unsigned char					ci_descriptor_index;
	unsigned char					ci_associativity;
	unsigned short					ci_line_size;
	size_t							ci_total_size;

	const char					*	ci_text_description;

} __arch_x86_CPUID_cache_information_t;

/* Cache and TLB Information leaf 02h (__arch_x86_CPUID_leaf_Cache_and_TLB) */
typedef struct __arch_x86_CPUID_tlb_information {

	__arch_x86_tlb_type_t	ti_type;

	unsigned char				ti_descriptor_index;
	unsigned char				ti_associativity;
	size_t						ti_page_size;
	unsigned short				ti_nr_entries;

	const char				*	ti_text_description;

} __arch_x86_CPUID_tlb_information_t;

/* CPU Prefetch Information leaf 02h (__arch_x86_CPUID_leaf_Cache_and_TLB) */
typedef enum __arch_x86_CPUID_prefetch_information {
	__arch_x86_CPUID_prefetch_64bytes	= 0xf0,
	__arch_x86_CPUID_prefetch_128bytes	= 0xf1,
} __arch_x86_CPUID_prefetch_information_t;

/* Processor Serial Number (PSN) leaf 03h (__arch_x86_CPUID_leaf_Processor_Serial_Number) */
typedef struct __arch_x86_CPUID_processor_serial_number {
	uint32_t	psn_Serial_Number	[32];	/* 96bit processor serial number */
} __arch_x86_CPUID_processor_serial_number_t;

/* Deterministic Cache Parameters leaf 04h (__arch_x86_CPUID_leaf_Deterministic_Cache_Params) */
typedef struct __arch_x86_CPUID_deterministic_cache_parameters {
	uint32_t	cache_type						: 5;		/* Cache Type Field - EAX[4:0] */
	uint32_t	cache_level						: 3;		/* Cache Level - EAX[7:5] */
	uint32_t	self_init						: 1;		/* Self Initializing cache level (does not need SW initialization) - EAX[8] */
	uint32_t	is_fully_associative			: 1;		/* Fully Associative cache - EAX[9] */
	uint32_t	nr_logical_processor_ids	: 12;		/* Maximum no. of addressable IDs for logical CPUs sharing the cache - EAX[25:14] */
	uint32_t	nr_processor_core_ids		: 12;		/* Maximum no. of addressable IDs for CPU cores in the physical package - EAX[26:31] */
	uint32_t	line_size						: 12;		/* L = System Coherency Line Size - EBX[11:0] */
	uint32_t	nr_partitions					: 12;		/* P = Physical Line partitions - EBX[21:12] */
	uint32_t	associativity					: 10;		/* W = Ways of associativity - EBX[31:22] */
	uint32_t	nr_sets;										/* S = Number of Sets - ECX[31:0] */
	uint32_t	writeback_invalidate			: 1;		/* Write-Back Invalidate/Invalidate - EDX[0] */
	uint32_t	inclusiveness					: 1;		/* Cache Inclusiveness - EDX[1] */
	uint32_t	complex_cache_indexing		: 1;		/* Complex Cache Indexing - EDX[2] */
} __arch_x86_CPUID_deterministic_cache_parameters_t;

typedef enum __arch_x86_CPUID_dcp_cache_type {
	__arch_x86_CPUID_dca_Cache_NA				= 0,
	__arch_x86_CPUID_dca_Data_Cache			= 1,
	__arch_x86_CPUID_dca_Instuction_Cache	= 2,
	__arch_x86_CPUID_dca_Unified_Cache		= 3,	/* a.k.a Shared Cache */
} __arch_x86_CPUID_dcp_cache_type_t;

typedef enum __arch_x86_CPUID_dcp_cache_level {
	__arch_x86_CPUID_dca_Cache_L1			= 1,
	__arch_x86_CPUID_dca_Cache_L2			= 2,
	__arch_x86_CPUID_dca_Cache_L3			= 3,
} __arch_x86_CPUID_dcp_cache_level_t;

/* MONITOR and MWAIT instructions parameters leaf 05h (__arch_x86_CPUID_leaf_MONITOR_MWAIT) */
typedef struct __arch_x86_CPUID_MONITOR_MWAIT_parameters {
	uint32_t	monitor_smallest_linesize	: 16;		/* Cache Type Field - EAX[4:0] */
	uint32_t	monitor_largest_linesize	: 16;		/* Cache Type Field - EAX[4:0] */
	uint32_t	extensions_enum_supported	: 1;
	uint32_t	intr_breakevent_support		: 1;		/* Self Initializing cache level (does not need SW initialization) - EAX[8] */
	uint32_t	nr_sub_c0_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c1_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c2_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c3_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c4_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c5_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c6_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
	uint32_t	nr_sub_c7_states				: 4;		/* Number of C0 procesor-specific sub C-states supported using MWAIT */
} __arch_x86_CPUID_MONITOR_MWAIT_parameters_t;

/* Thermal and Power Management leaf 06h (__arch_x86_CPUID_leaf_Thermal_and_Power) */
typedef struct __arch_x86_CPUID_thermal_power_info {
	uint8_t	digital_temperature_supported	: 1;	/* Digital temperature sensor is supported if set */
	uint8_t	turbo_boost_available			: 1;	/* Intel(R) Turbo Boost Technology Available */
	uint8_t	arat_supported						: 1;	/* ARAT. APIC-Timer-always-running feature is supported if set */
	uint8_t	pln_supported						: 1;	/* ECMD. Clock modulation duty cycle extension is supported if set */
	uint8_t	ecmd_supported						: 1;	/* PTM. Package thermal management is supported if set */
	uint8_t	ptm_supported						: 1;	/* HWP. HWP base registers (IA32_PM_ENABLE[bit 0], IA32_HWP_CAPABILITIES */
	uint8_t	hwp_supported						: 1;	/* HWP_Notification. IA32_HWP_INTERRUPT MSR is supported if set */
	uint8_t	hwp_notification					: 1;	/* HWP_Activity_Window. IA32_HWP_REQUEST[bits 41:32] is supported if set */
	uint8_t	hwp_activity_window				: 1;	/* HWP_Energy_Performance_Preference. IA32_HWP_REQUEST[bits 31:24] is supported if set */
	uint8_t	hwp_energy_performance_pref	: 1;	/* HWP_Package_Level_Request. IA32_HWP_REQUEST_PKG MSR is supported if set */
	uint8_t	hwp_package_level_req			: 1;
	uint8_t	hdc_supported						: 1;
	uint8_t	num_dts_intr_threshold			: 4;	/* Number of Interrupt Thresholds in Digital Thermal Sensor */
	uint8_t	hw_coordination_feedback		: 1;	/* Hardware Coordination Feedback Capability */
	uint8_t	performance_energy_bias			: 1;	/* The processor supports performance-energy bias preference */
} __arch_x86_CPUID_thermal_power_info_t;

/* Structured Extended Feature Flags Enumeration leaf 07h (__arch_x86_CPUID_leaf_Extended_Features) */
typedef struct __arch_x86_CPUID_extended_features {
	/* Extended Features: EAX=7, ECX=0 */
	uint32_t	max_function_number;
	uint32_t	fsgsbase												: 1;	/* FSGSBASE: Supports RDFSBASE/RDGSBASE/WRFSBASE/WRGSBASE if set */
	uint32_t	feature_tsc_adjust_msr							: 1;	/* IA32_TSC_ADJUST MSR is supported if set */
	uint32_t	feature_sgx_supported							: 1;	/* SGX: Supports Intel(R) Software Guard Extensions */
	uint32_t	feature_bmi_supported							: 1;	/* Bit Manipulation Instructions (BMI) */
	uint32_t	feature_hle_supported							: 1;	/* TSX Hardware Lock Elision (HLE) */
	uint32_t	feature_avx2_supported							: 1;	/* Advanced Vector eXtensions 2 (AVX-2) support if set */
	uint32_t	fdp_exceptn_only									: 1;	/* FPU Data Pointer updated only on x87 exceptions if set */
	uint32_t	feature_smep_supported							: 1;	/* Supports Supervisor-Mode Execution Prevention (SMEP) if set */
	uint32_t	feature_bmi2_supported							: 1;	/* Bit Manipulation Instructions 2 (BMI2) */
	uint32_t	feature_erep_movsb_supported					: 1;	/* Supports Enhanced REP MOVSB/STOSB if set */
	uint32_t	feature_invpcid_supported						: 1;	/* INVPCID: INVPCID instruction for software that manages process-context IDs. */
	uint32_t	feature_rtm_supported							: 1;	/* TSX Restricted Transactional Memory (RTM) */
	uint32_t	feature_rdt_m_supported							: 1;	/* RDT: Supports Intel(R) Resource Director Technology (RDT) Monitoring if set */
	uint32_t	fpu_deprecated_cs_ds								: 1;	/* Deprecates FPU CS and FPU DS values if set */
	uint32_t	feature_mpx_supported							: 1;	/* Supports Intel(R) Memory Protection Extensions (MPX) */
	uint32_t	feature_rdt_a_supported							: 1;	/* Supports Intel(R) Resource Director Technology (RDT) Allocation */
	uint32_t	feature_avx512f_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) foundation support if set */
	uint32_t	feature_avx512dq_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) doubleword and quadword support if set */
	uint32_t	feature_rdseed_supported						: 1;	/* RDSEED instruction is available */
	uint32_t	feature_adx_supported							: 1;	/* Intel ADX (Multi-Precision Add-Carry Instruction Extensions) */
	uint32_t	feature_smap_supported							: 1;	/* Supervisor-Mode Access Prevention (SMAP) (and the CLAC/STAC instructions) if set */
	uint32_t	feature_avx512ifma_supported					: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Integer Fused Multiply-Add Instructions */
	uint32_t	feature_clflushopt_supported					: 1;	/* CLFLUSHOPT instruction is available */
	uint32_t	feature_clwb_supported							: 1;	/* CLWB instruction is available */
	uint32_t	intel_proc_trace_supported						: 1;	/* Intel(R) Processor Trace */
	uint32_t	feature_avx512pf_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Prefetch Instructions */
	uint32_t	feature_avx512er_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Exponential and Reciprocal Instructions */
	uint32_t	feature_avx512cd_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Conflict Detection Instructions */
	uint32_t	feature_sha_supported							: 1;	/* Supports Intel(R) Secure Hash Algorithm (SHA) Extensions if set */
	uint32_t	feature_avx512bw_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Byte and Word Instructions */
	uint32_t	feature_avx512vl_supported						: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Vector Length Extension */
	uint32_t	feature_prefetchwt1_supported					: 1;	/* PREFETCHWT1 instruction is available */
	uint32_t	feature_avx512vbmi_supported					: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Vector Bit Manipulation Instructions */
	uint32_t	feature_umip_supported							: 1;	/* UMIP: Supports user-mode instruction prevention (UMIP) if set */
	uint32_t	feature_pku_supported							: 1;	/* PKU: Supports protection keys for user-mode pages if set */
	uint32_t	feature_ospke_supported							: 1;	/* OS has set CR4.PKE to enable protection keys (and the RDPKRU/WRPKRU instructions) */
	uint32_t	feature_waitpkg_supported						: 1;	/* Timed pause and user-level monitor/wait instructions (TPAUSE, UMONITOR, UMWAIT) */
	uint32_t	feature_avx512vbmi2_supported					: 1;	/* Advanced Vector eXtensions 512 (AVX-512) Vector Bit Manipulation Instructions 2 */
	uint32_t	feature_cet_ss_shstk_supported				: 1;	/* Control flow enforcement (CET): shadow stack (SHSTK) */
	uint32_t	feature_gfni_supported							: 1;	/* Galois Field instructions */
	uint32_t	feature_vaes_supported							: 1;	/* Vector AES instruction set (VEX-256/EVEX) */
	uint32_t	feature_vpclmulqdq_supported					: 1;	/* CLMUL instruction set (VEX-256/EVEX) */
	uint32_t	feature_avx512vnni_supported					: 1;	/* AVX-512 Vector Neural Network Instructions */
	uint32_t	feature_avx512bitalg_supported				: 1;	/* AVX-512 BITALG instructions */
	uint32_t	feature_tme_en_supported						: 1;	/* Total Memory Encryption (TME) MSRs available */
	uint32_t	feature_avx512vpopcntdq_supported			: 1;	/* AVX-512 Vector Population Count Double and Quad-word */
	uint32_t	feature_fzm_supported							: 1;	/* */
	uint32_t	feature_la57_supported							: 1;	/* 5-level paging (57 address bits) */
	uint32_t	mawau64bit_value									: 5;	/* The value of MAWAU used by the BNDLDX and BNDSTX instructions in 64-bit mode */
	uint32_t	feature_rdpid_supported							: 1;	/* The Read Processor ID (RDPID) instruction is available */
	uint32_t	feature_kl_supported								: 1;	/* AES Key Locker */
	uint32_t	feature_buslock_detect_supported				: 1;	/* Bus lock debug exceptions */
	uint32_t	feature_cldemote_supported						: 1;	/* CLDEMOTE (Cache line demote) instruction */
	uint32_t	feature_mprr_supported							: 1;	/* */
	uint32_t	feature_movdiri_supported						: 1;	/* MOVDIRI instruction */
	uint32_t	feature_movdiri64b_supported					: 1;	/* MOVDIR64B (64-byte direct store) instruction */
	uint32_t	feature_enqcmd_supported						: 1;	/* Enqueue Stores and EMQCMD/EMQCMDS instructions */
	uint32_t	feature_sgx_lc_supported						: 1;	/* Supports SGX Launch Configuration if set */
	uint32_t	feature_pks_supported							: 1;	/* Supports Protection keys for supervisor-mode pages */
	uint32_t	feature_sgx_tem_supported						: 1;	/* */
	uint32_t	feature_sgx_keys_supported						: 1;	/* Attestation Services for Intel SGX */
	uint32_t	feature_avx512_4vnniw_supported				: 1;	/* AVX-512 4-register Neural Network Instructions */
	uint32_t	feature_avx512_4fmaps_supported				: 1;	/* AVX-512 4-register Multiply Accumulation Single precision */
	uint32_t	feature_fsrm_supported							: 1;	/* Fast Short REP MOVSB */
	uint32_t	feature_uintr_supported							: 1;	/* User Inter-processor Interrupts */
	uint32_t	feature_avx512vp2intersect_supported		: 1;	/* AVX-512 vector intersection instructions on 32/64-bit integers */
	uint32_t	feature_srbds_ctrl_supported					: 1;	/* Special Register Buffer Data Sampling Mitigations */
	uint32_t	feature_md_clear_supported						: 1;	/* VERW instruction clears CPU buffers */
	uint32_t	feature_rtm_always_abort_supported			: 1;	/* All TSX transactions are aborted */
	uint32_t	feature_tsx_force_abort_supported			: 1;	/* TSX_FORCE_ABORT MSR is available */
	uint32_t	feature_serialize_supported					: 1;	/* SERIALIZE instruction */
	uint32_t	feature_hybrid_supported						: 1;	/* Mixture of CPU types in processor topology (eg. Alder Lake) */
	uint32_t	feature_tsxldtrk_supported						: 1;	/* TSX load address tracking suspend/resume instructions (TSUSLDTRK and TRESLDTRK) */
	uint32_t	feature_pconfig_supported						: 1;	/* Platform configuration (Memory Encryption Technologies Instructions) */
	uint32_t	feature_lbr_supported							: 1;	/* Architectural Last Branch Records */
	uint32_t	feature_cet_ibt_supported						: 1;	/* Control flow enforcement (CET): indirect branch tracking */
	uint32_t	feature_amx_bf16_supported						: 1;	/* AMX tile computation on bfloat16 numbers */
	uint32_t	feature_avx512fp16_supported					: 1;	/* AVX-512 half-precision floating-point arithmetic instructions */
	uint32_t	feature_amx_tile_supported						: 1;	/* AMX tile load/store instructions */
	uint32_t	feature_amx_int8_supported						: 1;	/* AMX tile computation on 8-bit integers */
	uint32_t	feature_ibrs_supported							: 1;	/* Speculation Control, part of Indirect Branch Control (IBC): */
																				/*	Indirect Branch Restricted Speculation (IBRS) and Indirect Branch Prediction Barrier */
	uint32_t	feature_stibp_supported							: 1;	/* Single Thread Indirect Branch Predictor, part of IBC */
	uint32_t	feature_L1D_FLUSH_supported					: 1;	/* IA32_FLUSH_CMD MSR */
	uint32_t	feature_ia32_arch_capabilities_supported	: 1;	/* IA32_ARCH_CAPABILITIES MSR (lists speculative side channel mitigations */
	uint32_t	feature_ia32_core_capabilities_supported	: 1;	/* IA32_CORE_CAPABILITIES MSR (lists model-specific core capabilities) */
	uint32_t	feature_ssbd_supported							: 1;	/* Speculative Store Bypass Disable as mitigation for Speculative Store Bypass (IA32_SPEC_CTRL) */
	/* Extended Features: EAX=7, ECX=1 */
	uint32_t	feature_sha512_supported						: 1;	/* SHA-512 extensions */
	uint32_t	feature_sm3_supported							: 1;	/* SM3 hash extensions */
	uint32_t	feature_sm4_supported							: 1;	/* SM4 cipher extensions */
	uint32_t	feature_raoint_supported						: 1;	/* Remote Atomic Operations on integers: AADD, AAND, AOR, AXOR instructions */
	uint32_t	feature_avx_vnni_supported						: 1;	/* AVX Vector Neural Network Instructions (VNNI) (VEX encoded) */
	uint32_t	feature_avx512bf16_supported					: 1;	/* AVX-512 instructions for bfloat16 numbers */
	uint32_t	feature_lass_supported							: 1;	/* Linear Address Space Separation (CR4 bit 27) */
	uint32_t	feature_cmpccxadd_supported					: 1;	/* CMPccXADD instructions */
	uint32_t	feature_archperfmonext_supported				: 1;	/* Architectural Performance Monitoring Extended Leaf (EAX=23h) */
	uint32_t	feature_dedup_supported							: 1;	/* */
	uint32_t	feature_fzrm_supported							: 1;	/* Fast zero-length REP MOVSB */
	uint32_t	feature_fsrs_supported							: 1;	/* Fast short REP STOSB */
	uint32_t	feature_rsrcs_supported							: 1;	/* Fast short REP CMPSB and REP SCASB */
	uint32_t	feature_fred_supported							: 1;	/* Flexible Return and Event Delivery */
	uint32_t	feature_lkgs_supported							: 1;	/* LKGS Instruction */
	uint32_t	feature_wrmsrns_supported						: 1;	/* WRMSRNS instruction (non-serializing write to MSRs) */
	uint32_t	feature_amx_fp16_supported						: 1;	/* AMX instructions for FP16 numbers */
	uint32_t	feature_hreset_supported						: 1;	/* HRESET instruction, IA32_HRESET_ENABLE (17DAh) MSR, and Processor History Reset Leaf (EAX=20h) */
	uint32_t	feature_avx_ifma_supported						: 1;	/* AVX IFMA instructions */
	uint32_t	feature_lam_supported							: 1;	/* Linear Address Masking */
	uint32_t	feature_msrlist_supported						: 1;	/* RDMSRLIST and WRMSRLIST instructions, and the IA32_BARRIER (02Fh) MSR */
	uint32_t	feature_IA32_PPIN_CTL_supported				: 1;	/* Intel PPIN (Protected Processor Inventory Number): IA32_PPIN_CTL (04Eh) and IA32_PPIN (04Fh) MSRs */
	uint32_t	feature_pbndkb_supported						: 1;	/* Total Storage Encryption: PBNDKB instruction and TSE_CAPABILITY (9F1h) MSR */
	uint32_t	feature_avx_vnni_int8_supported				: 1;	/* AVX VNNI INT8 instructions */
	uint32_t	feature_avx_ne_convert_supported				: 1;	/* AVX no-exception FP conversion instructions (bfloat16↔FP32 and FP16→FP32) */
	uint32_t	feature_amx_complex_supported					: 1;	/* AMX support for "complex" tiles (TCMMIMFP16PS and TCMMRLFP16PS) */
	uint32_t	feature_avx_vnni_int16_supported				: 1;	/* AVX VNNI INT16 instructions */
	uint32_t	feature_prefetchi_supported					: 1;	/* Instruction-cache prefetch instructions (PREFETCHIT0 and PREFETCHIT1) */
	uint32_t	feature_user_msr_supported						: 1;	/* User-mode MSR access instructions (URDMSR and UWRMSR) */
	uint32_t	feature_uiret_uif_from_rflags_supported	: 1;	/* UIRET (User Interrupt Return) */
	uint32_t	feature_cet_sss_supported						: 1;	/* Control-Flow Enforcement (CET) Supervisor Shadow Stacks (SSS) */
	uint32_t	feature_avx10_supported							: 1;	/* AVX10 Converged Vector ISA (see also leaf 24h) */
	uint32_t	feature_apx_f_supported							: 1;	/* Advanced Performance Extensions, Foundation */
	/* Extended Features: EAX=7, ECX=2 */
	uint32_t	feature_psfd_supported							: 1;	/* Fast Store Forwarding Predictor disable supported (SPEC_CTRL (MSR 48h) bit 7) */
	uint32_t	feature_ipred_ctrl_supported					: 1;	/* IPRED_DIS controls supported (SPEC_CTRL bits 3 and 4) */
	uint32_t	feature_rrsba_ctrl_supported					: 1;	/* RRSBA behavior disable supported (SPEC_CTRL bits 5 and 6) */
	uint32_t	feature_ddpd_u_supported						: 1;	/* Data Dependent Prefetcher disable supported (SPEC_CTRL bit 8) */
	uint32_t	feature_bhi_ctrl_supported						: 1;	/* BHI_DIS_S behavior enable supported (SPEC_CTRL bit 10) */
	uint32_t	feature_mcdt_no_supported						: 1;	/* Exhibit MXCSR configuration dependent timing */
	uint32_t	feature_UC_lock_disable_supported			: 1;	/* UC-lock disable feature supported */
} __arch_x86_CPUID_extended_features_t;

/* Direct Cache Access Information leaf 09h (__arch_x86_CPUID_leaf_Direct_Cache_Access) */
typedef struct __arch_x86_CPUID_direct_cache_access_info {
	uint32_t	platform_dca_capability;
} __arch_x86_CPUID_direct_cache_access_info_t;

/* Architecture Performance Monitoring leaf 0Ah (__arch_x86_CPUID_leaf_Performance_Monitor) */
typedef struct __arch_x86_CPUID_arch_performance_monitoring {
	/* Bits 07 - 00: Version ID of architectural performance monitoring.
	 * Bits 15 - 08: Number of general-purpose performance monitoring counter per logical processor.
	 * Bits 23 - 16: Bit width of general-purpose, performance monitoring counter.
	 * Bits 31 - 24: Length of EBX bit vector to enumerate architectural performance monitoring events. */
	uint8_t	version_id;
	uint8_t	num_performance_monitor_counters;
	uint8_t	performance_counter_bitwidth;
	uint8_t	ebx_bitvector_length;
	/* Bit 00: Core cycle event not available if 1.
	 * Bit 01: Instruction retired event not available if 1.
	 * Bit 02: Reference cycles event not available if 1.
	 * Bit 03: Last-level cache reference event not available if 1.
	 * Bit 04: Last-level cache misses event not available if 1.
	 * Bit 05: Branch instruction retired event not available if 1.
	 * Bit 06: Branch mispredict retired event not available if 1. */
	uint8_t	core_cycle_event_avail						: 1;
	uint8_t	instruction_retired_event_avail			: 1;
	uint8_t	reference_cycles_event_avail				: 1;
	uint8_t	last_level_cache_refs_event_avail		: 1;
	uint8_t	last_level_cache_misses_event_avail		: 1;
	uint8_t	branch_instruction_retired_event_avail	: 1;
	uint8_t	branch_mispredict_retired_event_avail	: 1;
	uint8_t	num_performance_counters					: 5;	/* Number of fixed-function performance counters */
	uint8_t	performance_counters_bitwidth;	/* Bit width of fixed-function performance counters (if Version ID > 1) */
} __arch_x86_CPUID_arch_performance_monitoring_t;

typedef enum __arch_x86_CPUID_topology_level_type {
	__arch_x86_CPUID_topology_level_Invalid	= 0,
	__arch_x86_CPUID_topology_level_SMT			= 1,
	__arch_x86_CPUID_topology_level_Core		= 2,
} __arch_x86_CPUID_topology_level_type;

/* Extended Topology Enumeration leaf 0Bh (__arch_x86_CPUID_leaf_Extended_Topology) */
typedef struct __arch_x86_CPUID_extended_topology {
	uint16_t	num_logical_processors;			/* Number of hardware threads */
	uint8_t	level_number;						/* Topology level */
	uint8_t	level_type;							/* 0: Invalid, 1: SMT, 2: Core */
	uint32_t	curr_lcpu_x2APIC_ID;				/* xAPIC ID */
	uint8_t	shift_x2APIC_ID			: 5;
} __arch_x86_CPUID_extended_topology_t;

/* Extended State Enumeration leaf 0Dh main (%ecx=0) (__arch_x86_CPUID_leaf_Extended_State) */
typedef struct __arch_x86_CPUID_extended_state_main {
	uint32_t	xcr0_enabled_maximum_size;			/* Maximum size in bytes into the XSAVE/XRSTOR save area) required by XCR0 */
	uint32_t	xcr0_all_maximum_size;				/* Maximum size in bytes into the XSAVE/XRSTOR save area */
	uint32_t	xcr0_upper_bits_support;			/* The supported bits of the upper 32 bits of XCR0 */
	uint32_t	x87_state						: 1;	/* x87 state supported if set */
	uint32_t	sse_enabled						: 1;	/* SSE state supported if set */
	uint32_t	avx_state						: 1;	/* AVX state supported if set */
	uint32_t	mpx_state						: 2;	/* MPX state supported if set */
	uint32_t	avx512_gate						: 3;	/* AVX-512 state supported if set */
	uint32_t	xss								: 1;	/* IA32_XSS */
	uint32_t	pkru_state						: 1;	/* PKRU state supported if set */
} __arch_x86_CPUID_extended_state_main_t;

/* Extended State Enumeration leaf 0Dh sub (%ecx=1) (__arch_x86_CPUID_leaf_Extended_State) */
typedef struct __arch_x86_CPUID_extended_state_sub1 {
	uint32_t	xsave_enabled_area_size;			/* The size in bytes of the XSAVE area containing all states */
	uint32_t	xss_lower_bits_support;				/* The supported bits of the lower 32 bits of the IA32_XSS MSR */
	uint32_t	xss_upper_bits_support;				/* The supported bits of the upper 32 bits of the IA32_XSS MSR */
	uint32_t	xsaveopt_available			: 1;	/* XSAVEOPT is available */
	uint32_t	xsavec_supported				: 1;	/* Supports XSAVEC and the compacted form of XRSTOR if set */
	uint32_t	xgetbv_supported				: 1;	/* Supports XGETBV with ECX = 1 if set */
	uint32_t	xsaves_xrstors_supported	: 1;	/* Supports XSAVES/XRSTORS and IA32_XSS if set */
} __arch_x86_CPUID_extended_state_sub1_t;

/* Extended State Enumeration leaf 0Dh sub (%ecx=n, n >= 2) (__arch_x86_CPUID_leaf_Extended_State) */
typedef struct __arch_x86_CPUID_extended_state_subn {
	uint32_t	extended_state_size;			/* The size in bytes of the save area for an extended state feature */
	uint32_t	extended_state_offset;		/* The offset in bytes into XSAVE/XRSTOR area of this extended state component */
	uint32_t xss_msr_xcr0			: 1;	/* Supported in the IA32_XSS MSR */
	uint32_t compacted_save_area	: 1;
} __arch_x86_CPUID_extended_state_subn_t;

/* Intel Resource Directory Technology (RDT) Monitoring leaf 0Fh (__arch_x86_CPUID_leaf_RDT_Monitoring) */
typedef struct __arch_x86_CPUID_RDT_monitoring {
	uint32_t	RMID_maximum_range;					/* Maximum range (zero-based) of RMID within this physical processor of all types */
	uint32_t l3_cache_monitor_supported	: 1;	/* Supports L3 Cache Intel RDT Monitoring if set */
} __arch_x86_CPUID_RDT_monitoring_t;

/* Intel RDT Monitoring Capability leaf 0Fh (%ecx=1) (__arch_x86_CPUID_leaf_RDT_Monitoring_Capability) */
typedef struct __arch_x86_CPUID_RDT_monitoring_capability {
	uint32_t	conversion_factor;						/* Conversion factor from reported IA32_QM_CTR value in bytes */
	uint32_t	RMID_maximum_range;						/* Maximum range (zero-based) of RMID of this resource type */
	uint32_t l3_cache_monitor_supported		: 1;	/* Supports L3 occupancy monitoring if set */
	uint32_t l3_total_bandwidth_monitor		: 1;	/* Supports L3 Total Bandwidth monitoring if set */
	uint32_t l3_local_bandwidth_monitor		: 1;	/* Supports L3 Local Bandwidth monitoring if set */
} __arch_x86_CPUID_RDT_monitoring_capability_t;

/* Intel RDT Allocation leaf 10h (__arch_x86_CPUID_leaf_RDT_Allocation) */
typedef struct __arch_x86_CPUID_RDT_allocation {
	uint32_t l3_cache_alloc_tech_supported		: 1;	/* Supports L3 Cache Allocation Technology if set */
	uint32_t l2_cache_alloc_tech_supported		: 1;	/* Supports L2 Cache Allocation Technology if set */
	uint32_t memory_bw_allocation_supported	: 1;	/* Supports Memory Bandwidth Allocation if set */
} __arch_x86_CPUID_RDT_allocation_t;

/* L3 Cache Allocation Technology leaf 10h (%ecx=1) (__arch_x86_CPUID_leaf_L3_Cache_Alloc_Technology) */
typedef struct __arch_x86_CPUID_l3_cache_allocation_technology {
	uint32_t	isolation_contention_map;				/* Map of isolation/contention of allocation units */
	uint32_t	capacity_bitmask_length			: 5;	/* Length of the capacity bitmask for this ResID minus 1 */
	uint32_t code_data_prio_tech_supported	: 1;	/* Code and Data Prioritization Technology supported if set */
	uint32_t highest_COS_number				: 16;	/* Highest COS number supported for this ResID */
} __arch_x86_CPUID_l3_cache_allocation_technology_t;

/* L2 Cache Allocation Technology leaf 10h (%ecx=2) (__arch_x86_CPUID_leaf_L2_Cache_Alloc_Technology) */
typedef struct __arch_x86_CPUID_l2_cache_allocation_technology {
	uint32_t	isolation_contention_map;			/* Map of isolation/contention of allocation units */
	uint32_t	capacity_bitmask_length		: 5;	/* Length of the capacity bitmask for this ResID minus 1 */
	uint32_t code_data_prio_tech_supported	: 1;	/* Code and Data Prioritization Technology supported if set */
	uint32_t highest_COS_number			: 16;	/* Highest COS number supported for this ResID */
} __arch_x86_CPUID_l2_cache_allocation_technology_t;

/* Memory Bandwidth Allocation leaf 10h (%ecx=3) (__arch_x86_CPUID_leaf_Memory_Bandwidth_Alloc) */
typedef struct __arch_x86_CPUID_memory_bandwidth_allocation {
	uint32_t	maximum_MBA_value		: 12;	/* The maximum MBA throttling value supported for the corresponding ResID */
	uint32_t	linear_delay_value	: 1;	/* Whether the response of the delay values is linear */
	uint32_t highest_COS_number	: 16;	/* Highest COS number supported for this ResID */
} __arch_x86_CPUID_memory_bandwidth_allocation_t;

/* Intel Safe Guard eXtensions (SGX) Capability leaf 12h (__arch_x86_CPUID_leaf_SGX_Capability) */
typedef struct __arch_x86_CPUID_SGX_capability {
	uint32_t	max_enclave_size_non64b	: 8;	/* The maximum supported enclave size in non-64-bit mode is 2^(EDX[7:0]) */
	uint32_t max_enclave_size_64b		: 8;	/* The maximum supported enclave size in 64-bit mode is 2^(EDX[15:8]) */
	uint32_t SGX1_functions_support	: 1;	/* Intel SGX supports the collection of SGX1 leaf functions if set */
	uint32_t SGX2_functions_support	: 1;	/* Intel SGX supports the collection of SGX2 leaf functions if set */
	uint32_t extended_SGX_features;			/* Bit vector of supported extended SGX features */
} __arch_x86_CPUID_SGX_capability_t;

/* Intel Safe Guard eXtensions (SGX) Attribute leaf 12h (%ecx=1) (__arch_x86_CPUID_leaf_SGX_Attributes) */
typedef struct __arch_x86_CPUID_SGX_attribute {
	uint32_t	ECREATE_SECS_ATTRIBUTES_31_0;		/* the valid bits of SECS.ATTRIBUTES[31:0] that software can set with ECREATE */
	uint32_t	ECREATE_SECS_ATTRIBUTES_63_32;	/* the valid bits of SECS.ATTRIBUTES[63:32] that software can set with ECREATE */
	uint32_t	ECREATE_SECS_ATTRIBUTES_95_64;	/* the valid bits of SECS.ATTRIBUTES[95:64] that software can set with ECREATE */
	uint32_t	ECREATE_SECS_ATTRIBUTES_127_96;	/* the valid bits of SECS.ATTRIBUTES[127:96] that software can set with ECREATE */
} __arch_x86_CPUID_SGX_attribute_t;

/* Intel Safe Guard eXtensions (SGX) Enclave Page Cache (EPC) leaf 12h (%ecx=2) (__arch_x86_CPUID_leaf_SGX_EPC) */
typedef struct __arch_x86_CPUID_SGX_EPC {
	uint32_t	subleaf_type	: 4;
} __arch_x86_CPUID_SGX_EPC_t;

/* Intel Processor Trace Enumeration leaf 14h (__arch_x86_CPUID_leaf_Processor_Trace) */
typedef struct __arch_x86_CPUID_processor_trace_main {
	uint32_t	maximum_subleaf_supported;	/* the maximum sub-leaf supported in leaf 14H */
	uint32_t RTIT_CTL_and_CR3_MATCH_accessible		: 1;	/* IA32_RTIT_CTL.CR3 and IA32_RTIT_CR3_MATCH MSR are accessible */
	uint32_t PSB_Config_Cycle_Accurate_Mode_support	: 1;	/* Configurable PSB and Cycle-Accurate Mode support */
	uint32_t IPf_TraceStop_PT_MSRs_preserve_support	: 1;	/* IP Filtering, TraceStop filtering, Intel PT MSRs preserved */
	uint32_t MTC_timing_packet_COFI_packets			: 1;	/* MTC timing packet and suppression of COFI-based packets support */
	uint32_t PTWRITE_support								: 1;	/* PTWRITE support */
	uint32_t Power_Event_Trace_support					: 1;	/* Power Event Trace support */
	uint32_t Tracing_with_ToPA_support					: 1;	/* Tracing can be enabled with IA32_RTIT_CTL.ToPA = 1 */
	uint32_t ToPA_tables_any_support						: 1;	/* ToPA tables can hold any number of output entries, up to the maximum */
	uint32_t Single_Range_Output_support				: 1;	/* Single-Range Output scheme support */
	uint32_t	Trace_Transport_Output_support			: 1;	/* Output to Trace Transport subsystem support */
	uint32_t IP_payloads_have_LIP_values				: 1;	/* generated packets which contain IP payloads have LIP values */
} __arch_x86_CPUID_processor_trace_main_t;

/* Intel Processor Trace Enumeration leaf 14h (%ecx=1) (__arch_x86_CPUID_leaf_Processor_Trace) */
typedef struct __arch_x86_CPUID_processor_trace_sub {
	uint32_t	nr_Address_Ranges						: 3;	/* Number of configurable Address Ranges for filtering */
	uint32_t	MTC_period_encodings_bitmap		: 16;	/* Bitmap of supported MTC period encodings */
	uint32_t	Cycle_Threshold_encodings_bitmap	: 16;	/* Bitmap of supported Cycle Threshold value encodings */
	uint32_t Config_PSB_freq_encodings_bitmap	: 16;	/* Bitmap of supported Configurable PSB frequency encodings */
} __arch_x86_CPUID_processor_trace_sub_t;

/* Timestamp Counter and Nominal Core Crystal Clock Information leaf 15h (__arch_x86_CPUID_leaf_Timestamp_and_CoreClk) */
/* TSC frequency = core_clock_freq * tsc_clock_numerator / tsc_clock_denominator
 * ---
 * NOTE from "Intel 64 and IA32 Architecture Software Developer Manual - Volume 2":
 * Data is returned from this interface in accordance with the processor's specification and does not reflect
 * actual values. Suitable use of this data includes the display of processor information in like manner to the
 * processor brand string and for determining the appropriate range to use when displaying processor
 * information e.g. frequency history graphs. The returned information should not be used for any other
 * purpose as the returned information does not accurately correlate to information / counters returned by
 * other processor interfaces. */
typedef struct __arch_x86_CPUID_timestamp_clock_info {
	uint32_t	tsc_clock_denominator;
	uint32_t	tsc_clock_numerator;
	uint32_t	core_clock_frequency_Hz;
} __arch_x86_CPUID_timestamp_clock_info_t;

/* Processor Frequency Information leaf 16h (__arch_x86_CPUID_leaf_Processor_Frequency) */
typedef struct __arch_x86_CPUID_frequency_info {
	uint32_t	base_frequency_MHz;				/* Processor Base Frequency (in MHz) */
	uint32_t	maximum_frequency_MHz;			/* Maximum Frequency (in MHz) */
	uint32_t	bus_reference_frequency_MHz;	/* Bus (Reference) Frequency (in MHz) */
} __arch_x86_CPUID_frequency_info_t;

/* System-On-Chip Vendor Attribute Enumeration Main leaf 17h (%ecx=0) (__arch_x86_CPUID_leaf_SoC_Vendor_Attribute) */
typedef struct __arch_x86_CPUID_soc_vendor_attribute_main {
	uint32_t	max_SOCID_Index;	/* Maximum input value of supported sub-leaf in leaf */
	uint16_t	soc_vendor_id;
	uint8_t	is_vendor_scheme	: 1;
	uint32_t	project_id;			/* A unique number an SOC vendor assigns to its SOC projects */
	uint32_t	stepping_id;		/* A unique number within an SOC project that an SOC vendor assigns */
} __arch_x86_CPUID_soc_vendor_attribute_main_t;

/* System-On-Chip Vendor Attribute Enumeration Sub-leaf leaf 17h (%ecx=1..3) (__arch_x86_CPUID_leaf_SoC_Vendor_Attribute) */
/* The complete SOC Vendor Brand String is constructed by concatenating in ascending order of
 * EAX:EBX:ECX:EDX and from the sub-leaf 1 fragment towards sub-leaf 3. */
typedef struct __arch_x86_CPUID_soc_vendor_attribute_sub {
	union {
		struct {
			uint32_t	soc_vendor_brand_string_0;	/* SOC Vendor Brand String. UTF-8 encoded string */
			uint32_t	soc_vendor_brand_string_1;	/* SOC Vendor Brand String. UTF-8 encoded string */
			uint32_t	soc_vendor_brand_string_2;	/* SOC Vendor Brand String. UTF-8 encoded string */
			uint32_t	soc_vendor_brand_string_3;	/* SOC Vendor Brand String. UTF-8 encoded string */
		};
		uint8_t	soc_vendor_brand_string	[16];
	};
} __arch_x86_CPUID_soc_vendor_attribute_sub_t;

/* Extended Function CPUID Information leaf 80000000h (__arch_x86_CPUID_leaf_Ext_CPUID_Function) */
typedef struct __arch_x86_CPUID_extended_information {
	uint32_t	max_extended_CPUID_level;
} __arch_x86_CPUID_extended_information_t;

/* Extended Processor Signature and Features Bits leaf 80000001h (__arch_x86_CPUID_leaf_Ext_Sig_and_Feature) */
typedef struct __arch_x86_CPUID_extended_signature_features {
	uint32_t	ext_processor_signature_features;	/* Extended Processor Signature and Feature Bits */
	uint8_t	LAHF_SAHF				: 1;				/* LAHF/SAHF available in 64-bit mode */
	uint8_t	LZCNT						: 1;				/* LZCNT instruction support */
	uint8_t	PREFETCHW				: 1;				/* PREFETCHW instruction support */
	uint8_t	SYSCALL_SYSRET			: 1;				/* SYSCALL/SYSRET available in 64-bit mode */
	uint8_t	execute_disable_bit	: 1;				/* Execute Disable (NX) Bit available (in page tables) */
	uint8_t	one_gbyte_pages		: 1;				/* 1-GByte pages are available if set */
	uint8_t	rdtscp_tsc_aux			: 1;				/* RDTSCP and IA32_TSC_AUX are available if set */
	uint8_t	x86_64bit_arch			: 1;				/* Intel(R) 64 Architecture available if set */
} __arch_x86_CPUID_extended_signature_features_t;

/* Processor Brand String leaves 80000002/3/4h (__arch_x86_CPUID_leaf_Processor_Brand_String_0/1/2) */
typedef struct __arch_x86_CPUID_processor_brand_string {
	union {
		struct {
			uint32_t	processor_brand_string_0;	/* Processor Brand String / Continued */
			uint32_t	processor_brand_string_1;	/* Processor Brand String Continued */
			uint32_t	processor_brand_string_2;	/* Processor Brand String Continued */
			uint32_t	processor_brand_string_3;	/* Processor Brand String Continued */
		} block[3];
		char			processor_brand_string	[3 * 4 * sizeof(uint32_t)];
	};
} __arch_x86_CPUID_processor_brand_string_t;

/* Linear/Physical Address size leaf 80000008h (__arch_x86_CPUID_leaf_Linear_Phys_Addr_Size) */
typedef struct __arch_x86_CPUID_linear_physical_addr_size_info {
	uint8_t	phys_addr_bitwidth;		/* Number of Physical Address Bits */
	uint8_t	linear_addr_bitwidth;	/* Number of linear Address Bits */
} __arch_x86_CPUID_linear_physical_addr_size_info_t;

#endif /* !__ASSEMBLY__ */

#define __arch_x86_CPUINFO_IDX_MAX_INPUT_VAL			0
#define __arch_x86_CPUINFO_IDX_VENDOR_NAME			(__arch_x86_CPUINFO_IDX_MAX_INPUT_VAL	+ 4)
#define __arch_x86_CPUINFO_IDX_MODEL_NAME				(__arch_x86_CPUINFO_IDX_VENDOR_NAME		+ ARCH_CPUINFO_VENDOR_LEN)

#define __arch_x86_CPUINFO_IDX_PROCESSOR_TYPE		0
#define __arch_x86_CPUINFO_IDX_FAMILY_ID				(__arch_x86_CPUINFO_IDX_PROCESSOR_TYPE	+ 1)
#define __arch_x86_CPUINFO_IDX_MODEL_ID				(__arch_x86_CPUINFO_IDX_FAMILY_ID		+ 1)
#define __arch_x86_CPUINFO_IDX_EXT_FAMILY_ID			(__arch_x86_CPUINFO_IDX_MODEL_ID 		+ 1)
#define __arch_x86_CPUINFO_IDX_EXT_MODEL_ID			(__arch_x86_CPUINFO_IDX_EXT_FAMILY_ID	+ 1)
#define __arch_x86_CPUINFO_IDX_STEPPING_ID			(__arch_x86_CPUINFO_IDX_EXT_MODEL_ID 	+ 1)
#define __arch_x86_CPUINFO_IDX_BRAND_INDEX			(__arch_x86_CPUINFO_IDX_STEPPING_ID		+ 1)

#define __arch_x86_CPUINFO_IDX_CLFLUSH_LINE_SZ		0
#define __arch_x86_CPUINFO_IDX_MAX_LOG_ADDR_IDS		(__arch_x86_CPUINFO_IDX_CLFLUSH_LINE_SZ	+ 1)
#define __arch_x86_CPUINFO_IDX_INITIAL_APIC_ID		(__arch_x86_CPUINFO_IDX_MAX_LOG_ADDR_IDS	+ 1)
#define __arch_x86_CPUINFO_IDX_FEATURES_MASK_0		(__arch_x86_CPUINFO_IDX_CLFLUSH_LINE_SZ	+ 4)
#define __arch_x86_CPUINFO_IDX_FEATURES_MASK_1		(__arch_x86_CPUINFO_IDX_FEATURES_MASK_0	+ 4)

#define __arch_x86_CPUINFO_IDX_BASE_FREQ		0
#define __arch_x86_CPUINFO_IDX_MAX_FREQ		(__arch_x86_CPUINFO_IDX_BASE_FREQ	+ 4)
#define __arch_x86_CPUINFO_IDX_BUS_FREQ		(__arch_x86_CPUINFO_IDX_MAX_FREQ		+ 4)

#ifndef __ASSEMBLY__

typedef enum __x86_CPUID_status_code {
	__x86_Status_X_CPUID_Not_Supported				= 1,	/* CPUID instruction is not supported */
	__x86_Status_X_CPUID_Leaf_Not_Available,				/* Requested CPUID leaf is not available */
	__x86_Status_X_CPUID_Function_Not_Available,			/* Requested CPUID leaf is not available */
} __x86_CPUID_status_code_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern asmlinkage leafcall bool __arch_x86_CPUID_is_supported (void) __asmlinkage __leafcall;
extern asmlinkage leafcall unsigned int __arch_x86_CPUID_max_levels (void) __asmlinkage __leafcall;

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_CPUID
 * Description   : Probe the CPU for idenitifcation information using the CPUID instruction.
 ********************************************************************************************************/

extern asmlinkage leafcall void
	__arch_x86_CPUID (unsigned int function, unsigned int level, __arch_x86_CPUID_information_t* cpuid) __asmlinkage __leafcall;

extern asmlinkage leafcall void __arch_x86_probe_CPUID_basic_information
	(__arch_x86_CPUID_basic_info_t* cpu_basic_info) __asmlinkage __leafcall;

extern asmlinkage leafcall void __arch_x86_probe_CPUID_version_information
	(__arch_x86_CPUID_version_info_t* cpu_ver_info) __asmlinkage __leafcall;

extern asmlinkage leafcall void __arch_x86_probe_CPUID_features_information
	(__arch_x86_CPUID_features_info_t* cpu_features_info) __asmlinkage __leafcall;

extern asmlinkage leafcall void __arch_x86_probe_CPUID_frequency_information
	(__arch_x86_CPUID_frequency_info_t* cpu_frequencies_info) __asmlinkage __leafcall;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                        _                                                    //
 //  |  CPUID leaf probing functions prototype  |                                                   //
 //  V                                          V                                                   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_cache_and_TLB_information
 * Description   : Probe the CPU for the Cache and TLB Information using CPUID functon (leaf) 2h.
 ********************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_cache_and_TLB_information (__arch_x86_CPUID_cache_and_tlb_info_t* cpu_frequencies_info);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_determinisitc_cache_parameters
 * Description   : Probe the CPU for cache information using CPUID leaf 4h.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_determinisitc_cache_parameters
	(__arch_x86_CPUID_deterministic_cache_parameters_t* dcp, unsigned int cache_level);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_thermal_and_power
 * Description   : Probe the CPU for Thermal and Power Management using CPUID leaf 6h.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_thermal_and_power (__arch_x86_CPUID_thermal_power_info_t* thermal_and_power);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_features
 * Description   : Probe the CPU for Structured Extended Feature Flags Enumeration w/ CPUID functon (leaf) 7h
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_features (__arch_x86_CPUID_extended_features_t* ext_features);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_direct_cache_access
 * Description   : Probe the CPU for Direct Cache Access Information using CPUID leaf 9h.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_direct_cache_access (__arch_x86_CPUID_direct_cache_access_info_t* dca_info);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_performance_monitor
 * Description   : Probe the CPU for Architectural Performance Monitoring CPUID leaf Ah.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_performance_monitor (__arch_x86_CPUID_arch_performance_monitoring_t* perf_monitor);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_topology
 * Description   : Probe the CPU for Extended Topology Enumeration using CPUID functon (leaf) Bh.
 ********************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_topology (__arch_x86_CPUID_extended_topology_t* extended_topology, int level);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_state_main
 * Description   : Probe the CPU for Processor Extended State Enumeration Main w/ CPUID leaf Dh and level 0.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_state_main (__arch_x86_CPUID_extended_state_main_t* extended_state);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_state_sub1
 * Description   : Probe the CPU for Processor Extended State Enumeration Sub w/ CPUID leaf Dh and level 1.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_state_sub1 (__arch_x86_CPUID_extended_state_sub1_t* extended_state);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_state_subn
 * Description   : Probe the CPU for Processor Extended State Enumeration Sub w/ CPUID leaf Dh and level n.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_state_subn (__arch_x86_CPUID_extended_state_subn_t* extended_state, int level);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_RDT_monitoring
 * Description   : Probe the CPU for Intel Resource Director Technology (RDT) Monitoring leaf Fh.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_RDT_monitoring (__arch_x86_CPUID_RDT_monitoring_t* rdt_monitoring);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_RDT_monitoring_capability
 * Description   : Probe the CPU for Intel Resource Director Technology (RDT) Monitoring Capability leaf Fh function 1.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_RDT_monitoring_capability (__arch_x86_CPUID_RDT_monitoring_capability_t* rdt_mon_cap);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_RDT_allocation
 * Description   : Probe the CPU for Intel Resource Director Technology (RDT) Allocation leaf 10h function 2.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_RDT_allocation (__arch_x86_CPUID_RDT_allocation_t* rdt_allocation);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_l2_cache_allocation_technology
 * Description   : Probe the CPU for the L2 Cache Allocation Technology leaf 10h function 1.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_l2_cache_allocation_technology
	(__arch_x86_CPUID_l2_cache_allocation_technology_t* l2_cache_tech);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_l3_cache_allocation_technology
 * Description   : Probe the CPU for the L3 Cache Allocation Technology leaf 10h function 2.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_l3_cache_allocation_technology
	(__arch_x86_CPUID_l3_cache_allocation_technology_t* l3_cache_tech);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_memory_bandwith_technology
 * Description   : Probe the CPU for the Memory Bandwidth Technology leaf 10h function 3.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_memory_bandwith_technology (__arch_x86_CPUID_memory_bandwidth_allocation_t* mem_bw_tech);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_SGX_capability
 * Description   : Probe the CPU for the Intel Software Guard eXtensions (SGC) Capability leaf 12h.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_SGX_capability (__arch_x86_CPUID_SGX_capability_t* sgx_capability);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_SGX_attribute
 * Description   : Probe the CPU for the Intel Software Guard eXtensions (SGC) Attribute leaf 12h function 1.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_SGX_attribute (__arch_x86_CPUID_SGX_attribute_t* sgx_attrib);

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_SGX_EPC
 * Description   : Probe the CPU for the Intel Software Guard eXtensions (SGC) Enclave Page Cache (EPC) leaf 12h function 2
 ***************************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_SGX_EPC (__arch_x86_CPUID_SGX_EPC_t* sgx_epc);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_processor_trace_main
 * Description   : Probe the CPU for the Processor Trace leaf 14h.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_processor_main_trace (__arch_x86_CPUID_processor_trace_main_t* processor_trace);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_processor_trace_sub
 * Description   : Probe the CPU for the Processor Trace Sub-leaf 14h function 1.
 **********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_processor_trace_sub (__arch_x86_CPUID_processor_trace_sub_t* processor_trace_sub);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_timestamp_clock_information
 * Description   : Probe the CPU for Time-Stamp Counter and Nominal Core Crystal Clock Information
 *                 using CPUID functon (leaf) 15h
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_timestamp_clock_information (__arch_x86_CPUID_timestamp_clock_info_t* tsc_clock_info);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_soc_vendor_main
 * Description   : Probe the CPU for System-On-Chip Vendor Attribute Enumeration Main using CPUID function
 *                 (leaf) 17h and level 0.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_soc_vendor_main (__arch_x86_CPUID_soc_vendor_attribute_main_t* soc_vendor_main);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_soc_vendor_sub
 * Description   : Probe the CPU for System-On-Chip Vendor Attribute Enumeration Sub using CPUID function
 *                 (leaf) 17h and levels 1-3.
 *************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_SoC_Vendor_Attrib_Not_Available,
};

extern status_t __arch_x86_probe_CPUID_soc_vendor_sub (__arch_x86_CPUID_soc_vendor_attribute_sub_t* soc_vendor_sub, int level);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_information
 * Description   : Probe the CPU for Extended Function CPUID Information w/ CPUID leaf 80000000h.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_information (__arch_x86_CPUID_extended_information_t* ext_info);

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_sig_features
 * Description   : Probe the CPU for Extended Processor Signature and Feature Bits w/ CPUID leaf 80000001h.
 *********************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_extended_sig_features (__arch_x86_CPUID_extended_signature_features_t* extsig_features);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_processor_brand_string
 * Description   : Probe the CPU for Processor Brand String using CPUID leaves 0x80000002/3/4.
 *****************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_processor_brand_string (__arch_x86_CPUID_processor_brand_string_t* pbs);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_linear_physaddr_size
 * Description   : Probe the CPU for Linear/Physical Address Size using CPUID leaf 80000008h.
 *************************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_linear_physaddr_size (__arch_x86_CPUID_linear_physical_addr_size_info_t* physaddr);

static inline bool __arch_x86_CPUID_is_valid_prefetch_information (__arch_x86_CPUID_prefetch_information_t prefetch_info);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_probe_cpu_basic_with_CPUID
 * Description   : Probe the CPU with the CPUID instruction to interrogate fundamental details such
 *                 as the CPU model and vendor names, version and frequency.
 * Notes         : Query the following CPUID leaves:
 *                  . Basic CPUID Information (0)
 *                  . Processor Frequency Information (0x16)
 ****************************************************************************************************/

extern status_t __arch_x86_probe_cpu_basic_with_CPUID
	(__arch_x86_CPUID_basic_info_t* cpu_basic_info, __arch_x86_CPUID_version_info_t* cpu_version_info,
	 __arch_x86_CPUID_features_info_t* cpu_features_info, __arch_x86_CPUID_frequency_info_t* cpu_frequency_info);

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_probe_CPUID_information
 * Description   : Probe the CPU with the CPUID instruction to interrogate complete details as to
 *                 identify all capabilities, features, erratas, etc. of the give CPU @x86cpu.
 ****************************************************************************************************/

extern status_t __arch_x86_probe_CPUID_information (__arch_x86_cpu_CPUID_information_t* x86cpu_info);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                        _                                                    //
 //  |  CPUID leaf parsing functions prototype  |                                                   //
 //  V                                          V                                                   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_parse_cpu_basic_information
 * Description   : Parse a given x86 CPU information block @x86cpu_info and encode the basic details into the
 *                 given x86 CPU @x86cpu.
 ***************************************************************************************************************/

extern status_t __arch_x86_parse_CPUID_basic_information
	(const __arch_x86_CPUID_basic_info_t* cpu_basic_info, const __arch_x86_CPUID_version_info_t* cpu_version_info,
	 const __arch_x86_CPUID_features_info_t* cpu_features_info, const __arch_x86_CPUID_frequency_info_t* cpu_frequency_info,
	 __arch_x86_cpu_t* x86cpu);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_information
 * Description   : Parse a given x86 CPU information block @x86cpu_info and encode the basic details into the
 *                 given x86 CPU @x86cpu.
 ***************************************************************************************************************/

extern status_t __arch_x86_parse_CPUID_information (const __arch_x86_cpu_CPUID_information_t* x86cpu_info, __arch_x86_cpu_t* x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_features_information
 * Description   : Parse a given x86 CPU features information block @features and encode the features information
 *                 into the given x86 CPU @x86cpu.
 *****************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_feature_information			= 1,
	__x86_Status_W_CPUID_features_information_not_available,
};

extern status_t __arch_x86_parse_CPUID_features_information
	(const __arch_x86_CPUID_features_info_t* features, __arch_x86_cpu_t* x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_extended_features_information
 * Description   : Parse a given x86 CPU extended features information block @extended_features and encode the
 *                 information into the given x86 CPU @x86cpu.
 *****************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_extended_feature_information			= 1,
	__x86_Status_W_CPUID_extended_features_information_not_available,
};

extern status_t __arch_x86_parse_CPUID_extended_features_information
	(const __arch_x86_CPUID_extended_features_t* extended_features, __arch_x86_cpu_t* x86cpu);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_cache_information
 * Description   : Parse a given x86 CPU cache information block @cache_and_tlb_info and encode the details
 *                 into the given x86 CPU @x86cpu.
 *************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_cache_information			= 1,
	__x86_Status_W_CPUID_cache_information_not_available,
};

extern status_t __arch_x86_parse_CPUID_cache_information
	(const __arch_x86_CPUID_cache_and_tlb_info_t* cache_tlb_info, const __arch_x86_CPUID_cache_information_t* cache_info_table,
	 unsigned int cache_info_tbl_size, __arch_x86_cpu_t* x86cpu);

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_tlb_information
 * Description   : Parse a given x86 CPU TLB information block @cache_and_tlb_info and encode the details into
 *                 the given x86 CPU @x86cpu.
 ****************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_tlb_information			= 1,
	__x86_Status_W_CPUID_tlb_information_not_available,
};

extern status_t __arch_x86_parse_CPUID_tlb_information
	(const __arch_x86_CPUID_cache_and_tlb_info_t* cache_tlb_info, const __arch_x86_CPUID_tlb_information_t* tlb_info_table,
	 unsigned int tlb_info_tbl_size, __arch_x86_cpu_t* x86cpu);

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_prefetch_information
 * Description   : Parse a given x86 CPU Prefetch information from the Cache and TLB information block @cache_and_tlb_info
 *                 and encode the details into the given x86 CPU @x86cpu.
 ***************************************************************************************************************************/

enum {
	__x86_Status_W_CPUID_prefetch_info_not_available	= 1,
	__x86_Status_X_CPUID_invalid_prefetch_information,
};

extern status_t __arch_x86_parse_CPUID_prefetch_information
	(const __arch_x86_CPUID_cache_and_tlb_info_t* cache_tlb_info, __arch_x86_cpu_t* x86cpu);

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_deterministic_cache_parameters
 * Description   : Parse a given x86 CPU cache information from the Deterministic Cache Parameters @dcp and encode
 *                 the details into the given x86 CPU @x86cpu.
 *******************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_DCA_info_not_available	= 1,
	__x86_Status_X_CPUID_invalid_DCA_information,
	__x86_Status_X_CPUID_invalid_DCA_level,
};

extern status_t __arch_x86_parse_CPUID_deterministic_cache_parameters
	(const __arch_x86_CPUID_deterministic_cache_parameters_t* dcp, __arch_x86_cpu_t* x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_extended_topology
 * Description   : Parse a given x86 CPU Processor Extended Topology @ext_topology information block and encode
 *                 the topology details in the given x86 CPU @x86cpu.
 *****************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_extended_topology_level_type,
	__x86_Status_X_CPUID_invalid_extended_topology_level_number,
};

extern status_t
__arch_x86_parse_CPUID_extended_topology (const __arch_x86_CPUID_extended_topology_t* ext_topology,
														__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_RDT_monitoring
 * Description   : Parse the given CPU Intel Resource Director Technology (RDT) Monitoring information @rdt_monitoring
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_RDT_monitoring (const __arch_x86_CPUID_RDT_monitoring_t* rdt_monitoring,
													__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_RDT_monitoring_capability
 * Description   : Parse the given CPU Intel Resource Director Technology (RDT) Monitoring Capability information
 *                 @rdt_monitoring_cap and ecode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_RDT_monitoring_capability (const __arch_x86_CPUID_RDT_monitoring_capability_t* rdt_monitoring_cap,
																  __arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_RDT_allocation
 * Description   : Parse the given CPU Intel Resource Director Technology (RDT) Allocation information @rdt_allocation
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_RDT_allocation (const __arch_x86_CPUID_RDT_allocation_t* rdt_allocation,
													__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_l2_cache_allocation_technology
 * Description   : Parse the given CPU the L2 Cache Allocation Technology information @l2_cache_tech and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_l2_cache_allocation_technology (const __arch_x86_CPUID_l2_cache_allocation_technology_t* l2_cache_tech,
																		 __arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_l3_cache_allocation_technology
 * Description   : Parse the given CPU the L3 Cache Allocation Technology information @l3_cache_tech and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_l3_cache_allocation_technology (const __arch_x86_CPUID_l3_cache_allocation_technology_t* l3_cache_tech,
																		 __arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_memory_bandwith_technology
 * Description   : Parse the given CPU the Memory Bandwidth Technology information @mem_bw_tech and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_memory_bandwith_technology (const __arch_x86_CPUID_memory_bandwidth_allocation_t* mem_bw_tech,
																	__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_SGX_capability
 * Description   : Parse the given CPU the Intel Software Guard eXtensions (SGC) Capability information @sgx_capability
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_SGX_capability (const __arch_x86_CPUID_SGX_capability_t* sgx_capability,
													__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_SGX_attribute
 * Description   : Parse the given CPU the Intel Software Guard eXtensions (SGC) Attribute information @sgx_attribute
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_SGX_attribute (const __arch_x86_CPUID_SGX_attribute_t* sgx_attribute,
												  __arch_x86_cpu_t* x86cpu);

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_SGX_EPC
 * Description   : Parse the given CPU the Intel Software Guard eXtensions (SGC) Enclave Page Cache (EPC) information
 *                 @sgx_epc encode the information into the given x86 CPU @x86cpu.
 ***************************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_SGX_EPC (const __arch_x86_CPUID_SGX_EPC_t* sgx_epc,
										  __arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_processor_trace_main
 * Description   : Parse the given CPU the Processor Trace information @processor_trace and encode the information
 *                 into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_processor_trace_main (const __arch_x86_CPUID_processor_trace_main_t* processor_trace,
															__arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_processor_trace_sub
 * Description   : Parse the given CPU the Processor Trace Sub-leaf information @processor_trace_sub and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_processor_trace_sub (const __arch_x86_CPUID_processor_trace_sub_t* processor_trace_sub,
														  __arch_x86_cpu_t* x86cpu);

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_soc_vendor_sub
 * Description   : Parse the CPU System-On-Chip Vendor Attribute Enumeration Sub and encode the Vendor Brand
 *                 String into the CPU object @x86cpu.
 *************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_soc_vendor_sub (const __arch_x86_CPUID_soc_vendor_attribute_sub_t **const soc_vendor_sub,
													unsigned int nr_leaves, __arch_x86_cpu_t *const x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_processor_brand_string
 * Description   : Parse a given x86 CPU Processor Brand String @pbs information block and encode the processor
 *                 brand name into the given x86 CPU @x86cpu.
 *****************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_processor_brand_string,
};

extern status_t
__arch_x86_parse_CPUID_processor_brand_string (const __arch_x86_CPUID_processor_brand_string_t* pbs,
															  __arch_x86_cpu_t* x86cpu);

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_processor_base_frequency
 * Description   : Parse a given x86 CPU Processor Brand String @pbs information block and encode the processor
 *                 base frequency into the given x86 CPU @x86cpu.
 *****************************************************************************************************************/

enum {
	__x86_Status_X_CPUID_invalid_processor_base_frequency,
};

extern status_t
__arch_x86_parse_CPUID_processor_base_frequency (const __arch_x86_CPUID_processor_brand_string_t* pbs,
																 __arch_x86_cpu_t* x86cpu);

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_probe_and_parse_CPUID_information
 * Description   : Same as __arch_x86_probe_CPUID but encodes the information in the CPU object.
 **************************************************************************************************************/

extern status_t __arch_x86_probe_and_parse_CPUID_information (__arch_x86_cpu_t* x86cpu);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bool
__arch_x86_CPUID_is_valid_prefetch_information (__arch_x86_CPUID_prefetch_information_t prefetch_info)
{
	switch ( prefetch_info ) {

	case __arch_x86_CPUID_prefetch_64bytes:
	case __arch_x86_CPUID_prefetch_128bytes:
		return true;

	default:
		return false;

	}

	return false;
}

#endif /* !__ASSEMBLY__ */

#endif /* __SYBSILONII_ARCHITECTURE_X86_CPUID_H__ */
