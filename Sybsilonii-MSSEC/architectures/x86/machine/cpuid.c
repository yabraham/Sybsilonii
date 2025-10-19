
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/cpuid.c                                                                 **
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
 **   ○ Leaf 00h: Basic CPUID information.                                                        **
 **   ○ Leaf 01h: Version information: Type, Family, Model, and Stepping ID.                      **
 **   ○ Leaf 02h: Cache and TLB information as well as Prefetcher unit information.               **
 **   ○ Leaf 03h: Processor Serial Number (PSN).                                                  **
 **   ○ Leaf 04h: Deterministic Cache Parameters (DCP).                                           **
 **   ○ Leaf 05h: Implementation of MONITOR and MWAIT instructions.                               **
 **   ○ Leaf 06h: Thermal and power management.                                                   **
 **   ○ Leaf 07h: Structured Extended Feature Flags enumeration.                                  **
 **   ○ Leaf 09h: Direct Cache Access (DCA) information.                                          **
 **   ○ Leaf 0Ah: Architectural Performance Monitoring.                                           **
 **   ○ Leaf 0Bh: Extended Topology enumeration.                                                  **
 **   ○ Leaf 0Dh: Processor Extended State enumeration.                                           **
 **   ○ Leaf 0Fh: Intel Resource Directory Technologoy (RDT) Monitoring enumeration.              **
 **   ○ Leaf 0Fh: L3 Cache Intel RDT Monitoring Capability enumeration.                           **
 **   ○ Leaf 10h: Intel Resource Directory Technologoy (RDT) Allocation enumeration.              **
 **   ○ Leaf 10h: L2 Cache Allocation Technologoy enumeration.                                    **
 **   ○ Leaf 10h: L3 Cache Allocation Technologoy enumeration.                                    **
 **   ○ Leaf 10h: Memory Bandwidth Allocation enumeration.                                        **
 **   ○ Leaf 12h: Intel Software Guard eXtensions (SGX) Capability enumeration.                   **
 **   ○ Leaf 12h: Intel SGX Attributes enumeration.                                               **
 **   ○ Leaf 12h: Intel SGX EPC enumeration.                                                      **
 **   ○ Leaf 14h: Intel Processor Trace enumeration.                                              **
 **   ○ Leaf 15h: Timestamp Counter and Nominal Core Crystal Clock information.                   **
 **   ○ Leaf 16h: Processor Frequency information.                                                **
 **   ○ Leaf 17h: System-on-Chip Vendor Attribute enumeration.                                    **
 **                                                                                               **
 **  Extended CPUID leaves:                                                                       **
 **   ○ Leaf 80000000h    : Extended Function CPUID information.                                  **
 **   ○ Leaf 80000001h    : Extended Processor Signature and Feature bits.                        **
 **   ○ Leaf 80000002/3/4h: Processor brand strings.                                              **
 **   ○ Leaf 80000008h    : Linear/physical address size.                                         **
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
#include <architecture/machine/cache.h>
#include <architecture/machine/tlb.h>
#include <architecture/system/objects.h>
#include <architecture/system/devices.h>
#include <architecture/cpu_vendors.h>
#include <ctype.h>
#include <utilities/ilog2.h>
#include <locale/symbols.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const __arch_x86_CPUID_cache_information_t*
	lookup_cache_info_entry (const __arch_x86_CPUID_cache_information_t* cache_info_table,
									 unsigned int table_size, unsigned int desc_index);

static inline const __arch_x86_CPUID_tlb_information_t*
	lookup_tlb_info_entry (const __arch_x86_CPUID_tlb_information_t* tlb_info_table,
								  unsigned int table_size, unsigned int desc_index);

static inline char* format_CPUID_processor_brand_string
	(char* processor_brand_string, size_t max_processor_brand_len, const char* vendor, size_t max_vendor_len);

static inline char* format_CPUID_soc_brand_string (char* soc_brand_string, size_t max_soc_brand_len);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_probe_cpu_basic_with_CPUID
 * Description   : Probe the CPU with the CPUID instruction to interrogate fundamental details such
 *                 as the CPU model and vendor names, version and frequency.
 * Notes         : Probe CPUID EAX=0 (Basic CPUID information)
 ****************************************************************************************************/

extern status_t
__arch_x86_probe_cpu_basic_with_CPUID (__arch_x86_CPUID_basic_info_t *const cpu_basic_info,
													__arch_x86_CPUID_version_info_t *const cpu_version_info,
													__arch_x86_CPUID_features_info_t *const cpu_features_info,
													__arch_x86_CPUID_frequency_info_t *const cpu_frequency_info)
{
	debug_printf_function_trace("cpu_basic_info=%p,cpu_version_info=%p,cpu_features_info=%p,cpu_features_info=%p",
		cpu_basic_info, cpu_version_info, cpu_features_info, cpu_frequency_info);

	function_precondition ( cpu_basic_info != NULL );
	function_precondition ( cpu_version_info != NULL );
	function_precondition ( cpu_features_info != NULL );
	function_precondition ( cpu_frequency_info != NULL );

	debug_printf_trace0("Querying CPU with CPUID instruction leaf 0x00 (Basic)");

	if ( !__arch_x86_CPUID_is_supported() ) {
		define_function_error(__x86_Status_X_CPUID_Not_Supported, "CPUID instruction is not supported");
		return function_error_reference(__x86_Status_X_CPUID_Not_Supported);
	}

	memset(cpu_basic_info, 0, sizeof(*cpu_basic_info));
	memset(cpu_version_info, 0, sizeof(*cpu_version_info));
	memset(cpu_features_info, 0, sizeof(*cpu_features_info));
	memset(cpu_frequency_info, 0, sizeof(*cpu_frequency_info));

	__arch_x86_probe_CPUID_basic_information(cpu_basic_info);

	if ( cpu_basic_info->max_CPUID_level >= 1 ) {
		debug_printf_trace0("Querying CPU with CPUID instruction leaf 0x01 (Version)");
		__arch_x86_probe_CPUID_version_information(cpu_version_info);
		if ( cpu_basic_info->max_CPUID_level >= 2 ) {
			debug_printf_trace0("Querying CPU with CPUID instruction leaf 0x02 (Features)");
			__arch_x86_probe_CPUID_features_information(cpu_features_info);
			if ( cpu_basic_info->max_CPUID_level >= 0x16 ) {
				debug_printf_trace0("Querying CPU with CPUID instruction leaf 0x16 (Frequency)");
				__arch_x86_probe_CPUID_frequency_information(cpu_frequency_info);
			}
		}
	}

	debug_printf_trace("cpu_basic_info.max_CPUID_level=%u.", cpu_basic_info->max_CPUID_level);
	debug_printf_trace("cpu_basic_info.vendor_name=%s.", cpu_basic_info->vendor_name);

	debug_printf_trace("cpu_version_info.processor_type_id=%u.", cpu_version_info->processor_type_id);
	debug_printf_trace("cpu_version_info.family_id=%u.", cpu_version_info->family_id);
	debug_printf_trace("cpu_version_info.model_id=%u.", cpu_version_info->model_id);
	debug_printf_trace("cpu_version_info.stepping_id=%u.", cpu_version_info->stepping_id);
	debug_printf_trace("cpu_version_info.extended_family_id=%u.", cpu_version_info->extended_family_id);
	debug_printf_trace("cpu_version_info.extended_model_id=%u.", cpu_version_info->extended_model_id);
	debug_printf_trace("cpu_version_info.brand_index=%u.", cpu_version_info->brand_index);

	debug_printf_trace("cpu_features_info.clflush_line_size=%u.", cpu_features_info->clflush_line_size);
	debug_printf_trace("cpu_features_info.max_logical_addr_ids=%u.", cpu_features_info->max_logical_addr_ids);
	debug_printf_trace("cpu_features_info.initial_APIC_id=%u.", cpu_features_info->initial_APIC_id);
	debug_printf_trace("cpu_features_info.features_information_mask_0=0x%8.8lx.", cpu_features_info->features_information_mask_0);
	debug_printf_trace("cpu_features_info.features_information_mask_1=0x%8.8lx.", cpu_features_info->features_information_mask_1);

	debug_printf_trace("cpu_frequency_info.base_frequency_MHz=%lu.", cpu_frequency_info->base_frequency_MHz);
	debug_printf_trace("cpu_frequency_info.maximum_frequency_MHz=%lu.", cpu_frequency_info->maximum_frequency_MHz);
	debug_printf_trace("cpu_frequency_info.bus_reference_frequency_MHz=%lu.", cpu_frequency_info->bus_reference_frequency_MHz);

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                                               //
 //  |  CPUID leaf probing functions implementation  |                                              //
 //  V                                               V                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_cache_and_TLB_information
 * Description   : Probe the CPU for the Cache and TLB Information using CPUID functon (leaf) 2h.
 * Notes         : Probe CPUID EAX=0x2 (Cache and TLB information)
 ********************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_cache_and_TLB_information (__arch_x86_CPUID_cache_and_tlb_info_t *const cache_tlb_info)
{
	debug_printf_function_trace("cache_tlb_info=%p", cache_tlb_info);

	function_precondition ( cache_tlb_info != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Cache_and_TLB, 0, &cpuid_info);

	cache_tlb_info->descriptor_bytes[0] = cpuid_info.eax & 0xff;
	cache_tlb_info->descriptor_bytes[1] = (cpuid_info.eax >> 8) & 0xff;
	cache_tlb_info->descriptor_bytes[2] = (cpuid_info.eax >> 16) & 0xff;
	cache_tlb_info->descriptor_bytes[3] = (cpuid_info.eax >> 24) & 0xff;

	cache_tlb_info->descriptor_bytes[4] = cpuid_info.ebx & 0xff;
	cache_tlb_info->descriptor_bytes[5] = (cpuid_info.ebx >> 8) & 0xff;
	cache_tlb_info->descriptor_bytes[6] = (cpuid_info.ebx >> 16) & 0xff;
	cache_tlb_info->descriptor_bytes[7] = (cpuid_info.ebx >> 24) & 0xff;

	cache_tlb_info->descriptor_bytes[8] = cpuid_info.ecx & 0xff;
	cache_tlb_info->descriptor_bytes[9] = (cpuid_info.ecx >> 8) & 0xff;
	cache_tlb_info->descriptor_bytes[10] = (cpuid_info.ecx >> 16) & 0xff;
	cache_tlb_info->descriptor_bytes[11] = (cpuid_info.ecx >> 24) & 0xff;


	cache_tlb_info->descriptor_bytes[12] = cpuid_info.edx & 0xff;
	cache_tlb_info->descriptor_bytes[13] = (cpuid_info.edx >> 8) & 0xff;
	cache_tlb_info->descriptor_bytes[14] = (cpuid_info.edx >> 16) & 0xff;
	cache_tlb_info->descriptor_bytes[15] = (cpuid_info.edx >> 24) & 0xff;

	debug_printf_trace("cache_tlb_info.descriptor_bytes[0]=0x%08.8x.", cache_tlb_info->descriptor_bytes[0]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[1]=0x%08.8x.", cache_tlb_info->descriptor_bytes[1]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[2]=0x%08.8x.", cache_tlb_info->descriptor_bytes[2]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[3]=0x%08.8x.", cache_tlb_info->descriptor_bytes[3]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[4]=0x%08.8x.", cache_tlb_info->descriptor_bytes[4]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[5]=0x%08.8x.", cache_tlb_info->descriptor_bytes[5]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[6]=0x%08.8x.", cache_tlb_info->descriptor_bytes[6]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[7]=0x%08.8x.", cache_tlb_info->descriptor_bytes[7]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[8]=0x%08.8x.", cache_tlb_info->descriptor_bytes[8]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[9]=0x%08.8x.", cache_tlb_info->descriptor_bytes[9]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[10]=0x%08.8x.", cache_tlb_info->descriptor_bytes[10]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[11]=0x%08.8x.", cache_tlb_info->descriptor_bytes[11]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[12]=0x%08.8x.", cache_tlb_info->descriptor_bytes[12]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[13]=0x%08.8x.", cache_tlb_info->descriptor_bytes[13]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[14]=0x%08.8x.", cache_tlb_info->descriptor_bytes[14]);
	debug_printf_trace("cache_tlb_info.descriptor_bytes[15]=0x%08.8x.", cache_tlb_info->descriptor_bytes[15]);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_determinisitc_cache_parameters
 * Description   : Probe the CPU for cache information using CPUID function (leaf) 4h (Deterministic Cache
 *                 Parameters)
 * Notes         : Probe CPUID EAX=0x4 (Deterministic Cache Parameters (DCP))
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_determinisitc_cache_parameters (__arch_x86_CPUID_deterministic_cache_parameters_t *const dcp,
																		 unsigned int cache_level)
{
	debug_printf_function_trace("dcp=%p,cache_level=%u", dcp, cache_level);

	function_precondition ( dcp != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Deterministic_Cache_Params, cache_level, &cpuid_info);

	dcp->cache_type 					= cpuid_info.eax & 0x1f;
	dcp->cache_level					= (cpuid_info.eax >> 5) & 0x7;
	dcp->self_init						= (cpuid_info.eax >> 8) & 1;
	dcp->is_fully_associative		= (cpuid_info.eax >> 9) & 1;
	dcp->nr_logical_processor_ids	= (cpuid_info.eax >> 14) & 0xfff;
	dcp->nr_processor_core_ids		= (cpuid_info.ebx >> 26) & 0xfff;
	dcp->line_size						= cpuid_info.ebx & 0xfff;
	dcp->nr_partitions				= (cpuid_info.ebx >> 12) & 0x3ff;
	dcp->associativity				= (cpuid_info.ebx >> 22) & 0x3ff;	/* # of ways */
	dcp->nr_sets						= cpuid_info.ecx;
	dcp->writeback_invalidate		= cpuid_info.edx & 1;
	dcp->inclusiveness				= (cpuid_info.edx >> 1) & 1;
	dcp->complex_cache_indexing	= (cpuid_info.edx >> 2) & 1;

	debug_printf_trace("dcp->cache_type=%u.", dcp->cache_type);
	debug_printf_trace("dcp->cache_level=%d.", dcp->cache_level);
	debug_printf_trace("dcp->self_init=%d.", dcp->self_init);
	debug_printf_trace("dcp->is_fully_associative=%d.", dcp->is_fully_associative);
	debug_printf_trace("dcp->nr_logical_processor_ids=%u.", dcp->nr_logical_processor_ids);
	debug_printf_trace("dcp->nr_processor_core_ids=%u.", dcp->nr_processor_core_ids);
	debug_printf_trace("dcp->line_size=%u.", dcp->line_size);
	debug_printf_trace("dcp->associativity=%u.", dcp->associativity);
	debug_printf_trace("dcp->nr_partitions=%u.", dcp->nr_partitions);
	debug_printf_trace("dcp->nr_sets=%u.", dcp->nr_sets);
	debug_printf_trace("dcp->writeback_invalidate=%d.", dcp->writeback_invalidate);
	debug_printf_trace("dcp->inclusiveness=%d.", dcp->inclusiveness);
	debug_printf_trace("dcp->complex_cache_indexing=%d.", dcp->complex_cache_indexing);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_thermal_and_power
 * Description   : Probe the CPU for Thermal and Power Management using CPUID function (leaf) 6h.
 * Notes         : Probe CPUID EAX=0x6 (Thermal and power management)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_thermal_and_power (__arch_x86_CPUID_thermal_power_info_t *const thermal_and_power)
{
	debug_printf_function_trace("thermal_and_power=%p", thermal_and_power);

	function_precondition ( thermal_and_power != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Thermal_and_Power, 0, &cpuid_info);

	thermal_and_power->digital_temperature_supported	= cpuid_info.eax & 1;
	thermal_and_power->turbo_boost_available				= (cpuid_info.eax >> 1) & 1;
	thermal_and_power->arat_supported						= (cpuid_info.eax >> 2) & 1;
	thermal_and_power->pln_supported							= (cpuid_info.eax >> 4) & 1;
	thermal_and_power->ecmd_supported						= (cpuid_info.eax >> 5) & 1;
	thermal_and_power->ptm_supported							= (cpuid_info.eax >> 6) & 1;
	thermal_and_power->hwp_supported							= (cpuid_info.eax >> 7) & 1;
	thermal_and_power->hwp_notification						= (cpuid_info.eax >> 8) & 1;
	thermal_and_power->hwp_activity_window					= (cpuid_info.eax >> 9) & 1;
	thermal_and_power->hwp_energy_performance_pref		= (cpuid_info.eax >> 10) & 1;
	thermal_and_power->hwp_package_level_req				= (cpuid_info.eax >> 11) & 1;
	thermal_and_power->hdc_supported							= (cpuid_info.eax >> 13) & 1;
	thermal_and_power->num_dts_intr_threshold				= cpuid_info.ebx & 0xf;
	thermal_and_power->hw_coordination_feedback			= cpuid_info.ecx & 1;
	thermal_and_power->performance_energy_bias			= (cpuid_info.ecx >> 3) & 1;

	debug_printf_trace("thermal_and_power->digital_temperature_supported=%u.", thermal_and_power->digital_temperature_supported);
	debug_printf_trace("thermal_and_power->turbo_boost_available=%u.", thermal_and_power->turbo_boost_available);
	debug_printf_trace("thermal_and_power->arat_supported=%u.", thermal_and_power->arat_supported);
	debug_printf_trace("thermal_and_power->pln_supported=%u.", thermal_and_power->pln_supported);
	debug_printf_trace("thermal_and_power->ecmd_supported=%u.", thermal_and_power->ecmd_supported);
	debug_printf_trace("thermal_and_power->ptm_supported=%u.", thermal_and_power->ptm_supported);
	debug_printf_trace("thermal_and_power->hwp_supported=%u.", thermal_and_power->hwp_supported);
	debug_printf_trace("thermal_and_power->hwp_notification=%u.", thermal_and_power->hwp_notification);
	debug_printf_trace("thermal_and_power->hwp_activity_window=%u.", thermal_and_power->hwp_activity_window);
	debug_printf_trace("thermal_and_power->hwp_energy_performance_pref=%u.", thermal_and_power->hwp_energy_performance_pref);
	debug_printf_trace("thermal_and_power->hwp_package_level_req=%u.", thermal_and_power->hwp_package_level_req);
	debug_printf_trace("thermal_and_power->hdc_supported=%u.", thermal_and_power->hdc_supported);
	debug_printf_trace("thermal_and_power->num_dts_intr_threshold=%u.", thermal_and_power->num_dts_intr_threshold);
	debug_printf_trace("thermal_and_power->hw_coordination_feedback=%u.", thermal_and_power->hw_coordination_feedback);
	debug_printf_trace("thermal_and_power->performance_energy_bias=%u.", thermal_and_power->performance_energy_bias);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_features
 * Description   : Probe the CPU for Structured Extended Feature Flags Enumeration w/ CPUID functon (leaf) 7h
 * Notes         : Probe CPUID EAX=0x7 (Structured Extended Feature Flags)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_features (__arch_x86_CPUID_extended_features_t* ext_features)
{
	debug_printf_function_trace("ext_features=%p", ext_features);

	function_precondition ( ext_features != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };

	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_Features, /*ECX*/ 0, &cpuid_info);

	ext_features->max_function_number								= cpuid_info.eax;

	ext_features->fsgsbase												= cpuid_info.ebx & 1;
	ext_features->feature_tsc_adjust_msr							= (cpuid_info.ebx >> 1) & 1;
	ext_features->feature_sgx_supported								= (cpuid_info.ebx >> 2) & 1;
	ext_features->feature_bmi_supported								= (cpuid_info.ebx >> 3) & 1;
	ext_features->feature_hle_supported								= (cpuid_info.ebx >> 4) & 1;
	ext_features->feature_avx2_supported							= (cpuid_info.ebx >> 5) & 1;
	ext_features->fdp_exceptn_only									= (cpuid_info.ebx >> 6) & 1;
	ext_features->feature_smep_supported							= (cpuid_info.ebx >> 7) & 1;
	ext_features->feature_bmi2_supported							= (cpuid_info.ebx >> 8) & 1;
	ext_features->feature_erep_movsb_supported					= (cpuid_info.ebx >> 9) & 1;
	ext_features->feature_invpcid_supported						= (cpuid_info.ebx >> 10) & 1;
	ext_features->feature_rtm_supported								= (cpuid_info.ebx >> 11) & 1;
	ext_features->feature_rdt_m_supported							= (cpuid_info.ebx >> 12) & 1;
	ext_features->fpu_deprecated_cs_ds								= (cpuid_info.ebx >> 13) & 1;
	ext_features->feature_mpx_supported								= (cpuid_info.ebx >> 14) & 1;
	ext_features->feature_rdt_a_supported							= (cpuid_info.ebx >> 15) & 1;
	ext_features->feature_avx512f_supported						= (cpuid_info.ebx >> 16) & 1;
	ext_features->feature_avx512dq_supported						= (cpuid_info.ebx >> 17) & 1;
	ext_features->feature_rdseed_supported							= (cpuid_info.ebx >> 18) & 1;
	ext_features->feature_adx_supported								= (cpuid_info.ebx >> 19) & 1;
	ext_features->feature_smap_supported							= (cpuid_info.ebx >> 20) & 1;
	ext_features->feature_avx512ifma_supported					= (cpuid_info.ebx >> 21) & 1;
	ext_features->feature_clflushopt_supported					= (cpuid_info.ebx >> 23) & 1;
	ext_features->feature_clwb_supported							= (cpuid_info.ebx >> 24) & 1;
	ext_features->intel_proc_trace_supported						= (cpuid_info.ebx >> 25) & 1;
	ext_features->feature_avx512pf_supported						= (cpuid_info.ebx >> 26) & 1;
	ext_features->feature_avx512er_supported						= (cpuid_info.ebx >> 27) & 1;
	ext_features->feature_avx512cd_supported						= (cpuid_info.ebx >> 28) & 1;
	ext_features->feature_sha_supported								= (cpuid_info.ebx >> 29) & 1;
	ext_features->feature_avx512bw_supported						= (cpuid_info.ebx >> 30) & 1;
	ext_features->feature_avx512vl_supported						= (cpuid_info.ebx >> 31) & 1;

	ext_features->feature_prefetchwt1_supported					= cpuid_info.ecx & 1;
	ext_features->feature_avx512vbmi_supported					= (cpuid_info.ecx >> 1) & 1;
	ext_features->feature_umip_supported							= (cpuid_info.ecx >> 2) & 1;
	ext_features->feature_pku_supported								= (cpuid_info.ecx >> 3) & 1;
	ext_features->feature_ospke_supported							= (cpuid_info.ecx >> 4) & 1;
	ext_features->feature_waitpkg_supported						= (cpuid_info.ecx >> 5) & 1;
	ext_features->feature_avx512vbmi2_supported					= (cpuid_info.ecx >> 6) & 1;
	ext_features->feature_cet_ss_shstk_supported					= (cpuid_info.ecx >> 7) & 1;
	ext_features->feature_gfni_supported							= (cpuid_info.ecx >> 8) & 1;
	ext_features->feature_vaes_supported							= (cpuid_info.ecx >> 9) & 1;
	ext_features->feature_vpclmulqdq_supported					= (cpuid_info.ecx >> 10) & 1;
	ext_features->feature_avx512vnni_supported					= (cpuid_info.ecx >> 11) & 1;
	ext_features->feature_avx512bitalg_supported					= (cpuid_info.ecx >> 12) & 1;
	ext_features->feature_tme_en_supported							= (cpuid_info.ecx >> 13) & 1;
	ext_features->feature_avx512vpopcntdq_supported				= (cpuid_info.ecx >> 14) & 1;
	ext_features->feature_fzm_supported								= (cpuid_info.ecx >> 15) & 1;
	ext_features->feature_la57_supported							= (cpuid_info.ecx >> 16) & 1;
	ext_features->mawau64bit_value									= (cpuid_info.ecx >> 17) & 0x1f;
	ext_features->feature_rdpid_supported							= (cpuid_info.ecx >> 22) & 1;
	ext_features->feature_kl_supported								= (cpuid_info.ecx >> 23) & 1;
	ext_features->feature_buslock_detect_supported				= (cpuid_info.ecx >> 24) & 1;
	ext_features->feature_cldemote_supported						= (cpuid_info.ecx >> 25) & 1;
	ext_features->feature_mprr_supported							= (cpuid_info.ecx >> 26) & 1;
	ext_features->feature_movdiri_supported						= (cpuid_info.ecx >> 27) & 1;
	ext_features->feature_movdiri64b_supported					= (cpuid_info.ecx >> 28) & 1;
	ext_features->feature_enqcmd_supported							= (cpuid_info.ecx >> 29) & 1;
	ext_features->feature_sgx_lc_supported							= (cpuid_info.ecx >> 30) & 1;
	ext_features->feature_pks_supported								= (cpuid_info.ecx >> 31) & 1;

	ext_features->feature_sgx_tem_supported						= cpuid_info.edx & 1;
	ext_features->feature_sgx_keys_supported						= (cpuid_info.edx >> 1) & 1;
	ext_features->feature_avx512_4vnniw_supported				= (cpuid_info.edx >> 2) & 1;
	ext_features->feature_avx512_4fmaps_supported				= (cpuid_info.edx >> 3) & 1;
	ext_features->feature_fsrm_supported							= (cpuid_info.edx >> 4) & 1;
	ext_features->feature_uintr_supported							= (cpuid_info.edx >> 5) & 1;
	ext_features->feature_avx512vp2intersect_supported			= (cpuid_info.edx >> 8) & 1;
	ext_features->feature_srbds_ctrl_supported					= (cpuid_info.edx >> 9) & 1;
	ext_features->feature_md_clear_supported						= (cpuid_info.edx >> 10) & 1;
	ext_features->feature_rtm_always_abort_supported			= (cpuid_info.edx >> 11) & 1;
	ext_features->feature_tsx_force_abort_supported				= (cpuid_info.edx >> 13) & 1;
	ext_features->feature_serialize_supported						= (cpuid_info.edx >> 14) & 1;
	ext_features->feature_hybrid_supported							= (cpuid_info.edx >> 15) & 1;
	ext_features->feature_tsxldtrk_supported						= (cpuid_info.edx >> 16) & 1;
	ext_features->feature_pconfig_supported						= (cpuid_info.edx >> 18) & 1;
	ext_features->feature_lbr_supported								= (cpuid_info.edx >> 19) & 1;
	ext_features->feature_cet_ibt_supported						= (cpuid_info.edx >> 20) & 1;
	ext_features->feature_amx_bf16_supported						= (cpuid_info.edx >> 22) & 1;
	ext_features->feature_avx512fp16_supported					= (cpuid_info.edx >> 23) & 1;
	ext_features->feature_amx_tile_supported						= (cpuid_info.edx >> 24) & 1;
	ext_features->feature_amx_int8_supported						= (cpuid_info.edx >> 25) & 1;
	ext_features->feature_ibrs_supported							= (cpuid_info.edx >> 26) & 1;
	ext_features->feature_stibp_supported							= (cpuid_info.edx >> 27) & 1;
	ext_features->feature_L1D_FLUSH_supported						= (cpuid_info.edx >> 28) & 1;
	ext_features->feature_ia32_arch_capabilities_supported	= (cpuid_info.edx >> 29) & 1;
	ext_features->feature_ia32_core_capabilities_supported	= (cpuid_info.edx >> 30) & 1;
	ext_features->feature_ssbd_supported							= (cpuid_info.edx >> 31) & 1;

	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_Features, /*ECX*/ 1, &cpuid_info);

	ext_features->feature_sha512_supported							= cpuid_info.eax & 1;
	ext_features->feature_sm3_supported								= (cpuid_info.eax >> 1) & 1;
	ext_features->feature_sm4_supported								= (cpuid_info.eax >> 2) & 1;
	ext_features->feature_raoint_supported							= (cpuid_info.eax >> 3) & 1;
	ext_features->feature_avx_vnni_supported						= (cpuid_info.eax >> 4) & 1;
	ext_features->feature_avx512bf16_supported					= (cpuid_info.eax >> 5) & 1;
	ext_features->feature_lass_supported							= (cpuid_info.eax >> 6) & 1;
	ext_features->feature_cmpccxadd_supported						= (cpuid_info.eax >> 7) & 1;
	ext_features->feature_archperfmonext_supported				= (cpuid_info.eax >> 8) & 1;
	ext_features->feature_dedup_supported							= (cpuid_info.eax >> 9) & 1;
	ext_features->feature_fzrm_supported							= (cpuid_info.eax >> 10) & 1;
	ext_features->feature_fsrs_supported							= (cpuid_info.eax >> 11) & 1;
	ext_features->feature_rsrcs_supported							= (cpuid_info.eax >> 12) & 1;
	ext_features->feature_fred_supported							= (cpuid_info.eax >> 17) & 1;
	ext_features->feature_lkgs_supported							= (cpuid_info.eax >> 10) & 1;
	ext_features->feature_wrmsrns_supported						= (cpuid_info.eax >> 18) & 1;
	ext_features->feature_amx_fp16_supported						= (cpuid_info.eax >> 21) & 1;
	ext_features->feature_hreset_supported							= (cpuid_info.eax >> 22) & 1;
	ext_features->feature_avx_ifma_supported						= (cpuid_info.eax >> 23) & 1;
	ext_features->feature_lam_supported								= (cpuid_info.eax >> 26) & 1;
	ext_features->feature_msrlist_supported						= (cpuid_info.eax >> 27) & 1;

	ext_features->feature_IA32_PPIN_CTL_supported				= cpuid_info.ebx & 1;
	ext_features->feature_pbndkb_supported							= (cpuid_info.ebx >> 1) & 1;
	ext_features->feature_avx_vnni_int8_supported				= (cpuid_info.edx >> 4) & 1;
	ext_features->feature_avx_ne_convert_supported				= (cpuid_info.edx >> 5) & 1;
	ext_features->feature_amx_complex_supported					= (cpuid_info.edx >> 8) & 1;
	ext_features->feature_avx_vnni_int16_supported				= (cpuid_info.edx >> 10) & 1;
	ext_features->feature_prefetchi_supported						= (cpuid_info.edx >> 14) & 1;
	ext_features->feature_user_msr_supported						= (cpuid_info.edx >> 15) & 1;
	ext_features->feature_uiret_uif_from_rflags_supported		= (cpuid_info.edx >> 17) & 1;
	ext_features->feature_cet_sss_supported						= (cpuid_info.edx >> 18) & 1;
	ext_features->feature_avx10_supported							= (cpuid_info.edx >> 19) & 1;
	ext_features->feature_apx_f_supported							= (cpuid_info.edx >> 21) & 1;

	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_Features, /*ECX*/ 2, &cpuid_info);

	ext_features->feature_psfd_supported							= cpuid_info.edx & 1;
	ext_features->feature_ipred_ctrl_supported					= (cpuid_info.edx >> 1) & 1;
	ext_features->feature_rrsba_ctrl_supported					= (cpuid_info.edx >> 2) & 1;
	ext_features->feature_ddpd_u_supported							= (cpuid_info.edx >> 4) & 1;
	ext_features->feature_bhi_ctrl_supported						= (cpuid_info.edx >> 5) & 1;
	ext_features->feature_mcdt_no_supported						= (cpuid_info.edx >> 6) & 1;

	debug_printf_trace("ext_features->max_function_number=%d.", ext_features->max_function_number);
	debug_printf_trace("ext_features->fsgsbase=%d.", ext_features->fsgsbase);
	debug_printf_trace("ext_features->feature_tsc_adjust_msr=%d.", ext_features->feature_tsc_adjust_msr);
	debug_printf_trace("ext_features->feature_sgx_supported=%d.", ext_features->feature_sgx_supported);
	debug_printf_trace("ext_features->feature_bmi_supported=%d.", ext_features->feature_bmi_supported);
	debug_printf_trace("ext_features->feature_hle_supported=%d.", ext_features->feature_hle_supported);
	debug_printf_trace("ext_features->feature_avx2_supported=%d.", ext_features->feature_avx2_supported);
	debug_printf_trace("ext_features->fdp_exceptn_only=%d.", ext_features->fdp_exceptn_only);
	debug_printf_trace("ext_features->feature_smep_supported=%d.", ext_features->feature_smep_supported);
	debug_printf_trace("ext_features->feature_bmi2_supported=%d.", ext_features->feature_bmi2_supported);
	debug_printf_trace("ext_features->feature_erep_movsb_supported=%d.", ext_features->feature_erep_movsb_supported);
	debug_printf_trace("ext_features->feature_invpcid_supported=%d.", ext_features->feature_invpcid_supported);
	debug_printf_trace("ext_features->feature_rtm_supported=%d.", ext_features->feature_rtm_supported);
	debug_printf_trace("ext_features->feature_rdt_m_supported=%d.", ext_features->feature_rdt_m_supported);
	debug_printf_trace("ext_features->fpu_deprecated_cs_ds=%d.", ext_features->fpu_deprecated_cs_ds);
	debug_printf_trace("ext_features->feature_mpx_supported=%d.", ext_features->feature_mpx_supported);
	debug_printf_trace("ext_features->feature_rdt_a_supported=%d.", ext_features->feature_rdt_a_supported);
	debug_printf_trace("ext_features->feature_avx512f_supported=%d.", ext_features->feature_avx512f_supported);
	debug_printf_trace("ext_features->feature_avx512dq_supported=%d.", ext_features->feature_avx512dq_supported);
	debug_printf_trace("ext_features->feature_rdseed_supported=%d.", ext_features->feature_rdseed_supported);
	debug_printf_trace("ext_features->feature_adx_supported=%d.", ext_features->feature_adx_supported);
	debug_printf_trace("ext_features->feature_smap_supported=%d.", ext_features->feature_smap_supported);
	debug_printf_trace("ext_features->feature_avx512ifma_supported=%d.", ext_features->feature_avx512ifma_supported);
	debug_printf_trace("ext_features->feature_clflushopt_supported=%d.", ext_features->feature_clflushopt_supported);
	debug_printf_trace("ext_features->feature_clwb_supported=%d.", ext_features->feature_clwb_supported);
	debug_printf_trace("ext_features->intel_proc_trace_supported=%d.", ext_features->intel_proc_trace_supported);
	debug_printf_trace("ext_features->feature_avx512pf_supported=%d.", ext_features->feature_avx512pf_supported);
	debug_printf_trace("ext_features->feature_avx512er_supported=%d.", ext_features->feature_avx512er_supported);
	debug_printf_trace("ext_features->feature_avx512cd_supported=%d.", ext_features->feature_avx512cd_supported);
	debug_printf_trace("ext_features->feature_sha_supported=%d.", ext_features->feature_sha_supported);
	debug_printf_trace("ext_features->feature_avx512bw_supported=%d.", ext_features->feature_avx512bw_supported);
	debug_printf_trace("ext_features->feature_avx512vl_supported=%d.", ext_features->feature_avx512vl_supported);
	debug_printf_trace("ext_features->feature_prefetchwt1_supported=%d.", ext_features->feature_prefetchwt1_supported);
	debug_printf_trace("ext_features->feature_avx512vbmi_supported=%d.", ext_features->feature_avx512vbmi_supported);
	debug_printf_trace("ext_features->feature_umip_supported=%d.", ext_features->feature_umip_supported);
	debug_printf_trace("ext_features->feature_pku_supported=%d.", ext_features->feature_pku_supported);
	debug_printf_trace("ext_features->feature_ospke_supported=%d.", ext_features->feature_ospke_supported);
	debug_printf_trace("ext_features->feature_waitpkg_supported=%d.", ext_features->feature_waitpkg_supported);
	debug_printf_trace("ext_features->feature_avx512vbmi2_supported=%d.", ext_features->feature_avx512vbmi2_supported);
	debug_printf_trace("ext_features->feature_cet_ss_shstk_supported=%d.", ext_features->feature_cet_ss_shstk_supported);
	debug_printf_trace("ext_features->feature_gfni_supported=%d.", ext_features->feature_gfni_supported);
	debug_printf_trace("ext_features->feature_vaes_supported=%d.", ext_features->feature_vaes_supported);
	debug_printf_trace("ext_features->feature_vpclmulqdq_supported=%d.", ext_features->feature_vpclmulqdq_supported);
	debug_printf_trace("ext_features->feature_avx512vnni_supported=%d.", ext_features->feature_avx512vnni_supported);
	debug_printf_trace("ext_features->feature_avx512bitalg_supported=%d.", ext_features->feature_avx512bitalg_supported);
	debug_printf_trace("ext_features->feature_tme_en_supported=%d.", ext_features->feature_tme_en_supported);
	debug_printf_trace("ext_features->feature_avx512vpopcntdq_supported=%d.", ext_features->feature_avx512vpopcntdq_supported);
	debug_printf_trace("ext_features->feature_fzm_supported=%d.", ext_features->feature_fzm_supported);
	debug_printf_trace("ext_features->feature_la57_supported=%d.", ext_features->feature_la57_supported);
	debug_printf_trace("ext_features->mawau64bit_value=%u.", ext_features->mawau64bit_value);
	debug_printf_trace("ext_features->feature_rdpid_supported=%d.", ext_features->feature_rdpid_supported);
	debug_printf_trace("ext_features->feature_kl_supported=%d.", ext_features->feature_kl_supported);
	debug_printf_trace("ext_features->feature_buslock_detect_supported=%d.", ext_features->feature_buslock_detect_supported);
	debug_printf_trace("ext_features->feature_cldemote_supported=%d.", ext_features->feature_cldemote_supported);
	debug_printf_trace("ext_features->feature_mprr_supported=%d.", ext_features->feature_mprr_supported);
	debug_printf_trace("ext_features->feature_movdiri_supported=%d.", ext_features->feature_movdiri_supported);
	debug_printf_trace("ext_features->feature_movdiri64b_supported=%d.", ext_features->feature_movdiri64b_supported);
	debug_printf_trace("ext_features->feature_enqcmd_supported=%d.", ext_features->feature_enqcmd_supported);
	debug_printf_trace("ext_features->feature_sgx_lc_supported=%d.", ext_features->feature_sgx_lc_supported);
	debug_printf_trace("ext_features->feature_pks_supported=%d.", ext_features->feature_pks_supported);
	debug_printf_trace("ext_features->feature_sgx_tem_supported=%d.", ext_features->feature_sgx_tem_supported);
	debug_printf_trace("ext_features->feature_sgx_keys_supported=%d.", ext_features->feature_sgx_keys_supported);
	debug_printf_trace("ext_features->feature_avx512_4vnniw_supported=%d.", ext_features->feature_avx512_4vnniw_supported);
	debug_printf_trace("ext_features->feature_avx512_4fmaps_supported=%d.", ext_features->feature_avx512_4fmaps_supported);
	debug_printf_trace("ext_features->feature_fsrm_supported=%d.", ext_features->feature_fsrm_supported);
	debug_printf_trace("ext_features->feature_uintr_supported=%d.", ext_features->feature_uintr_supported);
	debug_printf_trace("ext_features->feature_avx512vp2intersect_supported=%d.", ext_features->feature_avx512vp2intersect_supported);
	debug_printf_trace("ext_features->feature_srbds_ctrl_supported=%d.", ext_features->feature_srbds_ctrl_supported);
	debug_printf_trace("ext_features->feature_md_clear_supported=%d.", ext_features->feature_md_clear_supported);
	debug_printf_trace("ext_features->feature_rtm_always_abort_supported=%d.", ext_features->feature_rtm_always_abort_supported);
	debug_printf_trace("ext_features->feature_tsx_force_abort_supported=%d.", ext_features->feature_tsx_force_abort_supported);
	debug_printf_trace("ext_features->feature_serialize_supported=%d.", ext_features->feature_serialize_supported);
	debug_printf_trace("ext_features->feature_hybrid_supported=%d.", ext_features->feature_hybrid_supported);
	debug_printf_trace("ext_features->feature_tsxldtrk_supported=%d.", ext_features->feature_tsxldtrk_supported);
	debug_printf_trace("ext_features->feature_pconfig_supported=%d.", ext_features->feature_pconfig_supported);
	debug_printf_trace("ext_features->feature_lbr_supported=%d.", ext_features->feature_lbr_supported);
	debug_printf_trace("ext_features->feature_cet_ibt_supported=%d.", ext_features->feature_cet_ibt_supported);
	debug_printf_trace("ext_features->feature_amx_bf16_supported=%d.", ext_features->feature_amx_bf16_supported);
	debug_printf_trace("ext_features->feature_avx512fp16_supported=%d.", ext_features->feature_avx512fp16_supported);
	debug_printf_trace("ext_features->feature_amx_tile_supported=%d.", ext_features->feature_amx_tile_supported);
	debug_printf_trace("ext_features->feature_amx_int8_supported=%d.", ext_features->feature_amx_int8_supported);
	debug_printf_trace("ext_features->feature_ibrs_supported=%d.", ext_features->feature_ibrs_supported);
	debug_printf_trace("ext_features->feature_stibp_supported=%d.", ext_features->feature_stibp_supported);
	debug_printf_trace("ext_features->feature_L1D_FLUSH_supported=%d.", ext_features->feature_L1D_FLUSH_supported);
	debug_printf_trace("ext_features->feature_ia32_arch_capabilities_supported=%d.", ext_features->feature_ia32_arch_capabilities_supported);
	debug_printf_trace("ext_features->feature_ia32_core_capabilities_supported=%d.", ext_features->feature_ia32_core_capabilities_supported);
	debug_printf_trace("ext_features->feature_ssbd_supported=%d.", ext_features->feature_ssbd_supported);

	debug_printf_trace("ext_features->feature_sha512_supported=%d.", ext_features->feature_sha512_supported);
	debug_printf_trace("ext_features->feature_sm3_supported=%d.", ext_features->feature_sm3_supported);
	debug_printf_trace("ext_features->feature_sm4_supported=%d.", ext_features->feature_sm4_supported);
	debug_printf_trace("ext_features->feature_raoint_supported=%d.", ext_features->feature_raoint_supported);
	debug_printf_trace("ext_features->feature_avx_vnni_supported=%d.", ext_features->feature_avx_vnni_supported);
	debug_printf_trace("ext_features->feature_avx512bf16_supported=%d.", ext_features->feature_avx512bf16_supported);
	debug_printf_trace("ext_features->feature_lass_supported=%d.", ext_features->feature_lass_supported);
	debug_printf_trace("ext_features->feature_cmpccxadd_supported=%d.", ext_features->feature_cmpccxadd_supported);
	debug_printf_trace("ext_features->feature_archperfmonext_supported=%d.", ext_features->feature_archperfmonext_supported);
	debug_printf_trace("ext_features->feature_dedup_supported=%d.", ext_features->feature_dedup_supported);
	debug_printf_trace("ext_features->feature_fzrm_supported=%d.", ext_features->feature_fzrm_supported);
	debug_printf_trace("ext_features->feature_fsrs_supported=%d.", ext_features->feature_fsrs_supported);
	debug_printf_trace("ext_features->feature_rsrcs_supported=%d.", ext_features->feature_rsrcs_supported);
	debug_printf_trace("ext_features->feature_fred_supported=%d.", ext_features->feature_fred_supported);
	debug_printf_trace("ext_features->feature_lkgs_supported=%d.", ext_features->feature_lkgs_supported);
	debug_printf_trace("ext_features->feature_wrmsrns_supported=%d.", ext_features->feature_wrmsrns_supported);
	debug_printf_trace("ext_features->feature_amx_fp16_supported=%d.", ext_features->feature_amx_fp16_supported);
	debug_printf_trace("ext_features->feature_hreset_supported=%d.", ext_features->feature_hreset_supported);
	debug_printf_trace("ext_features->feature_avx_ifma_supported=%d.", ext_features->feature_avx_ifma_supported);
	debug_printf_trace("ext_features->feature_lam_supported=%d.", ext_features->feature_lam_supported);
	debug_printf_trace("ext_features->feature_msrlist_supported=%d.", ext_features->feature_msrlist_supported);
	debug_printf_trace("ext_features->feature_IA32_PPIN_CTL_supported=%d.", ext_features->feature_IA32_PPIN_CTL_supported);
	debug_printf_trace("ext_features->feature_pbndkb_supported=%d.", ext_features->feature_pbndkb_supported);
	debug_printf_trace("ext_features->feature_avx_vnni_int8_supported=%d.", ext_features->feature_avx_vnni_int8_supported);
	debug_printf_trace("ext_features->feature_avx_ne_convert_supported=%d.", ext_features->feature_avx_ne_convert_supported);
	debug_printf_trace("ext_features->feature_amx_complex_supported=%d.", ext_features->feature_amx_complex_supported);
	debug_printf_trace("ext_features->feature_avx_vnni_int16_supported=%d.", ext_features->feature_avx_vnni_int16_supported);
	debug_printf_trace("ext_features->feature_prefetchi_supported=%d.", ext_features->feature_prefetchi_supported);
	debug_printf_trace("ext_features->feature_user_msr_supported=%d.", ext_features->feature_user_msr_supported);
	debug_printf_trace("ext_features->feature_uiret_uif_from_rflags_supported=%d.", ext_features->feature_uiret_uif_from_rflags_supported);
	debug_printf_trace("ext_features->feature_cet_sss_supported=%d.", ext_features->feature_cet_sss_supported);
	debug_printf_trace("ext_features->feature_avx10_supported=%d.", ext_features->feature_avx10_supported);
	debug_printf_trace("ext_features->feature_apx_f_supported=%d.", ext_features->feature_apx_f_supported);

	debug_printf_trace("ext_features->feature_psfd_supported=%d.", ext_features->feature_psfd_supported);
	debug_printf_trace("ext_features->feature_ipred_ctrl_supported=%d.", ext_features->feature_ipred_ctrl_supported);
	debug_printf_trace("ext_features->feature_rrsba_ctrl_supported=%d.", ext_features->feature_rrsba_ctrl_supported);
	debug_printf_trace("ext_features->feature_ddpd_u_supported=%d.", ext_features->feature_ddpd_u_supported);
	debug_printf_trace("ext_features->feature_bhi_ctrl_supported=%d.", ext_features->feature_bhi_ctrl_supported);
	debug_printf_trace("ext_features->feature_mcdt_no_supported=%d.", ext_features->feature_mcdt_no_supported);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_direct_cache_access
 * Description   : Probe the CPU for Direct Cache Access Information using CPUID function (leaf) 9h
 * Notes         : Probe CPUID EAX=0x9 (Direct Cache Access (DCA) information)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_direct_cache_access (__arch_x86_CPUID_direct_cache_access_info_t *const dca_info)
{
	debug_printf_function_trace("dca_info=%p", dca_info);

	function_precondition ( dca_info != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Direct_Cache_Access, 0, &cpuid_info);

	dca_info->platform_dca_capability = cpuid_info.eax;

	debug_printf_trace("dca_info->platform_dca_capability=0x%x.", dca_info->platform_dca_capability);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_performance_monitor
 * Description   : Probe the CPU for Architectural Performance Monitoring CPUID function (leaf) Ah
 * Notes         : Probe CPUID EAX=0xA (Architectural Performance Monitoring)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_performance_monitor (__arch_x86_CPUID_arch_performance_monitoring_t *const perf_monitor)
{
	debug_printf_function_trace("perf_monitor=%p", perf_monitor);

	function_precondition ( perf_monitor != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Performance_Monitor, 0, &cpuid_info);

	perf_monitor->version_id										= cpuid_info.eax & 0xff;
	perf_monitor->num_performance_monitor_counters			= (cpuid_info.eax >> 8) & 0xff;
	perf_monitor->performance_counter_bitwidth				= (cpuid_info.eax >> 16) & 0xff;
	perf_monitor->ebx_bitvector_length							= (cpuid_info.eax >> 24) & 0xff;
	perf_monitor->core_cycle_event_avail						= cpuid_info.ebx & 1;
	perf_monitor->instruction_retired_event_avail			= (cpuid_info.ebx >> 1) & 1;
	perf_monitor->reference_cycles_event_avail				= (cpuid_info.ebx >> 2) & 1;
	perf_monitor->last_level_cache_refs_event_avail			= (cpuid_info.ebx >> 3) & 1;
	perf_monitor->last_level_cache_misses_event_avail		= (cpuid_info.ebx >> 4) & 1;
	perf_monitor->branch_instruction_retired_event_avail	= (cpuid_info.ebx >> 5) & 1;
	perf_monitor->branch_mispredict_retired_event_avail	= (cpuid_info.ebx >> 6) & 1;
	perf_monitor->num_performance_counters						= cpuid_info.edx & 0x1f;
	perf_monitor->performance_counters_bitwidth				= (cpuid_info.eax >> 5) & 0xff;

	debug_printf_trace("perf_monitor->version_id=0x%x.", perf_monitor->version_id);
	debug_printf_trace("perf_monitor->num_performance_monitor_counters=%u.", perf_monitor->num_performance_monitor_counters);
	debug_printf_trace("perf_monitor->performance_counters_bitwidth=%u.", perf_monitor->performance_counters_bitwidth);
	debug_printf_trace("perf_monitor->ebx_bitvector_length=%u.", perf_monitor->ebx_bitvector_length);
	debug_printf_trace("perf_monitor->core_cycle_event_avail=%u.", perf_monitor->core_cycle_event_avail);
	debug_printf_trace("perf_monitor->instruction_retired_event_avail=%u.", perf_monitor->instruction_retired_event_avail);
	debug_printf_trace("perf_monitor->reference_cycles_event_avail=%u.", perf_monitor->reference_cycles_event_avail);
	debug_printf_trace("perf_monitor->last_level_cache_refs_event_avail=%u.", perf_monitor->last_level_cache_refs_event_avail);
	debug_printf_trace("perf_monitor->last_level_cache_misses_event_avail=%u.", perf_monitor->last_level_cache_misses_event_avail);
	debug_printf_trace("perf_monitor->branch_instruction_retired_event_avail=%u.", perf_monitor->branch_instruction_retired_event_avail);
	debug_printf_trace("perf_monitor->branch_mispredict_retired_event_avail=%u.", perf_monitor->branch_mispredict_retired_event_avail);
	debug_printf_trace("perf_monitor->num_performance_counters=%u.", perf_monitor->num_performance_counters);
	debug_printf_trace("perf_monitor->performance_counters_bitwidth=%u.", perf_monitor->performance_counters_bitwidth);

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_topology
 * Description   : Probe the CPU for Extended Topology Enumeration using CPUID functon (leaf) Bh.
 * Notes         : Probe CPUID EAX=0xB (Extended Topology)
 ********************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_topology (__arch_x86_CPUID_extended_topology_t *const extended_topology, int level)
{
	debug_printf_function_trace("extended_topology=%p,level=%d", extended_topology, level);

	function_precondition ( extended_topology != NULL );
	function_precondition ( level >= 0 );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_Topology, level, &cpuid_info);

	extended_topology->shift_x2APIC_ID			= cpuid_info.eax & ((1U << 5) - 1);
	extended_topology->num_logical_processors	= cpuid_info.ebx & 0xffff;
	extended_topology->level_number				= cpuid_info.ecx & 0xff;
	extended_topology->level_type					= (cpuid_info.ecx >> 8) & 0xff;
	extended_topology->curr_lcpu_x2APIC_ID		= cpuid_info.edx;

	debug_printf_trace("extended_topology->shift_x2APIC_ID=0x%x.", extended_topology->shift_x2APIC_ID);
	debug_printf_trace("extended_topology->num_logical_processors=%u.", extended_topology->num_logical_processors);
	debug_printf_trace("extended_topology->level_number=%u.", extended_topology->level_number);
	debug_printf_trace("extended_topology->level_type=%u.", extended_topology->level_type);
	debug_printf_trace("extended_topology->curr_lcpu_x2APIC_ID=0x%x.", extended_topology->curr_lcpu_x2APIC_ID);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_state_main
 * Description   : Probe the CPU for Processor Extended State Enumeration Main w/ CPUID functon (leaf) Dh and level 0.
 * Notes         : Probe CPUID EAX=0xD (Processor Extended State)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_state_main (__arch_x86_CPUID_extended_state_main_t *const ext_state_main)
{
	debug_printf_function_trace("ext_state_main=%p", ext_state_main);

	function_precondition ( ext_state_main != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_State, 0, &cpuid_info);

	ext_state_main->x87_state						= cpuid_info.eax & 1;
	ext_state_main->sse_enabled					= (cpuid_info.eax >> 1) & 1;
	ext_state_main->avx_state						= (cpuid_info.eax >> 2) & 1;
	ext_state_main->mpx_state						= (cpuid_info.eax >> 3) & 3;
	ext_state_main->avx512_gate					= (cpuid_info.eax >> 5) & 7;
	ext_state_main->xss								= (cpuid_info.eax >> 8) & 1;
	ext_state_main->pkru_state						= (cpuid_info.eax >> 9) & 1;
	ext_state_main->xcr0_enabled_maximum_size	= cpuid_info.ebx;
	ext_state_main->xcr0_all_maximum_size		= cpuid_info.ecx;
	ext_state_main->xcr0_upper_bits_support	= cpuid_info.edx;

	debug_printf_trace("ext_state_main->x87_state=%d.", ext_state_main->x87_state);
	debug_printf_trace("ext_state_main->sse_enabled=%d.", ext_state_main->sse_enabled);
	debug_printf_trace("ext_state_main->avx_state=%d.", ext_state_main->avx_state);
	debug_printf_trace("ext_state_main->mpx_state=%u.", ext_state_main->mpx_state);
	debug_printf_trace("ext_state_main->avx512_gate=%u.", ext_state_main->avx512_gate);
	debug_printf_trace("ext_state_main->xss=%d.", ext_state_main->xss);
	debug_printf_trace("ext_state_main->pkru_state=%d.", ext_state_main->pkru_state);
	debug_printf_trace("ext_state_main->xcr0_enabled_maximum_size=%u.", ext_state_main->xcr0_enabled_maximum_size);
	debug_printf_trace("ext_state_main->xcr0_all_maximum_size=%u.", ext_state_main->xcr0_all_maximum_size);
	debug_printf_trace("ext_state_main->xcr0_upper_bits_support=%u.", ext_state_main->xcr0_upper_bits_support);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_state_sub1
 * Description   : Probe the CPU for Processor Extended State Enumeration Sub w/ CPUID functon (leaf) Dh and level 1.
 * Notes         : Probe CPUID EAX=0xD (Processor Extended State)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_state_sub1 (__arch_x86_CPUID_extended_state_sub1_t* ext_state_sub)
{
	debug_printf_function_trace("ext_state_sub=%p", ext_state_sub);

	function_precondition ( ext_state_sub != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_State, 1, &cpuid_info);

	ext_state_sub->xsaveopt_available			= cpuid_info.eax & 1;
	ext_state_sub->xsavec_supported				= (cpuid_info.eax >> 1) & 1;
	ext_state_sub->xgetbv_supported				= (cpuid_info.eax >> 2) & 1;
	ext_state_sub->xsaves_xrstors_supported	= (cpuid_info.eax >> 3) & 1;
	ext_state_sub->xsave_enabled_area_size		= cpuid_info.ebx;
	ext_state_sub->xss_lower_bits_support		= cpuid_info.ecx;
	ext_state_sub->xss_upper_bits_support		= cpuid_info.edx;

	debug_printf_trace("ext_state_sub->xsaveopt_available=%d.", ext_state_sub->xsaveopt_available);
	debug_printf_trace("ext_state_sub->xsavec_supported=%d.", ext_state_sub->xsavec_supported);
	debug_printf_trace("ext_state_sub->xgetbv_supported=%d.", ext_state_sub->xgetbv_supported);
	debug_printf_trace("ext_state_sub->xsaves_xrstors_supported=%d.", ext_state_sub->xsaves_xrstors_supported);
	debug_printf_trace("ext_state_sub->xsave_enabled_area_size=%u.", ext_state_sub->xsave_enabled_area_size);
	debug_printf_trace("ext_state_sub->xss_lower_bits_support=%u.", ext_state_sub->xss_lower_bits_support);
	debug_printf_trace("ext_state_sub->xss_upper_bits_support=%u.", ext_state_sub->xss_upper_bits_support);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_state_subn
 * Description   : Probe the CPU for Processor Extended State Enumeration Sub w/ CPUID functon (leaf) Dh and level n.
 * Notes         : Probe CPUID EAX=0xD (Processor Extended State)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_state_subn (__arch_x86_CPUID_extended_state_subn_t* ext_state_sub, int level)
{
	debug_printf_function_trace("ext_state_sub=%p,level=%d", ext_state_sub, level);

	function_precondition ( ext_state_sub != NULL );
	function_precondition ( level >= 0 );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Extended_State, level, &cpuid_info);

	ext_state_sub->extended_state_size		= cpuid_info.eax;
	ext_state_sub->extended_state_offset	= cpuid_info.ebx;
	ext_state_sub->xss_msr_xcr0				= cpuid_info.ecx & 1;
	ext_state_sub->compacted_save_area		= (cpuid_info.edx >> 1) & 1;

	debug_printf_trace("ext_state_sub->extended_state_size=%8.8x", ext_state_sub->extended_state_size);
	debug_printf_trace("ext_state_sub->extended_state_offset=%8.8x", ext_state_sub->extended_state_offset);
	debug_printf_trace("ext_state_sub->xss_msr_xcr0=%d", ext_state_sub->xss_msr_xcr0);
	debug_printf_trace("ext_state_sub->compacted_save_area=%d", ext_state_sub->compacted_save_area);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_RDT_monitoring
 * Description   : Probe the CPU for Intel Resource Director Technology (RDT) Monitoring leaf Fh.
 * Notes         : Probe CPUID EAX=0xF (Intel Resource Directory Technologoy (RDT) Monitoring)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_RDT_monitoring (__arch_x86_CPUID_RDT_monitoring_t* rdt_monitoring)
{
	debug_printf_function_trace("rdt_monitoring=%p", rdt_monitoring);

	function_precondition ( rdt_monitoring != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_RDT_Monitoring, 0, &cpuid_info);

	/* Maximum range (zero-based) of RMID within this physical processor of all types */
	rdt_monitoring->RMID_maximum_range				= cpuid_info.ebx;
	rdt_monitoring->l3_cache_monitor_supported	= (cpuid_info.edx >> 1) & 1; /* Supports L3 Cache Intel RDT Monitoring if set */

	debug_printf_trace("rdt_monitoring->RMID_maximum_range=%u", rdt_monitoring->RMID_maximum_range);
	debug_printf_trace("rdt_monitoring->l3_cache_monitor_supported=%d", rdt_monitoring->l3_cache_monitor_supported);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_RDT_monitoring_capability
 * Description   : Probe the CPU for Intel Resource Director Technology (RDT) Monitoring Capability leaf Fh function 1.
 * Notes         : Probe CPUID EAX=0xF (Intel Resource Directory Technologoy (RDT) Monitoring)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_RDT_monitoring_capability (__arch_x86_CPUID_RDT_monitoring_capability_t* rdt_monitoring_cap)
{
	debug_printf_function_trace("rdt_monitoring_cap=%p", rdt_monitoring_cap);

	function_precondition ( rdt_monitoring_cap != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_RDT_Monitoring_Capability, 1, &cpuid_info);

	rdt_monitoring_cap->conversion_factor				= cpuid_info.ebx;	/* Conversion factor from reported IA32_QM_CTR value in bytes */
	rdt_monitoring_cap->RMID_maximum_range				= cpuid_info.ecx;	/* Maximum range (zero-based) of RMID of this resource type */
	rdt_monitoring_cap->l3_cache_monitor_supported	= cpuid_info.edx & 1;	/* L3 occupancy monitoring support */
	rdt_monitoring_cap->l3_total_bandwidth_monitor	= (cpuid_info.edx >> 1) & 1;	/* L3 Total Bandwidth monitoring support */
	rdt_monitoring_cap->l3_local_bandwidth_monitor	= (cpuid_info.edx >> 2) & 1;	/* L3 Local Bandwidth monitoring support */

	debug_printf_trace("rdt_monitoring_cap->conversion_factor=%u", rdt_monitoring_cap->conversion_factor);
	debug_printf_trace("rdt_monitoring_cap->RMID_maximum_range=%u", rdt_monitoring_cap->RMID_maximum_range);
	debug_printf_trace("rdt_monitoring_cap->l3_cache_monitor_supported=%d", rdt_monitoring_cap->l3_cache_monitor_supported);
	debug_printf_trace("rdt_monitoring_cap->l3_total_bandwidth_monitor=%d", rdt_monitoring_cap->l3_total_bandwidth_monitor);
	debug_printf_trace("rdt_monitoring_cap->l3_local_bandwidth_monitor=%d", rdt_monitoring_cap->l3_local_bandwidth_monitor);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_RDT_allocation
 * Description   : Probe the CPU for Intel Resource Director Technology (RDT) Allocation leaf 10h.
 * Notes         : Probe CPUID EAX=0xF (Intel Resource Directory Technologoy (RDT) Monitoring)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_RDT_allocation (__arch_x86_CPUID_RDT_allocation_t* rdt_allocation)
{
	debug_printf_function_trace("rdt_allocation=%p", rdt_allocation);

	function_precondition ( rdt_allocation != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_RDT_Allocation, 0, &cpuid_info);

	rdt_allocation->l3_cache_alloc_tech_supported	= (cpuid_info.ebx >> 1) & 1;	/* L3 Cache Allocation Technology support */
	rdt_allocation->l2_cache_alloc_tech_supported	= (cpuid_info.ebx >> 2) & 1;	/* L2 Cache Allocation Technology support */
	rdt_allocation->memory_bw_allocation_supported	= (cpuid_info.ebx >> 3) & 1;	/* Memory Bandwidth Allocation support */

	debug_printf_trace("rdt_allocation->l3_cache_alloc_tech_supported=%d", rdt_allocation->l3_cache_alloc_tech_supported);
	debug_printf_trace("rdt_allocation->l2_cache_alloc_tech_supported=%d", rdt_allocation->l2_cache_alloc_tech_supported);
	debug_printf_trace("rdt_allocation->memory_bw_allocation_supported=%d", rdt_allocation->memory_bw_allocation_supported);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_l2_cache_allocation_technology
 * Description   : Probe the CPU for the L2 Cache Allocation Technology leaf 10h function 1.
 * Notes         : Probe CPUID EAX=0x10 (L2 Cache Allocation Technologoy)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_l2_cache_allocation_technology (__arch_x86_CPUID_l2_cache_allocation_technology_t* l2_cache_tech)
{
	debug_printf_function_trace("l2_cache_tech=%p", l2_cache_tech);

	function_precondition ( l2_cache_tech != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_L2_Cache_Alloc_Technology, 1, &cpuid_info);

	l2_cache_tech->isolation_contention_map		= cpuid_info.ebx;	/* Map of isolation/contention of allocation units */
	l2_cache_tech->capacity_bitmask_length			= cpuid_info.eax & 0x1f;	/* Length of the capacity bitmask for this ResID minus 1 */
	l2_cache_tech->code_data_prio_tech_supported	= (cpuid_info.ecx >> 2) & 1;	/* Code and Data Prioritization Technology support */
	l2_cache_tech->highest_COS_number				= cpuid_info.edx & 0xffff;		/* Highest COS number supported for this ResID */

	debug_printf_trace("l2_cache_tech->isolation_contention_map=0%x", l2_cache_tech->isolation_contention_map);
	debug_printf_trace("l2_cache_tech->capacity_bitmask_length=%u", l2_cache_tech->capacity_bitmask_length);
	debug_printf_trace("l2_cache_tech->code_data_prio_tech_supported=%d", l2_cache_tech->code_data_prio_tech_supported);
	debug_printf_trace("l2_cache_tech->highest_COS_number=%u", l2_cache_tech->highest_COS_number);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_l3_cache_allocation_technology
 * Description   : Probe the CPU for the L3 Cache Allocation Technology leaf 10h function 2.
 * Notes         : Probe CPUID EAX=0x10 (L3 Cache Allocation Technologoy)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_l3_cache_allocation_technology (__arch_x86_CPUID_l3_cache_allocation_technology_t* l3_cache_tech)
{
	debug_printf_function_trace("l3_cache_tech=%p", l3_cache_tech);

	function_precondition ( l3_cache_tech != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_L3_Cache_Alloc_Technology, 2, &cpuid_info);

	l3_cache_tech->isolation_contention_map		= cpuid_info.ebx;	/* Map of isolation/contention of allocation units */
	l3_cache_tech->capacity_bitmask_length			= cpuid_info.eax & 0x1f;	/* Length of the capacity bitmask for this ResID minus 1 */
	l3_cache_tech->code_data_prio_tech_supported	= (cpuid_info.ecx >> 2) & 1;	/* Code and Data Prioritization Technology support */
	l3_cache_tech->highest_COS_number				= cpuid_info.edx & 0xffff;		/* Highest COS number supported for this ResID */

	debug_printf_trace("l3_cache_tech->isolation_contention_map=0x%x", l3_cache_tech->isolation_contention_map);
	debug_printf_trace("l3_cache_tech->capacity_bitmask_length=%u", l3_cache_tech->capacity_bitmask_length);
	debug_printf_trace("l3_cache_tech->code_data_prio_tech_supported=%d", l3_cache_tech->code_data_prio_tech_supported);
	debug_printf_trace("l3_cache_tech->highest_COS_number=%u", l3_cache_tech->highest_COS_number);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_memory_bandwith_technology
 * Description   : Probe the CPU for the Memory Bandwidth Technology leaf 10h function 3.
 * Notes         : Probe CPUID EAX=0x10 (Memory Bandwidth Allocation)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_memory_bandwith_technology (__arch_x86_CPUID_memory_bandwidth_allocation_t* mem_bw_alloc)
{
	debug_printf_function_trace("mem_bw_alloc=%p", mem_bw_alloc);

	function_precondition ( mem_bw_alloc != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Memory_Bandwidth_Alloc, 3, &cpuid_info);

	mem_bw_alloc->maximum_MBA_value	= cpuid_info.eax & 0xfff;	/* The maximum MBA throttling value supported */
	mem_bw_alloc->linear_delay_value	= (cpuid_info.ecx >> 2) & 1;	/* Whether the response of the delay values is linear */
	mem_bw_alloc->highest_COS_number	= cpuid_info.edx & 0xffff;	/* Highest COS number supported for this ResID */

	debug_printf_trace("mem_bw_alloc->maximum_MBA_value=%u", mem_bw_alloc->maximum_MBA_value);
	debug_printf_trace("mem_bw_alloc->linear_delay_value=%d", mem_bw_alloc->linear_delay_value);
	debug_printf_trace("mem_bw_alloc->highest_COS_number=%u", mem_bw_alloc->highest_COS_number);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_SGX_capability
 * Description   : Probe the CPU for the Intel Software Guard eXtensions (SGC) Capability leaf 12h.
 * Notes         : Probe CPUID EAX=0x12 (Intel Software Guard eXtensions (SGX) Capability)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_SGX_capability (__arch_x86_CPUID_SGX_capability_t* sgx_capability)
{
	debug_printf_function_trace("sgx_capability=%p", sgx_capability);

	function_precondition ( sgx_capability != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_SGX_Capability, 0, &cpuid_info);

	/* The maximum supported enclave size in non-64-bit mode is 2^(EDX[7:0]) */
	sgx_capability->max_enclave_size_non64b	= cpuid_info.edx & 0xff;
	/* The maximum supported enclave size in 64-bit mode is 2^(EDX[15:8]) */
	sgx_capability->max_enclave_size_64b		= (cpuid_info.edx >> 8) & 0xff;
	sgx_capability->SGX1_functions_support		= cpuid_info.eax & 1;	/* Collection of SGX1 leaf functions supported */
	sgx_capability->SGX2_functions_support		= (cpuid_info.eax >> 1) & 1;	/* Collection of SGX2 leaf functions supported */
	sgx_capability->extended_SGX_features		= cpuid_info.ebx;	/* Bit vector of supported extended SGX features */

	debug_printf_trace("sgx_capability->max_enclave_size_non64b=%u", sgx_capability->max_enclave_size_non64b);
	debug_printf_trace("sgx_capability->max_enclave_size_64b=%u", sgx_capability->max_enclave_size_64b);
	debug_printf_trace("sgx_capability->SGX1_functions_support=%d", sgx_capability->SGX1_functions_support);
	debug_printf_trace("sgx_capability->SGX2_functions_support=%d", sgx_capability->SGX2_functions_support);
	debug_printf_trace("sgx_capability->extended_SGX_features=0x%x", sgx_capability->extended_SGX_features);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_SGX_attribute
 * Description   : Probe the CPU for the Intel Software Guard eXtensions (SGC) Attribute leaf 12h function 1.
 * Notes         : Probe CPUID EAX=0x12 (Intel SGX Attributes)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_SGX_attribute (__arch_x86_CPUID_SGX_attribute_t* sgx_attribute)
{
	debug_printf_function_trace("sgx_attribute=%p", sgx_attribute);

	function_precondition ( sgx_attribute != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_SGX_Attribute, 1, &cpuid_info);

	sgx_attribute->ECREATE_SECS_ATTRIBUTES_31_0		= cpuid_info.eax;	/* SECS.ATTRIBUTES[31:0] */
	sgx_attribute->ECREATE_SECS_ATTRIBUTES_63_32		= cpuid_info.ebx;	/* SECS.ATTRIBUTES[63:32] */
	sgx_attribute->ECREATE_SECS_ATTRIBUTES_95_64		= cpuid_info.ecx;	/* SECS.ATTRIBUTES[95:64] */
	sgx_attribute->ECREATE_SECS_ATTRIBUTES_127_96	= cpuid_info.edx;	/* SECS.ATTRIBUTES[127:96] */

	debug_printf_trace("sgx_attribute->ECREATE_SECS_ATTRIBUTES_31_0=0x%x", sgx_attribute->ECREATE_SECS_ATTRIBUTES_31_0);
	debug_printf_trace("sgx_attribute->ECREATE_SECS_ATTRIBUTES_63_32=0x%x", sgx_attribute->ECREATE_SECS_ATTRIBUTES_63_32);
	debug_printf_trace("sgx_attribute->ECREATE_SECS_ATTRIBUTES_95_64=0x%x", sgx_attribute->ECREATE_SECS_ATTRIBUTES_95_64);
	debug_printf_trace("sgx_attribute->ECREATE_SECS_ATTRIBUTES_127_96=0x%x", sgx_attribute->ECREATE_SECS_ATTRIBUTES_127_96);

	return SUCCESS;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_SGX_EPC
 * Description   : Probe the CPU for the Intel Software Guard eXtensions (SGC) Enclave Page Cache (EPC) leaf 12h function 2
 * Notes         : Probe CPUID EAX=0x12 (Intel SGX EPC)
 ***************************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_SGX_EPC (__arch_x86_CPUID_SGX_EPC_t* sgx_epc)
{
	debug_printf_function_trace("sgx_epc=%p", sgx_epc);

	function_precondition ( sgx_epc != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_SGX_EPC, 2, &cpuid_info);

	sgx_epc->subleaf_type = cpuid_info.eax & 0xf;

	debug_printf_trace("sgx_epc->subleaf_type=0x%x", sgx_epc->subleaf_type);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_processor_trace_main
 * Description   : Probe the CPU for the Processor Trace leaf 14h.
 * Notes         : Probe CPUID EAX=0x14 (Intel Processor Trace)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_processor_trace_main (__arch_x86_CPUID_processor_trace_main_t* processor_trace)
{
	debug_printf_function_trace("processor_trace=%p", processor_trace);

	function_precondition ( processor_trace != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Processor_Trace, 0, &cpuid_info);

	processor_trace->maximum_subleaf_supported					= cpuid_info.eax;	/* the maximum sub-leaf supported in leaf 14H */
	/* IA32_RTIT_CTL.CR3 and IA32_RTIT_CR3_MATCH MSR */
	processor_trace->RTIT_CTL_and_CR3_MATCH_accessible			= cpuid_info.ebx & 1;
	/* Configurable PSB and Cycle-Accurate Mode */
	processor_trace->PSB_Config_Cycle_Accurate_Mode_support	= (cpuid_info.ebx >> 1) & 1;
	/* IP Filtering, TraceStop filtering, Intel PT MSRs preserved */
	processor_trace->IPf_TraceStop_PT_MSRs_preserve_support	= (cpuid_info.ebx >> 2) & 1;
	/* MTC timing packet and suppression of COFI-based packets support */
	processor_trace->MTC_timing_packet_COFI_packets	= (cpuid_info.ebx >> 3) & 1;
	processor_trace->PTWRITE_support						= (cpuid_info.ebx >> 4) & 1;	/* PTWRITE support */
	processor_trace->Power_Event_Trace_support		= (cpuid_info.ebx >> 5) & 1;	/* Power Event Trace support */
	/* Tracing can be enabled with IA32_RTIT_CTL.ToPA = 1 */
	processor_trace->Tracing_with_ToPA_support		= cpuid_info.ecx & 1;
	/* ToPA tables can hold any number of output entries, up to the maximum */
	processor_trace->ToPA_tables_any_support			= (cpuid_info.ecx >> 1) & 1;
	processor_trace->Single_Range_Output_support		= (cpuid_info.ecx >> 2) & 1;	/* Single-Range Output scheme support */
	/* Output to Trace Transport subsystem support */
	processor_trace->Trace_Transport_Output_support	= (cpuid_info.ecx >> 3) & 1;
	/* Generated packets which contain IP payloads have LIP values */
	processor_trace->IP_payloads_have_LIP_values		= (cpuid_info.ecx >> 31) & 1;

	debug_printf_trace("processor_trace->maximum_subleaf_supported=%d", processor_trace->maximum_subleaf_supported);
	debug_printf_trace("processor_trace->RTIT_CTL_and_CR3_MATCH_accessible=%d", processor_trace->RTIT_CTL_and_CR3_MATCH_accessible);
	debug_printf_trace("processor_trace->PSB_Config_Cycle_Accurate_Mode_support=%d", processor_trace->PSB_Config_Cycle_Accurate_Mode_support);
	debug_printf_trace("processor_trace->IPf_TraceStop_PT_MSRs_preserve_support=%d", processor_trace->IPf_TraceStop_PT_MSRs_preserve_support);
	debug_printf_trace("processor_trace->MTC_timing_packet_COFI_packets=%d", processor_trace->MTC_timing_packet_COFI_packets);
	debug_printf_trace("processor_trace->PTWRITE_support=%d", processor_trace->PTWRITE_support);
	debug_printf_trace("processor_trace->Power_Event_Trace_support=%d", processor_trace->Power_Event_Trace_support);
	debug_printf_trace("processor_trace->Tracing_with_ToPA_support=%d", processor_trace->Tracing_with_ToPA_support);
	debug_printf_trace("processor_trace->ToPA_tables_any_support=%d", processor_trace->ToPA_tables_any_support);
	debug_printf_trace("processor_trace->Single_Range_Output_support=%d", processor_trace->Single_Range_Output_support);
	debug_printf_trace("processor_trace->Trace_Transport_Output_support=%d", processor_trace->Trace_Transport_Output_support);
	debug_printf_trace("processor_trace->IP_payloads_have_LIP_values=%d", processor_trace->IP_payloads_have_LIP_values);

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_processor_trace_sub
 * Description   : Probe the CPU for the Processor Trace Sub-leaf 14h function 1.
 * Notes         : Probe CPUID EAX=0x14 (Intel Processor Trace)
 **********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_processor_trace_sub (__arch_x86_CPUID_processor_trace_sub_t* processor_trace_sub)
{
	debug_printf_function_trace("processor_trace_sub=%p", processor_trace_sub);

	function_precondition ( processor_trace_sub != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Processor_Trace, 1, &cpuid_info);

	/* Number of configurable Address Ranges for filtering */
	processor_trace_sub->nr_Address_Ranges						= cpuid_info.eax & 7;
	/* Bitmap of supported MTC period encodings */
	processor_trace_sub->MTC_period_encodings_bitmap		= (cpuid_info.eax >> 16) & 0xffff;
	/* Bitmap of supported Cycle Threshold value encodings */
	processor_trace_sub->Cycle_Threshold_encodings_bitmap	= cpuid_info.ebx & 0xffff;
	/* Bitmap of supported Configurable PSB frequency encodings */
	processor_trace_sub->Config_PSB_freq_encodings_bitmap	= (cpuid_info.ebx >> 16) & 0xffff;

	debug_printf_trace("processor_trace_sub->nr_Address_Ranges=u", processor_trace_sub->nr_Address_Ranges);
	debug_printf_trace("processor_trace_sub->MTC_period_encodings_bitmap=0x%x", processor_trace_sub->MTC_period_encodings_bitmap);
	debug_printf_trace("processor_trace_sub->Cycle_Threshold_encodings_bitmap=0x%x",
		processor_trace_sub->Cycle_Threshold_encodings_bitmap);
	debug_printf_trace("processor_trace_sub->Config_PSB_freq_encodings_bitmap=0x%x",
		processor_trace_sub->Config_PSB_freq_encodings_bitmap);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_timestamp_clock_information
 * Description   : Probe the CPU for Time-Stamp Counter and Nominal Core Crystal Clock Information
 *                 using CPUID functon (leaf) 15h
 * Notes         : Probe CPUID EAX=0x15 (Timestamp Counter and Nominal Core Crystal Clock)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_timestamp_clock_information (__arch_x86_CPUID_timestamp_clock_info_t *const tsc_clock_info)
{
	debug_printf_function_trace("tsc_clock_info=%p", tsc_clock_info);

	function_precondition ( tsc_clock_info != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Timestamp_and_CoreClk, 0, &cpuid_info);

	tsc_clock_info->tsc_clock_denominator		= cpuid_info.eax;
	tsc_clock_info->tsc_clock_numerator			= cpuid_info.ebx;
	tsc_clock_info->core_clock_frequency_Hz	= cpuid_info.ecx;

	debug_printf_trace("tsc_clock_info->tsc_clock_denominator=%u.", tsc_clock_info->tsc_clock_denominator);
	debug_printf_trace("tsc_clock_info->tsc_clock_numerator=%u.", tsc_clock_info->tsc_clock_numerator);
	debug_printf_trace("tsc_clock_info->core_clock_frequency_Hz=%u.", tsc_clock_info->core_clock_frequency_Hz);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_soc_vendor_main
 * Description   : Probe the CPU for System-On-Chip Vendor Attribute Enumeration Main using CPUID function
 *                 (leaf) 17h and level 0.
 * Notes         : Probe CPUID EAX=0x17 (System-on-Chip Vendor Attribute)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_soc_vendor_main (__arch_x86_CPUID_soc_vendor_attribute_main_t *const soc_vendor_main)
{
	debug_printf_function_trace("soc_vendor_main=%p", soc_vendor_main);

	function_precondition ( soc_vendor_main != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_SoC_Vendor_Attribute, 0, &cpuid_info);

	soc_vendor_main->max_SOCID_Index		= cpuid_info.eax;
	soc_vendor_main->soc_vendor_id		= cpuid_info.ebx & 0xffff;
	soc_vendor_main->is_vendor_scheme	= (cpuid_info.ebx >> 16) & 1;
	soc_vendor_main->project_id			= cpuid_info.ecx;
	soc_vendor_main->stepping_id			= cpuid_info.edx;

	debug_printf_trace("soc_vendor_main->max_SOCID_Index=%u.", soc_vendor_main->max_SOCID_Index);
	debug_printf_trace("soc_vendor_main->soc_vendor_id=0x%x.", soc_vendor_main->soc_vendor_id);
	debug_printf_trace("soc_vendor_main->is_vendor_scheme=%d.", soc_vendor_main->is_vendor_scheme);
	debug_printf_trace("soc_vendor_main->project_id=0x%x.", soc_vendor_main->project_id);
	debug_printf_trace("soc_vendor_main->stepping_id=0x%x.", soc_vendor_main->stepping_id);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_soc_vendor_sub
 * Description   : Probe the CPU for System-On-Chip Vendor Attribute Enumeration Sub using CPUID function
 *                 (leaf) 17h and levels 1-3.
 * Notes         : Probe CPUID EAX=0x17 (System-on-Chip Vendor Attribute)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_soc_vendor_sub (__arch_x86_CPUID_soc_vendor_attribute_sub_t *const soc_vendor_sub, int level)
{
	debug_printf_function_trace("soc_vendor_sub=%p,level=%d", soc_vendor_sub, level);

	function_precondition ( soc_vendor_sub != NULL );
	function_precondition ( level >= 0 );

	if ( !(level >= 1 && level <= 3) ) {
		define_function_error(__x86_Status_X_CPUID_SoC_Vendor_Attrib_Not_Available, "CPUID SoC vendor attribute not available");
		return function_error_reference(__x86_Status_X_CPUID_SoC_Vendor_Attrib_Not_Available);
	}

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_SoC_Vendor_Attribute, level, &cpuid_info);

	soc_vendor_sub->soc_vendor_brand_string_0 = cpuid_info.eax;
	soc_vendor_sub->soc_vendor_brand_string_1 = cpuid_info.ebx;
	soc_vendor_sub->soc_vendor_brand_string_2 = cpuid_info.ecx;
	soc_vendor_sub->soc_vendor_brand_string_3 = cpuid_info.edx;

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_information
 * Description   : Probe the CPU for Extended Function CPUID Information w/ CPUID function (leaf) 80000000h
 * Notes         : Probe CPUID EAX=80000001 (Extended Processor Signature and Feature)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_information (__arch_x86_CPUID_extended_information_t *const ext_info)
{
	debug_printf_function_trace("ext_info=%p", ext_info);

	function_precondition ( ext_info != NULL );

	__arch_x86_CPUID_information_t cpuid_info = { 0 };
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Ext_CPUID_Function, 0, &cpuid_info);

	ext_info->max_extended_CPUID_level = cpuid_info.eax;

	debug_printf_trace("Extended CPUID level is 0x%08.8x.", ext_info->max_extended_CPUID_level);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_extended_sig_features
 * Description   : Probe the CPU for Extended Processor Signature and Feature Bits w/ CPUID function (leaf) 80000001h
 * Notes         : Probe CPUID EAX=80000001 (Extended Processor Signature and Feature)
 *********************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_extended_sig_features (__arch_x86_CPUID_extended_signature_features_t *const extsig_features)
{
	debug_printf_function_trace("extsig_features=%p", extsig_features);
	function_precondition ( extsig_features != NULL );
	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_processor_brand_string
 * Description   : Probe the CPU for Processor Brand String using CPUID functions (leaves) 0x80000002, 0x80000003
 *                 and 0x80000004.
 * Notes         : Probe CPUID EAX=80000002-4 (Processor brand strings)
 *****************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_processor_brand_string (__arch_x86_CPUID_processor_brand_string_t *const pbs)
{
	debug_printf_function_trace("pbs=%p", pbs);

	function_precondition ( pbs != NULL );

	__arch_x86_CPUID_information_t cpuid_info[3] = { 0 };

	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Processor_Brand_String_0, 0, &cpuid_info[0]);	/* 0x80000002 */
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Processor_Brand_String_1, 0, &cpuid_info[1]);	/* 0x80000003 */
	__arch_x86_CPUID(__arch_x86_CPUID_leaf_Processor_Brand_String_2, 0, &cpuid_info[2]);	/* 0x80000004 */

	memcpy(&pbs->block[0].processor_brand_string_0, &cpuid_info[0].eax, sizeof(cpuid_info[0].eax));
	memcpy(&pbs->block[0].processor_brand_string_1, &cpuid_info[0].ebx, sizeof(cpuid_info[0].ebx));
	memcpy(&pbs->block[0].processor_brand_string_2, &cpuid_info[0].ecx, sizeof(cpuid_info[0].ecx));
	memcpy(&pbs->block[0].processor_brand_string_3, &cpuid_info[0].edx, sizeof(cpuid_info[0].edx));

	memcpy(&pbs->block[1].processor_brand_string_0, &cpuid_info[1].eax, sizeof(cpuid_info[1].eax));
	memcpy(&pbs->block[1].processor_brand_string_1, &cpuid_info[1].ebx, sizeof(cpuid_info[1].ebx));
	memcpy(&pbs->block[1].processor_brand_string_2, &cpuid_info[1].ecx, sizeof(cpuid_info[1].ecx));
	memcpy(&pbs->block[1].processor_brand_string_3, &cpuid_info[1].edx, sizeof(cpuid_info[1].edx));

	memcpy(&pbs->block[2].processor_brand_string_0, &cpuid_info[2].eax, sizeof(cpuid_info[2].eax));
	memcpy(&pbs->block[2].processor_brand_string_1, &cpuid_info[2].ebx, sizeof(cpuid_info[2].ebx));
	memcpy(&pbs->block[2].processor_brand_string_2, &cpuid_info[2].ecx, sizeof(cpuid_info[2].ecx));
	memcpy(&pbs->block[2].processor_brand_string_3, &cpuid_info[2].edx, sizeof(cpuid_info[2].edx));

	debug_printf_trace("80000002H: Processor Brand String_0: 0x%08.8x", pbs->block[0].processor_brand_string_0);
	debug_printf_trace("80000002H: Processor Brand String_1: 0x%08.8x", pbs->block[0].processor_brand_string_1);
	debug_printf_trace("80000002H: Processor Brand String_2: 0x%08.8x", pbs->block[0].processor_brand_string_2);
	debug_printf_trace("80000002H: Processor Brand String_3: 0x%08.8x", pbs->block[0].processor_brand_string_3);

	debug_printf_trace("80000003H: Processor Brand String_0: 0x%08.8x", pbs->block[1].processor_brand_string_0);
	debug_printf_trace("80000003H: Processor Brand String_1: 0x%08.8x", pbs->block[1].processor_brand_string_1);
	debug_printf_trace("80000003H: Processor Brand String_2: 0x%08.8x", pbs->block[1].processor_brand_string_2);
	debug_printf_trace("80000003H: Processor Brand String_3: 0x%08.8x", pbs->block[1].processor_brand_string_3);

	debug_printf_trace("80000004H: Processor Brand String_0: 0x%08.8x", pbs->block[2].processor_brand_string_0);
	debug_printf_trace("80000004H: Processor Brand String_1: 0x%08.8x", pbs->block[2].processor_brand_string_1);
	debug_printf_trace("80000004H: Processor Brand String_2: 0x%08.8x", pbs->block[2].processor_brand_string_2);
	debug_printf_trace("80000004H: Processor Brand String_3: 0x%08.8x", pbs->block[2].processor_brand_string_3);

	debug_printf_trace("brand_string=‘%s’.", pbs->processor_brand_string);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_probe_CPUID_linear_physaddr_size
 * Description   : Probe the CPU for Linear/Physical Address Size using CPUID function (leaf) 80000008h
 * Notes         : Probe CPUID EAX=80000008 (Linear/physical address size)
 *************************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_linear_physaddr_size (__arch_x86_CPUID_linear_physical_addr_size_info_t *const physaddr_size)
{
	debug_printf_function_trace("physaddr_size=%p", physaddr_size);
	function_precondition ( physaddr_size != NULL );
	return SUCCESS;
}

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __arch_x86_probe_CPUID_information
 * Description   : Probe the CPU with the CPUID instruction to interrogate complete details as to
 *                 identify all capabilities, features, etc. of the give CPU @x86cpu.
 ****************************************************************************************************/

extern status_t
__arch_x86_probe_CPUID_information (__arch_x86_cpu_CPUID_information_t *const x86cpuid_info)
{
	debug_printf_function_trace("x86cpuid_info=%p", x86cpuid_info);

	function_precondition ( x86cpuid_info != NULL );

	memset(x86cpuid_info, 0, sizeof(*x86cpuid_info));

#define BREAK_IF_NOT_SUPPORTED_OR_ERROR(_level,_func_call,_max)						\
		if ( x86cpuid_info->_max < (_level) ) {												\
			status = SUCCESS;																			\
			break;																						\
		}																									\
		status = _func_call;																			\
		if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) )		\
			break;

#define BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR(level,func_call)							\
	BREAK_IF_NOT_SUPPORTED_OR_ERROR(level,func_call,basic.max_CPUID_level)

#define BREAK_IF_NOT_SUPPORTED_EXTENDED_OR_ERROR(level,func_call)												\
	BREAK_IF_NOT_SUPPORTED_OR_ERROR(level,func_call,extended_information.max_extended_CPUID_level)

	status_t status = __sys_Status_ERROR_General_Fault;

	/* ______________________________________________________________________________________________________________
	 * Probe basic information and features.
	 */

	do {

		/* CPUID leaf 0, 0x1 and 0x16 */
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_probe_cpu_basic_with_CPUID(&x86cpuid_info->basic, &x86cpuid_info->version,
																							 &x86cpuid_info->features, &x86cpuid_info->frequency), status, );

		/* CPUID leaf 0x2 (Cache and TLB Information) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Cache_and_TLB,
															 __arch_x86_probe_CPUID_cache_and_TLB_information(&x86cpuid_info->cache_and_tlb) );

		/* CPUID leaf 0x4 (Deterministic Cache Parameters) */
		for ( unsigned int lvl = 0; lvl < array_capacity(x86cpuid_info->deterministic_cache_params); ++lvl )
			__arch_x86_probe_CPUID_determinisitc_cache_parameters(&x86cpuid_info->deterministic_cache_params[lvl], lvl);

		/* CPUID leaf 0x6 (Thermal and Power Management) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Thermal_and_Power,
															 __arch_x86_probe_CPUID_thermal_and_power(&x86cpuid_info->thermal_and_power) );

		/* CPUID leaf 0x7 (Structured Extended Feature Flags Enumeration) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Extended_Features,
															 __arch_x86_probe_CPUID_extended_features(&x86cpuid_info->extended_features) );

		/* CPUID leaf 0x9 (Direct Cache Access Information) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Direct_Cache_Access,
															 __arch_x86_probe_CPUID_direct_cache_access(&x86cpuid_info->direct_cache_access) );

		/* CPUID leaf 0xA (Architectural Performance Monitoring) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Performance_Monitor,
															 __arch_x86_probe_CPUID_performance_monitor(&x86cpuid_info->performance_monitoring) );

		if ( x86cpuid_info->basic.max_CPUID_level < __arch_x86_CPUID_leaf_Extended_Topology ) {
			status = SUCCESS;
			break;
		}

		/* CPUID leaf 0xB (Extended Topology Enumeration) */
		for ( unsigned int lvl = 0; lvl < array_capacity(x86cpuid_info->extended_topology); ++lvl )
			__arch_x86_probe_CPUID_extended_topology(&x86cpuid_info->extended_topology[lvl], lvl);

		/* CPUID leaf 0xD (Processor Extended State Enumeration) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Extended_State,
															 __arch_x86_probe_CPUID_extended_state_main(&x86cpuid_info->extended_state_main) );
		BREAK_ON_FUNCTION_ERROR			  		  ( __arch_x86_probe_CPUID_extended_state_sub1(&x86cpuid_info->extended_state_sub), status, );

		/* CPUID leaf 0xF (Intel RDT Monitoring) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_RDT_Monitoring,
			__arch_x86_probe_CPUID_RDT_monitoring(&x86cpuid_info->rdt_monitoring) );

		/* CPUID leaf 0xF (Intel RDT Monitoring Capability) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_RDT_Monitoring_Capability,
			__arch_x86_probe_CPUID_RDT_monitoring_capability(&x86cpuid_info->rdt_monitoring_capability) );

		/* CPUID leaf 0x10 (Intel RDT Allocation) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_RDT_Allocation,
			__arch_x86_probe_CPUID_RDT_allocation(&x86cpuid_info->rdt_allocation) );

		/* CPUID leaf 0x10 (L3 Cache Allocation Technology) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_L3_Cache_Alloc_Technology,
			__arch_x86_probe_CPUID_l3_cache_allocation_technology(&x86cpuid_info->l3_cache_allocation_tech) );

		/* CPUID leaf 0x10 (L2 Cache Allocation Technology) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_L2_Cache_Alloc_Technology,
			__arch_x86_probe_CPUID_l2_cache_allocation_technology(&x86cpuid_info->l2_cache_allocation_tech) );

		/* CPUID leaf 0x10 (Memory Bandwidth Allocation) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Memory_Bandwidth_Alloc,
			__arch_x86_probe_CPUID_memory_bandwith_technology(&x86cpuid_info->memory_bandwidth_allocation) );

		/* CPUID leaf 0x12 (Intel SGX Capability) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SGX_Capability,
			__arch_x86_probe_CPUID_SGX_capability(&x86cpuid_info->sgx_capability) );

		/* CPUID leaf 0x12 (Intel SGX Attribute) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SGX_Attribute,
			__arch_x86_probe_CPUID_SGX_attribute(&x86cpuid_info->sgx_attribute) );

		/* CPUID leaf 0x12 (Intel SGX EPC) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SGX_EPC,
			__arch_x86_probe_CPUID_SGX_EPC(&x86cpuid_info->sgx_epc) );

		/* CPUID leaf 0x14 (Processor Trace Main leaf) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Processor_Trace,
			__arch_x86_probe_CPUID_processor_trace_main(&x86cpuid_info->processor_trace_main) );

		/* CPUID leaf 0x14 (Processor Trace Sub leaf) */
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_probe_CPUID_processor_trace_sub(&x86cpuid_info->processor_trace_sub), status, );

		/* CPUID leaf 0x15 (Time-Stamp Counter and Nominal Core Crystal Clock Information) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Timestamp_and_CoreClk,
															 __arch_x86_probe_CPUID_timestamp_clock_information(&x86cpuid_info->timestamp_clock) );

		/* CPUID leaf 0x17 (System-On-Chip Vendor Attribute Enumeration) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SoC_Vendor_Attribute,
													 		 __arch_x86_probe_CPUID_soc_vendor_main(&x86cpuid_info->soc_vendor_main) );

		BREAK_ON_FUNCTION_ERROR ( __arch_x86_probe_CPUID_soc_vendor_sub(&x86cpuid_info->soc_vendor_sub[0], 1), status, );
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_probe_CPUID_soc_vendor_sub(&x86cpuid_info->soc_vendor_sub[1], 2), status, );
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_probe_CPUID_soc_vendor_sub(&x86cpuid_info->soc_vendor_sub[2], 3), status, );

		status = SUCCESS;

	} while (0);

	if ( status != SUCCESS )
		return status;

	status = __sys_Status_ERROR_General_Fault;

	/* ______________________________________________________________________________________________________________
	 * Probe extended information and features.
	 */

	do {

		/* CPUID leaf 0x80000000 (Extended Function CPUID Information) */
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_probe_CPUID_extended_information(&x86cpuid_info->extended_information), status, );

		/* CPUID leaf 0x80000000 (Extended Function CPUID Information) */
		BREAK_IF_NOT_SUPPORTED_EXTENDED_OR_ERROR (
			__arch_x86_CPUID_leaf_Ext_Sig_and_Feature,
			__arch_x86_probe_CPUID_extended_sig_features(&x86cpuid_info->ext_signature_features) );

		BREAK_IF_NOT_SUPPORTED_EXTENDED_OR_ERROR ( __arch_x86_CPUID_leaf_Processor_Brand_String_2,
			__arch_x86_probe_CPUID_processor_brand_string(&x86cpuid_info->processor_brand_string) );

		status = SUCCESS;

	} while (0);

	return status;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                                               //
 //  |  CPUID leaf parsing functions implementation  |                                              //
 //  V                                               V                                              //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_basic_information
 * Description   : Same as `__arch_x86_probe_cpu_basic_with_CPUID' but encodes the information in the
 *                 x86 CPU object @x86cpu.
 *******************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_basic_information (const __arch_x86_CPUID_basic_info_t *const cpu_basic_info,
														const __arch_x86_CPUID_version_info_t *const cpu_version_info,
														const __arch_x86_CPUID_features_info_t *const cpu_features_info,
														const __arch_x86_CPUID_frequency_info_t *const cpu_frequency_info,
														__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("cpu_basic_info=%p,cpu_vesion_info=%p,cpu_features_info=%p,cpu_frequency_info=%p,x86cpu=%p",
		cpu_basic_info, cpu_version_info, cpu_features_info, cpu_frequency_info, x86cpu);

	function_precondition ( cpu_basic_info != NULL );
	function_precondition ( cpu_version_info != NULL );
	function_precondition ( cpu_features_info != NULL );
	function_precondition ( cpu_frequency_info != NULL );
	function_precondition ( x86cpu != NULL );

	if ( !__arch_x86_CPUID_is_supported() ) {
		define_function_error(__x86_Status_X_CPUID_Not_Supported, "CPUID instruction is not supported");
		return function_error_reference(__x86_Status_X_CPUID_Not_Supported);
	}

	const __arch_x86_CPUID_family_model_map_t* map = NULL;
	size_t nr_map_entries = 0;

	if (strncmp(cpu_basic_info->vendor_name, "GenuineIntel", 12) == 0)			/* Intel */
		x86cpu->information.cpu_vendor_id = __arch_x86_CPU_Vendor_Intel;
	else if (strncmp(cpu_basic_info->vendor_name,  "AuthenticAMD", 12) == 0)	/* AMD */
		x86cpu->information.cpu_vendor_id = __arch_x86_CPU_Vendor_AMD;
	else if (strncmp(cpu_basic_info->vendor_name,  "CyrixInstead", 12) == 0)	/* Cyrix */
		x86cpu->information.cpu_vendor_id = __arch_x86_CPU_Vendor_Cyrix;
	else
		x86cpu->information.cpu_vendor_id = __arch_x86_CPU_Vendor_Unknown;

	switch ( x86cpu->information.cpu_vendor_id ) {

	case __arch_x86_CPU_Vendor_Intel:
		strncpy(x86cpu->information.cpu_vendor_name, "Intel", sizeof(x86cpu->information.cpu_vendor_name));
		x86cpu->information.cpuid.vendor_cache_info_table	= __x86_Intel_cache_information;
		x86cpu->information.cpuid.vendor_citbl_nr_entries	= __x86_Intel_cache_info_nr_entries;
		x86cpu->information.cpuid.vendor_tlb_info_table		= __x86_Intel_tlb_information;
		x86cpu->information.cpuid.vendor_titbl_nr_entries	= __x86_Intel_tlb_info_nr_entries;
		map = __x86_Intel_ID_to_FamilyModel_map;
		nr_map_entries = __x86_nr_Intel_ID_to_FamilyModel_map_entries;
		break;

	case __arch_x86_CPU_Vendor_AMD:
		strncpy(x86cpu->information.cpu_vendor_name, "AMD", sizeof(x86cpu->information.cpu_vendor_name));
		x86cpu->information.cpuid.vendor_cache_info_table	= __x86_AMD_cache_information;
		x86cpu->information.cpuid.vendor_citbl_nr_entries	= __x86_AMD_cache_info_nr_entries;
		x86cpu->information.cpuid.vendor_tlb_info_table		= __x86_AMD_tlb_information;
		x86cpu->information.cpuid.vendor_titbl_nr_entries	= __x86_AMD_tlb_info_nr_entries;
		map = __x86_AMD_ID_to_FamilyModel_map;
		nr_map_entries = __x86_nr_AMD_ID_to_FamilyModel_map_entries;
		break;

	case __arch_x86_CPU_Vendor_Cyrix:
		strncpy(x86cpu->information.cpu_vendor_name, "Cyrix", sizeof(x86cpu->information.cpu_vendor_name));
		x86cpu->information.cpuid.vendor_cache_info_table	= __x86_Cyrix_cache_information;
		x86cpu->information.cpuid.vendor_citbl_nr_entries	= __x86_Cyrix_cache_info_nr_entries;
		x86cpu->information.cpuid.vendor_tlb_info_table		= __x86_Cyrix_tlb_information;
		x86cpu->information.cpuid.vendor_titbl_nr_entries	= __x86_Cyrix_tlb_info_nr_entries;
		map = __x86_Cyrix_ID_to_FamilyModel_map;
		nr_map_entries = __x86_nr_Cyrix_ID_to_FamilyModel_map_entries;
		break;

	default:
		strncpy(x86cpu->information.cpu_vendor_name, "Unknown!", sizeof(x86cpu->information.cpu_vendor_name));
		x86cpu->information.cpuid.vendor_cache_info_table	= NULL;
		x86cpu->information.cpuid.vendor_citbl_nr_entries	= 0;
		x86cpu->information.cpuid.vendor_tlb_info_table		= NULL;
		x86cpu->information.cpuid.vendor_titbl_nr_entries	= 0;
		break;

	} /* switch */

	x86cpu->information.version.stepping_id	= cpu_version_info->stepping_id;
	x86cpu->information.version.family_id		= cpu_version_info->family_id;
	x86cpu->information.version.model_id		= cpu_version_info->model_id;

	if ( likely ( map != NULL ) ) {

		assert ( nr_map_entries > 0 );

		const char *const cpu_model_name =
				(cpu_version_info->family_id < nr_map_entries
			 && cpu_version_info->model_id < array_capacity(map->model_name))
				?	map[cpu_version_info->family_id].model_name[cpu_version_info->model_id]
				:  NULL;

		if ( likely ( cpu_model_name != NULL ) ) {
			x86cpu->information.cpu_model_name = cpu_model_name;
		} else {
			x86cpu->information.cpu_model_name = "Generic";
			debug_printf_trace("WARNING: Could not find the model description entry for the x86 cpu family %u model %u",
				cpu_version_info->family_id, cpu_version_info->model_id);
		}

	} else {
		x86cpu->information.cpu_model_name = "Unknown!";
		debug_printf_trace("WARNING: Could not find the model description map table for the x86 vendor %s",
			x86cpu->information.cpu_vendor_name);
	}

	__arch_x86_parse_CPUID_features_information(&x86cpu->information.cpuid.features, x86cpu);
	__arch_x86_parse_CPUID_extended_features_information(&x86cpu->information.cpuid.extended_features, x86cpu);

	cpu_t *const cpu = upcast(cpu_t,__class_CPU,x86cpu);

	cpu->id.cpu_vendor_name	= x86cpu->information.cpu_vendor_name;
	cpu->id.cpu_model_name	= x86cpu->information.cpu_model_name;

	cpu->information.cpu_nominal_frequency	= cpu_frequency_info->base_frequency_MHz * Frequency_1MHz;
	cpu->information.cpu_minimum_frequency	= cpu_frequency_info->base_frequency_MHz * Frequency_1MHz;
	cpu->information.cpu_maximum_frequency	= cpu_frequency_info->maximum_frequency_MHz * Frequency_1MHz;

	return SUCCESS;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_information
 * Description   : Parse all of the x86 CPUID information block in @x86cpuid_info and encode all information
 *                 into the given x86 CPU object @x86cpu.
 ************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_information (const __arch_x86_cpu_CPUID_information_t *const x86cpuid_info, __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpuid_info=%p,x86cpu=%p", x86cpuid_info, x86cpu);

	function_precondition ( x86cpuid_info != NULL );
	function_precondition ( x86cpu != NULL );

	status_t status = __sys_Status_ERROR_General_Fault;

#define BREAK_IF_NOT_SUPPORTED_OR_ERROR(_level,_func_call,_max)						\
		if ( x86cpuid_info->_max < (_level) ) {												\
			status = SUCCESS;																			\
			break;																						\
		}																									\
		status = _func_call;																			\
		if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) )		\
			break;

#define BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR(level,func_call)							\
	BREAK_IF_NOT_SUPPORTED_OR_ERROR(level,func_call,basic.max_CPUID_level)

#define BREAK_IF_NOT_SUPPORTED_EXTENDED_OR_ERROR(level,func_call)												\
	BREAK_IF_NOT_SUPPORTED_OR_ERROR(level,func_call,extended_information.max_extended_CPUID_level)

	/* ______________________________________________________________________________________________________________
	 * Parse basic information and features.
	 */

	do {

		/* General information and CPUID availability and coverage */
		BREAK_ON_FUNCTION_ERROR (
			__arch_x86_parse_CPUID_basic_information(&x86cpu->information.cpuid.basic, &x86cpu->information.cpuid.version,
																  &x86cpu->information.cpuid.features, &x86cpu->information.cpuid.frequency,
																  x86cpu), status, );

		/* Parse CPUID leaf 0x2 (Cache Information) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
			__arch_x86_CPUID_leaf_Cache_and_TLB,
			__arch_x86_parse_CPUID_cache_information(&x86cpuid_info->cache_and_tlb, x86cpu->information.cpuid.vendor_cache_info_table,
																  x86cpu->information.cpuid.vendor_citbl_nr_entries, x86cpu) );

		/* Parse CPUID leaf 0x2 (TLB Information) */
		__arch_x86_parse_CPUID_tlb_information(&x86cpuid_info->cache_and_tlb, x86cpu->information.cpuid.vendor_tlb_info_table,
															x86cpu->information.cpuid.vendor_titbl_nr_entries, x86cpu);

		/* Parse CPUID leaf 0x2 (Prefetch Information) */
		__arch_x86_parse_CPUID_prefetch_information(&x86cpuid_info->cache_and_tlb, x86cpu);

		/* Parse CPUID leaf 0x4 (Deterministic Cache Parameters)
		 * in case CPUID leaf 0x2 (Cache Information) returned partial or no information.
		 */
		if ( (x86cpu->information.cache.ci_l1_icache.ci_type == __x86_cache_type_Invalid
				|| x86cpu->information.cache.ci_l1_dcache.ci_type == __x86_cache_type_Invalid)
				&& array_capacity(x86cpuid_info->deterministic_cache_params) >= 2 )
		{
			BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
				__arch_x86_CPUID_leaf_Deterministic_Cache_Params,
				__arch_x86_parse_CPUID_deterministic_cache_parameters(&x86cpuid_info->deterministic_cache_params[0], x86cpu) );
			BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
				__arch_x86_CPUID_leaf_Deterministic_Cache_Params,
				__arch_x86_parse_CPUID_deterministic_cache_parameters(&x86cpuid_info->deterministic_cache_params[1], x86cpu) );
		}

		if ( x86cpu->information.cache.ci_l2_cache.ci_type == __x86_cache_type_Invalid
			  && array_capacity(x86cpuid_info->deterministic_cache_params) >= 4 )
		{
			BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
				__arch_x86_CPUID_leaf_Deterministic_Cache_Params,
				__arch_x86_parse_CPUID_deterministic_cache_parameters(&x86cpuid_info->deterministic_cache_params[2], x86cpu) );
			BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
				__arch_x86_CPUID_leaf_Deterministic_Cache_Params,
				__arch_x86_parse_CPUID_deterministic_cache_parameters(&x86cpuid_info->deterministic_cache_params[3], x86cpu) );

		} else if ( x86cpu->information.cache.ci_l2_cache.ci_type == __x86_cache_type_Invalid
						&& array_capacity(x86cpuid_info->deterministic_cache_params) >= 3 )
		{
			BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
				__arch_x86_CPUID_leaf_Deterministic_Cache_Params,
				__arch_x86_parse_CPUID_deterministic_cache_parameters(&x86cpuid_info->deterministic_cache_params[2], x86cpu) );
		}

		if ( x86cpu->information.cache.ci_l3_cache.ci_type == __x86_cache_type_Invalid
				&& array_capacity(x86cpuid_info->deterministic_cache_params) >= 4 )
		{
			BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
				__arch_x86_CPUID_leaf_Deterministic_Cache_Params,
				__arch_x86_parse_CPUID_deterministic_cache_parameters(&x86cpuid_info->deterministic_cache_params[3], x86cpu) );
		}

#if 0
		/* Parse CPUID leaf 0x6 (Thermal and Power Management) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR (
			__arch_x86_CPUID_leaf_Thermal_and_Power,
			__arch_x86_parse_CPUID_thermal_and_power(&x86cpuid_info->thermal_and_power, x86cpu->information.cpuid.thermal_and_power,
																  x86cpu) );
#endif

		if ( x86cpuid_info->basic.max_CPUID_level < __arch_x86_CPUID_leaf_Extended_Topology ) {
			status = SUCCESS;
			break;
		}

		/* CPUID leaf 0xB (Extended Topology Enumeration) */
		for ( unsigned int lvl = 0; lvl < array_capacity(x86cpuid_info->extended_topology); ++lvl )
			__arch_x86_parse_CPUID_extended_topology(&x86cpu->information.cpuid.extended_topology[lvl], x86cpu);

		/* CPUID leaf 0xF (Intel RDT Monitoring) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_RDT_Monitoring,
			__arch_x86_parse_CPUID_RDT_monitoring(&x86cpu->information.cpuid.rdt_monitoring, x86cpu) );

		/* CPUID leaf 0xF (Intel RDT Monitoring Capability) */
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_parse_CPUID_RDT_monitoring_capability(&x86cpu->information.cpuid.rdt_monitoring_capability,
																								x86cpu), status, );

		/* CPUID leaf 0x10 (Intel RDT Allocation) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_RDT_Allocation,
			__arch_x86_parse_CPUID_RDT_allocation(&x86cpu->information.cpuid.rdt_allocation, x86cpu) );

		/* CPUID leaf 0x10 (L3 Cache Allocation Technology) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_L3_Cache_Alloc_Technology,
			__arch_x86_parse_CPUID_l3_cache_allocation_technology(&x86cpu->information.cpuid.l3_cache_allocation_tech, x86cpu) );

		/* CPUID leaf 0x10 (L2 Cache Allocation Technology) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_L2_Cache_Alloc_Technology,
			__arch_x86_parse_CPUID_l2_cache_allocation_technology(&x86cpu->information.cpuid.l2_cache_allocation_tech, x86cpu) );

		/* CPUID leaf 0x10 (Memory Bandwidth Allocation) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Memory_Bandwidth_Alloc,
			__arch_x86_parse_CPUID_memory_bandwith_technology(&x86cpu->information.cpuid.memory_bandwidth_allocation, x86cpu) );

		/* CPUID leaf 0x12 (Intel SGX Capability) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SGX_Capability,
			__arch_x86_parse_CPUID_SGX_capability(&x86cpu->information.cpuid.sgx_capability, x86cpu) );

		/* CPUID leaf 0x12 (Intel SGX Attribute) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SGX_Attribute,
			__arch_x86_parse_CPUID_SGX_attribute(&x86cpu->information.cpuid.sgx_attribute, x86cpu) );

		/* CPUID leaf 0x12 (Intel SGX EPC) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_SGX_EPC,
			__arch_x86_parse_CPUID_SGX_EPC(&x86cpu->information.cpuid.sgx_epc, x86cpu) );

		/* CPUID leaf 0x14 (Processor Trace Main leaf) */
		BREAK_IF_NOT_SUPPORTED_BASIC_OR_ERROR ( __arch_x86_CPUID_leaf_Processor_Trace,
			__arch_x86_parse_CPUID_processor_trace_main(&x86cpu->information.cpuid.processor_trace_main, x86cpu) );

		/* CPUID leaf 0x14 (Processor Trace Subleaf) */
		BREAK_ON_FUNCTION_ERROR ( __arch_x86_parse_CPUID_processor_trace_sub(&x86cpu->information.cpuid.processor_trace_sub, x86cpu), status, );

		status = SUCCESS;

	} while (0);

	if ( status != SUCCESS )
		return status;

	status = __sys_Status_ERROR_General_Fault;

	/* ______________________________________________________________________________________________________________
	 * Parse extended information and features.
	 */

	do {

		/* Check for extended information support */
		if ( x86cpuid_info->extended_information.max_extended_CPUID_level >= __arch_x86_CPUID_leaf_Processor_Brand_String_2 ) {

			status = __arch_x86_probe_CPUID_processor_brand_string(&x86cpu->information.cpuid.processor_brand_string);

			if ( status == SUCCESS ) {
				__arch_x86_parse_CPUID_processor_brand_string(&x86cpu->information.cpuid.processor_brand_string, x86cpu);
				/* In case the CPU base frequency has not been determined yet, try CPUID Processor Brand String
				 * (leaves 0x80000002/3/4) as that information might be encoded in the returned string. */
				if ( x86cpu->information.frequencies.cpu_core_base_frequency == 0 )
					__arch_x86_parse_CPUID_processor_base_frequency(&x86cpu->information.cpuid.processor_brand_string, x86cpu);
			}
		}

	} while (0);

	return status;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_features_information
 * Description   : Parse a given x86 CPU features information block @features and encode the details into the
 *                 given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @features - The CPUID features information block to parse.
 *               : @x86cpu   - The x86 CPU to which to encode the parsed features information.
 * Return        : @x86cpu - The x86 CPU with the CPUID features parsed and encoded.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_features_information (const __arch_x86_CPUID_features_info_t *const cpu_features_info,
															__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("cpu_features_info=%p,x86cpu=%p", cpu_features_info, x86cpu);

	function_precondition ( cpu_features_info != NULL );
	function_precondition ( x86cpu != NULL );

	/* Intel Streaming SIMD eXtensions 3 (SSE3) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_SSE3 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_SSE3);

	/* Intel PCLMULQDQ instruction */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_PCLMULQDQ )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_PCLMULQDQ);

	/* 64-bit DS Area */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_DTES64 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_DTES64);

	/* Intel MONITOR/MWAIT instructions */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_MONITOR )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_MONITOR);

	/* Intel CPL Qualified Debug Store */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_DSCPL )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_DS_CPL);

	/* Intel Virtual Machine Extensions (VMX) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_VMX )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_VMX);

	/* Intel Safe Mode Extensions (SMX) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_SMX )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_SMX);

	/* Enhanced Intel® SpeedStep® Technology (EST) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_EIST )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_EIST);

	/* Thermal Monitor 2 */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_TM2 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_TM2);

	/* Supplemental Streaming SIMD Extensions 3 (SSSE3) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_SSSE3 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_SSSE3);

	/* L1 Context ID */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_CTX_ID )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_CTX_ID);

	/* Debug Interface MSR for Silicon Debug */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_SDBG )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_SDBG);

	/* FMA extensions using YMM state */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_FMA )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_FMA);

	/* CMPXCHG16B instruction */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_CMPXCHG16B )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_CMPXCHG16B);

	/* Task Priority Message (TPR) update control */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_xTPR )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_xTPR);

	/* Performance/Debug Capability MSR (PDCM) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_PDCM )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_PDCM);

	/* Process Context ID (PCID) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_PCID )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_PCID);

	/* Direct Cache Access (DCA) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_DCA )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_DCA);

	/* Intel Streaming SIMD Extensions (SSE) 4.1 */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_SSE4_1 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_SSE4_1);

	/* Intel Streaming SIMD Extensions (SSE) 4.2 */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_SSE4_2 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_SSE4_2);

	/* x2 APIC Extensions */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_x2APIC )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_x2APIC);

	/* MOVBE instruction (MOV after byteswap) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_MOVBE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_MOVBE);

	/* POPCOUNT instruction */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_POPCNT )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_POPCNT);

	/* APIC Timer supports the TSC Deadline mode */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_TSCDeadline )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_TSC_Deadline);

	/* Advanced Encryption System (AES) support */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_AESNI )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_AES);

	/* XSAVE instruction */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_XSAVE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_XSAVE);

	/* XGETBV/XSETBV instructions */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_OSXSAVE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_OSXSAVE);

	/* Advanced Vector eXtensions (AVX) */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_AVX )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_AVX);

	/* Half-precision conversion */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_F16C )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_F16C);

	/* Hardware random number generator */
	if ( cpu_features_info->features_information_mask_0 & __arch_x86_CPUID_bit_RDRAND )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_RDRAND);

	/* Floating-Point Unit (FPU) is available */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_FPU )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_FPU);

	/* Virtual Mode Extensions (VMX) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_VME )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_VME);

	/* Debugging Extensions */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_DE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_DE);

	/* Page Size Extensions (PSE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PSE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PSE);

	/* Time-Stamp Counter (TSC) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_TSC )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_TSC);

	/* Model-Specific Registers (MSR) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_MSR )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_MSR);

	/* Physical Address Extensions (PAE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PAE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PAE);

	/* Machine Check Exception (MCE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_MCE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_MCE);

	/* CMPXCHG8 instruction */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_CX8 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_CX8);

	/* APIC is available */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_APIC )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_APIC);

	/* SYSENTER and SYSEXIT instructions */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_SEP )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_SEP);

	/* Memory Type Range Registers (MTRR) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_MTRR )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_MTRR);

	/* Page Global Enable (PGE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PGE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PGE);

	/* Machine Check Architecture (MCA) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_MCA )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_MCA);

	/* Conditional MOV/Compare instruction */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_CMOV )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_CMOV);

	/* Page Attribute Table (PAT) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PAT )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PAT);

	/* Page Size Extension (PSE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PSE36 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PSE36);

	/* Processor Serial Number (PSN) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PSN )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PSN);

	/* CLFLUSH instruction */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_CLFLUSH )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_CLFLUSH);

	/* Debug Store */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_DS )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_DS);

	/* Thermal Monitor and Clock Control */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_ACPI )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_ACPI);

	/* MultiMedia Extensions (MMX) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_MMX )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_MMX);

	/* FXSAVE/FXRSTOR instructions */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_FXSR )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_FXSR);

	/* Streaming SIMD Extensions (SSE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_SSE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_SSE);

	/* Streaming SIMD Extensions 2 (SSE2) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_SSE2 )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_SSE2);

	/* Self Snoop */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_SS )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_SS);

	/* Intel® Multithreading (Hyper-Threading Technology - HTT) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_HTT )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_HTT);

	/* Thermal Monitor */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_TM )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_TM);

	/* Pending Break Enable (PBE) */
	if ( cpu_features_info->features_information_mask_1 & __arch_x86_CPUID_bit_PBE )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_PBE);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_extended_features_information
 * Description   : Parse a given x86 CPU extended_features information block @extended_features and encode the
 *                  details into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @extended_features - The CPUID extended_features information block to parse.
 *               : @x86cpu            - The x86 CPU to which to encode the parsed extended_features information.
 * Return        : @x86cpu - The x86 CPU with the CPUID extended_features parsed and encoded.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_extended_features_information (const __arch_x86_CPUID_extended_features_t *const cpu_extended_features,
																		__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("cpu_extended_features=%p,x86cpu=%p", cpu_extended_features, x86cpu);

	function_precondition ( cpu_extended_features != NULL );
	function_precondition ( x86cpu != NULL );

	/* Intel CET Shadow Stack Support */
	if ( cpu_extended_features->feature_cet_ss_shstk_supported )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_CET_SS);

	/* Intel CET Instruction Branch Tracing (IBT) Support */
	if ( cpu_extended_features->feature_cet_ibt_supported )
		__arch_x86_cpu_features_mask_set(&x86cpu->features, __x86_cpu_feature_Intel_CET_IBT);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_cache_information
 * Description   : Parse a given x86 CPU cache information block @cache_and_tlb_info against the cache details
 *                 table @cache_info_table and encode the details into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @cache_tlb_info      - The CPUID cache information block to parse.
 *               : @cache_info_table    - Table of cache info entries mapping between the CPUID descriptor to
 *                                        the cache specifications (size, line size, level of associativity, etc.)
 *               : @cache_info_tbl_size - The number of entries in the table @cache_info_table.
 *               : @x86cpu              - The x86 CPU to which to encode the parsed cache information.
 * Return        : @x86cpu - The x86 CPU with the parsed cache information.
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The actual source cache info table (@cache_info_table) is passed depending on the vendor
 *                 (Intel, AMD, etc.) - see machine/vendors directory.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_cache_information (const __arch_x86_CPUID_cache_and_tlb_info_t *const cache_tlb_info,
														const __arch_x86_CPUID_cache_information_t *const cache_info_table,
														unsigned int cache_info_tblsize, __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("cache_tlb_info=%p,cache_info_table=%p,cache_info_tblsize=%u,x86cpu=%p",
		cache_tlb_info, cache_info_table, cache_info_tblsize, x86cpu);

	function_precondition ( cache_tlb_info != NULL );
	function_precondition ( cache_info_table != NULL );
	function_precondition ( cache_info_tblsize > 0 );
	function_precondition ( x86cpu != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_cache_information, "CPUID cache information is invalid (unrecognized)");
	define_function_warning(__x86_Status_W_CPUID_cache_information_not_available, "CPUID cache information is not available");

	x86cpu->information.cache.ci_nr_cache_units = 0;

	for (int i = 0; i < 16; ++i) {

		uint8_t descriptor = cache_tlb_info->descriptor_bytes[i];

		/* The most significant bit (bit 31) of each byte descriptor indicates whether the
		 * descriptor contains valid information. */
		if ( descriptor & (1U << 31) )
			continue;	/* reserved descriptor - skip */

		/* The least-significant byte in the byte descriptor is always 1.
		 * Software should ignore this value and not interpret it as an informational descriptor. */
		descriptor &= ~(1 || (1U << 31));

		const __arch_x86_CPUID_cache_information_t* cache_info_entry =
			lookup_cache_info_entry(cache_info_table, cache_info_tblsize, descriptor);

		if ( cache_info_entry ) {

			switch ( cache_info_entry->ci_type ) {

			case __x86_cache_type_L1_iCACHE:
				x86cpu->information.cache.ci_l1_icache.ci_type					= cache_info_entry->ci_type;
				x86cpu->information.cache.ci_l1_icache.ci_level					= __x86_cache_level_L1;
				x86cpu->information.cache.ci_l1_icache.ci_associativity		= cache_info_entry->ci_associativity;
				x86cpu->information.cache.ci_l1_icache.ci_line_size			= cache_info_entry->ci_line_size;
				x86cpu->information.cache.ci_l1_icache.ci_total_size			= cache_info_entry->ci_total_size;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
				x86cpu->information.cache.ci_l1_icache.ci_text_description	= cache_info_entry->ci_text_description;
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
				break;

			case __x86_cache_type_L1_dCACHE:
				x86cpu->information.cache.ci_l1_dcache.ci_type					= cache_info_entry->ci_type;
				x86cpu->information.cache.ci_l1_dcache.ci_level					= __x86_cache_level_L1;
				x86cpu->information.cache.ci_l1_dcache.ci_associativity		= cache_info_entry->ci_associativity;
				x86cpu->information.cache.ci_l1_dcache.ci_line_size			= cache_info_entry->ci_line_size;
				x86cpu->information.cache.ci_l1_dcache.ci_total_size			= cache_info_entry->ci_total_size;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
				x86cpu->information.cache.ci_l1_dcache.ci_text_description	= cache_info_entry->ci_text_description;
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
				break;

			case __x86_cache_type_L2_CACHE:
				x86cpu->information.cache.ci_l2_cache.ci_type					= cache_info_entry->ci_type;
				x86cpu->information.cache.ci_l2_cache.ci_level					= __x86_cache_level_L2;
				x86cpu->information.cache.ci_l2_cache.ci_associativity		= cache_info_entry->ci_associativity;
				x86cpu->information.cache.ci_l2_cache.ci_line_size				= cache_info_entry->ci_line_size;
				x86cpu->information.cache.ci_l2_cache.ci_total_size			= cache_info_entry->ci_total_size;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
				x86cpu->information.cache.ci_l2_cache.ci_text_description	= cache_info_entry->ci_text_description;
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
				break;

			case __x86_cache_type_L3_CACHE:
				x86cpu->information.cache.ci_l3_cache.ci_type					= cache_info_entry->ci_type;
				x86cpu->information.cache.ci_l3_cache.ci_level					= __x86_cache_level_L3;
				x86cpu->information.cache.ci_l3_cache.ci_associativity		= cache_info_entry->ci_associativity;
				x86cpu->information.cache.ci_l3_cache.ci_line_size				= cache_info_entry->ci_line_size;
				x86cpu->information.cache.ci_l3_cache.ci_total_size			= cache_info_entry->ci_total_size;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
				x86cpu->information.cache.ci_l3_cache.ci_text_description	= cache_info_entry->ci_text_description;
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
				break;

			default:
				return function_error_reference(__x86_Status_X_CPUID_invalid_cache_information);

			} /* switch */

			x86cpu->information.cache.ci_nr_cache_units++;

#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
			boot_printf_debug("L1 Instruction Cache: Type=%u, level=%u, associativity=%u, line_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.cache.ci_l1_icache.ci_type,				x86cpu->information.cache.ci_l1_icache.ci_level,
				x86cpu->information.cache.ci_l1_icache.ci_associativity, x86cpu->information.cache.ci_l1_icache.ci_line_size,
				x86cpu->information.cache.ci_l1_icache.ci_total_size,		x86cpu->information.cache.ci_l1_icache.ci_text_description);
			boot_printf_debug("L1 Data Cache: Type=%u, level=%u, associativity=%u, line_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.cache.ci_l1_dcache.ci_type,				x86cpu->information.cache.ci_l1_dcache.ci_level,
				x86cpu->information.cache.ci_l1_dcache.ci_associativity, x86cpu->information.cache.ci_l1_dcache.ci_line_size,
				x86cpu->information.cache.ci_l1_dcache.ci_total_size,		x86cpu->information.cache.ci_l1_dcache.ci_text_description);
			boot_printf_debug("L2 Cache: Type=%u, level=%u, associativity=%u, line_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.cache.ci_l2_cache.ci_type,				x86cpu->information.cache.ci_l2_cache.ci_level,
				x86cpu->information.cache.ci_l2_cache.ci_associativity,	x86cpu->information.cache.ci_l2_cache.ci_line_size,
				x86cpu->information.cache.ci_l2_cache.ci_total_size,		x86cpu->information.cache.ci_l2_cache.ci_text_description);
			boot_printf_debug("L3 Cache: Type=%u, level=%u, associativity=%u, line_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.cache.ci_l3_cache.ci_type,				x86cpu->information.cache.ci_l3_cache.ci_level,
				x86cpu->information.cache.ci_l3_cache.ci_associativity,	x86cpu->information.cache.ci_l3_cache.ci_line_size,
				x86cpu->information.cache.ci_l3_cache.ci_total_size,		x86cpu->information.cache.ci_l3_cache.ci_text_description);
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
		}
	}

	return x86cpu->information.cache.ci_nr_cache_units > 0
				? SUCCESS : function_warning_reference(__x86_Status_W_CPUID_cache_information_not_available);
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_tlb_information
 * Description   : Parse a given x86 CPU TLB information block @cache_and_tlb_info against the TLB details
 *                 table @tlb_info_table and encode the details into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @cache_tlb_info    - The CPUID cache and TLB information block to parse.
 *               : @cache_info_table  - Table of TLB info entries mapping between the CPUID descriptor to
 *                                      the TLB specifications (size, # of entries, level of associativity, etc.)
 *               : @tlb_info_tbl_size - The number of entries in the table @tlb_info_table.
 *               : @x86cpu            - The x86 CPU to which to encode the parsed TLB information.
 * Return        : @x86cpu - The x86 CPU with the parsed TLB information encoded.
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The actual source TLB info table (@cache_info_table) is passed depending on the vendor
 *                 (Intel, AMD, etc.) - see machine/vendors directory.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_tlb_information (const __arch_x86_CPUID_cache_and_tlb_info_t *const cache_tlb_info,
													 const __arch_x86_CPUID_tlb_information_t *const tlb_info_table,
													 unsigned int tlb_info_tblsize, __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("cache_tlb_info=%p,tlb_info_table=%p,tlb_info_tblsize=%u,x86cpu=%p",
		cache_tlb_info, tlb_info_table, tlb_info_tblsize, x86cpu);

	function_precondition ( cache_tlb_info != NULL );
	function_precondition ( tlb_info_table != NULL );
	function_precondition ( tlb_info_tblsize > 0 );
	function_precondition ( x86cpu != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_tlb_information, "CPUID TLB information is invalid (unrecognized)");
	define_function_warning(__x86_Status_W_CPUID_tlb_information_not_available, "CPUID TLB information is not available");

	for (int i = 0; i < 16; ++i) {

		uint8_t descriptor = cache_tlb_info->descriptor_bytes[i];

		/* The most significant bit (bit 31) of each byte descriptor indicates whether the
		 * descriptor contains valid information. */
		if ( descriptor & (1U << 31) )
			continue;	/* reserved descriptor - skip */

		/* The least-significant byte in the byte descriptor is always 1.
		 * Software should ignore this value and not interpret it as an informational descriptor. */
		descriptor &= ~(1 || (1U << 31));

		const __arch_x86_CPUID_tlb_information_t *const tlb_info_entry =
			lookup_tlb_info_entry(tlb_info_table, tlb_info_tblsize, descriptor);

		if ( tlb_info_entry ) {

			switch ( tlb_info_entry->ti_type ) {

			case __x86_tlb_type_L1_iTLB:
			case __x86_tlb_type_L1_iTLB2:
			case __x86_tlb_type_L1_1GB_iTLB:
				x86cpu->information.tlb.ti_l1_itlb.ti_type					= tlb_info_entry->ti_type;
				x86cpu->information.tlb.ti_l1_itlb.ti_level					= __x86_tlb_level_L1;
				x86cpu->information.tlb.ti_l1_itlb.ti_associativity		= tlb_info_entry->ti_associativity;
				x86cpu->information.tlb.ti_l1_itlb.ti_page_size				= tlb_info_entry->ti_page_size;
				x86cpu->information.tlb.ti_l1_itlb.ti_nr_entries			= tlb_info_entry->ti_nr_entries;
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				x86cpu->information.tlb.ti_l1_itlb.ti_text_description	= tlb_info_entry->ti_text_description;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
				break;

			case __x86_tlb_type_L1_dTLB:
			case __x86_tlb_type_L1_dTLB2:
			case __x86_tlb_type_L1_1GB_dTLB:
				x86cpu->information.tlb.ti_l1_dtlb.ti_type					= tlb_info_entry->ti_type;
				x86cpu->information.tlb.ti_l1_dtlb.ti_level					= __x86_tlb_level_L1;
				x86cpu->information.tlb.ti_l1_dtlb.ti_associativity		= tlb_info_entry->ti_associativity;
				x86cpu->information.tlb.ti_l1_dtlb.ti_page_size				= tlb_info_entry->ti_page_size;
				x86cpu->information.tlb.ti_l1_dtlb.ti_nr_entries			= tlb_info_entry->ti_nr_entries;
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				x86cpu->information.tlb.ti_l1_dtlb.ti_text_description	= tlb_info_entry->ti_text_description;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
				break;

			case __x86_tlb_type_L2_iTLB:
			case __x86_tlb_type_L2_iTLB2:
			case __x86_tlb_type_L2_1GB_iTLB:
				x86cpu->information.tlb.ti_l2_itlb.ti_type					= tlb_info_entry->ti_type;
				x86cpu->information.tlb.ti_l2_itlb.ti_level					= __x86_tlb_level_L2;
				x86cpu->information.tlb.ti_l2_itlb.ti_associativity		= tlb_info_entry->ti_associativity;
				x86cpu->information.tlb.ti_l2_itlb.ti_page_size				= tlb_info_entry->ti_page_size;
				x86cpu->information.tlb.ti_l2_itlb.ti_nr_entries			= tlb_info_entry->ti_nr_entries;
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				x86cpu->information.tlb.ti_l2_itlb.ti_text_description	= tlb_info_entry->ti_text_description;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
				break;

			case __x86_tlb_type_L2_dTLB:
			case __x86_tlb_type_L2_dTLB2:
			case __x86_tlb_type_L2_1GB_dTLB:
				x86cpu->information.tlb.ti_l2_dtlb.ti_type					= tlb_info_entry->ti_type;
				x86cpu->information.tlb.ti_l2_dtlb.ti_level					= __x86_tlb_level_L2;
				x86cpu->information.tlb.ti_l2_dtlb.ti_associativity		= tlb_info_entry->ti_associativity;
				x86cpu->information.tlb.ti_l2_dtlb.ti_page_size				= tlb_info_entry->ti_page_size;
				x86cpu->information.tlb.ti_l2_dtlb.ti_nr_entries			= tlb_info_entry->ti_nr_entries;
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				x86cpu->information.tlb.ti_l2_dtlb.ti_text_description	= tlb_info_entry->ti_text_description;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
				break;

			case __x86_tlb_type_L2_sTLB:
			case __x86_tlb_type_L2_sTLB2:
				x86cpu->information.tlb.ti_l2_stlb.ti_type					= tlb_info_entry->ti_type;
				x86cpu->information.tlb.ti_l2_stlb.ti_level					= __x86_tlb_level_L2;
				x86cpu->information.tlb.ti_l2_stlb.ti_associativity		= tlb_info_entry->ti_associativity;
				x86cpu->information.tlb.ti_l2_stlb.ti_page_size				= tlb_info_entry->ti_page_size;
				x86cpu->information.tlb.ti_l2_stlb.ti_nr_entries			= tlb_info_entry->ti_nr_entries;
#ifdef CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION
				x86cpu->information.tlb.ti_l2_stlb.ti_text_description	= tlb_info_entry->ti_text_description;
#endif /* CONFIG_MACHINE_TLB_INFORMATION_DESCRIPTION */
				break;

			default:
				return function_error_reference(__x86_Status_X_CPUID_invalid_tlb_information);

			} /* switch */

			x86cpu->information.tlb.ti_nr_tlb_units++;

#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
			boot_printf_debug("L1 Instruction TLB details: Type=%u, associativity=%u, line_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.tlb.ti_l1_itlb.ti_type,				x86cpu->information.tlb.ti_l1_itlb.ti_level,
				x86cpu->information.tlb.ti_l1_itlb.ti_associativity,	x86cpu->information.tlb.ti_l1_itlb.ti_page_size,
				x86cpu->information.tlb.ti_l1_itlb.ti_nr_entries,		x86cpu->information.tlb.ti_l1_itlb.ti_text_description);
			boot_printf_debug("L1 Data TLB details: Type=%u, associativity=%u, page_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.tlb.ti_l1_dtlb.ti_type,				x86cpu->information.tlb.ti_l1_dtlb.ti_level,
				x86cpu->information.tlb.ti_l1_dtlb.ti_associativity,	x86cpu->information.tlb.ti_l1_dtlb.ti_page_size,
				x86cpu->information.tlb.ti_l1_dtlb.ti_nr_entries,		x86cpu->information.tlb.ti_l1_dtlb.ti_text_description);
			boot_printf_debug("L2 Instruction TLB details: Type=%u, associativity=%u, page_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.tlb.ti_l2_itlb.ti_type,				x86cpu->information.tlb.ti_l2_itlb.ti_level,
				x86cpu->information.tlb.ti_l2_itlb.ti_associativity,	x86cpu->information.tlb.ti_l2_itlb.ti_page_size,
				x86cpu->information.tlb.ti_l2_itlb.ti_nr_entries,		x86cpu->information.tlb.ti_l2_itlb.ti_text_description);
			boot_printf_debug("L2 Data TLB details: Type=%u, associativity=%u, page_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.tlb.ti_l2_dtlb.ti_type,				x86cpu->information.tlb.ti_l2_dtlb.ti_level,
				x86cpu->information.tlb.ti_l2_dtlb.ti_associativity,	x86cpu->information.tlb.ti_l2_dtlb.ti_page_size,
				x86cpu->information.tlb.ti_l2_dtlb.ti_nr_entries,		x86cpu->information.tlb.ti_l2_dtlb.ti_text_description);
			boot_printf_debug("L2 Shared TLB details: Type=%u, associativity=%u, page_size=%u, size=%u, description=%s." __CONSOLE_ENDL,
				x86cpu->information.tlb.ti_l2_stlb.ti_type,				x86cpu->information.tlb.ti_l2_stlb.ti_level,
				x86cpu->information.tlb.ti_l2_stlb.ti_associativity,	x86cpu->information.tlb.ti_l2_stlb.ti_page_size,
				x86cpu->information.tlb.ti_l2_stlb.ti_nr_entries,		x86cpu->information.tlb.ti_l2_stlb.ti_text_description);
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
		}
	}

	return x86cpu->information.tlb.ti_nr_tlb_units > 0
				? SUCCESS : function_warning_reference(__x86_Status_W_CPUID_tlb_information_not_available);
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_prefetch_information
 * Description   : Parse a given x86 CPU prefetch information from the Cache and TLB information block @cache_and_tlb_info
 *                 and encode the details into the given x86 CPU @x86cpu.
 * -------------------------------------------------------------------------------------------------------------------------
 * Parameters    : @cache_tlb_info - The CPUID cache information block to parse.
 *               : @x86cpu         - The x86 CPU to which to encode the parsed prefetch information.
 * Return        : @x86cpu - The x8 CPU with the prefetch information.
 * -------------------------------------------------------------------------------------------------------------------------
 * Notes         : The actual source cache info table (@cache_info_table) is passed depending on the vendor
 *                 (Intel, AMD, etc.) - see machine/vendors directory.
 ***************************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_prefetch_information (const __arch_x86_CPUID_cache_and_tlb_info_t *const cache_tlb_info,
															__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("cache_tlb_info=%p,x86cpu=%p", cache_tlb_info, x86cpu);

	function_precondition ( cache_tlb_info != NULL );
	function_precondition ( x86cpu != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_prefetch_information, "CPUID prefetch information is invalid (unrecognized)");

	for (int i = 0; i < 16; ++i) {

		uint8_t descriptor = cache_tlb_info->descriptor_bytes[i];

		/* The most significant bit (bit 31) of each byte descriptor indicates whether the
		 * descriptor contains valid information. */
		if ( descriptor & (1U << 31) )
			continue;	/* reserved descriptor - skip */

		/* The least-significant byte in the byte descriptor is always 1.
		 * Software should ignore this value and not interpret it as an informational descriptor. */
		descriptor &= ~(1 || (1U << 31));

		switch ( descriptor ) {

		case __arch_x86_CPUID_prefetch_64bytes:
			boot_printf_debug("Prefetch details: Length=64bytes (__arch_x86_CPUID_prefetch_64bytes)" __CONSOLE_ENDL);
			break;

		case __arch_x86_CPUID_prefetch_128bytes:
			boot_printf_debug("Prefetch details: Length=128bytes (__arch_x86_CPUID_prefetch_128bytes)" __CONSOLE_ENDL);
			break;

		default:
			return function_error_reference(__x86_Status_X_CPUID_invalid_prefetch_information);

		} /* switch */
	}

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_deterministic_cache_parameters
 * Description   : Parse a given x86 CPU Deterministic Cache Parameters @dcp information block and encode the
 *                 details into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @dcp    - The CPUID deterministic cache parameters block to parse.
 *               : @x86cpu - The x86 CPU to which to encode the parsed cache details information.
 * Return        : @x86cpu - The x86 CPU with the parsed deterministic cache information.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_deterministic_cache_parameters (const __arch_x86_CPUID_deterministic_cache_parameters_t* dcp,
																		 __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("dcp=%p,x86cpu=%p", dcp, x86cpu);

	function_precondition ( dcp != NULL );
	function_precondition ( x86cpu != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_DCA_level, "CPUID deterministic cache parameters level is invalid");
	define_function_error(__x86_Status_X_CPUID_invalid_DCA_information, "CPUID deterministic cache parameters information is invalid (unrecognized)");

	__arch_x86_cache_information_t* cache_info = NULL;

#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
	char cache_type_ch = 0;
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */

	switch ( dcp->cache_level ) {

	case __arch_x86_CPUID_dca_Cache_L1:	switch ( dcp->cache_type ) {

		case __arch_x86_CPUID_dca_Data_Cache:
			cache_info = &x86cpu->information.cache.ci_l1_dcache;
			cache_info->ci_type = __x86_cache_type_L1_dCACHE;
			cache_info->ci_level = __x86_cache_level_L1;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
			cache_type_ch = 'd';	/* Data (dCache) */
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
			break;

		case __arch_x86_CPUID_dca_Instuction_Cache:
			cache_info = &x86cpu->information.cache.ci_l1_icache;
			cache_info->ci_type = __x86_cache_type_L1_iCACHE;
			cache_info->ci_level = __x86_cache_level_L1;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
			cache_type_ch = 'i';	/* Instruction (iCache) */
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
			break;
		}

		break;

	case __arch_x86_CPUID_dca_Cache_L2:	switch ( dcp->cache_type ) {

		case __arch_x86_CPUID_dca_Unified_Cache:
			cache_info = &x86cpu->information.cache.ci_l2_cache;
			cache_info->ci_type = __x86_cache_type_L2_CACHE;
			cache_info->ci_level = __x86_cache_level_L2;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
			cache_type_ch = 'u';	/* Unified (uCache) */
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
			break;
		}

		break;

	case __arch_x86_CPUID_dca_Cache_L3:
		cache_info = &x86cpu->information.cache.ci_l3_cache;
		cache_info->ci_type = __x86_cache_type_L3_CACHE;
		cache_info->ci_level = __x86_cache_level_L3;
#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
		cache_type_ch = 'u';	/* Unified (uCache) */
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */
		break;

	default:
			return function_error_reference(__x86_Status_X_CPUID_invalid_DCA_level);

	} /* switch */

	if ( cache_info == NULL )
		return function_error_reference(__x86_Status_X_CPUID_invalid_DCA_information);

	assert ( cache_info != NULL );

	cache_info->ci_is_fully_associative	= dcp->is_fully_associative;
	cache_info->ci_associativity			= dcp->associativity	+ 1;
	cache_info->ci_line_size				= dcp->line_size		+ 1;
	cache_info->ci_nr_sets					= dcp->nr_sets			+ 1;
	unsigned int ci_nr_partitions			= dcp->nr_partitions	+ 1;

	cache_info->ci_total_size =
		cache_info->ci_associativity	*
		cache_info->ci_nr_sets			*
		ci_nr_partitions					*
		cache_info->ci_line_size;

#ifdef CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION
	if ( cache_info->ci_is_fully_associative )
		snprintf(cache_info->ci_text_desc_buffer, sizeof(cache_info->ci_text_desc_buffer), "L%u%cC %.3zHu %uB CL",
			cache_info->ci_level, cache_type_ch, cache_info->ci_total_size, cache_info->ci_line_size);
	else
		snprintf(cache_info->ci_text_desc_buffer, sizeof(cache_info->ci_text_desc_buffer), "L%u%cC %.3zHu %u-way %uB CL",
			cache_info->ci_level, cache_type_ch, cache_info->ci_total_size, cache_info->ci_associativity,
			cache_info->ci_line_size);

	cache_info->ci_text_description = cache_info->ci_text_desc_buffer;
#endif /* CONFIG_MACHINE_CACHE_INFORMATION_DESCRIPTION */

	x86cpu->information.cache.ci_nr_cache_units++;

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_extended_topology
 * Description   : Parse a given x86 CPU Extended Topology @ext_topology information block and encode the details
 *                 into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @ext_topology - The CPUID Extended Topology information to parse.
 *               : @x86cpu       - The x86 CPU to which to encode the parsed CPU's extended topology information.
 * Return        : @x86cpu - The x86 CPU with the parsed extended topology information.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_extended_topology (const __arch_x86_CPUID_extended_topology_t *const ext_topology,
														__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("ext_topology=%p,x86cpu=%p", ext_topology, x86cpu);

	function_precondition ( ext_topology != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_extended_topology_level_type, "CPUID extended topology level type is invalid");

	const unsigned long apic_id = x86cpu->information.cpuid.features.initial_APIC_id;

	const unsigned int nr_logical_cpus =
		__arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_HTT)
		? x86cpu->information.cpuid.features.max_logical_addr_ids : 1;

	const unsigned int nr_cores_per_package =
		x86cpu->information.cpuid.deterministic_cache_params[0].nr_processor_core_ids + 1;

	assert ( nr_logical_cpus >= nr_cores_per_package );

	const unsigned int nr_smt_bits = ilog2((nr_logical_cpus / nr_cores_per_package) - 1) + 1;
	const unsigned int nr_core_bits = ilog2(nr_cores_per_package - 1) + 1;

	switch ( ext_topology->level_type ) {

	case 0:
		x86cpu->information.topology_package_id.topology_level_type = __x86_cpu_topology_level_type_Package;
		x86cpu->information.topology_package_id.topology_level_number = apic_id >> (nr_core_bits + nr_smt_bits);
		break;

	case __arch_x86_CPUID_topology_level_Core: {
		const unsigned long core_mask = __BITMASK(nr_smt_bits, nr_smt_bits + nr_core_bits - 1);
		x86cpu->information.topology_core_id.topology_level_type = __x86_cpu_topology_level_type_Core;
//		x86cpu->information.topology_core_id.topology_level_number = ext_topology->level_number;
		x86cpu->information.topology_core_id.topology_level_number = (apic_id & core_mask) >> nr_core_bits;
		break;
		}

	case __arch_x86_CPUID_topology_level_SMT: {
		const unsigned long smt_mask = __BITMASK(0, nr_smt_bits - 1);
		x86cpu->information.topology_smt_id.topology_level_type = __x86_cpu_topology_level_type_SMT;
//		x86cpu->information.topology_smt_id.topology_level_number = ext_topology->level_number;
		x86cpu->information.topology_smt_id.topology_level_number = (apic_id & smt_mask) >> nr_smt_bits;
		break;
		}

	default:
			return function_error_reference(__x86_Status_X_CPUID_invalid_extended_topology_level_type);

	} /* switch */

	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_RDT_monitoring
 * Description   : Parse the given CPU Intel Resource Director Technology (RDT) Monitoring information @rdt_monitoring
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_RDT_monitoring (const __arch_x86_CPUID_RDT_monitoring_t* rdt_monitoring, __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("rdt_monitoring=%p,x86cpu=%p", rdt_monitoring, x86cpu);
	function_precondition ( rdt_monitoring != NULL );
	/* TODO: Implement parsing CPUID RDT Monitoring */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_RDT_monitoring_capability
 * Description   : Parse the given CPU Intel Resource Director Technology (RDT) Monitoring Capability information
 *                 @rdt_monitoring_cap and ecode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_RDT_monitoring_capability (const __arch_x86_CPUID_RDT_monitoring_capability_t* rdt_monitoring_cap,
																  __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("rdt_monitoring_cap=%p,x86cpu=%p", rdt_monitoring_cap, x86cpu);
	function_precondition ( rdt_monitoring_cap!= NULL );
	/* TODO: Implement parsing CPUID RDT Monitoring Capability */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_RDT_allocation
 * Description   : Parse the given CPU Intel Resource Director Technology (RDT) Allocation information @rdt_allocation
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_RDT_allocation (const __arch_x86_CPUID_RDT_allocation_t* rdt_allocation, __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("rdt_allocation=%p,x86cpu=%p", rdt_allocation, x86cpu);
	function_precondition ( rdt_allocation != NULL );
	/* TODO: Implement parsing CPUID RDT Allocation */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_l2_cache_allocation_technology
 * Description   : Parse the given CPU the L2 Cache Allocation Technology information @l2_cache_tech and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_l2_cache_allocation_technology (const __arch_x86_CPUID_l2_cache_allocation_technology_t* l2_cache_tech,
																		 __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("l2_cache_tech=%p,x86cpu=%p", l2_cache_tech, x86cpu);
	function_precondition ( l2_cache_tech != NULL );
	/* TODO: Implement parsing CPUID L2 Cache Technology */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_l3_cache_allocation_technology
 * Description   : Parse the given CPU the L3 Cache Allocation Technology information @l3_cache_tech and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_l3_cache_allocation_technology (const __arch_x86_CPUID_l3_cache_allocation_technology_t* l3_cache_tech,
																		 __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("l3_cache_tech=%p,x86cpu=%p", l3_cache_tech, x86cpu);
	function_precondition ( l3_cache_tech != NULL );
	/* TODO: Implement parsing CPUID L3 Cache Technology */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_memory_bandwith_technology
 * Description   : Parse the given CPU the Memory Bandwidth Technology information @mem_bw_tech and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_memory_bandwith_technology (const __arch_x86_CPUID_memory_bandwidth_allocation_t* mem_bw_tech,
																	__arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("mem_bw_tech=%p,x86cpu=%p", mem_bw_tech, x86cpu);
	function_precondition ( mem_bw_tech != NULL );
	/* TODO: Implement parsing CPUID Memory Bandwidth Allocation */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_SGX_capability
 * Description   : Parse the given CPU the Intel Software Guard eXtensions (SGC) Capability information @sgx_capability
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_SGX_capability (const __arch_x86_CPUID_SGX_capability_t* sgx_capability, __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("sgx_capability=%p,x86cpu=%p", sgx_capability, x86cpu);
	function_precondition ( sgx_capability != NULL );
	/* TODO: Implement parsing CPUID SGX Capability */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_SGX_attribute
 * Description   : Parse the given CPU the Intel Software Guard eXtensions (SGC) Attribute information @sgx_attribute
 *                 and encode the information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_SGX_attribute (const __arch_x86_CPUID_SGX_attribute_t* sgx_attribute, __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("sgx_attribute=%p,x86cpu=%p", sgx_attribute, x86cpu);
	function_precondition ( sgx_attribute != NULL );
	/* TODO: Implement parsing CPUID SGX Attribute */
	return SUCCESS;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_SGX_EPC
 * Description   : Parse the given CPU the Intel Software Guard eXtensions (SGC) Enclave Page Cache (EPC) information
 *                 @sgx_epc encode the information into the given x86 CPU @x86cpu.
 ***************************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_SGX_EPC (const __arch_x86_CPUID_SGX_EPC_t* sgx_epc, __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("sgx_epc=%p,x86cpu=%p", sgx_epc, x86cpu);
	function_precondition ( sgx_epc != NULL );
	/* TODO: Implement parsing CPUID SGX EPC */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_processor_trace_main
 * Description   : Parse the given CPU the Processor Trace information @processor_trace and encode the information
 *                 into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_processor_trace_main (const __arch_x86_CPUID_processor_trace_main_t* processor_trace,
															__arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("processor_trace=%p,x86cpu=%p", processor_trace, x86cpu);
	function_precondition ( processor_trace != NULL );
	/* TODO: Implement parsing CPUID Processor Trace */
	return SUCCESS;
}

/* ____________________________________________________________________________________________________________ ░░░▒▒▓█ */
/**********************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_processor_trace_sub
 * Description   : Parse the given CPU the Processor Trace Sub-leaf information @processor_trace_sub and encode the
 *                 information into the given x86 CPU @x86cpu.
 **********************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_processor_trace_sub (const __arch_x86_CPUID_processor_trace_sub_t* processor_trace_sub,
														  __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("processor_trace_sub=%p,x86cpu=%p", processor_trace_sub, x86cpu);
	function_precondition ( processor_trace_sub != NULL );
	/* TODO: Implement parsing CPUID Processor Trace Subleaf */
	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/*************************************************************************************************************
 * Function name : __arch_x86_parse_CPUID_soc_vendor_sub
 * Description   : Parse the CPU System-On-Chip Vendor Attribute Enumeration Sub and encode the Vendor Brand
 *                 String into the x86 CPU object @x86cpu.
 *************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_soc_vendor_sub (const __arch_x86_CPUID_soc_vendor_attribute_sub_t **const soc_vendor_sub,
													unsigned int nr_leaves, __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("soc_vendor_sub=%p,nr_leaves=%u,x86cpu=%p", soc_vendor_sub, nr_leaves, x86cpu);

	function_precondition ( soc_vendor_sub != NULL );
	function_precondition ( nr_leaves >= 1 );
	function_precondition ( x86cpu != NULL );

	x86cpu->information.cpuid.soc_brand_string[0] = '\0';

#if 0
	for ( unsigned int idx = 0; idx < nr_leaves; ++idx ) {
		if ( (idx * 4 * sizeof(uint32_t)) >= sizeof(x86cpu->information.cpuid.soc_brand_string) )
			break;
		strncat(x86cpu->information.soc_brand_string, soc_vendor_sub[idx]->soc_vendor_brand_string,
				  sizeof(x86cpu->information.cpuid.soc_brand_string));
	}
#endif

	/* Format the SoC Vendor Brand String */
	format_CPUID_soc_brand_string(x86cpu->information.cpuid.soc_brand_string, sizeof(x86cpu->information.cpuid.soc_brand_string));

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_processor_brand_string
 * Description   : Parse a given x86 CPU Processor Brand String @pbs information block and encode the details
 *                 into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @pbs    - The CPUID Processor Brand String to parse.
 *               : @x86cpu - The x86 CPU to which to encode the parsed processor brand name information.
 * Return        : @x86cpu - The x86 CPU with the processor brand string encoded.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_processor_brand_string (const __arch_x86_CPUID_processor_brand_string_t *const pbs,
															  __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("pbs=%p,x86cpu=%p", pbs, x86cpu);

	function_precondition ( pbs != NULL );
	function_precondition ( x86cpu != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_processor_brand_string, "CPUID processor branding string is invalid (unrecognized)");

	strncpy(x86cpu->information.cpu_brand_string, pbs->processor_brand_string,
			  sizeof(x86cpu->information.cpu_brand_string));

	if ( (pbs->block[0].processor_brand_string_0 & 0xff) == 0 )
		return function_error_reference(__x86_Status_X_CPUID_invalid_processor_brand_string);

	/* Format the model name string */
	format_CPUID_processor_brand_string(x86cpu->information.cpu_brand_string, sizeof(x86cpu->information.cpu_brand_string),
													x86cpu->information.cpu_vendor_name, sizeof(x86cpu->information.cpu_vendor_name)),

	x86cpu->information.cpu_model_name = x86cpu->information.cpu_brand_string;

	cpu_t *const cpu = upcast(cpu_t,__class_CPU,x86cpu);

	cpu->id.cpu_vendor_name	= x86cpu->information.cpu_vendor_name;
	cpu->id.cpu_model_name	= x86cpu->information.cpu_model_name;

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_parse_CPUID_processor_base_frequency
 * Description   : Parse a given x86 CPU Processor Brand String @pbs information block and encode the processor
 *                 base frequency into the given x86 CPU @x86cpu.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @pbs    - The CPUID Processor Brand String to parse.
 *               : @x86cpu - The x86 CPU to which to encode the parsed base frequency information.
 * Return        : @x86cpu - The x86 CPU with the processor base frequency information.
 ***************************************************************************************************************/

extern status_t
__arch_x86_parse_CPUID_processor_base_frequency (const __arch_x86_CPUID_processor_brand_string_t *const pbs,
																 __arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("pbs=%p,x86cpu=%p", pbs, x86cpu);

	function_precondition ( pbs != NULL );
	function_precondition ( x86cpu != NULL );

	define_function_error(__x86_Status_X_CPUID_invalid_processor_base_frequency,
								 "CPUID processor base frequency is invalid (unrecognized format)");

	/*
	 * The algorithm here is based on Figure 3-10 in
	 *  "Intel 64 and IA-32 Architecture Software Developer - Volume 2 (Instruction Set Reference)"
	 * which descibes the algorithm in a flowchart - "Algorithm which software can use to extract the
	 * Processor Base frequency from the processor brand string."
	 */

	const unsigned int brand_len = strnlen(pbs->processor_brand_string, sizeof(pbs->processor_brand_string));

	if ( brand_len < 4 )
		return function_error_reference(__x86_Status_X_CPUID_invalid_processor_base_frequency);

	unsigned long long base_freq = 0, multiplier;

	/*
	 * Determine "Multiplier" by scanning "Brand String". */

	const char* const mult_substr = &pbs->processor_brand_string[brand_len - 3];

	if ( memcmp(mult_substr, "MHz", 3) == 0 )
		multiplier = Frequency_1MHz;
	else if ( memcmp(mult_substr, "GHz", 3) == 0 )
		multiplier = Frequency_1GHz;
	else if ( memcmp(mult_substr, "KHz", 3) == 0 )
		multiplier = Frequency_1KHz;
	else if ( memcmp(mult_substr, "THz", 3) == 0 )
		multiplier = Frequency_1THz;
	else
		return function_error_reference(__x86_Status_X_CPUID_invalid_processor_base_frequency);

	unsigned int curr_len = brand_len - 3;

	/*
	 * Determine "Freq": Scan digits in reverse byte order until blank. */

	const char* freq_substr = &pbs->processor_brand_string[brand_len - 3 - 1];

	while ( !isspace(*freq_substr) && curr_len > 0) {
		freq_substr--;
		curr_len--;
	}

	if ( curr_len == 0 )
		return function_error_reference(__x86_Status_X_CPUID_invalid_processor_base_frequency);

	char digit = *++freq_substr;

	if ( !isdigit(digit) )
		return function_error_reference(__x86_Status_X_CPUID_invalid_processor_base_frequency);

	do {
		/* Processor Base Frequency = "Freq" x "Multiplier" */
		base_freq += (digit - '0') * multiplier;
		multiplier /= 10;
	} while ( isdigit(digit = *++freq_substr) );

	x86cpu->information.frequencies.cpu_core_base_frequency = base_freq;

	return SUCCESS;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __arch_x86_probe_and_parse_CPUID_information
 * Description   : Same as __arch_x86_probe_CPUID but encodes the information in the x86 CPU object.
 **************************************************************************************************************/

extern status_t
__arch_x86_probe_and_parse_CPUID_information (__arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	__arch_x86_cpu_CPUID_information_t *const x86cpuid_info = &x86cpu->information.cpuid;

	status_t status =
		__arch_x86_probe_cpu_basic_with_CPUID(&x86cpuid_info->basic, &x86cpuid_info->version,
														  &x86cpuid_info->features, &x86cpuid_info->frequency);

	if ( status != SUCCESS && !_status_is_warning(status) )
			return status;

	status = __arch_x86_parse_CPUID_basic_information(&x86cpuid_info->basic, &x86cpuid_info->version,
																	  &x86cpuid_info->features, &x86cpuid_info->frequency, x86cpu);

	if ( status != SUCCESS && !_status_is_warning(status) )
			return status;

	/* Check for extended information support */
	status = __arch_x86_probe_CPUID_extended_information(&x86cpuid_info->extended_information);

	if ( status != SUCCESS && !_status_is_warning(status) )
		return SUCCESS;	/* Hmm... No support -> continue to other probing methods */

	if ( x86cpuid_info->extended_information.max_extended_CPUID_level >= __arch_x86_CPUID_leaf_Processor_Brand_String_2 ) {

		status = __arch_x86_probe_CPUID_processor_brand_string(&x86cpuid_info->processor_brand_string);

		if ( status == SUCCESS ) {
			__arch_x86_parse_CPUID_processor_brand_string(&x86cpuid_info->processor_brand_string, x86cpu);
			/* In case the CPU base frequency has not been determined yet, try CPUID Processor Brand String
			 * (leaves 0x80000002/3/4) as that information might be encoded in the returned string. */
			if ( x86cpu->information.frequencies.cpu_core_base_frequency == 0 )
				__arch_x86_parse_CPUID_processor_base_frequency(&x86cpuid_info->processor_brand_string, x86cpu);
		}
	}

	for ( unsigned int lvl = 0; lvl < array_capacity(x86cpuid_info->extended_topology); ++lvl )
		__arch_x86_parse_CPUID_extended_topology(&x86cpu->information.cpuid.extended_topology[lvl], x86cpu);

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : lookup_cache_info_entry
 * Description   : Search the given predefined cache info table @cache_info_table for the cache description
 *                 at descriptor index @desc_index and return a pointer to that entry or NULL if none can be
 *                 found.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @cache_info_table - The predefined cache information table (dependable upon vendor) to search
 *                                     for a cache description.
 *               : @table_size       - The number of elements in @cache_info_table.
 *               : @desc_index       - The entry's descriptor index to search for in @cache_info_table.
 * Return        : The requested cache description entry or NULL if none can be found.
 ****************************************************************************************************************/

static inline const __arch_x86_CPUID_cache_information_t*
lookup_cache_info_entry (const __arch_x86_CPUID_cache_information_t* cache_info_table, const unsigned int table_size,
								 const unsigned int desc_index)
{
	debug_printf_function_trace("cache_info_table=%p,table_size=%u,desc_index=%u",
		cache_info_table, table_size, desc_index);

	function_precondition ( cache_info_table != NULL );
	function_precondition ( table_size > 0 );

	for ( unsigned int idx = 0; idx < table_size; ++idx )
		if ( desc_index == cache_info_table[idx].ci_descriptor_index ) {
			debug_printf_trace("%s: Found cache entry of descriptor index %u at table index %u.", __func__, desc_index, idx);
			return &cache_info_table[idx];
		}

	return NULL;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : lookup_tlb_info_entry
 * Description   : Search the given predefined TLB information table @tlb_info_table for the TLN description
 *                 at descriptor index @desc_index and return a pointer to that entry or NULL if none can be
 *                 found.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @tlb_info_table - The predefined TLB information table (dependable upon vendor) to search
 *                                   for a TLB description.
 *               : @table_size     - The number of elements in @tlb_info_table.
 *               : @desc_index     - The entry's descriptor index to search for in @tlb_info_table.
 * Return        : The requested TLB description entry or NULL if none can be found.
 ****************************************************************************************************************/

static inline const __arch_x86_CPUID_tlb_information_t*
lookup_tlb_info_entry (const __arch_x86_CPUID_tlb_information_t* tlb_info_table, const unsigned int table_size,
							  const unsigned int desc_index)
{
	debug_printf_function_trace("tlb_info_table=%p,table_size=%u,desc_index=%u",
		tlb_info_table, table_size, desc_index);

	function_precondition ( tlb_info_table != NULL );
	function_precondition ( table_size > 0 );

	for ( unsigned int idx = 0; idx < table_size; ++idx )
		if ( desc_index == tlb_info_table[idx].ti_descriptor_index )
			return &tlb_info_table[idx];

	return NULL;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : format_CPUID_processor_brand_string
 * Description   : Format the Processor Brand string returned by the CPUID to be nicer looking string to print.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @processor_brand_string  - The Processor Brand string to format as returned by CPUID.
 *               : @max_processor_brand_len - The length of the string buffer (its maximum size).
 *               : @vendor                  - The vendor's name ("Intel", "AMD", etc.)
 *               : @max_vendor_len          - The string length of @vendor.
 * Return        : The formatted Processor Brand string (also in @processor_brand_string).
 ****************************************************************************************************************/

static inline char*
format_CPUID_processor_brand_string (char *const processor_brand, const size_t max_processor_brand_len,
												 const char *const vendor, const size_t max_vendor_len)
{
	debug_printf_function_trace("processor_brand=%p,max_processor_brand_len=%zu,vendor=%p,max_vendor_len=%zu",
		processor_brand, max_processor_brand_len, vendor, max_vendor_len);

	function_precondition ( processor_brand != NULL );
	function_precondition ( max_processor_brand_len > 0 );
	function_precondition ( vendor != NULL );
	function_precondition ( max_vendor_len > 0 );

	char* formatted_model = processor_brand;
	size_t curr_len = max_processor_brand_len;

	/* Strip leading whitespaces */
	while ( isspace(*formatted_model) && curr_len > 0 ) {
		formatted_model++;
		curr_len--;
	}

	if ( curr_len == 0 ) {
		*formatted_model = '\0';
		return processor_brand;
	}

	/* Strip the vendor name if it exist because the vendor name constitues a string in itself */
	const unsigned int vendor_len = strnlen(vendor, max_processor_brand_len);
	if ( strncasecmp(formatted_model, vendor, vendor_len) == 0 && curr_len >= vendor_len ) {
		formatted_model += vendor_len + 1;
		curr_len -= vendor_len;
	}

	if ( curr_len == 0 ) {
		*formatted_model = '\0';
		return processor_brand;
	}

	/* Strip (R) or (TM) from the vendor name */
	if ( *formatted_model == '(' && curr_len >= 3 ) {
		if ( (*(formatted_model + 1) == 'R' || *(formatted_model + 1) == 'r') && *(formatted_model + 2) == ')' ) {
			formatted_model += 3;
			curr_len -= 3;
		} else if ( curr_len >= 4 && (*(formatted_model + 1) == 'T' || (*formatted_model + 1) == 't')
					&& (*(formatted_model + 2) == 'M' || (*formatted_model + 2) == 'm') && *(formatted_model + 3) == ')' ) {
			formatted_model += 4;
			curr_len -= 4;
		}
	}

	if ( curr_len == 0 ) {
		*formatted_model = '\0';
		return processor_brand;
	}

	memmove(processor_brand, formatted_model, curr_len);
	assert ( max_processor_brand_len >= curr_len );
	processor_brand[curr_len - 1] = '\0';

	formatted_model = processor_brand;

	/* Add the register trademark (TM) right after the model name.
	 */

	while ( !isspace(*formatted_model) && *formatted_model != '_' && curr_len > 0 ) {
			formatted_model++;
			curr_len--;
	}

	if ( curr_len < sizeof(__encoding_symbol_TRADEMARK) - 1 ) {
		*formatted_model = '\0';
		return processor_brand;
	}

	memmove(formatted_model + sizeof(__encoding_symbol_TRADEMARK) - 1, formatted_model, curr_len);
	memmove(formatted_model, __encoding_symbol_TRADEMARK, sizeof(__encoding_symbol_TRADEMARK) - 1);

	return processor_brand;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : format_CPUID_soc_brand_string
 * Description   : Format the SoC Brand string returned by the CPUID to be nicer looking string to print.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @soc_brand_string  - The SoC Brand string to format as returned by CPUID.
 *               : @max_soc_brand_len - The length of the string buffer (its maximum size).
 *               : @vendor            - The vendor's name ("Intel", "AMD", etc.)
 *               : @max_vendor_len    - The string length of @vendor.
 * Return        : The formatted SoC Brand string (also in @soc_brand_string).
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The Soc Brand string is encoded in UTF-8 character set.
 ****************************************************************************************************************/

static inline char*
format_CPUID_soc_brand_string (char* soc_brand_string, size_t max_soc_brand_len)
{
	debug_printf_function_trace("soc_brand=%p,max_soc_brand_len=%zu", soc_brand_string, max_soc_brand_len);

	function_precondition ( soc_brand_string != NULL );
	function_precondition ( max_soc_brand_len > 0 );

	return soc_brand_string;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
