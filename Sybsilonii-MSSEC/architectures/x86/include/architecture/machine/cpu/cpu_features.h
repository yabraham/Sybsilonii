
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpu_features.h                                                                  **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_FEATURES_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_FEATURES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <sysconfig.h>
#ifndef __ASSEMBLY__
#	include <types.h>
#	include <architecture/types.h>
#	include <machine/cpu_capabilities_mask.h>
#	include <library/bitmap.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* Definition is according to Table 3.7 and 3.8 in the
 * Intel 64 and IA-32 Architecture Software Developer Manual - Volume 2.
 */
typedef enum __x86_cpu_feature {

	/* General CPU features as per CPUID leaf 1h - %edx */
	__x86_cpu_feature_FPU				= (0 * 32) +  0,	/* Floating-Point Unit (FPU) is available */
	__x86_cpu_feature_VME				= (0 * 32) +  1,	/* Virtual Mode Extensions (VMX) */
	__x86_cpu_feature_DE					= (0 * 32) +  2,	/* Debugging Extensions */
	__x86_cpu_feature_PSE				= (0 * 32) +  3,	/* Page Size Extensions (PSE) */
	__x86_cpu_feature_TSC				= (0 * 32) +  4,	/* Time-Stamp Counter (TSC) */
	__x86_cpu_feature_MSR				= (0 * 32) +  5,	/* Model-Specific Registers (MSR) */
	__x86_cpu_feature_PAE				= (0 * 32) +  6,	/* Physical Address Extensions (PAE) */
	__x86_cpu_feature_MCE				= (0 * 32) +  7,	/* Machine Check Exception (MCE) */
	__x86_cpu_feature_CX8				= (0 * 32) +  8,	/* CMPXCHG8 instruction */
	__x86_cpu_feature_APIC				= (0 * 32) +  9,	/* APIC is available */
	__x86_cpu_feature_BIT10_RESERVED	= (0 * 32) + 10,	/* RESERVED */
	__x86_cpu_feature_SEP				= (0 * 32) + 11,	/* SYSENTER and SYSCALL instructions */
	__x86_cpu_feature_MTRR				= (0 * 32) + 12,	/* Memory Type Range Registers (MTRR) */
	__x86_cpu_feature_PGE				= (0 * 32) + 13,	/* Page Global Enable (PGE) */
	__x86_cpu_feature_MCA				= (0 * 32) + 14,	/* Machine Check Architecture (MCA) */
	__x86_cpu_feature_CMOV				= (0 * 32) + 15,	/* Conditional MOV/Compare instruction */
	__x86_cpu_feature_PAT				= (0 * 32) + 16,	/* Page Attribute Table (PAT) */
	__x86_cpu_feature_PSE36				= (0 * 32) + 17,	/* Page Size Extension (PSE) */
	__x86_cpu_feature_PSN				= (0 * 32) + 18,	/* Processor Serial Number (PSN) */
	__x86_cpu_feature_CLFLUSH			= (0 * 32) + 19,	/* CLFLUSH instruction */
	__x86_cpu_feature_BIT20_RESERVED	= (0 * 32) + 20,	/* RESERVED */
	__x86_cpu_feature_DS					= (0 * 32) + 21,	/* Debug Store */
	__x86_cpu_feature_ACPI				= (0 * 32) + 22,	/* Thermal Monitor and Clock Control */
	__x86_cpu_feature_MMX				= (0 * 32) + 23,	/* MultiMedia Extensions (MMX) */
	__x86_cpu_feature_FXSR				= (0 * 32) + 24,	/* FXSAVE/FXRSTOR */
	__x86_cpu_feature_SSE				= (0 * 32) + 25,	/* Streaming SIMD Extensions (SSE) */
	__x86_cpu_feature_SSE2				= (0 * 32) + 26,	/* Streaming SIMD Extensions 2 (SSE2) */
	__x86_cpu_feature_SS					= (0 * 32) + 27,	/* Self Snoop */
	__x86_cpu_feature_HTT				= (0 * 32) + 28,	/* Multithreading (Hyper-Threading Technology) */
	__x86_cpu_feature_TM					= (0 * 32) + 29,	/* Thermal Monitor */
	__x86_cpu_feature_BIT30_RESERVED	= (0 * 32) + 30,	/* Thermal Monitor */
	__x86_cpu_feature_PBE				= (0 * 32) + 31,	/* Pending Break Enable (PBE) */

	/* Power and Thermal Management CPU features as per CPUID leaf 6h - %eax */
	__x86_cpu_feature_DIGITAL_TEMPR			= (1 * 32) +  0,	/* Digital termperature sensor */
	__x86_cpu_feature_TURBO_BOOST				= (1 * 32) +  1,	/* Intel Turbo Boost Technology */
	__x86_cpu_feature_ARAT						= (1 * 32) +  2,	/* APIC-Timer-Always-Running (ARAT) feature */
	__x86_cpu_feature_BIT03_RESERVED			= (1 * 32) +  3,	/* RESERVED */
	__x86_cpu_feature_PLN						= (1 * 32) +  4,	/* Power Limit Notification controls (PLN) */
	__x86_cpu_feature_ECMD						= (1 * 32) +  5,	/* Clock Modulation Duty Cycle extension */
	__x86_cpu_feature_PTM						= (1 * 32) +  6,	/* Package Thermal Monitoring (PTM) */
	__x86_cpu_feature_HWP						= (1 * 32) +  7,	/* Intel Hardware P-states (HWP) */
	__x86_cpu_feature_HWP_N						= (1 * 32) +  8,	/* Hardware P-states notification */
	__x86_cpu_feature_HWP_AW					= (1 * 32) +  9,	/* Hardware P-states Activity Window (AW) */
	__x86_cpu_feature_HWP_EPP					= (1 * 32) + 10,	/* Hardware P-states Energy Performance Preference (EPP) */
	__x86_cpu_feature_HWP_PLR					= (1 * 32) + 11,	/* Hardware P-states Package Level Request (PLR) */
	__x86_cpu_feature_BIT12_RESERVED			= (1 * 32) + 12,	/* RESERVED */
	__x86_cpu_feature_HWP_HDC					= (1 * 32) + 13,	/* Hardware P-states HDC */
	__x86_cpu_feature_INTEL_TURBO_BOOSTMT	= (1 * 32) + 14,	/* Intel® Turbo Boost Max Technology 3.0 available */
	__x86_cpu_feature_HWP_CAPABILITIES		= (1 * 32) + 15,	/* HWP Capabilities. Highest Performance change is supported */
	__x86_cpu_feature_HWP_PECI					= (1 * 32) + 16,	/* HWP PECI override is supported */
	__x86_cpu_feature_HWP_FLEXIBLE			= (1 * 32) + 17,	/* Flexible HWP is supported */
	__x86_cpu_feature_HWP_REQUEST_FAST		= (1 * 32) + 18,	/* Fast access mode for the IA32_HWP_REQUEST */
	__x86_cpu_feature_HW_FEEDBACK				= (1 * 32) + 19,	/* IA32_HW_FEEDBACK_PTR MSR, IA32_HW_FEEDBACK_CONFIG MSR,
																				 *	IA32_PACKAGE_THERM_STATUS MSR bit 26, and
																				 *	IA32_PACKAGE_THERM_INTERRUPT MSR bit 25 are supported */
	__x86_cpu_feature_HWP_IGN_IDLE_LP_REQ	= (1 * 32) + 20,	/* Ignoring Idle Logical Processor HWP request is supported */
	__x86_cpu_feature_BIT21_RESERVED			= (1 * 32) + 21,	/* RESERVED */
	__x86_cpu_feature_BIT22_RESERVED			= (1 * 32) + 22,	/* RESERVED */
	__x86_cpu_feature_BIT23_INTEL_THRDIR	= (1 * 32) + 23,	/* Intel® Thread Director supported */
	__x86_cpu_feature_IA32_THERM_INT_MSR	= (1 * 32) + 24,	/* IA32_THERM_INTERRUPT MSR supported */
	__x86_cpu_feature_BIT25_RESERVED			= (1 * 32) + 25,	/* RESERVED */
	__x86_cpu_feature_BIT26_RESERVED			= (1 * 32) + 26,	/* RESERVED */
	__x86_cpu_feature_BIT27_RESERVED			= (1 * 32) + 27,	/* RESERVED */
	__x86_cpu_feature_BIT28_RESERVED			= (1 * 32) + 28,	/* RESERVED */
	__x86_cpu_feature_BIT29_RESERVED			= (1 * 32) + 29,	/* RESERVED */
	__x86_cpu_feature_BIT30_RESERVED_		= (1 * 32) + 30,	/* RESERVED */
	__x86_cpu_feature_BIT31_RESERVED			= (1 * 32) + 31,	/* RESERVED */

	/* Intel-defined CPU features as per CPUID leaf 1h - %ecx */
	__x86_cpu_feature_Intel_SSE3				= (2 * 32) +  0,	/* SSE-3 */
	__x86_cpu_feature_Intel_PCLMULQDQ		= (2 * 32) +  1,	/* PCLMULQDQ instruction */
	__x86_cpu_feature_Intel_DTES64			= (2 * 32) +  2,	/* 64-bit DS Area */
	__x86_cpu_feature_Intel_MONITOR			= (2 * 32) +  3,	/* MONITOR/MWAIT instructions */
	__x86_cpu_feature_Intel_DS_CPL			= (2 * 32) +  4,	/* CPL Qualified Debug Store */
	__x86_cpu_feature_Intel_VMX				= (2 * 32) +  5,	/* Intel(R) Virtual Machine Extensions (VMX) */
	__x86_cpu_feature_Intel_SMX				= (2 * 32) +  6,	/* Intel (R) Safe Mode Extensions (SMX) */
	__x86_cpu_feature_Intel_EIST				= (2 * 32) +  7,	/* Enhanced Intel(R) SpeedStep(R) Technology (EIST) */
	__x86_cpu_feature_Intel_TM2				= (2 * 32) +  8,	/* Thermal Monitor 2 */
	__x86_cpu_feature_Intel_SSSE3				= (2 * 32) +  9,	/* Supplemental Streaming SIMD Extensions 3 (SSSE3) */
	__x86_cpu_feature_Intel_CTX_ID			= (2 * 32) + 10,	/* L1 Context ID */
	__x86_cpu_feature_Intel_SDBG				= (2 * 32) + 11,	/* Debug Interface MSR for Silicon debug */
	__x86_cpu_feature_Intel_FMA				= (2 * 32) + 12,	/* FMA extensions using YMM state */
	__x86_cpu_feature_Intel_CMPXCHG16B		= (2 * 32) + 13,	/* CMPXCHG16B instruction */
	__x86_cpu_feature_Intel_xTPR				= (2 * 32) + 14,	/* Task Priority Message (TPR) update control */
	__x86_cpu_feature_Intel_PDCM				= (2 * 32) + 15,	/* Performance/Debug Capability MSR (PDCM) */
	__x86_cpu_feature_Intel_BIT16_RESERVED	= (2 * 32) + 16,	/* RESERVED */
	__x86_cpu_feature_Intel_PCID				= (2 * 32) + 17,	/* Process Context ID (PCID) */
	__x86_cpu_feature_Intel_DCA				= (2 * 32) + 18,	/* Direct Cache Access (DCA) */
	__x86_cpu_feature_Intel_SSE4_1			= (2 * 32) + 19,	/* Streaming SIMD Extensions 4.1 */
	__x86_cpu_feature_Intel_SSE4_2			= (2 * 32) + 20,	/* Streaming SIMD Extensions 4.2 */
	__x86_cpu_feature_Intel_x2APIC			= (2 * 32) + 21,	/* x2 APIC Extensions */
	__x86_cpu_feature_Intel_MOVBE				= (2 * 32) + 22,	/* MOVBE instruction (MOV after byteswap) */
	__x86_cpu_feature_Intel_POPCNT			= (2 * 32) + 23,	/* POPCOUNT instruction */
	__x86_cpu_feature_Intel_TSC_Deadline	= (2 * 32) + 24,	/* APIC Timer supports the TSC Deadline mode */
	__x86_cpu_feature_Intel_AES				= (2 * 32) + 25,	/* Advanced Encryption System (AES) support */
	__x86_cpu_feature_Intel_XSAVE				= (2 * 32) + 26,	/* XSAVE instruction */
	__x86_cpu_feature_Intel_OSXSAVE			= (2 * 32) + 27,	/* XGETBV/XSETBV instructions */
	__x86_cpu_feature_Intel_AVX				= (2 * 32) + 28,	/* Advanced Vector eXtensions (AVX) */
	__x86_cpu_feature_Intel_F16C				= (2 * 32) + 29,	/* Half-precision conversion */
	__x86_cpu_feature_Intel_RDRAND			= (2 * 32) + 30,	/* Hardware random number generator */
	__x86_cpu_feature_Intel_BIT31_RESERVED	= (2 * 32) + 31,	/* RESERVED */

	/* Intel-defined Structured Extended CPU features as per CPUID leaf 7h level 0 - %ebx */
	__x86_cpu_feature_Intel_FSGSBASE			= (3 * 32) +  0,	/* RDFSBASE/RDGSBASE/WRFSBASE/WRGSBASE instructions */
	__x86_cpu_feature_Intel_TSCADJMSR		= (3 * 32) +  1,	/* TSC Adjust MSR (IA32_TSC_ADJUST) */
	__x86_cpu_feature_Intel_SGX				= (3 * 32) +  2,	/* Intel(R) Software Guard Extensions (SGX) */
	__x86_cpu_feature_Intel_BMI1				= (3 * 32) +  3,	/* 1st group bit manipulation extensions */
	__x86_cpu_feature_Intel_HLE				= (3 * 32) +  4,	/* 1st group bit manipulation extensions */
	__x86_cpu_feature_Intel_AVX2				= (3 * 32) +  5,	/* AVX2 instructions */
	__x86_cpu_feature_Intel_FDP_EXCP_ONLY	= (3 * 32) +  6,	/* x87 FPU Data Pointer updated only on x87 exceptions */
	__x86_cpu_feature_Intel_SMEP				= (3 * 32) +  7,	/* Supervisor Mode Execution Protection (SMEP) */
	__x86_cpu_feature_Intel_BMI2				= (3 * 32) +  8,	/* 2nd group bit manipulation extensions */
	__x86_cpu_feature_Intel_ERMS				= (3 * 32) +  9,	/* Enhanced REP MOVSB/STOSB instructions (ERMS) */
	__x86_cpu_feature_Intel_INVPCID			= (3 * 32) + 10,	/* Invalidate Processor Context ID */
	__x86_cpu_feature_Intel_RTM				= (3 * 32) + 11,	/* Restricted Transactional Memory (RTM) */
	__x86_cpu_feature_Intel_RDT_M				= (3 * 32) + 12,	/* Intel(R) Resource Directory Technology Monitoring (RDTM) */
	__x86_cpu_feature_Intel_DEP_FPU_CS_DS	= (3 * 32) + 13,	/* Deprecates FPU CS and FPU DS values */
	__x86_cpu_feature_Intel_MPX				= (3 * 32) + 14,	/* Memory Protection Extension (MPX) */
	__x86_cpu_feature_Intel_RDT_A				= (3 * 32) + 15,	/* Intel(R) Resource Director Technology Allocation (RDTA) */
	__x86_cpu_feature_Intel_AVX512F			= (3 * 32) + 16,	/* Intel AVX512F support */
	__x86_cpu_feature_Intel_AVX512DQ			= (3 * 32) + 17,	/* Intel AVX512DQ support */
	__x86_cpu_feature_Intel_RDSEED			= (3 * 32) + 18,	/* RDSEED instruction */
	__x86_cpu_feature_Intel_ADX				= (3 * 32) + 19,	/* ADCX and ADOX instructions */
	__x86_cpu_feature_Intel_SMAP				= (3 * 32) + 20,	/* Supervisor Mode Access Prevention (SMAP) */
	__x86_cpu_feature_Intel_AVX512_IFMA		= (3 * 32) + 21,	/* Intel AVX512_IFMA support */
	__x86_cpu_feature_Intel_BIT22_RESERVED	= (3 * 32) + 22,	/* RESERVED */
	__x86_cpu_feature_Intel_CLFLUSHOPT		= (3 * 32) + 23,	/* CLFLUSHOPT instruction */
	__x86_cpu_feature_Intel_CLWB				= (3 * 32) + 24,	/* CLWB instruction */
	__x86_cpu_feature_Intel_PTRACE			= (3 * 32) + 25,	/* Intel(R) Processor Trace */
	__x86_cpu_feature_Intel_AVX512PF			= (3 * 32) + 26,	/* Intel AVX512PF support (Intel® Xeon Phi™ only) */
	__x86_cpu_feature_Intel_AVX512ER			= (3 * 32) + 27,	/* Intel AVX512ER support (Intel® Xeon Phi™ only) */
	__x86_cpu_feature_Intel_AVX512CD			= (3 * 32) + 28,	/*  Intel AVX512CD support */
	__x86_cpu_feature_Intel_SHA				= (3 * 32) + 29,	/* Secure Hash Algorithm (SHA) extensions */
	__x86_cpu_feature_Intel_AVX512BW			= (3 * 32) + 30,	/* Intel AVX512BW support */
	__x86_cpu_feature_Intel_AVX512VL			= (3 * 32) + 31,	/* Intel AVX512VL support */

	/* Intel-defined Structured Extended CPU features as per CPUID leaf 7h level 0 - %ecx */
	__x86_cpu_feature_Intel_PREFETCHWT1			= (4 * 32) +  0,	/* PREFETCHWT instruction support */
	__x86_cpu_feature_Intel_AVX512VBMI			= (4 * 32) +  1,	/* AVX512 Vector Bit Manipulation instructions */
	__x86_cpu_feature_Intel_UMIP					= (4 * 32) +  2,	/* User-Mode Instruction Prevention (UMIP) */
	__x86_cpu_feature_Intel_PKU					= (4 * 32) +  3,	/* Protection Keys for Usermode pages (PKU) */
	__x86_cpu_feature_Intel_OSPKE					= (4 * 32) +  4,	/* OS Protection Keys Enable (OSPKE) in CR4.PKE with RDPKRU/WRPKRU */
	__x86_cpu_feature_Intel_WAITPKG				= (4 * 32) +  5,	/* WAITPKG instruction */
	__x86_cpu_feature_Intel_AVX512_VBMI2		= (4 * 32) +  6,	/* Additional AVX512 Vector Bit Manipulation Instructions (VBMI) */
	__x86_cpu_feature_Intel_CET_SS				= (4 * 32) +  7,	/* Supports CET shadow stack features */
	__x86_cpu_feature_Intel_GFNI					= (4 * 32) +  8,	/* Intel Galois Field New Instructions (GFNI) */
	__x86_cpu_feature_Intel_VAES					= (4 * 32) +  9,	/* Intel Vector AES (VAES) */
	__x86_cpu_feature_Intel_VPCLMULQDQ			= (4 * 32) + 10,	/* Intel Vector Carry-Less MULtiplication Double Quadword (VPLCMULQDQ) */
	__x86_cpu_feature_Intel_AVX512_VNNI			= (4 * 32) + 11,	/* Intel AVX-512 Vector Neural Network Instructions (VNNI) */
	__x86_cpu_feature_Intel_AVX512_BITALG		= (4 * 32) + 12,	/* Support for VPOPCNT[B,W] and VPSHUF-BITQMB instructions */
	__x86_cpu_feature_Intel_TME					= (4 * 32) + 13,	/* Intel Total Memory Encryption (TME) */
	__x86_cpu_feature_Intel_AVX512_VPOPCNTDQ	= (4 * 32) + 14,	/* Vector AVX-512 POPCNT Double Quadword (VPOPCNTDQ) instruction */
	__x86_cpu_feature_Intel_BIT15_RESERVED		= (4 * 32) + 15,	/* RESERVED */
	__x86_cpu_feature_Intel_LA57					= (4 * 32) + 16,	/* 5-level page tables */
	__x86_cpu_feature_Intel_MAWAU_Bit0			= (4 * 32) + 17,	/* The value of MAWAU used by the BNDLDX and BNDSTX instructions */
	__x86_cpu_feature_Intel_MAWAU_Bit1			= (4 * 32) + 18,	/* The value of MAWAU used by the BNDLDX and BNDSTX instructions */
	__x86_cpu_feature_Intel_MAWAU_Bit2			= (4 * 32) + 19,	/* The value of MAWAU used by the BNDLDX and BNDSTX instructions */
	__x86_cpu_feature_Intel_MAWAU_Bit3			= (4 * 32) + 20,	/* The value of MAWAU used by the BNDLDX and BNDSTX instructions */
	__x86_cpu_feature_Intel_MAWAU_Bit4			= (4 * 32) + 21,	/* The value of MAWAU used by the BNDLDX and BNDSTX instructions */
	__x86_cpu_feature_Intel_RDPID					= (4 * 32) + 22,	/* Read Processor ID (RDPID) instruction */
	__x86_cpu_feature_Intel_KL						= (4 * 32) + 23,	/* Indicates supports Key Locker */
	__x86_cpu_feature_Intel_BUS_LOCK_DETECT	= (4 * 32) + 24,	/* Indicates support for the OS bus-lock detection */
	__x86_cpu_feature_Intel_CLDEMOTE				= (4 * 32) + 25,	/* CLDEMOTE instruction */
	__x86_cpu_feature_Intel_BIT26_RESERVED		= (4 * 32) + 26,	/* RESERVED */
	__x86_cpu_feature_Intel_MOVDIRI				= (4 * 32) + 27,	/* Supports MOVDIRI instruction */
	__x86_cpu_feature_Intel_MOVDIR64B			= (4 * 32) + 28,	/* Supports MOVDIR64B instruction */
	__x86_cpu_feature_Intel_ENQCMD				= (4 * 32) + 29,	/* Supports Enqueue Stores */
	__x86_cpu_feature_Intel_SGX_LC				= (4 * 32) + 30,	/* SGX Launch Configuration (SGX_LC) */
	__x86_cpu_feature_Intel_PKS					= (4 * 32) + 31,	/* Indicates supports protection keys for supervisor-mode pages */

	/* Intel-defined Extended CPU features as per CPUID leaf 7h level 0 - %edx */
	__x86_cpu_feature_Intel_BIT00_RESRVED		= (5 * 32) +  0,	/* RESERVED */
	__x86_cpu_feature_Intel_SGX_KEYS				= (5 * 32) +  1,	/* Attestation Services for Intel® SGX is supported (Intel® Xeon Phi™ only.) */
	__x86_cpu_feature_Intel_AVX512_4VNNIW		= (5 * 32) +  2,	/* AVX-512 Neural Network Instructions (Intel® Xeon Phi™ only.) */
	__x86_cpu_feature_Intel_AVX512_4FMAPS		= (5 * 32) +  3,	/* AVX-512 Multiply Accumulation Single precision */
	__x86_cpu_feature_Intel_FAST_SHORT_REPMOV	= (5 * 32) +  4,	/* Fast Short REP MOV */
	__x86_cpu_feature_Intel_UINTR					= (5 * 32) +  5,	/* The processor supports user interrupts */
	__x86_cpu_feature_Intel_BIT06_RESERVED		= (5 * 32) +  6,	/* RESERVED */
	__x86_cpu_feature_Intel_BIT07_RESERVED		= (5 * 32) +  7,	/* RESERVED */
	__x86_cpu_feature_Intel_AVX512_VP2INTSCT	= (5 * 32) +  8,	/* Support for AVX512_VP2INTERSECT */
	__x86_cpu_feature_Intel_SRBDS_CTRL			= (5 * 32) +  9,	/* Enumerates support for the IA32_MCU_OPT_CTRL MSR and indicates
																					 * its bit 0 (RNGDS_MITG_DIS) is also supported */
	__x86_cpu_feature_Intel_MD_CLEAR				= (5 * 32) + 10,	/* Support MD_CLEAR */
	__x86_cpu_feature_Intel_RTM_ALWAYS_ABORT	= (5 * 32) + 11,	/* Execution of XBEGIN immediately aborts and transitions to the
																						specified fallback address */
	__x86_cpu_feature_Intel_BIT12_RESERVED		= (5 * 32) + 12,	/* RESERVED */
	__x86_cpu_feature_Intel_RTM_FORCE_ABORT	= (5 * 32) + 13,	/* Support for RTM_FORCE_ABORT */
	__x86_cpu_feature_Intel_SERIALIZE			= (5 * 32) + 14,	/* Support for SERIALIZE */
	__x86_cpu_feature_Intel_HYBRID				= (5 * 32) + 15,	/* The processor is identified as a hybrid part */
	__x86_cpu_feature_Intel_TSXLDTRK				= (5 * 32) + 16,	/* The processor supports Intel TSX suspend/resume of load address tracking */
	__x86_cpu_feature_Intel_BIT17_RESERVED		= (5 * 32) + 17,	/* RESERVED */
	__x86_cpu_feature_Intel_PCONFIG				= (5 * 32) + 18,	/* Intel PCONFIG */
	__x86_cpu_feature_Intel_ARCH_LBRS			= (5 * 32) + 19,	/* Indicates support for architectural LBRs */
	__x86_cpu_feature_Intel_CET_IBT				= (5 * 32) + 20,	/* Supports CET indirect branch tracking features */
	__x86_cpu_feature_Intel_BIT21_RESERVED		= (5 * 32) + 21,	/* RESERVED */
	__x86_cpu_feature_Intel_AMX_BF16				= (5 * 32) + 22,	/* The processor supports tile computational operations on bfloat16 numbers */
	__x86_cpu_feature_Intel_AVX512_FP16			= (5 * 32) + 23,	/* Support for AVX512-FP16 */
	__x86_cpu_feature_Intel_AMX_TILE				= (5 * 32) + 24,	/* Support for tile architecture */
	__x86_cpu_feature_Intel_AMX_INT8				= (5 * 32) + 25,	/* The processor supports tile computational operations on 8-bit integers */
	__x86_cpu_feature_Intel_SPEC_CTRL			= (5 * 32) + 26,	/* Speculation Control (IBRS + IBPB) */
	__x86_cpu_feature_Intel_INTEL_STIBP			= (5 * 32) + 27,	/* Single Thread Indirect Branch Predictors (STIBP) */
	__x86_cpu_feature_Intel_FLUSH_L1D			= (5 * 32) + 28,	/* Flush L1D cache */
	__x86_cpu_feature_Intel_ARCH_CAPABILITIES	= (5 * 32) + 29,	/* IA32_ARCH_CAPABILITIES MSR (Intel) */
	__x86_cpu_feature_Intel_CORE_CAPABILITIES	= (5 * 32) + 30,	/* IA32_CORE_CAPABILITIES MSR (Intel) */
	__x86_cpu_feature_Intel_SPEC_CTRL_SSBD		= (5 * 32) + 31,	/* Speculative Store Bypass Disable */

	/* Intel-defined Processor Extended State Enumeration as per CPUID leaf Dh level 1 - %eax */
	__x86_cpu_feature_Intel_XSAVEOPT			= (6 * 32) + 0,	/* XSAVEOPT instruction */
	__x86_cpu_feature_Intel_XSAVEC			= (6 * 32) + 1,	/* XSAVEC and compacted XRSTOR instructions */
	__x86_cpu_feature_Intel_XGETBV			= (6 * 32) + 2,	/* XGETBV instruction */
	__x86_cpu_feature_Intel_XSAVES			= (6 * 32) + 3,	/* XSAVES and XRSTORS instructions */

	/* Intel-defined Resource Director Technology (RDT) Monitoring Enumeration as per CPUID leaf Fh level 0 - %edx */
	__x86_cpu_feature_Intel_L3CACHE_RDT_M	= (7 * 32) + 0,	/* Support L3 Cache Intel RDT Monitoring */

	/* Intel-defined Resource Director Technology (RDT) Monitoring Enumeration as per CPUID leaf Fh level 1 - %edx */
	__x86_cpu_feature_Intel_L3OCCUPANCY_M	= (8 * 32) + 0,	/* Support L3 Occupancy Monitoring */
	__x86_cpu_feature_Intel_L3TOTAL_BW_M	= (8 * 32) + 1,	/* Support L3 Total Bandwidth Monitoring */
	__x86_cpu_feature_Intel_L3LOCAL_W_M		= (8 * 32) + 2,	/* Support L3 Local Bandwidth Monitoring */

	__x86_cpu_NR_features,

} __x86_cpu_feature_t;

typedef struct __arch_x86_cpu_feature_information {
	const char*	fi_mnemonic;
#ifdef CONFIG_MACHINE_CPU_FEATURE_INFORMATION_DESCRIPTION
	const char* fi_text_description;
#endif /* CONFIG_MACHINE_CPU_FEATURE_INFORMATION_DESCRIPTION */
} __arch_x86_cpu_feature_information_t;

#define _INIT_CPU_FEATURE_INFO_ENTRY(_mnemonic)	\
	.fi_mnemonic = (_mnemonic)

#ifdef CONFIG_MACHINE_CPU_FEATURE_INFORMATION_DESCRIPTION
#	define INIT_CPU_FEATURE_INFO_ENTRY(_mnemonic, _description)										\
		{ _INIT_CPU_FEATURE_INFO_ENTRY(_mnemonic), .fi_text_description = (_description), }
#else	/* !CONFIG_MACHINE_CPU_FEATURE_INFORMATION_DESCRIPTION */
#	define INIT_CPU_FEATURE_INFO_ENTRY(_mnemonic, _description)		\
		{ _INIT_CPU_FEATURE_INFO_ENTRY(_mnemonic), }
#endif /* CONFIG_MACHINE_CPU_FEATURE_INFORMATION_DESCRIPTION */

extern const __arch_x86_cpu_feature_information_t __arch_x86_CPU_features_information [__x86_cpu_NR_features];

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define declare_static_x86cpu_features_mask(_name,_nr_features)	\
	declare_static_cpu_capabilities_mask((_name), (_nr_features))

#define define_static_x86cpu_features_mask(_name,_nr_features)	\
	define_static_cpu_cabilities_mask((_name), (_nr_features))

typedef cpu_capabilities_mask_t __arch_x86_cpu_features_mask_t;
typedef dynamic_cpu_capabilities_mask_t __arch_x86_dynamic_cpu_features_mask_t;
typedef struct __arch_x86_cpu __arch_x86_cpu_t;

#define __x86_cpu_features_mask_numof_features(name)	\
	cpu_capabilities_mask_numof_features(name)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : __arch_x86_cpu_features_mask_init
 * Description : Initialize an x86 CPU featuers set @x86cpu_capabilities.
 *******************************************************************************************************/

#define __arch_x86_cpu_features_mask_init(x86cpu_features)		\
	static_bitmap_init(x86cpu_features);								\
	bitmap_clear_all_bits(x86cpu_features)

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_detect_cpu_features
 * Description   : Detect the CPU features of the given x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t __arch_x86_detect_cpu_features (__arch_x86_cpu_t* x86cpu);

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************
 * Function Names : __arch_x86_cpu_features_mask_set / __arch_x86_cpu_features_mask_clear
 * Description    : Set / unset a specific cpu_feature @x86cpu_feature in the given in the CPU features
 *                  mask @x86cpu_features.
 **********************************************************************************************************/

enum { __x86_Status_X_CPU_Invalid_Feature, };
static inline status_t __arch_x86_cpu_features_mask_set (void* x86cpu_features, __x86_cpu_feature_t x86cpu_feature);
static inline status_t __arch_x86_cpu_features_mask_clear (void* x86cpu_features, __x86_cpu_feature_t x86cpu_feature);

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __arch_x86_cpu_feature_is_available
 * Description   : Check whether or not a given CPU feature @x86cpu_feature is available or not.
 * Return        : True if @x86cpu_feature is available, false otherwise.
 ********************************************************************************************************/

static inline bool __arch_x86_cpu_feature_is_available (const void* x86cpu_features, __x86_cpu_feature_t x86cpu_feature);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline status_t
__arch_x86_cpu_features_mask_set (void *const x86cpu_features_mask, __x86_cpu_feature_t x86cpu_feature)
{
	debug_printf_function_trace("x86cpu_features_mask=%p,x86cpu_feature=%u", x86cpu_features_mask, x86cpu_feature);

	function_precondition ( x86cpu_features_mask != NULL );

	if ( unlikely ( x86cpu_feature >= __x86_cpu_features_mask_numof_features(x86cpu_features_mask) ) ) {
		define_function_error(__x86_Status_X_CPU_Invalid_Feature, "CPU feature is not available");
		return function_error_reference(__x86_Status_X_CPU_Invalid_Feature);
	}

	return cpu_capabilities_mask_set_capability(x86cpu_features_mask, x86cpu_feature);
}

static inline status_t
__arch_x86_cpu_features_mask_clear (void *const x86cpu_features_mask, __x86_cpu_feature_t x86cpu_feature)
{
	debug_printf_function_trace("x86cpu_features_mask=%p,x86cpu_feature=%u", x86cpu_features_mask, x86cpu_feature);

	function_precondition ( x86cpu_features_mask != NULL );

	if ( unlikely ( x86cpu_feature >= __x86_cpu_features_mask_numof_features(x86cpu_features_mask) ) ) {
		define_function_error(__x86_Status_X_CPU_Invalid_Feature, "CPU feature is not available");
		return function_error_reference(__x86_Status_X_CPU_Invalid_Feature);
	}

	return cpu_capabilities_mask_clear_capability(x86cpu_features_mask, x86cpu_feature);
}

static inline bool
__arch_x86_cpu_feature_is_available (const void *const x86cpu_features_mask, __x86_cpu_feature_t x86cpu_feature)
{
	debug_printf_function_trace("x86cpu_features_mask=%p,x86cpu_feature=%u", x86cpu_features_mask, x86cpu_feature);

	function_precondition ( x86cpu_features_mask != NULL );

	if ( unlikely ( x86cpu_feature >= __x86_cpu_features_mask_numof_features(x86cpu_features_mask) ) )
		return false;

	return cpu_capabilities_mask_test_capability_set(x86cpu_features_mask, x86cpu_feature);
}

#endif /* ! __ASSEMBLY__ */

/*
 * Allocation and deallocation of dynamic cpu_features_masks and other dynamic cpu_features_mask-related macros:
 */

#define __x86_dynamic_cpu_features_mask_allocate(_allocator,bitlen)		\
	dynamic_cpu_capabilities_mask_allocate((_allocator),(bitlen))

#define __x86_dynamic_cpu_features_mask_delete(_features_mask)		\
	dynamic_cpu_capabilities_mask_delete(_features_mask)

#define __x86_dynamic_cpu_features_mask_length(_features_mask)		\
	dynamic_cpu_capabilities_mask_length(_features_mask)

#define __x86_dynamic_cpu_features_mask_allocator(_features_mask)	 \
	dynamic_cpu_capabilities_mask_allocator(_features_mask)

#define __x86_static_cpu_features_mask_init(_features_mask)			 \
	static_cpu_capabilities_mask_init(_features_mask)

#define __x86_cpu_features_mask_clear_all(_features_mask)	\
	cpu_capabilities_mask_clear_all(_features_mask)

#define __x86_cpu_features_mask_copy(_dst_cpu_features_mask,_src_cpu_features_mask) \
	cpu_capabilities_mask_copy((_dst_cpu_features_mask),(_src_cpu_features_mask))

#define __x86_cpu_features_mask_copy_from_bitmask(_dst_cpu_features_mask,_src_bitmask,_len)	\
	cpu_capabilities_mask_copy_from_bitmask((_dst_cpu_features_mask),(_src_bitmask,_len))

#define __x86_cpu_features_mask_test_equal(_features_mask1,_features_mask2)	\
	cpu_capabilities_mask_test_equal((_features_mask1),(_features_mask2))

#define __x86_cpu_features_mask_test_cleared(_features_mask)	 	\
	cpu_capabilities_mask_test_cleared(_features_mask)

#define __x86_cpu_features_mask_test_fullyset(_features_mask)	 	\
	cpu_capabilities_mask_test_fullyset(_features_mask)

#define __x86_cpu_features_mask_test_powerof2(_features_mask)	 	\
	cpu_capabilities_mask_test_powerof2(_features_mask)

#define __x86_cpu_features_mask_test_all_1s_or_0(_features_mask)	 \
	cpu_capabilities_mask_test_all_1s_or_0(_features_mask)

#define __x86_cpu_features_mask_test_capability_set(_features_mask,_feature)		\
	cpu_capabilities_mask_test_capability_set((_features_mask),(_feature))

#define __x86_cpu_features_mask_test_capability_cleared(_features_mask,_feature)	\
	cpu_capabilities_mask_test_capability_cleared((_features_mask),(_features))	\

#define __x86_cpu_features_mask_set_feature(_features_mask,_feature)		\
	cpu_capabilities_mask_set_feature((_features_mask),(_feature))

#define __x86_cpu_features_mask_clear_feature(_features_mask,_feature)		\
	cpu_capabilities_mask_set_feature((_features_mask),(_feature))

#define __x86_cpu_features_mask_ffs(_features_mask)	cpu_capabilities_mask_ffs(_features_mask)
#define __x86_cpu_features_mask_fls(_features_mask)	cpu_capabilities_mask_fls(_features_mask)
#define __x86_cpu_features_mask_ffz(_features_mask)	cpu_capabilities_mask_ffz(_features_mask)
#define __x86_cpu_features_mask_flz(_features_mask)	cpu_capabilities_mask_flz(_features_mask)

#define __x86_cpu_features_mask_ffs_from_idx(_features_mask,_idx)	\
	cpu_capabilities_mask_ffs_from_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_ffs_up_to_idx(_features_mask,_idx)	\
	cpu_capabilities_mask_ffs_up_to_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_fls_from_idx(_features_mask,_idx) \
	cpu_capabilities_mask_fls_from_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_fls_up_to_idx(_features_mask,_idx) \
	cpu_capabilities_mask_fls_up_to_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_ffz_from_idx(_features_mask,_idx) \
	cpu_capabilities_mask_ffz_from_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_ffz_up_to_idx(_features_mask,_idx) \
	cpu_capabilities_mask_ffz_up_to_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_flz_from_idx(_features_mask,_idx) \
	cpu_capabilities_mask_flz_from_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_flz_up_to_idx(_features_mask,_idx) \
	cpu_capabilities_mask_flz_up_to_idx(_features_mask,_idx)

#define __x86_cpu_features_mask_invert(_features_mask,_results) \
	cpu_capabilities_mask_invert(_features_mask,_results)

#define __x86_cpu_features_mask_and(_features_mask,_results) \
	cpu_capabilities_mask_and(_features_mask,_results)

#define __x86_cpu_features_mask_or(_features_mask,_results) \
	cpu_capabilities_mask_or(_features_mask,_results)

#define __x86_cpu_features_mask_xor(_features_mask,_results) \
	cpu_capabilities_mask_xor(_features_mask,_results)

#define for_each_x86cpu_feature(_feature,_x86cpu)																		\
	for (	(_feature) = __x86_cpu_features_mask_ffs(&(_x86cpu)->features);										\
			(_feature) < __x86_cpu_features_mask_numof_features(&(_x86cpu)->features);							\
			(_feature) = __x86_cpu_features_mask_ffs_from_idx(&(_x86cpu)->features, (_feature) + 1) )

#define for_each_x86cpu_feature_in_mask(_feature,_mask)																\
	for (	(_feature) = __x86_cpu_features_mask_ffs(&(_mask));														\
			(_feature) < __x86_cpu_features_mask_numof_features(&(_mask));											\
			(_feature) = __x86_cpu_features_mask_ffs_from_idx(&(_mask), (_feature) + 1) )

#define for_each_x86cpu_feature_not_in_mask(_feature,_mask)															\
	for (	(_feature) = __x86_cpu_features_mask_ffz(&(_mask));														\
			(_feature) < __x86_cpu_features_mask_numof_features(&(_mask));											\
			(_feature) = __x86_cpu_features_mask_ffz_from_idx(&(_mask), (_feature) + 1) )

#define for_each_x86cpu_feature_in_mask_backwards(_feature,_mask)													\
	for (	(_feature) = __x86_cpu_features_mask_fls(&(_mask) + 1);													\
			((_feature)--) > 0 && (_feature) < __x86_cpu_features_mask_numof_features(&(_mask));			\
			(_feature) = __x86_cpu_features_mask_fls_up_to_idx(&(_mask), (_feature)) )

#define for_each_x86cpu_feature_not_in_mask_backwards(_feature,_mask)											\
	for (	(_feature) = __x86_cpu_features_mask_flz(&(_mask) + 1);													\
			((_feature)--) > 0 && (_feature) < __x86_cpu_features_mask_numof_features(&(_mask));			\
			(_feature) = __x86_cpu_features_mask_flz_up_to_idx(&(_mask), (_feature)) )

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_FEATURES_H__ */
