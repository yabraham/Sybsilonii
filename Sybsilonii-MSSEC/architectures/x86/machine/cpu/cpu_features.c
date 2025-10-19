
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : machine/cpu_features.c                                                         **
 **  Description : Detection of a x86 CPU specific feature and capabilities.                      **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cpuid.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/cpu_vendors.h>
#include <locale/symbols.h>

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

const __arch_x86_cpu_feature_information_t __arch_x86_CPU_features_information [__x86_cpu_NR_features] = {

	[__x86_cpu_feature_FPU]					= INIT_CPU_FEATURE_INFO_ENTRY("FPU",		"Floating-Point Unit (FPU) is available"),
	[__x86_cpu_feature_VME]					= INIT_CPU_FEATURE_INFO_ENTRY("VMX",		"Virtual Mode Extensions (VMX)"),
	[__x86_cpu_feature_DE]					= INIT_CPU_FEATURE_INFO_ENTRY("DE",			"Debugging Extensions"),
	[__x86_cpu_feature_PSE]					= INIT_CPU_FEATURE_INFO_ENTRY("PSE",		"Page Size Extensions (PSE)"),
	[__x86_cpu_feature_TSC]					= INIT_CPU_FEATURE_INFO_ENTRY("TSC",		"Time-Stamp Counter (TSC)"),
	[__x86_cpu_feature_MSR]					= INIT_CPU_FEATURE_INFO_ENTRY("MSR",		"Model-Specific Registers (MSR)"),
	[__x86_cpu_feature_PAE]					= INIT_CPU_FEATURE_INFO_ENTRY("PAE",		"Physical Address Extensions (PAE)"),
	[__x86_cpu_feature_MCE]					= INIT_CPU_FEATURE_INFO_ENTRY("MCE",		"Machine Check Exception (MCE)"),
	[__x86_cpu_feature_CX8]					= INIT_CPU_FEATURE_INFO_ENTRY("CX8",		"CMPXCHG8 instruction"),
	[__x86_cpu_feature_APIC]				= INIT_CPU_FEATURE_INFO_ENTRY("APIC",		"APIC is available"),
	[__x86_cpu_feature_SEP]					= INIT_CPU_FEATURE_INFO_ENTRY("SEP",		"SYSENTER and SYSCALL instructions"),
	[__x86_cpu_feature_HTT]					= INIT_CPU_FEATURE_INFO_ENTRY("HT",			"Intel" __encoding_symbol_REGISTERED " Hyper-Threading" __encoding_symbol_TRADEMARK),
	[__x86_cpu_feature_MTRR]				= INIT_CPU_FEATURE_INFO_ENTRY("MTRR",		"Memory Type Range Registers (MTRR)"),
	[__x86_cpu_feature_PGE]					= INIT_CPU_FEATURE_INFO_ENTRY("PGE",		"Page Global Enable (PGE)"),
	[__x86_cpu_feature_MCA]					= INIT_CPU_FEATURE_INFO_ENTRY("MCA",		"Machine Check Architecture (MCA)"),
	[__x86_cpu_feature_CMOV]				= INIT_CPU_FEATURE_INFO_ENTRY("CMOV",		"Conditional MOV/Compare instruction"),
	[__x86_cpu_feature_PAT]					= INIT_CPU_FEATURE_INFO_ENTRY("PAT",		"Page Attribute Table (PAT)"),
	[__x86_cpu_feature_PSE36]				= INIT_CPU_FEATURE_INFO_ENTRY("PSE36",		"Page Size Extension (PSE)"),
	[__x86_cpu_feature_PSN]					= INIT_CPU_FEATURE_INFO_ENTRY("PSN",		"Processor Serial Number (PSN)"),
	[__x86_cpu_feature_CLFLUSH]			= INIT_CPU_FEATURE_INFO_ENTRY("CLFLUSH",	"CLFLUSH instruction"),
	[__x86_cpu_feature_DS]					= INIT_CPU_FEATURE_INFO_ENTRY("DS",			"Debug Store"),
	[__x86_cpu_feature_ACPI]				= INIT_CPU_FEATURE_INFO_ENTRY("ACPI",		"Thermal Monitor and Clock Control"),
	[__x86_cpu_feature_MMX]					= INIT_CPU_FEATURE_INFO_ENTRY("MMX",		"MultiMedia Extensions (MMX)"),
	[__x86_cpu_feature_FXSR]				= INIT_CPU_FEATURE_INFO_ENTRY("FXSR",		"FXSAVE/FXRSTOR"),
	[__x86_cpu_feature_SSE]					= INIT_CPU_FEATURE_INFO_ENTRY("SSE",		"Streaming SIMD Extensions (SSE)"),
	[__x86_cpu_feature_SSE2]				= INIT_CPU_FEATURE_INFO_ENTRY("SSE2",		"Streaming SIMD Extensions 2 (SSE2)"),
	[__x86_cpu_feature_SS]					= INIT_CPU_FEATURE_INFO_ENTRY("SS",			"Self Snoop"),
	[__x86_cpu_feature_TM]					= INIT_CPU_FEATURE_INFO_ENTRY("TM",			"Thermal Monitor"),
	[__x86_cpu_feature_PBE]					= INIT_CPU_FEATURE_INFO_ENTRY("PBE",		"Pending Break Enable (PBE)"),
	[__x86_cpu_feature_DIGITAL_TEMPR]	= INIT_CPU_FEATURE_INFO_ENTRY("DTEMPR",	"Digital termperature sensor"),
	[__x86_cpu_feature_TURBO_BOOST]		= INIT_CPU_FEATURE_INFO_ENTRY("TB",			"Intel Turbo Boost Technology"),
	[__x86_cpu_feature_ARAT]				= INIT_CPU_FEATURE_INFO_ENTRY("ARAT",		"APIC-Timer-Always-Running (ARAT) feature"),
	[__x86_cpu_feature_PLN]					= INIT_CPU_FEATURE_INFO_ENTRY("PLN",		"Power Limit Notification controls (PLN)"),
	[__x86_cpu_feature_ECMD]				= INIT_CPU_FEATURE_INFO_ENTRY("ECMD",		"Clock Modulation Duty Cycle extension"),
	[__x86_cpu_feature_PTM]					= INIT_CPU_FEATURE_INFO_ENTRY("PTM",		"Package Thermal Monitoring (PTM)"),
	[__x86_cpu_feature_HWP]					= INIT_CPU_FEATURE_INFO_ENTRY("HWP",		"Intel Hardware P-states (HWP)"),
	[__x86_cpu_feature_HWP_N]				= INIT_CPU_FEATURE_INFO_ENTRY("HWP-N",		"Hardware P-states notification"),
	[__x86_cpu_feature_HWP_AW]				= INIT_CPU_FEATURE_INFO_ENTRY("HWP-AW",	"Hardware P-states Activity Window (AW)"),
	[__x86_cpu_feature_HWP_EPP]			= INIT_CPU_FEATURE_INFO_ENTRY("HWP-EPP",	"Hardware P-states Energy Performance Preference (EPP)"),
	[__x86_cpu_feature_HWP_PLR]			= INIT_CPU_FEATURE_INFO_ENTRY("HWP-PLR",		"Hardware P-states Package Level Request (PLR)"),
	[__x86_cpu_feature_HWP_HDC]			= INIT_CPU_FEATURE_INFO_ENTRY("HWP-HDC",		"Hardware P-states HDC"),
	[__x86_cpu_feature_Intel_SSE3]		= INIT_CPU_FEATURE_INFO_ENTRY("SSE3",			"SSE-3"),
	[__x86_cpu_feature_Intel_PCLMULQDQ]	= INIT_CPU_FEATURE_INFO_ENTRY("PCLMULQDQ",	"PCLMULQDQ instruction"),
	[__x86_cpu_feature_Intel_DTES64]		= INIT_CPU_FEATURE_INFO_ENTRY("DS64",			"64-bit DS Area"),
	[__x86_cpu_feature_Intel_MONITOR]	= INIT_CPU_FEATURE_INFO_ENTRY("MONITOR",		"MONITOR/MWAIT instructions"),
	[__x86_cpu_feature_Intel_DS_CPL]		= INIT_CPU_FEATURE_INFO_ENTRY("DS-CPL",		"CPL Qualified Debug Store"),
	[__x86_cpu_feature_Intel_VMX]			= INIT_CPU_FEATURE_INFO_ENTRY("VMX",			"Intel" __encoding_symbol_REGISTERED " Virtual Machine Extensions (VMX)"),
	[__x86_cpu_feature_Intel_SMX]			= INIT_CPU_FEATURE_INFO_ENTRY("SMX",			"Intel" __encoding_symbol_REGISTERED " Safe Mode Extensions (SMX)"),
	[__x86_cpu_feature_Intel_EIST]		= INIT_CPU_FEATURE_INFO_ENTRY("EIST",			"Enhanced Intel" __encoding_symbol_REGISTERED " SpeedStep" __encoding_symbol_REGISTERED " Technology (EIST)"),
	[__x86_cpu_feature_Intel_TM2]			= INIT_CPU_FEATURE_INFO_ENTRY("TM2",			"Thermal Monitor 2"),
	[__x86_cpu_feature_Intel_SSSE3]		= INIT_CPU_FEATURE_INFO_ENTRY("SSSE3",			"Supplemental Streaming SIMD Extensions 3 (SSSE3)"),
	[__x86_cpu_feature_Intel_CTX_ID]		= INIT_CPU_FEATURE_INFO_ENTRY("L1CTXID",		"L1 Context ID"),
	[__x86_cpu_feature_Intel_SDBG]		= INIT_CPU_FEATURE_INFO_ENTRY("SDBG",			"Debug Interface MSR for Silicon debug"),
	[__x86_cpu_feature_Intel_FMA]			= INIT_CPU_FEATURE_INFO_ENTRY("FMA",			"FMA extensions using YMM state"),

	[__x86_cpu_feature_Intel_CMPXCHG16B]	= INIT_CPU_FEATURE_INFO_ENTRY("CMPXCHG16B",	"CMPXCHG16B instruction"),
	[__x86_cpu_feature_Intel_xTPR]			= INIT_CPU_FEATURE_INFO_ENTRY("xTPR",			"Task Priority Message (TPR) update control"),
	[__x86_cpu_feature_Intel_PDCM]			= INIT_CPU_FEATURE_INFO_ENTRY("PDCM",			"Performance/Debug Capability MSR (PDCM)"),
	[__x86_cpu_feature_Intel_PCID]			= INIT_CPU_FEATURE_INFO_ENTRY("PCIOD",			"Process Context ID (PCID)"),
	[__x86_cpu_feature_Intel_DCA]				= INIT_CPU_FEATURE_INFO_ENTRY("DCA",			"Direct Cache Access (DCA)"),
	[__x86_cpu_feature_Intel_SSE4_1]			= INIT_CPU_FEATURE_INFO_ENTRY("SSE4.1",		"Streaming SIMD Extensions 4.1"),
	[__x86_cpu_feature_Intel_SSE4_2]			= INIT_CPU_FEATURE_INFO_ENTRY("SSE4.2",		"Streaming SIMD Extensions 4.2"),
	[__x86_cpu_feature_Intel_x2APIC]			= INIT_CPU_FEATURE_INFO_ENTRY("x2APIC",		"x2 APIC Extensions"),
	[__x86_cpu_feature_Intel_MOVBE]			= INIT_CPU_FEATURE_INFO_ENTRY("MOVBE",			"MOVBE instruction (MOV after byteswap)"),
	[__x86_cpu_feature_Intel_POPCNT]			= INIT_CPU_FEATURE_INFO_ENTRY("POPCNT",		"POPCOUNT instruction"),
	[__x86_cpu_feature_Intel_TSC_Deadline]	= INIT_CPU_FEATURE_INFO_ENTRY("TSC-DM",		"APIC Timer supports the TSC Deadline mode"),
	[__x86_cpu_feature_Intel_AES]				= INIT_CPU_FEATURE_INFO_ENTRY("AES",			"Advanced Encryption System (AES) support"),
	[__x86_cpu_feature_Intel_XSAVE]			= INIT_CPU_FEATURE_INFO_ENTRY("XSAVE",			"XSAVE instruction"),
	[__x86_cpu_feature_Intel_OSXSAVE]		= INIT_CPU_FEATURE_INFO_ENTRY("OSXSAVE",		"XGETBV/XSETBV instructions"),
	[__x86_cpu_feature_Intel_AVX]				= INIT_CPU_FEATURE_INFO_ENTRY("AVX",			"Advanced Vector eXtensions (AVX)"),
	[__x86_cpu_feature_Intel_F16C]			= INIT_CPU_FEATURE_INFO_ENTRY("F16C",			"Half-precision conversion"),
	[__x86_cpu_feature_Intel_RDRAND]			= INIT_CPU_FEATURE_INFO_ENTRY("RDRAND",		"Hardware random number generator"),
	[__x86_cpu_feature_Intel_FSGSBASE]		= INIT_CPU_FEATURE_INFO_ENTRY("FSGSBASE",		"RDFSBASE/RDGSBASE/WRFSBASE/WRGSBASE instructions"),
	[__x86_cpu_feature_Intel_TSCADJMSR]		= INIT_CPU_FEATURE_INFO_ENTRY("TSCADJMSR",	"TSC Adjust MSR"),
	[__x86_cpu_feature_Intel_SGX]				= INIT_CPU_FEATURE_INFO_ENTRY("SGX",			"Intel" __encoding_symbol_REGISTERED " Software Guard Extensions (SGX)"),
	[__x86_cpu_feature_Intel_BMI1]			= INIT_CPU_FEATURE_INFO_ENTRY("BMI1",			"1st group bit manipulation extensions"),
	[__x86_cpu_feature_Intel_HLE]				= INIT_CPU_FEATURE_INFO_ENTRY("HLE",			"1st group bit manipulation extensions"),
	[__x86_cpu_feature_Intel_AVX2]			= INIT_CPU_FEATURE_INFO_ENTRY("AVX2",			"AVX2 instructions"),
	[__x86_cpu_feature_Intel_SMEP]			= INIT_CPU_FEATURE_INFO_ENTRY("SMEP",			"Supervisor Mode Execution Protection (SMEP)"),
	[__x86_cpu_feature_Intel_BMI2]			= INIT_CPU_FEATURE_INFO_ENTRY("BMI2",			"2nd group bit manipulation extensions"),
	[__x86_cpu_feature_Intel_ERMS]			= INIT_CPU_FEATURE_INFO_ENTRY("ERMS",			"Enhanced REP MOVSB/STOSB instructions (ERMS)"),
	[__x86_cpu_feature_Intel_INVPCID]		= INIT_CPU_FEATURE_INFO_ENTRY("INVPCID",		"Invalidate Processor Context ID"),
	[__x86_cpu_feature_Intel_RTM]				= INIT_CPU_FEATURE_INFO_ENTRY("RTM",			"Restricted Transactional Memory (RTM)"),
	[__x86_cpu_feature_Intel_RDT_M]			= INIT_CPU_FEATURE_INFO_ENTRY("RDT-M",			"Intel" __encoding_symbol_REGISTERED " Resource Directory Technology Monitoring (RDTM)"),
	[__x86_cpu_feature_Intel_MPX]				= INIT_CPU_FEATURE_INFO_ENTRY("MPX",			"Memory Protection Extension (MPX)"),
	[__x86_cpu_feature_Intel_RDT_A]			= INIT_CPU_FEATURE_INFO_ENTRY("RDT-A",			"Intel" __encoding_symbol_REGISTERED " Resource Director Technology Allocation (RDTA)"),
	[__x86_cpu_feature_Intel_RDSEED]			= INIT_CPU_FEATURE_INFO_ENTRY("RDSEED",		"RDSEED instruction"),
	[__x86_cpu_feature_Intel_ADX]				= INIT_CPU_FEATURE_INFO_ENTRY("ADX",			"ADCX and ADOX instructions"),
	[__x86_cpu_feature_Intel_SMAP]			= INIT_CPU_FEATURE_INFO_ENTRY("SMAP",			"Supervisor Mode Access Prevention (SMAP)"),
	[__x86_cpu_feature_Intel_CLFLUSHOPT]	= INIT_CPU_FEATURE_INFO_ENTRY("CLFLUSHOPT",	"CLFLUSHOPT instruction"),
	[__x86_cpu_feature_Intel_CLWB]			= INIT_CPU_FEATURE_INFO_ENTRY("CLWB",			"CLWB instruction"),
	[__x86_cpu_feature_Intel_PTRACE]			= INIT_CPU_FEATURE_INFO_ENTRY("PTRACE",		"Intel" __encoding_symbol_REGISTERED " Processor Trace"),
	[__x86_cpu_feature_Intel_SHA]				= INIT_CPU_FEATURE_INFO_ENTRY("SHA",			"Secure Hash Algorithm (SHA) extensions"),
	[__x86_cpu_feature_Intel_PREFETCHWT1]	= INIT_CPU_FEATURE_INFO_ENTRY("PREFETCHWT1",	"PREFETCHWT instruction support"),
	[__x86_cpu_feature_Intel_AVX512VBMI]	= INIT_CPU_FEATURE_INFO_ENTRY("AVX512VBMI",	"AVX512 Vector Bit Manipulation instructions"),
	[__x86_cpu_feature_Intel_UMIP]			= INIT_CPU_FEATURE_INFO_ENTRY("UMIP",			"User-Mode Instruction Prevention (UMIP)"),
	[__x86_cpu_feature_Intel_PKU]				= INIT_CPU_FEATURE_INFO_ENTRY("PKU",			"Protection Keys for Usermode pages (PKU)"),
	[__x86_cpu_feature_Intel_OSPKE]			= INIT_CPU_FEATURE_INFO_ENTRY("OSPKE",			"OS Protection Keys Enable (OSPKE) in CR4.PKE with RDPKRU/WRPKRU"),
	[__x86_cpu_feature_Intel_AVX512_VBMI2]	= INIT_CPU_FEATURE_INFO_ENTRY("AVX512_VBMI2",	"Additional AVX512 Vector Bit Manipulation Instructions (VBMI)"),
	[__x86_cpu_feature_Intel_CET_SS]			= INIT_CPU_FEATURE_INFO_ENTRY("CET-SS",			"Supports CET shadow stack features"),
	[__x86_cpu_feature_Intel_GFNI]			= INIT_CPU_FEATURE_INFO_ENTRY("GFNI",				"Intel Galois Field New Instructions (GFNI)"),
	[__x86_cpu_feature_Intel_VAES]			= INIT_CPU_FEATURE_INFO_ENTRY("VAES",				"Intel Vector AES (VAES)"),
	[__x86_cpu_feature_Intel_VPCLMULQDQ]	= INIT_CPU_FEATURE_INFO_ENTRY("VPCLMULQDQ",		"Intel Vector Carry-Less MULtiplication Double Quadword (VPLCMULQDQ)"),

	[__x86_cpu_feature_Intel_AVX512_VNNI]			= INIT_CPU_FEATURE_INFO_ENTRY("AVX512-VNNI",			"Intel AVX-512 Vector Neural Network Instructions (VNNI)"),
	[__x86_cpu_feature_Intel_AVX512_BITALG]		= INIT_CPU_FEATURE_INFO_ENTRY("AVX512-BITLAG",		"Support for VPOPCNT[B,W] and VPSHUF-BITQMB instructions"),
	[__x86_cpu_feature_Intel_TME]						= INIT_CPU_FEATURE_INFO_ENTRY("TME",					"Intel Total Memory Encryption (TME)"),
	[__x86_cpu_feature_Intel_AVX512_VPOPCNTDQ]	= INIT_CPU_FEATURE_INFO_ENTRY("AVX512-VPOPCNTDQ",	"Vector AVX-512 POPCNT Double Quadword (VPOPCNTDQ) instruction"),
	[__x86_cpu_feature_Intel_LA57]					= INIT_CPU_FEATURE_INFO_ENTRY("LA57",					"5-level page tables"),
	[__x86_cpu_feature_Intel_RDPID]					= INIT_CPU_FEATURE_INFO_ENTRY("RDPID",					"Read Processor ID (RDPID) instruction"),
	[__x86_cpu_feature_Intel_KL]						= INIT_CPU_FEATURE_INFO_ENTRY("KL",						"Support Key Locker"),
	[__x86_cpu_feature_Intel_BUS_LOCK_DETECT]		= INIT_CPU_FEATURE_INFO_ENTRY("BUS-LOCK-DETECT",	"Support support for the OS bus-lock detection"),
	[__x86_cpu_feature_Intel_CLDEMOTE]				= INIT_CPU_FEATURE_INFO_ENTRY("CLDEMOTE",				"CLDEMOTE instruction"),
	[__x86_cpu_feature_Intel_SGX_LC]					= INIT_CPU_FEATURE_INFO_ENTRY("SGX-LC",				"SGX Launch Configuration (SGX_LC)"),
	[__x86_cpu_feature_Intel_AVX512_4VNNIW]		= INIT_CPU_FEATURE_INFO_ENTRY("AVX-4VNNIW",			"AVX-512 Neural Network Instructions"),
	[__x86_cpu_feature_Intel_AVX512_4FMAPS]		= INIT_CPU_FEATURE_INFO_ENTRY("AVX512-4FMAPS",		"AVX-512 Multiply Accumulation Single precision"),
	[__x86_cpu_feature_Intel_PCONFIG]				= INIT_CPU_FEATURE_INFO_ENTRY("PCONFIG",				"Intel PCONFIG"),
	[__x86_cpu_feature_Intel_CET_IBT]				= INIT_CPU_FEATURE_INFO_ENTRY("CET-IBT",				"Supports CET indirect branch tracking features"),
	[__x86_cpu_feature_Intel_SPEC_CTRL]				= INIT_CPU_FEATURE_INFO_ENTRY("SPEC-CTRL",			"Speculation Control (IBRS + IBPB)"),
	[__x86_cpu_feature_Intel_INTEL_STIBP]			= INIT_CPU_FEATURE_INFO_ENTRY("STIBP",					"Single Thread Indirect Branch Predictors (STIBP)"),
	[__x86_cpu_feature_Intel_FLUSH_L1D]				= INIT_CPU_FEATURE_INFO_ENTRY("FLUSH-L1D",			"Flush L1D cache"),
	[__x86_cpu_feature_Intel_ARCH_CAPABILITIES]	= INIT_CPU_FEATURE_INFO_ENTRY("ARCH-CAPABILITIES-MSR", "Intel IA32_ARCH_CAPABILITIES MSR"),
	[__x86_cpu_feature_Intel_CORE_CAPABILITIES]	= INIT_CPU_FEATURE_INFO_ENTRY("CORE-CAPABILITIES-MSR", "Intel IA32_CORE_CAPABILITIES MSR"),
	[__x86_cpu_feature_Intel_SPEC_CTRL_SSBD]		= INIT_CPU_FEATURE_INFO_ENTRY("SPEC-CTRL-SSBD",		"Speculative Store Bypass Disable"),
	[__x86_cpu_feature_Intel_XSAVEOPT]				= INIT_CPU_FEATURE_INFO_ENTRY("XSAVEOPT",				"XSAVEOPT instruction"),
	[__x86_cpu_feature_Intel_XSAVEC]					= INIT_CPU_FEATURE_INFO_ENTRY("XSAVEC",				"XSAVEC and compacted XRSTOR instructions"),
	[__x86_cpu_feature_Intel_XGETBV]					= INIT_CPU_FEATURE_INFO_ENTRY("XGETBV",				"XGETBV instruction"),
	[__x86_cpu_feature_Intel_XSAVES]					= INIT_CPU_FEATURE_INFO_ENTRY("XSAVES",				"XSAVES and XRSTORS instructions"),
	[__x86_cpu_feature_Intel_L3CACHE_RDT_M]		= INIT_CPU_FEATURE_INFO_ENTRY("L3CACHE-RDT-M",		"Support L3 Cache Intel RDT Monitoring"),
	[__x86_cpu_feature_Intel_L3OCCUPANCY_M]		= INIT_CPU_FEATURE_INFO_ENTRY("L3OCCUPANCY-M",		"Support L3 Occupancy Monitoring"),
	[__x86_cpu_feature_Intel_L3TOTAL_BW_M]			= INIT_CPU_FEATURE_INFO_ENTRY("L3TOTAL-BW-M",		"Support L3 Total Bandwidth Monitoring"),
	[__x86_cpu_feature_Intel_L3LOCAL_W_M]			= INIT_CPU_FEATURE_INFO_ENTRY("L3LOCAL-W-M",			"Support L3 Local Bandwidth Monitoring"),

}; /* __arch_x86_CPU_features_description */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_detect_cpu_features
 * Description   : Detect the features and capabilities on the given x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t
__arch_x86_detect_cpu_features (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_probe_cpu_capabilities
 * Description   : Detect the capapilities available on the given x86 CPU @x86cpu.
 ****************************************************************************************************/

extern status_t
__arch_x86_probe_cpu_capabilities (__arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
