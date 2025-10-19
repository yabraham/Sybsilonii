
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    msr.h                                                                           **
 **  Description: Definition of the x86 architecture's Model Specific Register (MSR) registers    **
 **               based on Intel's Model-Specific Registers in Volume 4 of the 64 and IA-32 Arch- **
 **               itectures Software Developer Manaul.                                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 4 - Model-Specific Registers.                                                       **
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
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 4, list and desc- **
 **  ribe all available Model-Specific Registers (MSRs).                                          **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MSR_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MSR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/check_arch.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/cpu.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* __________________________________________________________________________________________
 * Extended Features Enable Register (IA32_EFER)
 */
#define __arch_x86_MSR_EFER			0xc0000080	/* Extended Feature Enable Register (EFER) */
#define __arch_x86_MSR_EFER_SCE		(1	<< 0 )	/* SYSCALL/SYSRET instructions in 64-bit mode */
#define __arch_x86_MSR_EFER_LME		(1 << 8)		/* IA-32e mode operation */
#define __arch_x86_MSR_EFER_LMA		(1 << 10)	/* Indicates IA-32e mode is active when set */
#define __arch_x86_MSR_EFER_NXE		(1 << 11)	/* Page access restriction */
#define __arch_x86_MSR_EFER_SVME		(1 << 12)	/* Enable virtualization */
#define __arch_x86_MSR_EFER_LMSLE	(1 << 13)	/* Long Mode Segment Limit Enable */
#define __arch_x86_MSR_EFER_FFXSR	(1 << 14)	/* Enable Fast FXSAVE/FXRSTOR */

#define __arch_x86_MSR_FS_BASE			0xc0000100	/* IA32_FS_BASE: Map of BASE Address of FS (R/W). CPUID.80000001:EDX.[29]=1 */
#define __arch_x86_MSR_GS_BASE			0xc0000101	/* IA32_GS_BASE: Map of BASE Address of GS (R/W). CPUID.80000001:EDX.[29]=1 */
#define __arch_x86_IA32_KERNEL_GS_BASE	0xc0000102	/* IA32_KERNEL_GS_BASE: Swap Target of BASE Address of GS (R/W). CPUID.80000001:EDX.[29]=1 */

#define __arch_x86_MSR_STAR				0xc0000081	/* System Call Target (SYSCALL/SYSRET) Address (IA32_STAR) */
#define __arch_x86_MSR_LSTAR				0xc0000082	/* Long mode System Call (SYSCALL/SYSRET) Target Address (IA32_LSTAR) */
#define __arch_x86_MSR_CSTAR				0xc0000083	/* Compatibility mode System Call (SYSCALL/SYSRET) Target Address (IA32_CSTAR) */
#define __arch_x86_MSR_FMASK				0xc0000084	/* System Call (SYSCALL/SYSRET) Flag Mask (IA32_FMASK) */
#define __arch_x86_MSR_TSC_AUX			0xc0000103	/* Auxiliary TSC (IA32_TSC_AUX) */

/* __________________________________________________________________________________________
 * Speculation Control (IA32_SPEC_CTRL)
 */
#define __arch_x86_MSR_IA32_SPEC_CTRL				0x00000048 /* Speculation Control */
#define __arch_x86_MSR_IA32_SPEC_CTRL_IBRS		(1 << 0)   /* Indirect Branch Restricted Speculation */
#define __arch_x86_MSR_IA32_SPEC_CTRL_STIBP		(1 << 1)   /* Single Thread Indirect Branch Predictors */
#define __arch_x86_MSR_IA32_SPEC_CTRL_SSBD		(1 << 2)   /* Speculative Store Bypass Disable */

/* __________________________________________________________________________________________
 * Prediction Command (IA32_PRED_CMD)
 */
#define __arch_x86_MSR_IA32_PRED_CMD				0x00000049 /* Prediction Command */
#define __arch_x86_MSR_IA32_PRED_CMD_IBPB			(1 << 0)   /* Indirect Branch Prediction Barrier */

#define __arch_x86_MSR_PPIN_CTL		0x0000004e
#define __arch_x86_MSR_PPIN			0x0000004f

#define __arch_x86_MSR_IA32_PERFCTR0		0x000000c1
#define __arch_x86_MSR_IA32_PERFCTR1		0x000000c2
#define __arch_x86_MSR_FSB_FREQ			0x000000cd
#define __arch_x86_MSR_PLATFORM_INFO		0x000000ce
#define __arch_x86_MSR_PLATFORM_INFO_CPUID_FAULT_BIT	31
#define __arch_x86_MSR_PLATFORM_INFO_CPUID_FAULT		BIT_ULL(__arch_x86_MSR_PLATFORM_INFO_CPUID_FAULT_BIT)

#define __arch_x86_MSR_MTRRCAP			0x000000fe

#define __arch_x86_MSR_IA32_ARCH_CAPABILITIES					0x0000010a
#define __arch_x86_MSR_IA32_ARCH_CAP_RDCL_NO						(1 << 0)   /* Not susceptible to Meltdown */
#define __arch_x86_MSR_IA32_ARCH_CAP_IBRS_ALL					(1 << 1)   /* Enhanced IBRS support */
#define __arch_x86_MSR_IA32_ARCH_CAP_SKIP_VMENTRY_L1DFLUSH	(1 << 3)   /* Skip L1D flush on vmentry */
#define __arch_x86_MSR_IA32_ARCH_CAP_SSB_NO						(1 << 4)   /* Not susceptible to Speculative Store Bypass */

#define __arch_x86_MSR_IA32_FLUSH_CMD		0x0000010b
#define __arch_x86_MSR_IA32_L1D_FLUSH		(1 << 0)   /* Writeback and invalidate the L1 data cache. */

#define __arch_x86_MSR_IA32_BBL_CR_CTL			0x00000119
#define __arch_x86_MSR_IA32_BBL_CR_CTL3		0x0000011e
#define __arch_x86_MSR_IA32_SYSENTER_CS		0x00000174
#define __arch_x86_MSR_IA32_SYSENTER_ESP		0x00000175
#define __arch_x86_MSR_IA32_SYSENTER_EIP		0x00000176
#define __arch_x86_MSR_IA32_MCG_CAP				0x00000179
#define __arch_x86_MSR_IA32_MCG_STATUS			0x0000017a
#define __arch_x86_MSR_IA32_MCG_CTL				0x0000017b
#define __arch_x86_MSR_IA32_MCG_EXT_CTL		0x000004d0
#define __arch_x86_MSR_OFFCORE_RSP_0			0x000001a6
#define __arch_x86_MSR_OFFCORE_RSP_1			0x000001a7
#define __arch_x86_MSR_TURBO_RATIO_LIMIT		0x000001ad
#define __arch_x86_MSR_TURBO_RATIO_LIMIT1		0x000001ae
#define __arch_x86_MSR_TURBO_RATIO_LIMIT2		0x000001af
#define __arch_x86_MSR_LBR_SELECT				0x000001c8
#define __arch_x86_MSR_LBR_TOS					0x000001c9
#define __arch_x86_MSR_LBR_NHM_FROM				0x00000680
#define __arch_x86_MSR_LBR_NHM_TO				0x000006c0
#define __arch_x86_MSR_LBR_CORE_FROM			0x00000040
#define __arch_x86_MSR_LBR_CORE_TO				0x00000060

#define __arch_x86_MSR_LBR_INFO_0				0x00000dc0
#define __arch_x86_MSR_LBR_INFO_MISPRED		63ULL
#define __arch_x86_MSR_LBR_INFO_IN_TX			62ULL
#define __arch_x86_MSR_LBR_INFO_ABORT			61ULL
#define __arch_x86_MSR_LBR_INFO_CYCLES			0xffff

#define __arch_x86_MSR_IA32_PEBS_ENABLE			0x000003f1
#define __arch_x86_MSR_IA32_DS_AREA					0x00000600
#define __arch_x86_MSR_IA32_PERF_CAPABILITIES	0x00000345
#define __arch_x86_MSR_PEBS_LD_LAT_THRESHOLD		0x000003f6

#define __arch_x86_MSR_IA32_RTIT_CTL			0x00000570
#define __arch_x86_MSR_IA32_RTIT_STATUS		0x00000571
#define __arch_x86_MSR_IA32_RTIT_ADDR0_A		0x00000580
#define __arch_x86_MSR_IA32_RTIT_ADDR0_B		0x00000581
#define __arch_x86_MSR_IA32_RTIT_ADDR1_A		0x00000582
#define __arch_x86_MSR_IA32_RTIT_ADDR1_B		0x00000583
#define __arch_x86_MSR_IA32_RTIT_ADDR2_A		0x00000584
#define __arch_x86_MSR_IA32_RTIT_ADDR2_B		0x00000585
#define __arch_x86_MSR_IA32_RTIT_ADDR3_A		0x00000586
#define __arch_x86_MSR_IA32_RTIT_ADDR3_B		0x00000587
#define __arch_x86_MSR_IA32_RTIT_CR3_MATCH	0x00000572
#define __arch_x86_MSR_IA32_RTIT_OUTPUT_BASE	0x00000560
#define __arch_x86_MSR_IA32_RTIT_OUTPUT_MASK	0x00000561

#define __arch_x86_MSR_MTRRfix64K_00000	0x00000250
#define __arch_x86_MSR_MTRRfix16K_80000	0x00000258
#define __arch_x86_MSR_MTRRfix16K_A0000	0x00000259
#define __arch_x86_MSR_MTRRfix4K_C0000		0x00000268
#define __arch_x86_MSR_MTRRfix4K_C8000		0x00000269
#define __arch_x86_MSR_MTRRfix4K_D0000		0x0000026a
#define __arch_x86_MSR_MTRRfix4K_D8000		0x0000026b
#define __arch_x86_MSR_MTRRfix4K_E0000		0x0000026c
#define __arch_x86_MSR_MTRRfix4K_E8000		0x0000026d
#define __arch_x86_MSR_MTRRfix4K_F0000		0x0000026e
#define __arch_x86_MSR_MTRRfix4K_F8000		0x0000026f
#define __arch_x86_MSR_MTRR_DEFTYPE			0x000002ff

#define __arch_x86_MSR_IA32_CR_PAT			0x00000277

#define __arch_x86_MSR_IA32_DEBUGCTLMSR			0x000001d9
#define __arch_x86_MSR_IA32_LASTBRANCHFROMIP		0x000001db
#define __arch_x86_MSR_IA32_LASTBRANCHTOIP		0x000001dc
#define __arch_x86_MSR_IA32_LASTINTFROMIP			0x000001dd
#define __arch_x86_MSR_IA32_LASTINTTOIP			0x000001de

#define __arch_x86_MSR_PEBS_FRONTEND		0x000003f7
#define __arch_x86_MSR_IA32_POWER_CTL		0x000001fc
#define __arch_x86_MSR_IA32_MC0_CTL			0x00000400
#define __arch_x86_MSR_IA32_MC0_STATUS		0x00000401
#define __arch_x86_MSR_IA32_MC0_ADDR		0x00000402
#define __arch_x86_MSR_IA32_MC0_MISC		0x00000403

/* C-state Residency Counters */
#define __arch_x86_MSR_PKG_C3_RESIDENCY		0x000003f8
#define __arch_x86_MSR_PKG_C6_RESIDENCY		0x000003f9
#define __arch_x86_MSR_ATOM_PKG_C6_RESIDENCY	0x000003fa
#define __arch_x86_MSR_PKG_C7_RESIDENCY		0x000003fa
#define __arch_x86_MSR_CORE_C3_RESIDENCY		0x000003fc
#define __arch_x86_MSR_CORE_C6_RESIDENCY		0x000003fd
#define __arch_x86_MSR_CORE_C7_RESIDENCY		0x000003fe
#define __arch_x86_MSR_KNL_CORE_C6_RESIDENCY	0x000003ff
#define __arch_x86_MSR_PKG_C2_RESIDENCY		0x0000060d
#define __arch_x86_MSR_PKG_C8_RESIDENCY		0x00000630
#define __arch_x86_MSR_PKG_C9_RESIDENCY		0x00000631
#define __arch_x86_MSR_PKG_C10_RESIDENCY		0x00000632

/* Interrupt Response Limit */
#define __arch_x86_MSR_PKGC3_IRTL			0x0000060a
#define __arch_x86_MSR_PKGC6_IRTL			0x0000060b
#define __arch_x86_MSR_PKGC7_IRTL			0x0000060c
#define __arch_x86_MSR_PKGC8_IRTL			0x00000633
#define __arch_x86_MSR_PKGC9_IRTL			0x00000634
#define __arch_x86_MSR_PKGC10_IRTL			0x00000635

/* Run Time Average Power Limiting (RAPL) Interface */

#define __arch_x86_MSR_RAPL_POWER_UNIT		0x00000606

#define __arch_x86_MSR_PKG_POWER_LIMIT		0x00000610
#define __arch_x86_MSR_PKG_ENERGY_STATUS	0x00000611
#define __arch_x86_MSR_PKG_PERF_STATUS		0x00000613
#define __arch_x86_MSR_PKG_POWER_INFO		0x00000614

#define __arch_x86_MSR_DRAM_POWER_LIMIT		0x00000618
#define __arch_x86_MSR_DRAM_ENERGY_STATUS		0x00000619
#define __arch_x86_MSR_DRAM_PERF_STATUS		0x0000061b
#define __arch_x86_MSR_DRAM_POWER_INFO			0x0000061c

#define __arch_x86_MSR_PP0_POWER_LIMIT		0x00000638
#define __arch_x86_MSR_PP0_ENERGY_STATUS	0x00000639
#define __arch_x86_MSR_PP0_POLICY			0x0000063a
#define __arch_x86_MSR_PP0_PERF_STATUS		0x0000063b

#define __arch_x86_MSR_PP1_POWER_LIMIT		0x00000640
#define __arch_x86_MSR_PP1_ENERGY_STATUS	0x00000641
#define __arch_x86_MSR_PP1_POLICY			0x00000642

/* Config TDP MSRs */
#define __arch_x86_MSR_CONFIG_TDP_NOMINAL			0x00000648
#define __arch_x86_MSR_CONFIG_TDP_LEVEL_1			0x00000649
#define __arch_x86_MSR_CONFIG_TDP_LEVEL_2			0x0000064A
#define __arch_x86_MSR_CONFIG_TDP_CONTROL			0x0000064B
#define __arch_x86_MSR_TURBO_ACTIVATION_RATIO	0x0000064C

#define __arch_x86_MSR_PLATFORM_ENERGY_STATUS	0x0000064D

#define __arch_x86_MSR_PKG_WEIGHTED_CORE_C0_RES		0x00000658
#define __arch_x86_MSR_PKG_ANY_CORE_C0_RES			0x00000659
#define __arch_x86_MSR_PKG_ANY_GFXE_C0_RES			0x0000065A
#define __arch_x86_MSR_PKG_BOTH_CORE_GFXE_C0_RES	0x0000065B

#define __arch_x86_MSR_CORE_C1_RES			0x00000660
#define __arch_x86_MSR_MODULE_C6_RES_MS	0x00000664

#define __arch_x86_MSR_CC6_DEMOTION_POLICY_CONFIG	0x00000668
#define __arch_x86_MSR_MC6_DEMOTION_POLICY_CONFIG	0x00000669

#define __arch_x86_MSR_ATOM_CORE_RATIOS			0x0000066a
#define __arch_x86_MSR_ATOM_CORE_VIDS				0x0000066b
#define __arch_x86_MSR_ATOM_CORE_TURBO_RATIOS	0x0000066c
#define __arch_x86_MSR_ATOM_CORE_TURBO_VIDS		0x0000066d


#define __arch_x86_MSR_CORE_PERF_LIMIT_REASONS	0x00000690
#define __arch_x86_MSR_GFX_PERF_LIMIT_REASONS	0x000006B0
#define __arch_x86_MSR_RING_PERF_LIMIT_REASONS	0x000006B1

/* Hardware P state interface */
#define __arch_x86_MSR_PPERF						0x0000064e
#define __arch_x86_MSR_PERF_LIMIT_REASONS		0x0000064f
#define __arch_x86_MSR_PM_ENABLE					0x00000770
#define __arch_x86_MSR_HWP_CAPABILITIES		0x00000771
#define __arch_x86_MSR_HWP_REQUEST_PKG			0x00000772
#define __arch_x86_MSR_HWP_INTERRUPT			0x00000773
#define __arch_x86_MSR_HWP_REQUEST 				0x00000774
#define __arch_x86_MSR_HWP_STATUS				0x00000777

/* CPUID.6.EAX */
#define __x86_HWP_BASE_BIT							(1 << 7)
#define __x86_HWP_NOTIFICATIONS_BIT				(1 << 8)
#define __x86_HWP_ACTIVITY_WINDOW_BIT			(1 << 9)
#define __x86_HWP_ENERGY_PERF_PREFERENCE_BIT	(1 << 10)
#define __x86_HWP_PACKAGE_LEVEL_REQUEST_BIT	(1 << 11)

/* IA32_HWP_CAPABILITIES */
#define __x86_HWP_HIGHEST_PERF(x)			(((x) >> 0) & 0xff)
#define __x86_HWP_GUARANTEED_PERF(x)		(((x) >> 8) & 0xff)
#define __x86_HWP_MOSTEFFICIENT_PERF(x)	(((x) >> 16) & 0xff)
#define __x86_HWP_LOWEST_PERF(x)				(((x) >> 24) & 0xff)

/* IA32_HWP_REQUEST */
#define __x86_HWP_MIN_PERF(x) 					(x & 0xff)
#define __x86_HWP_MAX_PERF(x) 					((x & 0xff) << 8)
#define __x86_HWP_DESIRED_PERF(x)				((x & 0xff) << 16)
#define __x86_HWP_ENERGY_PERF_PREFERENCE(x)	(((unsigned long long) x & 0xff) << 24)
#define __x86_HWP_EPP_PERFORMANCE				0x00
#define __x86_HWP_EPP_BALANCE_PERFORMANCE		0x80
#define __x86_HWP_EPP_BALANCE_POWERSAVE		0xC0
#define __x86_HWP_EPP_POWERSAVE					0xFF
#define __x86_HWP_ACTIVITY_WINDOW(x)			((unsigned long long)(x & 0xff3) << 32)
#define __x86_HWP_PACKAGE_CONTROL(x)			((unsigned long long)(x & 0x1) << 42)

/* IA32_HWP_STATUS */
#define __x86_HWP_GUARANTEED_CHANGE(x)		(x & 0x1)
#define __x86_HWP_EXCURSION_TO_MINIMUM(x)	(x & 0x4)

/* IA32_HWP_INTERRUPT */
#define __x86_HWP_CHANGE_TO_GUARANTEED_INT(x)	(x & 0x1)
#define __x86_HWP_EXCURSION_TO_MINIMUM_INT(x)	(x & 0x2)

#define __arch_x86_MSR_AMD64_MC0_MASK		0xc0010044

#define __arch_x86_MSR_IA32_MCx_CTL(x)			(__arch_x86_MSR_IA32_MC0_CTL + 4 * (x))
#define __arch_x86_MSR_IA32_MCx_STATUS(x)		(__arch_x86_MSR_IA32_MC0_STATUS + 4 * (x))
#define __arch_x86_MSR_IA32_MCx_ADDR(x)		(__arch_x86_MSR_IA32_MC0_ADDR + 4 * (x))
#define __arch_x86_MSR_IA32_MCx_MISC(x)		(__arch_x86_MSR_IA32_MC0_MISC + 4 * (x))

#define __arch_x86_MSR_AMD64_MCx_MASK(x)		(__arch_x86_MSR_AMD64_MC0_MASK + (x))

/* These are consecutive and not in the normal 4er MCE bank block */
#define __arch_x86_MSR_IA32_MC0_CTL2		0x00000280
#define __arch_x86_MSR_IA32_MCx_CTL2(x)		(__arch_x86_MSR_IA32_MC0_CTL2 + (x))

#define __arch_x86_MSR_P6_PERFCTR0	0x000000c1
#define __arch_x86_MSR_P6_PERFCTR1	0x000000c2
#define __arch_x86_MSR_P6_EVNTSEL0	0x00000186
#define __arch_x86_MSR_P6_EVNTSEL1	0x00000187

#define __arch_x86_MSR_KNC_PERFCTR0	0x00000020
#define __arch_x86_MSR_KNC_PERFCTR1	0x00000021
#define __arch_x86_MSR_KNC_EVNTSEL0	0x00000028
#define __arch_x86_MSR_KNC_EVNTSEL1	0x00000029

/* Alternative perfctr range with full access. */
#define __arch_x86_MSR_IA32_PMC0		0x000004c1

/* ______________________________________________________________________________________________________________
 *  Intel Control-flow Enforcement (CET) Technology
 *
 * Bits 1:0 are defined if CPUID.(EAX=07H, ECX=0H):ECX.CET_SS[07] = 1.
 * Bits 5:2 and bits 63:10 are defined if CPUID.(EAX=07H, ECX=0H):EDX.CET_IBT[20] = 1.
 */
#define __arch_x86_MSR_IA32_U_CET								0x6a0			/* Configure User Mode CET (R/W) */
#define __arch_x86_MSR_IA32_U_CET_SH_STK_EN						(1 << 0)		/* Enable CET shadow stacks at CPL3 */
#define __arch_x86_MSR_IA32_U_CET_WR_SHSTK_E						(1 << 1)		/* Enables the WRSSD/WRSSQ instructions */
#define __arch_x86_MSR_IA32_U_CET_ENDBR_EN						(1 << 2)		/* Enables indirect branch tracking. */
#define __arch_x86_MSR_IA32_U_CET_LEG_IW_EN						(1 << 3)		/* Enable legacy compatibility treatment for indirect branch tracking */
#define __arch_x86_MSR_IA32_U_CET_NO_TRACK_EN					(1 << 4)		/* Enables use of no-track prefix for indirect branch tracking */
#define __arch_x86_MSR_IA32_U_CET_SUPPRESS_DIS					(1 << 5)		/* Disables suppression of CET indirect branch tracking on legacy compatibility */
#define __arch_x86_MSR_IA32_U_CET_SUPPRESS						(1 << 10)	/* Disables suppression of CET indirect branch tracking on legacy compatibility */
#define __arch_x86_MSR_IA32_U_CET_TRACKER							(1 << 11)	/* Disables suppression of CET indirect branch tracking on legacy compatibility */
#define __arch_x86_MSR_IA32_U_CET_EB_LEG_BITMAP_BASE(addr)	(((x) & ((1ul << 52) - 1)) << 12)	/* Linear address bits 63:12 of a legacy code page bitmap used
																																	for legacy compatibility when indirect branch tracking is enabled. */

#define __arch_x86_MSR_IA32_S_CET								0x6a2		/* Configure Supervisor Mode CET (R/W) */
/* The IA32_PL[0,1,2,3]_SSP and IA32_INTERRUPT_SSP_TABLE_ADDR MSR registers below are
 * available if CPUID.(EAX=07H, ECX=0H):ECX.CET_SS[07] = 1. */
#define __arch_x86_MSR_IA32_PL0_SSP								0x6a4		/* Linear address to be loaded into SSP on transition to privilege level 0 (R/W) */
#define __arch_x86_MSR_IA32_PL1_SSP								0x6a5		/* Linear address to be loaded into SSP on transition to privilege level 1 (R/W) */
#define __arch_x86_MSR_IA32_PL2_SSP								0x6a6		/* Linear address to be loaded into SSP on transition to privilege level 2 (R/W) */
#define __arch_x86_MSR_IA32_PL3_SSP								0x6a7		/* Linear address to be loaded into SSP on transition to privilege level 3 (R/W) */
#define __arch_x86_MSR_IA32_INTERRUPT_SSP_TABLE_ADDR		0x6a8		/* Linear address of a table of seven shadow stack pointers that are selected in IA-32e mode
																							using the IST index (when not 0) from the interrupt gate descriptor (R/W) */

/* __________________________________________________________________________________
 * AMD MSRs.
 */

#define __arch_x86_MSR_AMD64_PATCH_LEVEL		0x0000008b
#define __arch_x86_MSR_AMD64_TSC_RATIO			0xc0000104
#define __arch_x86_MSR_AMD64_NB_CFG				0xc001001f
#define __arch_x86_MSR_AMD64_PATCH_LOADER		0xc0010020
#define __arch_x86_MSR_AMD64_OSVW_ID_LENGTH	0xc0010140
#define __arch_x86_MSR_AMD64_OSVW_STATUS		0xc0010141
#define __arch_x86_MSR_AMD64_LS_CFG				0xc0011020
#define __arch_x86_MSR_AMD64_DC_CFG				0xc0011022
#define __arch_x86_MSR_AMD64_BU_CFG2			0xc001102a
#define __arch_x86_MSR_AMD64_IBSFETCHCTL		0xc0011030
#define __arch_x86_MSR_AMD64_IBSFETCHLINAD	0xc0011031
#define __arch_x86_MSR_AMD64_IBSFETCHPHYSAD	0xc0011032
#define __arch_x86_MSR_AMD64_IBSFETCH_REG_COUNT	3
#define __arch_x86_MSR_AMD64_IBSFETCH_REG_MASK	((1UL<<__arch_x86_MSR_AMD64_IBSFETCH_REG_COUNT)-1)
#define __arch_x86_MSR_AMD64_IBSOPCTL			0xc0011033
#define __arch_x86_MSR_AMD64_IBSOPRIP			0xc0011034
#define __arch_x86_MSR_AMD64_IBSOPDATA			0xc0011035
#define __arch_x86_MSR_AMD64_IBSOPDATA2		0xc0011036
#define __arch_x86_MSR_AMD64_IBSOPDATA3		0xc0011037
#define __arch_x86_MSR_AMD64_IBSDCLINAD		0xc0011038
#define __arch_x86_MSR_AMD64_IBSDCPHYSAD		0xc0011039
#define __arch_x86_MSR_AMD64_IBSOP_REG_COUNT	7
#define __arch_x86_MSR_AMD64_IBSOP_REG_MASK	((1UL<<__arch_x86_MSR_AMD64_IBSOP_REG_COUNT)-1)
#define __arch_x86_MSR_AMD64_IBSCTL				0xc001103a
#define __arch_x86_MSR_AMD64_IBSBRTARGET		0xc001103b
#define __arch_x86_MSR_AMD64_IBSOPDATA4		0xc001103d
#define __arch_x86_MSR_AMD64_IBS_REG_COUNT_MAX	8 /* includes __arch_x86_MSR_AMD64_IBSBRTARGET */
#define __arch_x86_MSR_AMD64_SEV					0xc0010131
#define __arch_x86_MSR_AMD64_SEV_ENABLED_BIT	0
#define __arch_x86_MSR_AMD64_SEV_ENABLED		BIT_ULL(__arch_x86_MSR_AMD64_SEV_ENABLED_BIT)

#define __arch_x86_MSR_AMD64_VIRT_SPEC_CTRL	0xc001011f

/* Fam 17h MSRs */
#define __arch_x86_MSR_F17H_IRPERF				0xc00000e9

/* Fam 16h MSRs */
#define __arch_x86_MSR_F16H_L2I_PERF_CTL		0xc0010230
#define __arch_x86_MSR_F16H_L2I_PERF_CTR		0xc0010231
#define __arch_x86_MSR_F16H_DR1_ADDR_MASK		0xc0011019
#define __arch_x86_MSR_F16H_DR2_ADDR_MASK		0xc001101a
#define __arch_x86_MSR_F16H_DR3_ADDR_MASK		0xc001101b
#define __arch_x86_MSR_F16H_DR0_ADDR_MASK		0xc0011027

/* Fam 15h MSRs */
#define __arch_x86_MSR_F15H_PERF_CTL		0xc0010200
#define __arch_x86_MSR_F15H_PERF_CTL0		__arch_x86_MSR_F15H_PERF_CTL
#define __arch_x86_MSR_F15H_PERF_CTL1		(__arch_x86_MSR_F15H_PERF_CTL + 2)
#define __arch_x86_MSR_F15H_PERF_CTL2		(__arch_x86_MSR_F15H_PERF_CTL + 4)
#define __arch_x86_MSR_F15H_PERF_CTL3		(__arch_x86_MSR_F15H_PERF_CTL + 6)
#define __arch_x86_MSR_F15H_PERF_CTL4		(__arch_x86_MSR_F15H_PERF_CTL + 8)
#define __arch_x86_MSR_F15H_PERF_CTL5		(__arch_x86_MSR_F15H_PERF_CTL + 10)

#define __arch_x86_MSR_F15H_PERF_CTR		0xc0010201
#define __arch_x86_MSR_F15H_PERF_CTR0		__arch_x86_MSR_F15H_PERF_CTR
#define __arch_x86_MSR_F15H_PERF_CTR1		(__arch_x86_MSR_F15H_PERF_CTR + 2)
#define __arch_x86_MSR_F15H_PERF_CTR2		(__arch_x86_MSR_F15H_PERF_CTR + 4)
#define __arch_x86_MSR_F15H_PERF_CTR3		(__arch_x86_MSR_F15H_PERF_CTR + 6)
#define __arch_x86_MSR_F15H_PERF_CTR4		(__arch_x86_MSR_F15H_PERF_CTR + 8)
#define __arch_x86_MSR_F15H_PERF_CTR5		(__arch_x86_MSR_F15H_PERF_CTR + 10)

#define __arch_x86_MSR_F15H_NB_PERF_CTL		0xc0010240
#define __arch_x86_MSR_F15H_NB_PERF_CTR		0xc0010241
#define __arch_x86_MSR_F15H_PTSC					0xc0010280
#define __arch_x86_MSR_F15H_IC_CFG				0xc0011021

/* Fam 10h MSRs */
#define __arch_x86_MSR_FAM10H_MMIO_CONF_BASE					0xc0010058
#define __arch_x86_MSR_FAM10H_MMIO_CONF_ENABLE				(1 << 0)
#define __arch_x86_MSR_FAM10H_MMIO_CONF_BUSRANGE_MASK		0xf
#define __arch_x86_MSR_FAM10H_MMIO_CONF_BUSRANGE_SHIFT	2
#define __arch_x86_MSR_FAM10H_MMIO_CONF_BASE_MASK			0xfffffffULL
#define __arch_x86_MSR_FAM10H_MMIO_CONF_BASE_SHIFT			20
#define __arch_x86_MSR_FAM10H_NODE_ID							0xc001100c
#define __arch_x86_MSR_F10H_DECFG								0xc0011029
#define __arch_x86_MSR_F10H_DECFG_LFENCE_SERIALIZE_BIT	1
#define __arch_x86_MSR_F10H_DECFG_LFENCE_SERIALIZE			__arch_x86_MSR_F10H_DECFG_LFENCE_SERIALIZE_BIT

/* K8 MSRs */
#define __arch_x86_MSR_K8_TOP_MEM1						0xc001001a
#define __arch_x86_MSR_K8_TOP_MEM2						0xc001001d
#define __arch_x86_MSR_K8_SYSCFG							0xc0010010
#define __arch_x86_MSR_K8_SYSCFG_MEM_ENCRYPT_BIT	23
#define __arch_x86_MSR_K8_SYSCFG_MEM_ENCRYPT			__arch_x86_MSR_K8_SYSCFG_MEM_ENCRYPT_BIT
#define __arch_x86_MSR_K8_INT_PENDING_MSG				0xc0010055
/* C1E active bits in int pending message */
#define __arch_x86_MSR_K8_INTP_C1E_ACTIVE_MASK		0x18000000
#define __arch_x86_MSR_K8_TSEG_ADDR						0xc0010112
#define __arch_x86_MSR_K8_TSEG_MASK						0xc0010113
#define __arch_x86_MSR_K8_MTRRFIXRANGE_DRAM_ENABLE	0x00040000 /* MtrrFixDramEn bit    */
#define __arch_x86_MSR_K8_MTRRFIXRANGE_DRAM_MODIFY	0x00080000 /* MtrrFixDramModEn bit */
#define __arch_x86_MSR_K8_MTRR_RDMEM_WRMEM_MASK		0x18181818 /* Mask: RdMem|WrMem    */

/* K7 MSRs */
#define __arch_x86_MSR_K7_EVNTSEL0			0xc0010000
#define __arch_x86_MSR_K7_PERFCTR0			0xc0010004
#define __arch_x86_MSR_K7_EVNTSEL1			0xc0010001
#define __arch_x86_MSR_K7_PERFCTR1			0xc0010005
#define __arch_x86_MSR_K7_EVNTSEL2			0xc0010002
#define __arch_x86_MSR_K7_PERFCTR2			0xc0010006
#define __arch_x86_MSR_K7_EVNTSEL3			0xc0010003
#define __arch_x86_MSR_K7_PERFCTR3			0xc0010007
#define __arch_x86_MSR_K7_CLK_CTL			0xc001001b
#define __arch_x86_MSR_K7_HWCR				0xc0010015
#define __arch_x86_MSR_K7_HWCR_SMMLOCK_BIT		0
#define __arch_x86_MSR_K7_HWCR_SMMLOCK		BIT_ULL(__arch_x86_MSR_K7_HWCR_SMMLOCK_BIT)
#define __arch_x86_MSR_K7_FID_VID_CTL		0xc0010041
#define __arch_x86_MSR_K7_FID_VID_STATUS	0xc0010042

/* K6 MSRs */
#define __arch_x86_MSR_K6_WHCR			0xc0000082
#define __arch_x86_MSR_K6_UWCCR			0xc0000085
#define __arch_x86_MSR_K6_EPMR			0xc0000086
#define __arch_x86_MSR_K6_PSOR			0xc0000087
#define __arch_x86_MSR_K6_PFIR			0xc0000088

/* Centaur-Hauls/IDT defined MSRs. */
#define __arch_x86_MSR_IDT_FCR1			0x00000107
#define __arch_x86_MSR_IDT_FCR2			0x00000108
#define __arch_x86_MSR_IDT_FCR3			0x00000109
#define __arch_x86_MSR_IDT_FCR4			0x0000010a

#define __arch_x86_MSR_IDT_MCR0			0x00000110
#define __arch_x86_MSR_IDT_MCR1			0x00000111
#define __arch_x86_MSR_IDT_MCR2			0x00000112
#define __arch_x86_MSR_IDT_MCR3			0x00000113
#define __arch_x86_MSR_IDT_MCR4			0x00000114
#define __arch_x86_MSR_IDT_MCR5			0x00000115
#define __arch_x86_MSR_IDT_MCR6			0x00000116
#define __arch_x86_MSR_IDT_MCR7			0x00000117
#define __arch_x86_MSR_IDT_MCR_CTRL		0x00000120

/* VIA Cyrix defined MSRs*/
#define __arch_x86_MSR_VIA_FCR			0x00001107
#define __arch_x86_MSR_VIA_LONGHAUL		0x0000110a
#define __arch_x86_MSR_VIA_RNG			0x0000110b
#define __arch_x86_MSR_VIA_BCR2			0x00001147

/* Transmeta defined MSRs */
#define __arch_x86_MSR_TMTA_LONGRUN_CTRL		0x80868010
#define __arch_x86_MSR_TMTA_LONGRUN_FLAGS		0x80868011
#define __arch_x86_MSR_TMTA_LRTI_READOUT		0x80868018
#define __arch_x86_MSR_TMTA_LRTI_VOLT_MHZ		0x8086801a

/* Intel defined MSRs. */
#define __arch_x86_MSR_IA32_P5_MC_ADDR			0x00000000
#define __arch_x86_MSR_IA32_P5_MC_TYPE			0x00000001
#define __arch_x86_MSR_IA32_TSC					0x00000010
#define __arch_x86_MSR_IA32_PLATFORM_ID		0x00000017
#define __arch_x86_MSR_IA32_EBL_CR_POWERON	0x0000002a
#define __arch_x86_MSR_EBC_FREQUENCY_ID		0x0000002c
#define __arch_x86_MSR_SMI_COUNT					0x00000034
#define __arch_x86_MSR_IA32_FEATURE_CONTROL	0x0000003a
#define __arch_x86_MSR_IA32_TSC_ADJUST			0x0000003b
#define __arch_x86_MSR_IA32_BNDCFGS				0x00000d90

#define __arch_x86_MSR_IA32_BNDCFGS_RSVD		0x00000ffc

#define __arch_x86_MSR_IA32_XSS					0x00000da0

#define __x86_FEATURE_CONTROL_LOCKED							(1 << 0)
#define __x86_FEATURE_CONTROL_VMXON_ENABLED_INSIDE_SMX	(1 << 1)
#define __x86_FEATURE_CONTROL_VMXON_ENABLED_OUTSIDE_SMX	(1 << 2)
#define __x86_FEATURE_CONTROL_LMCE								(1 << 20)

/*
 * APIC MSRs.
 */
#define __arch_x86_MSR_IA32_APICBASE			0x0000001b
#define __arch_x86_MSR_IA32_APICBASE_BSP		(1 << 8)
#define __arch_x86_MSR_IA32_APICBASE_ENABLE	(1 << 11)
#define __arch_x86_MSR_IA32_APICBASE_BASE		(0xfffff << 12)

/*
 * X2APIC MSRs.
 */
#define __arch_x86_MSR_IA32_x2APIC_BASE			0x0800
#define __arch_x86_MSR_IA32_x2APIC_ID				0x0802
#define __arch_x86_MSR_IA32_x2APIC_VERSION		0x0803
#define __arch_x86_MSR_IA32_x2APIC_TPR				0x0808
#define __arch_x86_MSR_IA32_x2APIC_EOI				0x080b
#define __arch_x86_MSR_IA32_x2APIC_LDR				0x080d
#define __arch_x86_MSR_IA32_x2APIC_SVR				0x080f
#define __arch_x86_MSR_IA32_x2APIC_ISR0			0x0810
#define __arch_x86_MSR_IA32_x2APIC_ISR1			0x0811
#define __arch_x86_MSR_IA32_x2APIC_ISR2			0x0812
#define __arch_x86_MSR_IA32_x2APIC_ISR3			0x0813
#define __arch_x86_MSR_IA32_x2APIC_ISR4			0x0814
#define __arch_x86_MSR_IA32_x2APIC_ISR5			0x0815
#define __arch_x86_MSR_IA32_x2APIC_ISR6			0x0816
#define __arch_x86_MSR_IA32_x2APIC_ISR7			0x0817
#define __arch_x86_MSR_IA32_x2APIC_TMR0			0x0818
#define __arch_x86_MSR_IA32_x2APIC_IRR0			0x0820
#define __arch_x86_MSR_IA32_x2APIC_ESR				0x0828
#define __arch_x86_MSR_IA32_x2APIC_LVT_CMCI		0x082F
#define __arch_x86_MSR_IA32_x2APIC_ICR				0x0830
#define __arch_x86_MSR_IA32_x2APIC_LVT_TIMER		0x0832
#define __arch_x86_MSR_IA32_x2APIC_LVT_THERMAL	0x0833
#define __arch_x86_MSR_IA32_x2APIC_LVT_PCINT		0x0834
#define __arch_x86_MSR_IA32_x2APIC_LVT_LINT0		0x0835
#define __arch_x86_MSR_IA32_x2APIC_LVT_LINT1		0x0836
#define __arch_x86_MSR_IA32_x2APIC_LVT_ERROR		0x0837
#define __arch_x86_MSR_IA32_x2APIC_ICR_TIMER		0x0838
#define __arch_x86_MSR_IA32_x2APIC_CCR_TIMER		0x0839
#define __arch_x86_MSR_IA32_x2APIC_DCR_TIMER		0x083e
#define __arch_x86_MSR_IA32_x2APIC_SELF_IPI		0x083f

#define __arch_x86_MSR_IA32_TSCDEADLINE		0x000006e0

#define __arch_x86_MSR_IA32_UCODE_WRITE		0x00000079
#define __arch_x86_MSR_IA32_UCODE_REV			0x0000008b

#define __arch_x86_MSR_IA32_SMM_MONITOR_CTL	0x0000009b
#define __arch_x86_MSR_IA32_SMBASE				0x0000009e

#define __arch_x86_MSR_IA32_PERF_STATUS		0x00000198
#define __arch_x86_MSR_IA32_PERF_CTL			0x00000199
#define __x86_INTEL_PERF_CTL_MASK				0xffff
#define __arch_x86_MSR_AMD_PSTATE_DEF_BASE	0xc0010064
#define __arch_x86_MSR_AMD_PERF_STATUS			0xc0010063
#define __arch_x86_MSR_AMD_PERF_CTL				0xc0010062

#define __arch_x86_MSR_IA32_MPERF			0x000000e7
#define __arch_x86_MSR_IA32_APERF			0x000000e8

#define __arch_x86_MSR_IA32_THERM_CONTROL		0x0000019a
#define __arch_x86_MSR_IA32_THERM_INTERRUPT	0x0000019b

#define __x86_THERM_INT_HIGH_ENABLE		(1 << 0)
#define __x86_THERM_INT_LOW_ENABLE		(1 << 1)
#define __x86_THERM_INT_PLN_ENABLE		(1 << 24)

#define __arch_x86_MSR_IA32_THERM_STATUS		0x0000019c

#define __x86_THERM_STATUS_PROCHOT		(1 << 0)
#define __x86_THERM_STATUS_POWER_LIMIT	(1 << 10)

#define __arch_x86_MSR_THERM2_CTL			0x0000019d

#define __arch_x86_MSR_THERM2_CTL_TM_SELECT	(1ULL << 16)

#define __arch_x86_MSR_IA32_MISC_ENABLE		0x000001a0
#define __arch_x86_IA32_MISC_FAST_STRS_EN		(1ULL << 0)		/* Fast-Strings Enable */
#define __arch_x86_IA32_MISC_ATCC_EN			(1ULL << 3)		/* Automatic Thermal Control Circuit (ATCC) Enable */
#define __arch_x86_IA32_MISC_PERFMON_EN		(1ULL << 7)		/* Performance Monitoring Available */
#define __arch_x86_IA32_MISC_BTS_UNAVAIL		(1ULL << 11)	/* Branch Trace Storage Unavailable (RO) */
#define __arch_x86_IA32_MISC_PEBS_UNAVAIL		(1ULL << 12)	/* Processor Event Based Sampling (PEBS) */
#define __arch_x86_IA32_MISC_EIST_EN			(1ULL << 16)	/* Enhanced Intel SpeedStep Technology (EIST) */
#define __arch_x86_IA32_MISC_MONITOR_FSM_EN	(1ULL << 18)	/* MONITOR FSM */
#define __arch_x86_IA32_MISC_LIMIT_CPUID		(1ULL << 22)	/* Limit CPUID Maxval */
#define __arch_x86_IA32_MISC_XTPR_DIS			(1ULL << 23)	/* xTPR Message Disable */
#define __arch_x86_IA32_MISC_XD_DIS				(1ULL << 34)	/* XD Bit Disable */

#define __arch_x86_MSR_IA32_TEMPERATURE_TARGET	0x000001a2

#define __arch_x86_MSR_MISC_FEATURE_CONTROL	0x000001a4
#define __arch_x86_MSR_MISC_PWR_MGMT			0x000001aa

#define __arch_x86_MSR_IA32_ENERGY_PERF_BIAS					0x000001b0
#define __arch_x86_ENERGY_PERF_BIAS_PERFORMANCE				0
#define __arch_x86_ENERGY_PERF_BIAS_BALANCE_PERFORMANCE	4
#define __arch_x86_ENERGY_PERF_BIAS_NORMAL					6
#define __arch_x86_ENERGY_PERF_BIAS_BALANCE_POWERSAVE		8
#define __arch_x86_ENERGY_PERF_BIAS_POWERSAVE				15

#define __arch_x86_MSR_IA32_PACKAGE_THERM_STATUS		0x000001b1

#define __x86_PACKAGE_THERM_STATUS_PROCHOT		(1 << 0)
#define __x86_PACKAGE_THERM_STATUS_POWER_LIMIT	(1 << 10)

#define __arch_x86_MSR_IA32_PACKAGE_THERM_INTERRUPT	0x000001b2

#define __x86_PACKAGE_THERM_INT_HIGH_ENABLE		(1 << 0)
#define __x86_PACKAGE_THERM_INT_LOW_ENABLE		(1 << 1)
#define __x86_PACKAGE_THERM_INT_PLN_ENABLE		(1 << 24)

/* Thermal Thresholds Support */
#define __x86_THERM_INT_THRESHOLD0_ENABLE    (1 << 15)
#define __x86_THERM_SHIFT_THRESHOLD0        	8
#define __x86_THERM_MASK_THRESHOLD0          (0x7f << THERM_SHIFT_THRESHOLD0)
#define __x86_THERM_INT_THRESHOLD1_ENABLE    (1 << 23)
#define __x86_THERM_SHIFT_THRESHOLD1        	16
#define __x86_THERM_MASK_THRESHOLD1          (0x7f << THERM_SHIFT_THRESHOLD1)
#define __x86_THERM_STATUS_THRESHOLD0        (1 << 6)
#define __x86_THERM_LOG_THRESHOLD0           (1 << 7)
#define __x86_THERM_STATUS_THRESHOLD1        (1 << 8)
#define __x86_THERM_LOG_THRESHOLD1           (1 << 9)

/* MISC_ENABLE bits: architectural */
#define __arch_x86_MSR_IA32_MISC_ENABLE_FAST_STRING_BIT			0
#define __arch_x86_MSR_IA32_MISC_ENABLE_FAST_STRING				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_FAST_STRING_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_TCC_BIT						1
#define __arch_x86_MSR_IA32_MISC_ENABLE_TCC							(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_TCC_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_EMON_BIT					7
#define __arch_x86_MSR_IA32_MISC_ENABLE_EMON							(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_EMON_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_BTS_UNAVAIL_BIT			11
#define __arch_x86_MSR_IA32_MISC_ENABLE_BTS_UNAVAIL				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_BTS_UNAVAIL_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_PEBS_UNAVAIL_BIT			12
#define __arch_x86_MSR_IA32_MISC_ENABLE_PEBS_UNAVAIL				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_PEBS_UNAVAIL_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_ENHANCED_SPEEDSTEP_BIT	16
#define __arch_x86_MSR_IA32_MISC_ENABLE_ENHANCED_SPEEDSTEP		(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_ENHANCED_SPEEDSTEP_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_MWAIT_BIT					18
#define __arch_x86_MSR_IA32_MISC_ENABLE_MWAIT						(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_MWAIT_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_LIMIT_CPUID_BIT			22
#define __arch_x86_MSR_IA32_MISC_ENABLE_LIMIT_CPUID				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_LIMIT_CPUID_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_XTPR_DISABLE_BIT			23
#define __arch_x86_MSR_IA32_MISC_ENABLE_XTPR_DISABLE				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_XTPR_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_XD_DISABLE_BIT			34
#define __arch_x86_MSR_IA32_MISC_ENABLE_XD_DISABLE					(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_XD_DISABLE_BIT)

/* MISC_ENABLE bits: model-specific, meaning may vary from core to core */
#define __arch_x86_MSR_IA32_MISC_ENABLE_X87_COMPAT_BIT			2
#define __arch_x86_MSR_IA32_MISC_ENABLE_X87_COMPAT					(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_X87_COMPAT_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_TM1_BIT						3
#define __arch_x86_MSR_IA32_MISC_ENABLE_TM1							(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_TM1_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_SPLIT_LOCK_DISABLE_BIT	4
#define __arch_x86_MSR_IA32_MISC_ENABLE_SPLIT_LOCK_DISABLE		(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_SPLIT_LOCK_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_L3CACHE_DISABLE_BIT		6
#define __arch_x86_MSR_IA32_MISC_ENABLE_L3CACHE_DISABLE			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_L3CACHE_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_SUPPRESS_LOCK_BIT		8
#define __arch_x86_MSR_IA32_MISC_ENABLE_SUPPRESS_LOCK				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_SUPPRESS_LOCK_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_PREFETCH_DISABLE_BIT	9
#define __arch_x86_MSR_IA32_MISC_ENABLE_PREFETCH_DISABLE			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_PREFETCH_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_FERR_BIT					10
#define __arch_x86_MSR_IA32_MISC_ENABLE_FERR							(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_FERR_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_FERR_MULTIPLEX_BIT		10
#define __arch_x86_MSR_IA32_MISC_ENABLE_FERR_MULTIPLEX			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_FERR_MULTIPLEX_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_TM2_BIT						13
#define __arch_x86_MSR_IA32_MISC_ENABLE_TM2							(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_TM2_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_ADJ_PREF_DISABLE_BIT	19
#define __arch_x86_MSR_IA32_MISC_ENABLE_ADJ_PREF_DISABLE			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_ADJ_PREF_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_SPEEDSTEP_LOCK_BIT		20
#define __arch_x86_MSR_IA32_MISC_ENABLE_SPEEDSTEP_LOCK			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_SPEEDSTEP_LOCK_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_L1D_CONTEXT_BIT			24
#define __arch_x86_MSR_IA32_MISC_ENABLE_L1D_CONTEXT				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_L1D_CONTEXT_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_DCU_PREF_DISABLE_BIT	37
#define __arch_x86_MSR_IA32_MISC_ENABLE_DCU_PREF_DISABLE			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_DCU_PREF_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_TURBO_DISABLE_BIT		38
#define __arch_x86_MSR_IA32_MISC_ENABLE_TURBO_DISABLE				(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_TURBO_DISABLE_BIT)
#define __arch_x86_MSR_IA32_MISC_ENABLE_IP_PREF_DISABLE_BIT		39
#define __arch_x86_MSR_IA32_MISC_ENABLE_IP_PREF_DISABLE			(1ULL << __arch_x86_MSR_IA32_MISC_ENABLE_IP_PREF_DISABLE_BIT)

/* MISC_FEATURES_ENABLES non-architectural features */
#define __arch_x86_MSR_MISC_FEATURES_ENABLES	0x00000140

#define __arch_x86_MSR_MISC_FEATURES_ENABLES_CPUID_FAULT_BIT	0
#define __arch_x86_MSR_MISC_FEATURES_ENABLES_CPUID_FAULT			BIT_ULL(__arch_x86_MSR_MISC_FEATURES_ENABLES_CPUID_FAULT_BIT)
#define __arch_x86_MSR_MISC_FEATURES_ENABLES_RING3MWAIT_BIT		1

#define __arch_x86_MSR_IA32_TSC_DEADLINE		0x000006E0

/* P4/Xeon+ specific */
#define __arch_x86_MSR_IA32_MCG_EAX			0x00000180
#define __arch_x86_MSR_IA32_MCG_EBX			0x00000181
#define __arch_x86_MSR_IA32_MCG_ECX			0x00000182
#define __arch_x86_MSR_IA32_MCG_EDX			0x00000183
#define __arch_x86_MSR_IA32_MCG_ESI			0x00000184
#define __arch_x86_MSR_IA32_MCG_EDI			0x00000185
#define __arch_x86_MSR_IA32_MCG_EBP			0x00000186
#define __arch_x86_MSR_IA32_MCG_ESP			0x00000187
#define __arch_x86_MSR_IA32_MCG_EFLAGS		0x00000188
#define __arch_x86_MSR_IA32_MCG_EIP			0x00000189
#define __arch_x86_MSR_IA32_MCG_RESERVED	0x0000018a

/* Pentium IV performance counter MSRs */
#define __arch_x86_MSR_P4_BPU_PERFCTR0			0x00000300
#define __arch_x86_MSR_P4_BPU_PERFCTR1			0x00000301
#define __arch_x86_MSR_P4_BPU_PERFCTR2			0x00000302
#define __arch_x86_MSR_P4_BPU_PERFCTR3			0x00000303
#define __arch_x86_MSR_P4_MS_PERFCTR0			0x00000304
#define __arch_x86_MSR_P4_MS_PERFCTR1			0x00000305
#define __arch_x86_MSR_P4_MS_PERFCTR2			0x00000306
#define __arch_x86_MSR_P4_MS_PERFCTR3			0x00000307
#define __arch_x86_MSR_P4_FLAME_PERFCTR		0x00000308
#define __arch_x86_MSR_P4_FLAME_PERFCTR1		0x00000309
#define __arch_x86_MSR_P4_FLAME_PERFCTR2		0x0000030a
#define __arch_x86_MSR_P4_FLAME_PERFCTR3		0x0000030b
#define __arch_x86_MSR_P4_IQ_PERFCTR0			0x0000030c
#define __arch_x86_MSR_P4_IQ_PERFCTR1			0x0000030d
#define __arch_x86_MSR_P4_IQ_PERFCTR2			0x0000030e
#define __arch_x86_MSR_P4_IQ_PERFCTR3			0x0000030f
#define __arch_x86_MSR_P4_IQ_PERFCTR4			0x00000310
#define __arch_x86_MSR_P4_IQ_PERFCTR5			0x00000311
#define __arch_x86_MSR_P4_BPU_CCCR0				0x00000360
#define __arch_x86_MSR_P4_BPU_CCCR1				0x00000361
#define __arch_x86_MSR_P4_BPU_CCCR2				0x00000362
#define __arch_x86_MSR_P4_BPU_CCCR3				0x00000363
#define __arch_x86_MSR_P4_MS_CCCR0				0x00000364
#define __arch_x86_MSR_P4_MS_CCCR1				0x00000365
#define __arch_x86_MSR_P4_MS_CCCR2				0x00000366
#define __arch_x86_MSR_P4_MS_CCCR3				0x00000367
#define __arch_x86_MSR_P4_FLAME_CCCR0			0x00000368
#define __arch_x86_MSR_P4_FLAME_CCCR1			0x00000369
#define __arch_x86_MSR_P4_FLAME_CCCR2			0x0000036a
#define __arch_x86_MSR_P4_FLAME_CCCR3			0x0000036b
#define __arch_x86_MSR_P4_IQ_CCCR0				0x0000036c
#define __arch_x86_MSR_P4_IQ_CCCR1				0x0000036d
#define __arch_x86_MSR_P4_IQ_CCCR2				0x0000036e
#define __arch_x86_MSR_P4_IQ_CCCR3				0x0000036f
#define __arch_x86_MSR_P4_IQ_CCCR4				0x00000370
#define __arch_x86_MSR_P4_IQ_CCCR5				0x00000371
#define __arch_x86_MSR_P4_ALF_ESCR0				0x000003ca
#define __arch_x86_MSR_P4_ALF_ESCR1				0x000003cb
#define __arch_x86_MSR_P4_BPU_ESCR0				0x000003b2
#define __arch_x86_MSR_P4_BPU_ESCR1				0x000003b3
#define __arch_x86_MSR_P4_BSU_ESCR0				0x000003a0
#define __arch_x86_MSR_P4_BSU_ESCR1				0x000003a1
#define __arch_x86_MSR_P4_CRU_ESCR0				0x000003b8
#define __arch_x86_MSR_P4_CRU_ESCR1				0x000003b9
#define __arch_x86_MSR_P4_CRU_ESCR2				0x000003cc
#define __arch_x86_MSR_P4_CRU_ESCR3				0x000003cd
#define __arch_x86_MSR_P4_CRU_ESCR4				0x000003e0
#define __arch_x86_MSR_P4_CRU_ESCR5				0x000003e1
#define __arch_x86_MSR_P4_DAC_ESCR0				0x000003a8
#define __arch_x86_MSR_P4_DAC_ESCR1				0x000003a9
#define __arch_x86_MSR_P4_FIRM_ESCR0			0x000003a4
#define __arch_x86_MSR_P4_FIRM_ESCR1			0x000003a5
#define __arch_x86_MSR_P4_FLAME_ESCR0			0x000003a6
#define __arch_x86_MSR_P4_FLAME_ESCR1			0x000003a7
#define __arch_x86_MSR_P4_FSB_ESCR0				0x000003a2
#define __arch_x86_MSR_P4_FSB_ESCR1				0x000003a3
#define __arch_x86_MSR_P4_IQ_ESCR0				0x000003ba
#define __arch_x86_MSR_P4_IQ_ESCR1				0x000003bb
#define __arch_x86_MSR_P4_IS_ESCR0				0x000003b4
#define __arch_x86_MSR_P4_IS_ESCR1				0x000003b5
#define __arch_x86_MSR_P4_ITLB_ESCR0			0x000003b6
#define __arch_x86_MSR_P4_ITLB_ESCR1			0x000003b7
#define __arch_x86_MSR_P4_IX_ESCR0				0x000003c8
#define __arch_x86_MSR_P4_IX_ESCR1				0x000003c9
#define __arch_x86_MSR_P4_MOB_ESCR0				0x000003aa
#define __arch_x86_MSR_P4_MOB_ESCR1				0x000003ab
#define __arch_x86_MSR_P4_MS_ESCR0				0x000003c0
#define __arch_x86_MSR_P4_MS_ESCR1				0x000003c1
#define __arch_x86_MSR_P4_PMH_ESCR0				0x000003ac
#define __arch_x86_MSR_P4_PMH_ESCR1				0x000003ad
#define __arch_x86_MSR_P4_RAT_ESCR0				0x000003bc
#define __arch_x86_MSR_P4_RAT_ESCR1				0x000003bd
#define __arch_x86_MSR_P4_SAAT_ESCR0			0x000003ae
#define __arch_x86_MSR_P4_SAAT_ESCR1			0x000003af
#define __arch_x86_MSR_P4_SSU_ESCR0				0x000003be
#define __arch_x86_MSR_P4_SSU_ESCR1				0x000003bf

#define __arch_x86_MSR_P4_TBPU_ESCR0	0x000003c2
#define __arch_x86_MSR_P4_TBPU_ESCR1	0x000003c3
#define __arch_x86_MSR_P4_TC_ESCR0		0x000003c4
#define __arch_x86_MSR_P4_TC_ESCR1		0x000003c5
#define __arch_x86_MSR_P4_U2L_ESCR0		0x000003b0
#define __arch_x86_MSR_P4_U2L_ESCR1		0x000003b1

#define __arch_x86_MSR_P4_PEBS_MATRIX_VERT		0x000003f2

/* Intel Core-based CPU performance counters */
#define __arch_x86_MSR_CORE_PERF_FIXED_CTR0			0x00000309
#define __arch_x86_MSR_CORE_PERF_FIXED_CTR1			0x0000030a
#define __arch_x86_MSR_CORE_PERF_FIXED_CTR2			0x0000030b
#define __arch_x86_MSR_CORE_PERF_FIXED_CTR_CTRL		0x0000038d
#define __arch_x86_MSR_CORE_PERF_GLOBAL_STATUS		0x0000038e
#define __arch_x86_MSR_CORE_PERF_GLOBAL_CTRL			0x0000038f
#define __arch_x86_MSR_CORE_PERF_GLOBAL_OVF_CTRL	0x00000390

/* Geode defined MSRs */
#define __arch_x86_MSR_GEODE_BUSCONT_CONF0			0x00001900

/* Intel VT MSRs */
#define __arch_x86_MSR_IA32_VMX_BASIC						0x00000480
#define __arch_x86_MSR_IA32_VMX_PINBASED_CTLS			0x00000481
#define __arch_x86_MSR_IA32_VMX_PROCBASED_CTLS			0x00000482
#define __arch_x86_MSR_IA32_VMX_EXIT_CTLS					0x00000483
#define __arch_x86_MSR_IA32_VMX_ENTRY_CTLS				0x00000484
#define __arch_x86_MSR_IA32_VMX_MISC						0x00000485
#define __arch_x86_MSR_IA32_VMX_CR0_FIXED0				0x00000486
#define __arch_x86_MSR_IA32_VMX_CR0_FIXED1				0x00000487
#define __arch_x86_MSR_IA32_VMX_CR4_FIXED0				0x00000488
#define __arch_x86_MSR_IA32_VMX_CR4_FIXED1				0x00000489
#define __arch_x86_MSR_IA32_VMX_VMCS_ENUM					0x0000048a
#define __arch_x86_MSR_IA32_VMX_PROCBASED_CTLS2			0x0000048b
#define __arch_x86_MSR_IA32_VMX_EPT_VPID_CAP				0x0000048c
#define __arch_x86_MSR_IA32_VMX_TRUE_PINBASED_CTLS		0x0000048d
#define __arch_x86_MSR_IA32_VMX_TRUE_PROCBASED_CTLS	0x0000048e
#define __arch_x86_MSR_IA32_VMX_TRUE_EXIT_CTLS			0x0000048f
#define __arch_x86_MSR_IA32_VMX_TRUE_ENTRY_CTLS			0x00000490
#define __arch_x86_MSR_IA32_VMX_VMFUNC						0x00000491

/* VMX_BASIC bits and bitmasks */
#define __x86_VMX_BASIC_VMCS_SIZE_SHIFT	32
#define __x86_VMX_BASIC_TRUE_CTLS			(1ULL << 55)
#define __x86_VMX_BASIC_64						0x0001000000000000LLU
#define __x86_VMX_BASIC_MEM_TYPE_SHIFT		50
#define __x86_VMX_BASIC_MEM_TYPE_MASK		0x003c000000000000LLU
#define __x86_VMX_BASIC_MEM_TYPE_WB			6LLU
#define __x86_VMX_BASIC_INOUT					0x0040000000000000LLU

/* __arch_x86_MSR_IA32_VMX_MISC bits */
#define __arch_x86_MSR_IA32_VMX_MISC_VMWRITE_SHADOW_RO_FIELDS (1ULL << 29)
#define __arch_x86_MSR_IA32_VMX_MISC_PREEMPTION_TIMER_SCALE   0x1f
/* AMD-V MSRs */

#define __arch_x86_MSR_VM_CR					0xc0010114
#define __arch_x86_MSR_VM_IGNNE				0xc0010115
#define __arch_x86_MSR_VM_HSAVE_PA			0xc0010117

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MSR_H__ */

