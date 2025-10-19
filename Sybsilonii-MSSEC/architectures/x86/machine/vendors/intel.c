
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    Intel.c                                                                         **
 **  Description: Specific x86 architecture definition, initialization, detection and parameters  **
 **               for Intel® brand CPU's.                                                         **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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
 ** _____________________________________________________________________________________________ **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <system/configuration.h>
#include <utilities/function_macros.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/cache.h>
#include <architecture/machine/tlb.h>
#include <architecture/machine/thermal_monitor_control.h>
#include <architecture/machine/cet.h>
#include <architecture/vendors/intel.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <boot/boot_print.h>
#include <utilities/function_macros.h>
#include <locale/symbols.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _______________________________________________________________________________________
 * CPU model names
 */

const __arch_x86_CPUID_family_model_map_t __x86_Intel_ID_to_FamilyModel_map[] = {

	/* __________________________________________________________
	 * Family ID 4:
	 */
	[4] = { .model_name =
		{
			[0] = "i486-DX 25/33MHz",
			[1] = "i486-DX 50MHz",
			[2] = "i486-SX",
			[3] = "i486-DX/2",
			[4] = "i486-SL",
			[5] = "i486-SX/2",
			[7] = "i486-DX/2-WB",
			[8] = "i486 DX/4",
			[9] = "i486 DX/4-WB",
		},
	},
	/* __________________________________________________________
	 * Family ID 5:
	 */
	[5] = { .model_name =
		{
			[0] = "Pentium" __encoding_symbol_TRADEMARK " 60/66MHz A-Step",
			[1] = "Pentium" __encoding_symbol_TRADEMARK " 60/66Mhz",
			[2] = "Pentium" __encoding_symbol_TRADEMARK " 75/90/100/120/133/150/166/200MHz",
			[3] = "Pentium" __encoding_symbol_TRADEMARK " OverDrive POPP5V83 for i486-based",
			[4] = "Pentium" __encoding_symbol_TRADEMARK " MMX",
			[7] = "Mobile Pentium" __encoding_symbol_TRADEMARK " 75/90/100/120/133/150/166/200MHz",
			[8] = "Mobile Pentium" __encoding_symbol_TRADEMARK " MMX",
			[9] = "Quark SoC X1000",
		},
	},
	/* __________________________________________________________
	 * Family ID 6:
	 */
	[6] = { .model_name =
		{
			[0]	= "Pentium" __encoding_symbol_TRADEMARK " Pro A-Step",
			[1]	= "Pentium" __encoding_symbol_TRADEMARK " Pro A",
			[3]	= "Pentium" __encoding_symbol_TRADEMARK " II (Klamath)",
			[4]	= "Pentium" __encoding_symbol_TRADEMARK " II (Deschutes/Tonga)",
			[5]	= "Pentium" __encoding_symbol_TRADEMARK " II (Deschutes/Tonga)",
			[6]	= "Pentium" __encoding_symbol_TRADEMARK " II (Dixon)",
			[7]	= "Pentium" __encoding_symbol_TRADEMARK " III (Katamai)",
			[8]	= "Pentium" __encoding_symbol_TRADEMARK " III (Coppermine)",
			[9]	= "Pentium" __encoding_symbol_TRADEMARK " M (Banias)",
			[10]	= "Pentium III Xeon" __encoding_symbol_TRADEMARK " (Cascades)",
			[11]	= "Pentium" __encoding_symbol_TRADEMARK " III (Tualatin)",
			[13]	= "Pentium" __encoding_symbol_TRADEMARK " M (Dothan)",
			[14]	= "Core" __encoding_symbol_TRADEMARK " Solo/Duo (Yonah)",
			[15]	= "Core" __encoding_symbol_TRADEMARK " 2 Duo (Conroe, Conroe-2M, Merom)",
			[21]	= "Intel" __encoding_symbol_REGISTERED " 80579 (Tolapai)",
			[22]	= "Celeron (Conroe-L, Merom-L)",
			[23]	= "Core" __encoding_symbol_TRADEMARK " 2 Duo (Penryn-3M)",
			[26]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Bloomfield)",
			[29]	= "Xeon" __encoding_symbol_TRADEMARK " (Dunnington)",
			[30]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Lynnfield, Clarksfield)",
			[31]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Havendale)",
			[37]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Clarkdale)",
			[42]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Sandy Bridge)",
			[44]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Gulftown)",
			[45]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Sandy Bridge-E)",
			[46]	= "Xeon" __encoding_symbol_TRADEMARK " (Beckton)",
			[47]	= "Xeon" __encoding_symbol_TRADEMARK " (Eagleton)",
			[58]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Ivy Bridge)",
			[62]	= "Core" __encoding_symbol_TRADEMARK " i3/5/7 (Ivy Bridge-E)",



#if 0
						case 0x3C:
						case 0x3F: // Haswell-E
						case 0x45: // Haswell ULT
						case 0x46: // Haswell with eDRAM
							return cpuinfo_uarch_haswell;
						case 0x3D: // Broadwell-U
						case 0x47: // Broadwell-H
						case 0x4F: // Broadwell-E
						case 0x56: // Broadwell-DE
							return cpuinfo_uarch_broadwell;
						case 0x4E: // Skylake-U/Y
						case 0x55: // Skylake Server (SKX)
						case 0x5E: // Skylake-H/S
							return cpuinfo_uarch_sky_lake;
						case 0x8E: // Kaby Lake U/Y
case 0x9E: // Kaby Lake H/S
#endif

		},
	},
	/* __________________________________________________________
	 * Family ID 15:
	 */
	[15] = { .model_name =
		{
			[0] = "Pentium" __encoding_symbol_TRADEMARK " 4",
			[1] = "Pentium" __encoding_symbol_TRADEMARK " 4 (Willamette)",
			[2] = "Pentium" __encoding_symbol_TRADEMARK " 4 (Nothwood)",
			[4] = "Pentium" __encoding_symbol_TRADEMARK " 4 (Foster)",
			[5] = "Pentium" __encoding_symbol_TRADEMARK " 4 (Foster)",
		},
	},
};

const unsigned int __x86_nr_Intel_ID_to_FamilyModel_map_entries = array_capacity(__x86_Intel_ID_to_FamilyModel_map);

/* _______________________________________________________________________________________
 * Cache and TLB information
 */

const __arch_x86_CPUID_cache_information_t __x86_Intel_cache_information[] = {
#ifdef LONG_CACHE_DETAILS
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x06,	4,		32,			8 * Size_1KiB,	"L1 iCache 8KiB 4-way 32B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x08,	4,		32,		  16 * Size_1KiB,	"L1 iCache 16KiB 4-way 32B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x09,	4,		64,		  32 * Size_1KiB,	"L1 iCache 32KiB 4-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0a,	8,		32,			8 * Size_1KiB,	"L1 dCache 8KiB 8-way 32B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0c,	4,		32,		  16 * Size_1KiB,	"L1 dCache 16KiB 4-way 32B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0d,	4,		64,		  16 * Size_1KiB,	"L1 dCache 16KiB 4-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0e,	8,		64,		  24 * Size_1KiB,	"L1 dCache 24KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x21,	8,		64,		 256 * Size_1KiB,	"L2 Unified Cache 256KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x22,	0xff,	64,		 512 * Size_1KiB,	"L3 Unified Cache 512KiB fully associative 64B cacheline")	},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x23,	0xff,	64,			1 * Size_1MiB,	"L3 Unified Cache 1MiB fully associative 64B cacheline")		},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x24,	8,		64,			1 * Size_1MiB,	"L2 Unified Cache 1MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x25,	0xff,	64,			2 * Size_1MiB,	"L3 Unified Cache 2MiB fully associative 64B cacheline")		},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x29,	0xff,	64,			4 * Size_1MiB,	"L3 Unified Cache 4MiB fully associative 64B cacheline")		},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x2c,	8,		64,		  32 * Size_1KiB,	"L1 dCache 32KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x30,	8,		64,		  32 * Size_1KiB,	"L1 iCache 32KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x39,	4,		64,		 128 * Size_1KiB,	"L2 Unified Cache 128KiB 4-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3a,	8,		64,		 192 * Size_1KiB,	"L2 Unified Cache 192KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3b,	8,		64,		 128 * Size_1KiB,	"L2 Unified Cache 128KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3c,	4,		64,		 256 * Size_1KiB,	"L2 Unified Cache 256KiB 4-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3d,	8,		64,		 384 * Size_1KiB,	"L2 Unified Cache 384KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3e,	4,		64,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 4-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x41,	4,		32,		 128 * Size_1KiB,	"L2 Unified Cache 128KiB 4-way 32B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x42,	4,		32,		 256 * Size_1KiB,	"L2 Unified Cache 256KiB 4-way 32B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x43,	4,		32,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 4-way 32B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x44,	4,		32,			1 * Size_1MiB,	"L2 Unified Cache 1MiB 4-way 32B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x45,	4,		32,			2 * Size_1MiB,	"L2 Unified Cache 2MiB 4-way 32B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x46,	4,		64,			4 * Size_1MiB,	"L2 Unified Cache 4MiB 4-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x47,	8,		64,			8 * Size_1MiB,	"L3 Unified Cache 8MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x48,	8,		64,			3 * Size_1MiB,	"L2 Unified Cache 3MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x49,	8,		64,			4 * Size_1MiB,	"L2 Unified Cache 4MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x49,	8,		64,			4 * Size_1MiB,	"L3 Unified Cache 4MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4a,	8,		64,			6 * Size_1MiB,	"L3 Unified Cache 6MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4b,	8,		64,			8 * Size_1MiB,	"L3 Unified Cache 8MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4c,	8,		64,		  12 * Size_1MiB,	"L3 Unified Cache 12MiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4d,	8,		64,		  16 * Size_1MiB,	"L3 Unified Cache 16MiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x4e,	8,		64,			6 * Size_1MiB,	"L2 Unified Cache 6MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x60,	8,		64,		  16 * Size_1KiB,	"L1 dCACHE 16KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x66,	4,		64,			8 * Size_1KiB,	"L1 dCACHE 8KiB 4-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x67,	4,		64,		  16 * Size_1KiB,	"L1 dCACHE 16KiB 4-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x68,	4,		64,		  32 * Size_1KiB,	"L1 dCACHE 32KiB 4-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x70,	8,		64,		  12 * Size_1KiB,	"L1 iCACHE 12KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x71,	8,		64,		  16 * Size_1KiB,	"L1 iCACHE 16KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x72,	8,		64,		  32 * Size_1KiB,	"L1 iCACHE 32KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x73,	8,		64,		  64 * Size_1KiB,	"L1 iCACHE 64KiB 8-way 64B cacheline")								},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x78,	4,		64,			1 * Size_1MiB,	"L2 Unified Cache 1MiB 4-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x79,	8,		64,		 128 * Size_1KiB,	"L2 Unified Cache 128KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7a,	8,		64,		 256 * Size_1KiB,	"L2 Unified Cache 256KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7b,	8,		64,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7c,	8,		64,			1 * Size_1MiB,	"L2 Unified Cache 1MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7d,	8,		64,			2 * Size_1MiB,	"L2 Unified Cache 2MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7f,	8,		64,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x80,	8,		64,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x82,	8,		32,		 256 * Size_1KiB,	"L2 Unified Cache 256KiB 8-way 32B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x83,	8,		32,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 8-way 32B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x84,	8,		32,			1 * Size_1MiB,	"L2 Unified Cache 1MiB 8-way 32B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x85,	8,		32,			2 * Size_1MiB,	"L2 Unified Cache 2MiB 8-way 32B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x86,	4,		64,		 512 * Size_1KiB,	"L2 Unified Cache 512KiB 4-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x87,	8,		64,	      1 * Size_1MiB,	"L2 Unified Cache 1MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd0,	4,		64,	    512 * Size_1KiB,	"L3 Unified Cache 512KiB 4-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd1,	4,		64,	      1 * Size_1MiB,	"L3 Unified Cache 1MiB 4-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd2,	4,		64,	      2 * Size_1MiB,	"L3 Unified Cache 2MiB 4-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd6,	8,		64,	      1 * Size_1MiB,	"L3 Unified Cache 1MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd7,	8,		64,	      2 * Size_1MiB,	"L3 Unified Cache 2MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd8,	8,		64,	      4 * Size_1MiB,	"L3 Unified Cache 4MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xdc,	8,		64,	3 * 512 * Size_1KiB,	"L3 Unified Cache 1536KiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xdd,	8,		64,			3 * Size_1MiB,	"L3 Unified Cache 3MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xde,	8,		64,			6 * Size_1MiB,	"L3 Unified Cache 6MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xe2,	8,		64,			2 * Size_1MiB,	"L3 Unified Cache 2MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xe3,	8,		64,			4 * Size_1MiB,	"L3 Unified Cache 4MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xe4,	8,		64,			8 * Size_1MiB,	"L3 Unified Cache 8MiB 8-way 64B cacheline")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xea,	8,		64,		  12 * Size_1MiB,	"L3 Unified Cache 12MiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xeb,	8,		64,		  18 * Size_1MiB,	"L3 Unified Cache 18MiB 8-way 64B cacheline")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xec,	8,		64,		  24 * Size_1MiB,	"L3 Unified Cache 24MiB 8-way 64B cacheline")					},
#else
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x06,	4,		32,			8 * Size_1KiB,	"L1iC 8KiB 4-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x08,	4,		32,		  16 * Size_1KiB,	"L1iC 16KiB 4-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x09,	4,		64,		  32 * Size_1KiB,	"L1iC 32KiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0a,	8,		32,			8 * Size_1KiB,	"L1dC 8KiB 8-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0c,	4,		32,		  16 * Size_1KiB,	"L1dC 16KiB 4-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0d,	4,		64,		  16 * Size_1KiB,	"L1dC 16KiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x0e,	8,		64,		  24 * Size_1KiB,	"L1dC 24KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x21,	8,		64,		 256 * Size_1KiB,	"L2uC 256KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x22,	0xff,	64,		 512 * Size_1KiB,	"L3uC 512KiB fully associative 64B CL")	},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x23,	0xff,	64,			1 * Size_1MiB,	"L3uC 1MiB fully associative 64B CL")		},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x24,	8,		64,			1 * Size_1MiB,	"L2uC 1MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x25,	0xff,	64,			2 * Size_1MiB,	"L3uC 2MiB fully associative 64B CL")		},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x29,	0xff,	64,			4 * Size_1MiB,	"L3uC 4MiB fully associative 64B CL")		},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x2c,	8,		64,		  32 * Size_1KiB,	"L1dC 32KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x30,	8,		64,		  32 * Size_1KiB,	"L1iC 32KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x39,	4,		64,		 128 * Size_1KiB,	"L2uC 128KiB 4-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3a,	8,		64,		 192 * Size_1KiB,	"L2uC 192KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3b,	8,		64,		 128 * Size_1KiB,	"L2uC 128KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3c,	4,		64,		 256 * Size_1KiB,	"L2uC 256KiB 4-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3d,	8,		64,		 384 * Size_1KiB,	"L2uC 384KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x3e,	4,		64,		 512 * Size_1KiB,	"L2uC 512KiB 4-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x41,	4,		32,		 128 * Size_1KiB,	"L2uC 128KiB 4-way 32B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x42,	4,		32,		 256 * Size_1KiB,	"L2uC 256KiB 4-way 32B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x43,	4,		32,		 512 * Size_1KiB,	"L2uC 512KiB 4-way 32B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x44,	4,		32,			1 * Size_1MiB,	"L2uC 1MiB 4-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x45,	4,		32,			2 * Size_1MiB,	"L2uC 2MiB 4-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x46,	4,		64,			4 * Size_1MiB,	"L2uC 4MiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x47,	8,		64,			8 * Size_1MiB,	"L3uC 8MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x48,	8,		64,			3 * Size_1MiB,	"L2uC 3MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x49,	8,		64,			4 * Size_1MiB,	"L2uC 4MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x49,	8,		64,			4 * Size_1MiB,	"L3uC 4MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4a,	8,		64,			6 * Size_1MiB,	"L3uC 6MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4b,	8,		64,			8 * Size_1MiB,	"L3uC 8MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4c,	8,		64,		  12 * Size_1MiB,	"L3uC 12MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0x4d,	8,		64,		  16 * Size_1MiB,	"L3uC 16MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x4e,	8,		64,			6 * Size_1MiB,	"L2uC 6MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x60,	8,		64,		  16 * Size_1KiB,	"L1dC 16KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x66,	4,		64,			8 * Size_1KiB,	"L1dC 8KiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x67,	4,		64,		  16 * Size_1KiB,	"L1dC 16KiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_dCACHE,	0x68,	4,		64,		  32 * Size_1KiB,	"L1dC 32KiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x70,	8,		64,		  12 * Size_1KiB,	"L1iC 12KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x71,	8,		64,		  16 * Size_1KiB,	"L1iC 16KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x72,	8,		64,		  32 * Size_1KiB,	"L1iC 32KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L1_iCACHE,	0x73,	8,		64,		  64 * Size_1KiB,	"L1iC 64KiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x78,	4,		64,			1 * Size_1MiB,	"L2uC 1MiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x79,	8,		64,		 128 * Size_1KiB,	"L2uC 128KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7a,	8,		64,		 256 * Size_1KiB,	"L2uC 256KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7b,	8,		64,		 512 * Size_1KiB,	"L2uC 512KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7c,	8,		64,			1 * Size_1MiB,	"L2uC 1MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7d,	8,		64,			2 * Size_1MiB,	"L2uC 2MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x7f,	8,		64,		 512 * Size_1KiB,	"L2uC 512KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x80,	8,		64,		 512 * Size_1KiB,	"L2uC 512KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x82,	8,		32,		 256 * Size_1KiB,	"L2uC 256KiB 8-way 32B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x83,	8,		32,		 512 * Size_1KiB,	"L2uC 512KiB 8-way 32B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x84,	8,		32,			1 * Size_1MiB,	"L2uC 1MiB 8-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x85,	8,		32,			2 * Size_1MiB,	"L2uC 2MiB 8-way 32B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x86,	4,		64,		 512 * Size_1KiB,	"L2uC 512KiB 4-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L2_CACHE,		0x87,	8,		64,	      1 * Size_1MiB,	"L2uC 1MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd0,	4,		64,	    512 * Size_1KiB,	"L3uC 512KiB 4-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd1,	4,		64,	      1 * Size_1MiB,	"L3uC 1MiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd2,	4,		64,	      2 * Size_1MiB,	"L3uC 2MiB 4-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd6,	8,		64,	      1 * Size_1MiB,	"L3uC 1MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd7,	8,		64,	      2 * Size_1MiB,	"L3uC 2MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xd8,	8,		64,	      4 * Size_1MiB,	"L3uC 4MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xdc,	8,		64,	3 * 512 * Size_1KiB,	"L3uC 1536KiB 8-way 64B CL")					},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xdd,	8,		64,			3 * Size_1MiB,	"L3uC 3MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xde,	8,		64,			6 * Size_1MiB,	"L3uC 6MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xe2,	8,		64,			2 * Size_1MiB,	"L3uC 2MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xe3,	8,		64,			4 * Size_1MiB,	"L3uC 4MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xe4,	8,		64,			8 * Size_1MiB,	"L3uC 8MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xea,	8,		64,		  12 * Size_1MiB,	"L3uC 12MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xeb,	8,		64,		  18 * Size_1MiB,	"L3uC 18MiB 8-way 64B CL")						},
	{ INIT_CACHE_INFO_ENTRY(__x86_cache_type_L3_CACHE,		0xec,	8,		64,		  24 * Size_1MiB,	"L3uC 24MiB 8-way 64B CL")						},
#endif
};

const __arch_x86_CPUID_tlb_information_t __x86_Intel_tlb_information[] = {
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x01,	4,		4 * Size_1KiB,	32,	"L1 iTLB 4-way 32-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB2,		0x02,	0xff,	4 * Size_1MiB,	2,		"L1 iTLB fully associative 2-entries 1MiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x03,	4,		4 * Size_1KiB,	64,	"L1 dTLB 4-way 64-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0x04,	4,		4 * Size_1MiB,	8,		"L1 dTLB 4-way 8-entries 4MiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0x05,	4,		4 * Size_1MiB,	32,	"L1 dTLB 4-way 32-entries 4MiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB2,		0x0b,	4,		4 * Size_1MiB,	4,		"L1 iTLB 4-way 4-entries 4MiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x4f,	0xff,	4 * Size_1KiB,	32,	"L1 iTLB fully associative 32-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x50,	0xff,	4 * Size_1KiB,	64,	"L1 iTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x51,	0xff,	4 * Size_1KiB,	64,	"L1 iTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x52,	0xff,	4 * Size_1KiB,	64,	"L1 iTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB2,		0x55,	0xff,	4 * Size_1KiB,	64,	"L1 iTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0x56,	4,		4 * Size_1MiB,	16,	"L1 dTLB 4-way 16-entries 4MiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x57,	4,		4 * Size_1KiB,	16,	"L1 dTLB 4-way 16-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x59,	0xff,	4 * Size_1KiB,	16,	"L1 dTLB fully associative 16-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0x5a,	0xff,	4 * Size_1KiB,	64,	"L1 dTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x5b,	0xff,	4 * Size_1KiB,	64,	"L1 dTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x5c,	0xff,	4 * Size_1KiB,	64,	"L1 dTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x5d,	0xff,	4 * Size_1KiB,	64,	"L1 dTLB fully associative 64-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x61,	0xff,	4 * Size_1KiB,	48,	"L1 iTLB fully associative 48-entries 4KiB pagesize")	},
//	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_1GBdTLB,	0x63,	4,		4 * Size_1GiB,	4,		"L1 dTLB 4-way 4-entries 1GiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x64,	4,		4 * Size_1KiB,	512,	"L1 dTLB 4-way 512-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0x6a,	8,		4 * Size_1KiB,	64,	"L1 iTLB 8-way 64-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0x6b,	8,		4 * Size_1KiB,	256,	"L1 dTLB 8-way 256-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L2_dTLB2,		0x6c,	8,		0,					128,	"L2 iTLB 8-way 128-entries")									},
//	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_1GBdTLB,	0x6d,	0xff,	4 * Size_1GiB,	16,	"L1 dTLB fully associative 16-entries 4GiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB2,		0x76,	0xff,	4 * Size_1MiB,	8,		"L1 iTLB fully associative 8-entries 4MiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0xa0,	0xff,	4 * Size_1KiB,	32,	"L1 dTLB fully associative 32-entries 4KiB pagesize")	},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0xb0,	4,		4 * Size_1KiB,	128,	"L1 iTLB 4-way 128-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB2,		0xb1,	4,		0,					64,	"L1 iTLB 64-entries 4KiB pagesize")							},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0xb2,	4,		4 * Size_1KiB,	64,	"L1 iTLB 4-way 64-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0xb3,	4,		4 * Size_1KiB,	128,	"L1 dTLB 4-way 128-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0xb4,	4,		4 * Size_1KiB,	256,	"L1 dTLB 4-way 256-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0xb5,	8,		4 * Size_1KiB,	64,	"L1 iTLB 8-way 64-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_iTLB,		0xb6,	8,		4 * Size_1KiB,	128,	"L1 iTLB 8-way 128-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB,		0xba,	4,		4 * Size_1KiB,	64,	"L1 dTLB 4-way 64-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0xc0,	4,		4 * Size_1KiB,	8,		"L1 dTLB 4-way 8-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L2_sTLB2,		0xc1,	8,		4 * Size_1KiB,	1024,	"L2 iTLB 8-way 1024-entries 4KiB pagesize")				},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0xc2,	4,		4 * Size_1KiB,	16,	"L1 dTLB 4-way 16-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L2_sTLB,		0xc3,	8,		4 * Size_1KiB,	1536,	"L2 Shared TLB 8-way 1536-entries 4KiB pagesize")		},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L1_dTLB2,		0xc4,	4,		4 * Size_1KiB,	32,	"L1 dTLB 4-way 32-entries 4KiB pagesize")					},
	{ INIT_TLB_INFO_ENTRY(__x86_tlb_type_L2_sTLB,		0xca,	4,		4 * Size_1KiB,	512,	"L2 Shared TLB 4-way 512-entries 4KiB pagesize")		},
};

const unsigned int __x86_Intel_cache_info_nr_entries = array_capacity(__x86_Intel_cache_information);
const unsigned int __x86_Intel_tlb_info_nr_entries = array_capacity(__x86_Intel_tlb_information);

#undef INIT_CACHE_INFO_ENTRY
#undef INIT_TLB_INFO_ENTRY

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                  _                          //
 //  |  Features and facilities enablement functions prototype (private)  |                         //
 //  V                                                                    V                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void __feature_enable_Fast_Strings (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length);
static void __feature_enable_Execute_Disable (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length);
static void __facility_enable_EIST (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length);
static void __facility_enable_MONITOR_fsm (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length);
static void __facility_enable_ATCC (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length);
static void __facility_enable_CET (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_cpu_initialize_Intel_specific
 * Description   : Perform a CPU initialization procedure specifically for Intel® CPUs.
 ***************************************************************************************************************/

extern status_t
__arch_x86_cpu_initialize_Intel_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);

	function_precondition ( x86cpu != NULL );

	char subject[160];

	snprintf(subject, sizeof(subject) - 1, "cpu%u: " BOOT_PRF_PREFIX(cpu) __CONSOLE_ANSI_SEQ_BOLD "Enabling:" __CONSOLE_ANSI_SEQ_RESET " ",
				cpu_index(x86cpu));

	/* Enable Fast-Strings (for REP MOVS and REP STORS) */
	__feature_enable_Fast_Strings(x86cpu, subject, sizeof(subject));

	/* Enable Execute Disasble (XD) support in page tables */
	__feature_enable_Execute_Disable(x86cpu, subject, sizeof(subject));

	/* Enhanced Intel SpeedStep Technologoy (EIST) */
	if ( __arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_Intel_EIST) )
		__facility_enable_EIST(x86cpu, subject, sizeof(subject));

	/* Enable the MONITOR and MWAIT instructions */
	if ( __arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_Intel_MONITOR) )
		if ( __arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_Intel_SSE3) )
				__facility_enable_MONITOR_fsm(x86cpu, subject, sizeof(subject));

	/* Enable Automatic Thermal Control Circuit (ATCC) if available */
	if ( __arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_TM) )
		__facility_enable_ATCC(x86cpu, subject, sizeof(subject));

	/* Enable Control-flow Enforcement Technology (CET) if available */
	if ( __arch_x86_cpu_feature_is_available(&x86cpu->features, __x86_cpu_feature_Intel_CET_SS) )
		__facility_enable_CET(x86cpu, subject, sizeof(subject));

	if ( __sys_loglevel < BOOTLOG_LEVEL_VERBOSE )
		boot_printf_normal(BOOT_PRF_PREFIX(CPU_init) "%.*s" "Supported processor features and facilities ENABLED." __CONSOLE_ENDL,
								 sizeof(subject), subject);

	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_cpu_early_initialize_Intel_specific
 * Description   : Perform an early boostrap CPU initialization procedure specifically for Intel® CPUs.
 ***************************************************************************************************************/

extern status_t
__arch_x86_cpu_early_initialize_Intel_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __arch_x86_cpu_BSP_initialize_Intel_specific
 * Description   : Perform an BSP CPU initialization procedure specifically for Intel® CPUs.
 ***************************************************************************************************************/

extern status_t
__arch_x86_cpu_BSP_initialize_Intel_specific (__arch_x86_cpu_t *const x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                       _                     //
 //  |  Features and facilities enablement functions implementation (private)  |                    //
 //  V                                                                         V                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __feature_enable_Fast_Strings
 * Description   : Enable Fast-Strings (for REP MOVS and REP STORS)
 **************************************************************************************************************/

static void __feature_enable_Fast_Strings (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length)
{
	debug_printf_function_trace("x86cpu=%p,subject=%p,subj_length=%d", x86cpu, subject, subj_length);

	function_precondition ( x86cpu != NULL );
	function_precondition ( subject != NULL );
	function_precondition ( subj_length > 0 );

	boot_printf_debug(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_UNDERLINE "FASTSTRS:" __CONSOLE_ANSI_SEQ_RESET " "
		"Enabling the Fast Strings instructions (REP MOVS/STORS)... " __CONSOLE_ENDL, subj_length, subject);

	const uint64_t msr = __arch_x86_read_msr(__arch_x86_MSR_IA32_MISC_ENABLE);
	__arch_x86_write_msr(__arch_x86_MSR_IA32_MISC_ENABLE, msr | __arch_x86_IA32_MISC_FAST_STRS_EN);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __feature_enable_Execute_Disable
 * Description   : Enable Execute Disable (XD) bit support in MMU page tables.
 **************************************************************************************************************/

static void __feature_enable_Execute_Disable (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length)
{
	debug_printf_function_trace("x86cpu=%p,subject=%p,subj_length=%d", x86cpu, subject, subj_length);

	function_precondition ( x86cpu != NULL );
	function_precondition ( subject != NULL );
	function_precondition ( subj_length > 0 );

	boot_printf_debug(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_UNDERLINE "XD:" __CONSOLE_ANSI_SEQ_RESET " "
		"Enabling the page tables Execute Disable (XD) feature... " __CONSOLE_ENDL, subj_length, subject);

	const uint64_t msr = __arch_x86_read_msr(__arch_x86_MSR_IA32_MISC_ENABLE);
	__arch_x86_write_msr(__arch_x86_MSR_IA32_MISC_ENABLE, msr & ~__arch_x86_IA32_MISC_XD_DIS);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __facility_enable_EIST
 * Description   : Enable Enhanced Intel SpeedStep Technology® (EIST)
 **************************************************************************************************************/

static void __facility_enable_EIST (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length)
{
	debug_printf_function_trace("x86cpu=%p,subject=%p,subj_length=%d", x86cpu, subject, subj_length);

	function_precondition ( x86cpu != NULL );
	function_precondition ( subject != NULL );
	function_precondition ( subj_length > 0 );

	boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_UNDERLINE "EIST:" __CONSOLE_ANSI_SEQ_RESET " "
		"Enabling the Enhanced Intel SpeedStep Technology" __encoding_symbol_TRADEMARK " (EIST) support... " __CONSOLE_ENDL, subj_length, subject);

	const uint64_t msr = __arch_x86_read_msr(__arch_x86_MSR_IA32_MISC_ENABLE);
	__arch_x86_write_msr(__arch_x86_MSR_IA32_MISC_ENABLE, msr | __arch_x86_IA32_MISC_EIST_EN);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __facility_enable_MONITOR_fsm
 * Description   : Enable the MONITOR and MWAIT instructions.
 * Notes         : Must _not_ be called when the SSE3 feature (__x86_cpu_feature_Intel_SSE3) is not availble.
 **************************************************************************************************************/

static void __facility_enable_MONITOR_fsm (__arch_x86_cpu_t* x86cpu, const char* subject, int subj_length)
{
	debug_printf_function_trace("x86cpu=%p,subject=%p,subj_length=%d", x86cpu, subject, subj_length);

	function_precondition ( x86cpu != NULL );
	function_precondition ( subject != NULL );
	function_precondition ( subj_length > 0 );

	boot_printf_debug(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_UNDERLINE "MONITOR:" __CONSOLE_ANSI_SEQ_RESET " "
		"Enabling the Intel"  __encoding_symbol_COPYRIGHT " MONITOR and MWAIT instructions support... " __CONSOLE_ENDL, subj_length, subject);

	const uint64_t msr = __arch_x86_read_msr(__arch_x86_MSR_IA32_MISC_ENABLE);
	__arch_x86_write_msr(__arch_x86_MSR_IA32_MISC_ENABLE, msr | __arch_x86_IA32_MISC_MONITOR_FSM_EN);
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __facility_enable_ATCC
 * Description   : Enable the Intel's ATCC (Automatic Thermal Control Circuit)
 **************************************************************************************************************/

static inline void __facility_enable_ATCC (__arch_x86_cpu_t* x86cpu, const char *const subject, int subj_length)
{
	debug_printf_function_trace("x86cpu=%p,subject=%p,subj_length=%d", x86cpu, subject, subj_length);

	function_precondition ( x86cpu != NULL );
	function_precondition ( subject != NULL );
	function_precondition ( subj_length > 0 );

	boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_UNDERLINE "ATCC:" __CONSOLE_ANSI_SEQ_RESET " "
		"Enabling the Intel"  __encoding_symbol_COPYRIGHT " ATCC (Automatic Thermal Control Circuit) facility... " __CONSOLE_ENDL,
		subj_length, subject);

	__arch_x86_ATCC_enable();
}

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __facility_enable_CET
 * Description   : Enable the Intel's CET (Control-flow Enforcement Technology)
 **************************************************************************************************************/

static inline void __facility_enable_CET (__arch_x86_cpu_t* x86cpu, const char *const subject, int subj_length)
{
	debug_printf_function_trace("x86cpu=%p,subject=%p,subj_length=%d", x86cpu, subject, subj_length);

	function_precondition ( x86cpu != NULL );
	function_precondition ( subject != NULL );
	function_precondition ( subj_length > 0 );

	boot_printf_verbose(BOOT_PRF_PREFIX(CPU_init) "%.*s" __CONSOLE_ANSI_SEQ_UNDERLINE "CET:" __CONSOLE_ANSI_SEQ_RESET " "
		"Enabling the Intel"  __encoding_symbol_COPYRIGHT " CET (Control-flow Enforcement Technology) facility... " __CONSOLE_ENDL,
		subj_length, subject);

	__arch_x86_CET_enable();
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
