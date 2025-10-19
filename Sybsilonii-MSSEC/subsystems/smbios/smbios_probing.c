
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : subsystems/smbios/smbios_probing.c                                             **
 **  Description : Probing of System Management BIOS (SMBIOS) instrumentation and tables.         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The System Management BIOS Reference Specification addresses how motherboard and system ven- **
 **  dors present management information about their products in a standard format by extending   **
 **  the BIOS interface on Intel architecture systems.                                            **
 **  The information is intended to allow generic instrumentation to deliver this data to manage- **
 **  ment applications and eliminates the need for error prone operations such as probing system  **
 **  hardware for presence detection.                                                             **
 **                                                                                               **
 **  The access method defined for the SMBIOS structures is a table-based method. It provides the **
 **  SMBIOS structures as a packed list of data referenced by a table entry point.                **
 **  The table convention allows the SMBIOS structures to be accessed under 32-bit and 64-bit pr- **
 **  otected mode operating systems. This table convention provides a searchable entry-point str- **
 **  ucture (which can be queried on EFI-based systems) that contains a pointer to the packed SM- **
 **  BIOS structures.                                                                             **
 **                                                                                               **
 **  The original SMBIOS 2.1 (32-bit) entry point, described in clause 5.2.1, allows the SMBIOS   **
 **  structure table to reside anywhere in 32-bit physical address space (that is, below 4 GB).   **
 **  The SMBIOS 3.0 (64-bit) entry point, described in clause 5.2.2, allows the SMBIOS structure  **
 **  table to reside anywhere in 64-bit memory.                                                   **
 **  An implementation may provide either the 32-bit entry point or the 64-bit entry point, or b- **
 **  oth. For compatibility with existing SMBIOS parsers, an implementation provideis the 32-bit  **
 **  entry point.                                                                                 **
 **                                                                                               **
 **  (based on the description from the DMTF SMBIOS Reference Specification (DSP0134)             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “Desktop Management Task Force's (DMTF) System Management BIOS (SMBIO- **
 **  -S) Reference Specification (DSP0134) version 3.30” 22 August  2019.                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <subsystems/smbios.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/system_information.h>
#include <kernel/kernel_address_space.h>
#include <memory-management/mm_mmio.h>
#include <hal/mmio.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <error-handling/status_information_stackable.h>
#include <memory-management/translation.h>
#include <locale/symbols.h>
#include <syslogger.h>
#include <console.h>
#include <stacktrace.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Helper functions prototypes (private)  |                                                    //
 //  V                                         V                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t SMBIOS_probe (__subsystem_SMBIOS_descriptor_t* smbios);

static const __subsystem_SMBIOS_32bit_Entry_Point_Structure_t*
	search_32bit_EPS (const phys_addr_t start_addr, const size_t len, bool heuristic, phys_addr_t* eps_physaddr);

static const __subsystem_SMBIOS_64bit_Entry_Point_Structure_t*
 search_64bit_EPS (const phys_addr_t start_addr, const size_t len, bool heuristic, phys_addr_t* eps_physaddr);

static inline status_t smbios_map_area (phys_addr_t physaddr, size_t length);
static inline void smbios_unmap_area (phys_addr_t physaddr, size_t length);

static uint8_t eps_checksum (const void* _p, int len);
static uint8_t eps_intermediate_checksum (const void* _p, int len);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                                           //
 //  |  SMBIOS Probing functions implementation (public) |                                          //
 //  V                                                   V                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : subsystem_SMBIOS_initialize
 * Description   : Initialize and start the SMBIOS subsystem software and enable system SMBIOS mode.
 *******************************************************************************************************/

extern status_t
subsystem_SMBIOS_initialize (__subsystem_SMBIOS_descriptor_t *const smbios)
{
	debug_printf_function_trace("smbios=%p", smbios);

	function_precondition ( smbios != NULL );

	/* On non-UEFI systems, the 32-bit SMBIOS Entry Point structure, can be located by application software
	 * by searching for the anchor-string on paragraph (16-byte) boundaries within the physical memory address
	 * range 000F0000h to 000FFFFFh. */
	status_t status = smbios_map_area(__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_SIZE);

	if ( unlikely ( status != SUCCESS ) ) {
		syslog_printf_error("FAILURE! (%s)" __CONSOLE_ENDL, _status_description(status));
		smbios_unmap_area(__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_SIZE);
		return status;
	}

	status = SMBIOS_probe(smbios);

	if ( unlikely ( status != SUCCESS ) ) {
		smbios_unmap_area(__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_SIZE);
		return status;
	}

	smbios_unmap_area(__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_SIZE);

	assert ( smbios->structures_table_length > 0 );
	assert ( smbios->structures_physical_address > 0 );

	status = smbios_map_area(smbios->structures_physical_address, smbios->structures_table_length);

	if ( unlikely ( status != SUCCESS ) )
		return status;

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : subsystem_SMBIOS_shutdown
 * Description   : Terminate the SMBIOS subsystem and release associated resources back to the system.
 *******************************************************************************************************/

extern status_t subsystem_SMBIOS_shutdown (__subsystem_SMBIOS_descriptor_t *const smbios)
{
	debug_printf_function_trace("smbios=%p", smbios);
	function_precondition ( smbios != NULL );
	smbios_unmap_area(mm_align_physaddr_to_page(smbios->structures_physical_address), smbios->structures_table_length);
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : SMBIOS_probe
 * Description   : Probe the system for support of DTMF System Management BIOS (SMBIOS).
 **************************************************************************************************************/

static status_t
SMBIOS_probe (__subsystem_SMBIOS_descriptor_t *const smbios)
{
	debug_printf_function_trace("smbios=%p", smbios);

	function_precondition ( smbios != NULL );

	const __subsystem_SMBIOS_32bit_Entry_Point_Structure_t* eps32bit = NULL;
	const __subsystem_SMBIOS_64bit_Entry_Point_Structure_t* eps64bit = NULL;

	phys_addr_t eps_physaddr = 0;

	syslog_puts_normal(SYSLOG_PRF_PREFIX(SMBIOS) __CONSOLE_ANSI_SEQ_C_BRYELLOW "Scanning the system for System Management BIOS (SMBIOS) firmware support -- " __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL);

	/*
	 * Scan the system for SMBIOS Entry Point Structure (EPS) which designates SMBIOS-compliant system.
	 * According to the spec the search for the MPF structure should be between physical 0x000F0000 and 0x000FFFFF.
	 */

	syslog_printf_verbose(SYSLOG_PRF_PREFIX(SMBIOS) SYSLOG_PRF_SMBIOS_CONT "Searching memory between %'08lXh and %'08lXh... ",
		__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_END);

	eps32bit = search_32bit_EPS(__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_SIZE, true, &eps_physaddr);

	if ( eps32bit == NULL )
		eps64bit = search_64bit_EPS(__subsystem_SMBIOS_MEMORY_START, __subsystem_SMBIOS_MEMORY_SIZE, true, &eps_physaddr);

	if ( eps32bit == NULL && eps64bit == NULL ) {
		syslog_puts_verbose("Not found. " __CONSOLE_ENDL);
		syslog_puts_normal(SYSLOG_PRF_PREFIX(SMBIOS) "This system is not compliant with System Management BIOS (SMBIOS): Skipping enumeration.\n");
		define_function_error(__SMBIOS_status_X_EPS_Not_Found, "Could not find SMBIOS structures");
		return function_error_reference(__SMBIOS_status_X_EPS_Not_Found);
	}

	const __subsystem_SMBIOS_Entry_Point_Structure_t* eps = eps64bit ? (void *) eps64bit : (void *) eps32bit;
	bool eps_is_valid = false;

	unsigned int smbios_major_version = 0;
	unsigned int smbios_minor_version = 0;

	syslog_printf_verbose("Found! (EPS is at %'pas)" __CONSOLE_ENDL, eps_physaddr);

	status_t status = __sys_Status_ERROR_General_Fault;

	do {

		/* _________________________________________________________________________________________________
		 * Validate that the SMBIOS table is valid.
		 * Based on SMBIOS Reference Specification ANNEX A section 2 ("Table entry-point verification")
		 */

		uint8_t eps_chksum = ~0;

		 /* SMBIOS Reference Specification DSP0134 Table entry-point verification
		  * Section 2.2 - The entry-point checksum evaluates to 0. */
		if ( (eps_chksum = eps_checksum(eps, __select_struct_member(!!eps64bit, eps64bit, eps32bit, eps_length))) != 0 ) {
			syslog_printf_error(SYSLOG_SMBIOS_ERROR_MESSAGE("SMBIOS: Bad SMBIOS Entry Point Structure (EPS) checksum (expected 0, got 0x%x) !", eps_chksum));
			define_function_error(__SMBIOS_status_X_EPS_Invalid_Checksum, "SMBIOS Entry Point Structure (EPS) has bad checksum");
			status = function_error_reference(__SMBIOS_status_X_EPS_Invalid_Checksum);
			break;
		}

		 /* SMBIOS Reference Specification DSP0134 Table entry-point verification
		  * Section 2.1 - The Entry Point Length field value is at least 0x1F. */
		const size_t eps_length = __select_struct_member(!!eps64bit, eps64bit, eps32bit, eps_length);
		if ( eps_length < 0x1F ) {
			syslog_printf_error(SYSLOG_SMBIOS_ERROR_MESSAGE("SMBIOS: Bad SMBIOS Entry Point Structure (EPS) length (expected at least 1Fh, got %xh) !", eps_length));
			define_function_error(__SMBIOS_status_X_EPS_Invalid_Length, "SMBIOS Entry Point Structure (EPS) has invalid length");
			status = function_error_reference(__SMBIOS_status_X_EPS_Invalid_Length);
			break;
		}

		/* SMBIOS Reference Specification DSP0134 Table entry-point verification
		 * Section 2.3 - The SMBIOS version (Major.Minor) is at least 2.4. */
		smbios_major_version = __select_struct_member(!!eps64bit, eps64bit, eps32bit, smbios_major_version);
		smbios_minor_version = __select_struct_member(!!eps64bit, eps64bit, eps32bit, smbios_minor_version);
		if ( !(smbios_major_version >= 2 && smbios_minor_version >= 4) ) {
			syslog_printf_error(SYSLOG_SMBIOS_ERROR_MESSAGE("SMBIOS: Bad SMBIOS version (expected at least 2.4, got %u.%u) !",
				smbios_major_version, smbios_minor_version));
			define_function_error(__SMBIOS_status_X_EPS_Invalid_Version, "SMBIOS version is not supported (unrecognized)");
			status = function_error_reference(__SMBIOS_status_X_EPS_Invalid_Version);
			break;
		}

		/* SMBIOS Reference Specification DSP0134 Table entry-point verification
		 * Section - 2.4 The Intermediate Anchor String is "_DMI_". */
		if ( eps32bit && memcmp(eps32bit->intermediate_anchor_string, "_DMI_", 5) != 0 ) {
			syslog_printf_error(SYSLOG_SMBIOS_ERROR_MESSAGE("SMBIOS: Bad SMBIOS Intermediate Signature (expected `_DMI_', got %.8s) !",
				eps32bit->intermediate_anchor_string));
			define_function_error(__SMBIOS_status_X_EPS_Invalid_Intermediate_Signature,
				"SMBIOS intermediate signature is invalid (mismatches `_DMI_')");
			status = function_error_reference(__SMBIOS_status_X_EPS_Invalid_Intermediate_Signature);
		}

		/* SMBIOS Reference Specification DSP0134 Table entry-point verification
		 * Section - 2.5 The intermediate checksum evaluates to 0. */
		if ( eps32bit && (eps_chksum = eps_intermediate_checksum(eps, eps32bit->eps_length)) != 0 ) {
			syslog_printf_error(SYSLOG_SMBIOS_ERROR_MESSAGE("SMBIOS: Bad SMBIOS Entry Point Structure (EPS) intermediate checksum (expected 0, got 0x%x) !", eps_chksum));
			define_function_error(__SMBIOS_status_X_EPS_Invalid_Intermediate_Checksum,
				"SMBIOS Entry Point Structure (EPS) has bad intermediate checksum");
			status = function_error_reference(__SMBIOS_status_X_EPS_Invalid_Intermediate_Checksum);
			break;
		}

		eps_is_valid = true;
		status = SUCCESS;

	} while ( 0 );

	if ( unlikely ( !eps_is_valid ) ) {
		syslog_puts_normal(SYSLOG_PRF_PREFIX(SMBIOS) "This system is probably not compliant with System Management BIOS (SMBIOS) as scanning failed due to error and/or corruption." __CONSOLE_ENDL);
		return status;
	}

	smbios->structures_physical_address = eps32bit->structure_table_address;
	smbios->structures_virtual_address = mm_phys_to_virt_addr(smbios->structures_physical_address);

	smbios->structures_table_length	= eps32bit->structure_table_length;
	smbios->nr_smbios_structures		= eps32bit->number_smbios_structures;

	smbios->smbios_major_version = smbios_major_version;
	smbios->smbios_minor_version = smbios_minor_version;

	syslog_printf_normal(SYSLOG_PRF_PREFIX(SMBIOS) __CONSOLE_ANSI_SEQ_C_BRWHITE "This system is compliant with System Management BIOS (SMBIOS) version %u.%u" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL,
		__select_struct_member(!!eps64bit, eps64bit, eps32bit, smbios_major_version),
		__select_struct_member(!!eps64bit, eps64bit, eps32bit, smbios_minor_version));

	syslog_printf_info(SYSLOG_PRF_PREFIX(SMBIOS) "Number of Structures: %u, total size of table: %'zu bytes." __CONSOLE_ENDL,
		smbios->nr_smbios_structures, smbios->structures_table_length);

	return SUCCESS;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : search_32bit_EPS
 * Description   : Search the given physical address range [@start_addr, @start_addr+@len) for the 32bit SMBIOS
 *                 Entry Point Structure (EPS), as per the SMBIOS Reference Specification DSP0134.
 *****************************************************************************************************************/

static const __subsystem_SMBIOS_32bit_Entry_Point_Structure_t *
search_32bit_EPS (const phys_addr_t start_addr, const size_t len, bool heuristic, phys_addr_t* out_eps_physaddr)
{
	debug_printf_function_trace("start_addr=%pa,len=%lu,heuristic=%d,out_eps_physaddr=%p",
		start_addr, len, heuristic, out_eps_physaddr);

	function_precondition ( len >= sizeof(__subsystem_SMBIOS_32bit_Entry_Point_Structure_t) );

	const __subsystem_SMBIOS_32bit_Entry_Point_Structure_t* eps = NULL;
	const uint8_t *const start = mm_phys_to_virt_addr(start_addr);

	if ( heuristic ) {

		for ( uint32_t offset = 0; offset < len; offset += 16 ) {

			const uint8_t *const cursor = start + offset;
			const uint32_t signature = * (uint32_t *) cursor;

			if ( signature == __subsystem_SMBIOS_32BIT_SIGNATURE )
				if ( eps_checksum(cursor, cursor[5]) == 0 ) {
					if ( out_eps_physaddr != NULL )
						*out_eps_physaddr = start_addr + (cursor - start);
					return eps = (__subsystem_SMBIOS_32bit_Entry_Point_Structure_t*) cursor;
				}
		}
	} else { /* !heuristic */

		for ( uint32_t offset = 0; offset < len; offset += 16 ) {

			const uint8_t *const cursor = start + offset;
			const uint32_t signature = * (uint32_t *) cursor;

			if ( signature == __subsystem_SMBIOS_32BIT_SIGNATURE )
				if ( eps_checksum(cursor, cursor[5]) == 0 ) {
					if ( out_eps_physaddr != NULL )
						*out_eps_physaddr = start_addr + (cursor - start);
					return eps = (__subsystem_SMBIOS_32bit_Entry_Point_Structure_t*) cursor;
				}
		}
	}

	return eps;
}

/* _______________________________________________________________________________________________________________*/
/*****************************************************************************************************************
 * Function Name : search_64bit_EPS
 * Description   : Search the given physical address range [@start_addr, @start_addr+@len) for the 64bit SMBIOS
 *                 Entry Point Structure (EPS), as per the SMBIOS Reference Specification DSP0134.
 *****************************************************************************************************************/

static const __subsystem_SMBIOS_64bit_Entry_Point_Structure_t *
search_64bit_EPS (const phys_addr_t start_addr, const size_t len, bool heuristic, phys_addr_t* out_eps_physaddr)
{
	debug_printf_function_trace("start_addr=%pa,len=%lu,heuristic=%d,out_eps_physaddr=%p", start_addr, len, heuristic, out_eps_physaddr);
	function_precondition ( len >= sizeof(__subsystem_SMBIOS_64bit_Entry_Point_Structure_t) );
	return NULL;
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : smbios_map_area / smbios_unmap_area
 * Description   : Map / unmap specific System Management (SMBIOS) data areas into the kernel address space.
 **************************************************************************************************************/

static inline status_t
smbios_map_area (phys_addr_t physaddr, size_t length)
{
	debug_printf_function_trace("physaddr=%pa,length=%zu", physaddr, length);
	return mm_map_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace),
											 physaddr, length, __mm_to_page_permissions(mm_page_access_Readonly),
											 __mm_to_page_attributes(mm_page_attribute_Uncached | mm_page_attribute_Protected), NULL);
}

static inline void
smbios_unmap_area (phys_addr_t physaddr, size_t length)
{
	debug_printf_function_trace("physaddr=%pa,length=%zu", physaddr, length);
	mm_unmap_physical_address(upcast(address_space_t,__class_AddressSpace,__sys_kernel_addrspace), physaddr, round_up(length, PAGE_SIZE));
	/* TODO: Flush page tables */
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : eps_checksum
 * Description   : Simple checksum algorithm as per the DTMF System Management BIOS Reference Specification
 *                 DSP0134 performed on the 32bit and 64bit Entry Point Structures (EPS) to verify their integrity.
 *******************************************************************************************************************/

static uint8_t
eps_checksum (const void *const _p, int len)
{
	const uint8_t* p = _p;
	uint8_t cksum = 0;

	while ( len-- > 0 )
		cksum += *p++;

	return cksum;
}

/* _________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************************
 * Function Name : eps_intermediate_checksum
 * Description   : Simple checksum algorithm as per the DTMF System Management BIOS Reference Specification
 *                 DSP0134 performed on the 32bit and 64bit Entry Point Structures (EPS) to verify their integrity.
 *******************************************************************************************************************/

static uint8_t
eps_intermediate_checksum (const void *const _p, int len)
{
	const uint8_t* p = _p;
	uint8_t cksum = 0;

	while ( len-- > 0 )
		cksum += *p++;

	return cksum;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
