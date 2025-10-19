
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    cpu_information.h                                                               **
 **  Description: Enumeration of x86 CPU information from various sources and capabilities.       **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_INFORMATION_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_INFORMATION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <sysconfig.h>
#ifndef __ASSEMBLY__
#	include <types.h>
#	include <cache.h>
#	include <architecture/types.h>
#	include <architecture/machine/processor.h>
#	include <architecture/machine/msr.h>
#	include <architecture/machine/cpuid.h>
#	include <architecture/machine/cpu/cpu_features.h>
#	include <architecture/machine/cpu/cpu_errata.h>
#	include <architecture/machine/cpu/cpu_frequency.h>
#	include <architecture/machine/cpu/cpu_topology.h>
#	include <architecture/machine/cache.h>
#	include <architecture/machine/tlb.h>
#	include <architecture/machine/topology.h>
#	include <classes/cpu.h>
#	include <subsystems/smbios/smbios_information.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define CPU_VENDOR_NAME_LEN	32
#define CPU_BRAND_NAME_LEN		64

#ifndef __ASSEMBLY__

typedef struct __arch_x86_processor_version_info {
	uint8_t	stepping_id;
	uint8_t	family_id;
	uint8_t	model_id;
} __arch_x86_processor_version_info_t;

typedef struct __arch_x86_cpu_CPUID_information {

	const __arch_x86_CPUID_cache_information_t	*	vendor_cache_info_table;
	unsigned int												vendor_citbl_nr_entries;
	const __arch_x86_CPUID_tlb_information_t		*	vendor_tlb_info_table;
	unsigned int												vendor_titbl_nr_entries;

	__arch_x86_CPUID_basic_info_t			basic;
	__arch_x86_CPUID_version_info_t		version;
	__arch_x86_CPUID_features_info_t		features;
	__arch_x86_CPUID_frequency_info_t	frequency;

	__arch_x86_CPUID_processor_type_t			procesor_type;
	__arch_x86_CPUID_processor_brand_string_t	processor_brand_string;

	__arch_x86_CPUID_extended_features_t		extended_features;
	__arch_x86_CPUID_extended_information_t	extended_information;
	__arch_x86_CPUID_extended_topology_t		extended_topology	[__x86_cpu_topology_NR_types];

	__arch_x86_CPUID_cache_and_tlb_info_t					cache_and_tlb;
	__arch_x86_CPUID_deterministic_cache_parameters_t	deterministic_cache_params	[__x86_cache_NR_types];
	__arch_x86_CPUID_prefetch_information_t				prefetch;
	__arch_x86_CPUID_direct_cache_access_info_t			direct_cache_access;

	__arch_x86_CPUID_timestamp_clock_info_t	timestamp_clock;

	__arch_x86_CPUID_thermal_power_info_t				thermal_and_power;
	__arch_x86_CPUID_arch_performance_monitoring_t	performance_monitoring;

	__arch_x86_CPUID_extended_signature_features_t	ext_signature_features;

	__arch_x86_CPUID_extended_state_main_t	extended_state_main;
	__arch_x86_CPUID_extended_state_sub1_t	extended_state_sub;

	__arch_x86_CPUID_RDT_monitoring_t				rdt_monitoring;
	__arch_x86_CPUID_RDT_monitoring_capability_t	rdt_monitoring_capability;
	__arch_x86_CPUID_RDT_allocation_t				rdt_allocation;

	__arch_x86_CPUID_l2_cache_allocation_technology_t	l2_cache_allocation_tech;
	__arch_x86_CPUID_l3_cache_allocation_technology_t	l3_cache_allocation_tech;
	__arch_x86_CPUID_memory_bandwidth_allocation_t		memory_bandwidth_allocation;

	__arch_x86_CPUID_SGX_capability_t	sgx_capability;
	__arch_x86_CPUID_SGX_attribute_t		sgx_attribute;
	__arch_x86_CPUID_SGX_EPC_t				sgx_epc;

	__arch_x86_CPUID_processor_trace_main_t	processor_trace_main;
	__arch_x86_CPUID_processor_trace_sub_t		processor_trace_sub;

	/* SoC vendor-specific information */
	__arch_x86_CPUID_soc_vendor_attribute_main_t	soc_vendor_main;
	__arch_x86_CPUID_soc_vendor_attribute_sub_t	soc_vendor_sub	[3];

	/* There are 3 System-On-Chip Vendor Attribute Enumeration Sub-leaves,
	 * each leaf has 4x dwords of 4 bytes each. */
	char soc_brand_string	[3 * 4 * sizeof(uint32_t)];

} __arch_x86_cpu_CPUID_information_t;

typedef struct __arch_x86_cpu_information {

	__arch_x86_cpu_vendor_t		cpu_vendor_id;
	char								cpu_vendor_name	[CPU_VENDOR_NAME_LEN];
	const char					*	cpu_model_name;									/* for Processor brand index (brand string table) */
	char								cpu_brand_string	[CPU_BRAND_NAME_LEN];	/* for Processor brand string method */

	__arch_x86_processor_version_info_t		version;
	__arch_x86_cpu_frequency_information_t	frequencies;

	struct cache_information {
		__arch_x86_cache_information_t	ci_l1_icache, ci_l1_dcache;
		__arch_x86_cache_information_t	ci_l2_cache;
		__arch_x86_cache_information_t	ci_l3_cache;
		unsigned int							ci_nr_cache_units;
	} cache;

	struct tlb_information {
		__arch_x86_tlb_information_t	ti_l1_itlb;
		__arch_x86_tlb_information_t	ti_l1_dtlb;
		__arch_x86_tlb_information_t	ti_l2_itlb;
		__arch_x86_tlb_information_t	ti_l2_dtlb;
		__arch_x86_tlb_information_t	ti_l2_stlb;
		unsigned int						ti_nr_tlb_units;
	} tlb;

	__arch_x86_cpu_topology_information_t topology_package_id;
	__arch_x86_cpu_topology_information_t topology_core_id;
	__arch_x86_cpu_topology_information_t topology_smt_id;

	/* All information gathered from the CPUID instruction (see above) */
	__arch_x86_cpu_CPUID_information_t	cpuid;

} __arch_x86_cpu_information_t;

typedef __arch_x86_cpu_information_t __arch_cpu_information_t;

#endif /* ! __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_CPU_INFORMATION_H__ */
