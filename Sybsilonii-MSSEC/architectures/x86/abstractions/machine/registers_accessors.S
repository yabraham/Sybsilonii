
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    registers_accessors.S                                                           **
 **  Description: Access routines that read from and write into machine registers such as the     **
 **               purpose registers (GPRs) and model-specific registers (MSRs).                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/registers_accessors.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * extern unsigned long __arch_x86_read_instruction_pointer (void);
 */
	.globl __arch_x86_read_instruction_pointer
	.type	__arch_x86_read_instruction_pointer, @function
__arch_x86_read_instruction_pointer:
	mov	(%reg_sp), %reg_ax
	ret
	.size __arch_x86_read_instruction_pointer, . - __arch_x86_read_instruction_pointer

/*
 * _______________________________________________________________________________________________________
 * POPF pops a doubleword (POPFD) from the top of the stack (if the current operand-size attribute is 32)
 * and stores the value in the EFLAGS register, or pops a word from the top of the stack (if the
 * operand-size attribute is 16) and stores it in the lower 16 bits of the EFLAGS register (that is,
 * the FLAGS register). These instructions reverse the operation of the PUSHF/PUSHFD instructions.
 */

/*
 * extern unsigned long __arch_x86_read_flags_register (void);
 */
	.globl __arch_x86_read_flags_register
	.type	__arch_x86_read_flags_register, @function
__arch_x86_read_flags_register:
	pushf
	pop	%reg_ax
	ret
	.size __arch_x86_read_flags_register, . - __arch_x86_read_flags_register

/*
 * __________________________________________________________________________________________________
 * PUSHF decrements the stack pointer by 4 (if the current operand-size attribute is 32) and pushes
 * the entire contents of the EFLAGS register onto the stack, or decrements the stack pointer by 2
 * (if the operand-size attribute is 16) and pushes the lower 16 bits of the EFLAGS register (that is,
 * the FLAGS register) onto the stack. These instructions reverse the operation of the POPF/POPFD
 * instructions.
 */

/*
 * extern unsigned long __arch_x86_write_flags_register (unsigned long flags);
 */
	.globl __arch_x86_write_flags_register
	.type	__arch_x86_write_flags_register, @function
__arch_x86_write_flags:
	mov	%reg_di, %reg_ax
	push	%reg_ax
	popf
	ret
	.size __arch_x86_write_flags, . - __arch_x86_write_flags

/*
 * extern unsigned long __arch_x86_read_gpr_ax (void);
 */
	.globl __arch_x86_read_gpr_ax
	.type	__arch_x86_read_gpr_ax, @function
__arch_x86_read_gpr_ax:
	ret
	.size __arch_x86_read_gpr_ax, . - __arch_x86_read_gpr_ax

/*
 * extern unsigned long __arch_x86_read_gpr_bx (void);
 */
	.globl __arch_x86_read_gpr_bx
	.type	__arch_x86_read_gpr_bx, @function
__arch_x86_read_gpr_bx:
	mov	%reg_bx, %reg_ax
	ret
	.size __arch_x86_read_gpr_bx, . - __arch_x86_read_gpr_bx

/*
 * extern unsigned long __arch_x86_read_gpr_cx (void);
 */
	.globl __arch_x86_read_gpr_cx
	.type	__arch_x86_read_gpr_cx, @function
__arch_x86_read_gpr_cx:
	mov	%reg_cx, %reg_ax
	ret
	.size __arch_x86_read_gpr_cx, . - __arch_x86_read_gpr_cx

/*
 * extern unsigned long __arch_x86_read_gpr_dx (void);
 */
	.globl __arch_x86_read_gpr_dx
	.type	__arch_x86_read_gpr_dx, @function
__arch_x86_read_gpr_dx:
	mov	%reg_dx, %reg_ax
	ret
	.size __arch_x86_read_gpr_dx, . - __arch_x86_read_gpr_dx

/*
 * extern unsigned long __arch_x86_read_sp (void);
 */
	.globl __arch_x86_read_sp
	.type	__arch_x86_read_sp, @function
__arch_x86_read_sp:
	mov	%reg_sp, %reg_ax
	/* Take into account the return address pushed to the
	 * stack by the call instruction. */
#ifdef __x86_64__
	add	$8, %reg_ax
#else /* __i386__ */
	add	$4, %reg_ax
#endif /* __x86_64__ */
	ret
	.size __arch_x86_read_sp, . - __arch_x86_read_sp

/*
 * extern unsigned long __arch_x86_read_bp (void);
 */
	.globl __arch_x86_read_bp
	.type	__arch_x86_read_bp, @function
__arch_x86_read_bp:
	mov	%reg_bp, %reg_ax
	ret
	.size __arch_x86_read_bp, . - __arch_x86_read_bp

/*
* extern unsigned long __arch_x86_write_sp (void* sp);
*/
  .globl __arch_x86_write_sp
  .type	__arch_x86_write_sp, @function
__arch_x86_write_sp:
	mov	%reg_sp, %reg_ax
	mov	%reg_di, %reg_sp
	ret
	.size __arch_x86_write_sp, . - __arch_x86_write_sp

/*
* extern unsigned long __arch_x86_write_bp (void* bp);
*/
  .globl __arch_x86_write_bp
  .type	__arch_x86_write_bp, @function
__arch_x86_write_bp:
	mov	%reg_bp, %reg_ax
	mov	%reg_di, %reg_bp
	ret
	.size __arch_x86_write_bp, . - __arch_x86_write_bp

/*
 * extern unsigned long __arch_x86_read_segment_cs (void);
 */
	.globl __arch_x86_read_segment_cs
	.type	__arch_x86_read_segment_cs, @function
__arch_x86_read_segment_cs:
	mov	%reg_cs, %reg_ax
	ret
	.size __arch_x86_read_segment_cs, . - __arch_x86_read_segment_cs

/*
 * extern unsigned long __arch_x86_read_segment_ss (void);
 */
	.globl __arch_x86_read_segment_ss
	.type	__arch_x86_read_segment_ss, @function
__arch_x86_read_segment_ss:
	mov	%reg_ss, %reg_ax
	ret
	.size __arch_x86_read_segment_ss, . - __arch_x86_read_segment_ss

/*
 * extern unsigned long __arch_x86_read_segment_ds (void);
 */
	.globl __arch_x86_read_segment_ds
	.type	__arch_x86_read_segment_ds, @function
__arch_x86_read_segment_ds:
	mov	%reg_ds, %reg_ax
	ret
	.size __arch_x86_read_segment_ds, . - __arch_x86_read_segment_ds

/*
 * extern unsigned long __arch_x86_read_segment_es (void);
 */
	.globl __arch_x86_read_segment_es
	.type	__arch_x86_read_segment_es, @function
__arch_x86_read_segment_es:
	mov	%reg_es, %reg_ax
	ret
	.size __arch_x86_read_segment_es, . - __arch_x86_read_segment_es

/*
 * extern unsigned long __arch_x86_read_segment_fs (void);
 */
	.globl __arch_x86_read_segment_fs
	.type	__arch_x86_read_segment_fs, @function
__arch_x86_read_segment_fs:
	mov	%reg_fs, %reg_ax
	ret
	.size __arch_x86_read_segment_fs, . - __arch_x86_read_segment_fs

/*
 * extern unsigned long __arch_x86_read_segment_gs (void);
 */
	.globl __arch_x86_read_segment_gs
	.type	__arch_x86_read_segment_gs, @function
__arch_x86_read_segment_gs:
	mov	%reg_gs, %reg_ax
	ret
	.size __arch_x86_read_segment_gs, . - __arch_x86_read_segment_gs

/*
 * __________________________________________________________________________________________________
 * RDMSR reads the contents of a 64-bit model specific register (MSR) specified in the ECX register
 * into registers EDX:EAX. (On processors that support the Intel 64 architecture, the high-order
 * 32 bits of RCX are ignored.) The EDX register is loaded with the high-order 32 bits of the MSR
 * and the EAX register is loaded with the low-order 32 bits. (On processors that support the
 * Intel 64 architecture, the high-order 32 bits of each of RAX and RDX are cleared.) If fewer
 * than 64 bits are implemented in the MSR being read, the values returned to EDX:EAX in unimplemented
 * bit locations are undefined.
 *
 * This instruction must be executed at privilege level 0 or in real-address mode; otherwise, a general
 * protection exception #GP(0) will be generated. Specifying a reserved or unimplemented MSR address in
 * ECX will also cause a general protection exception.
 *
 * The MSRs control functions for testability, execution tracing, performance-monitoring, and machine
 * check errors. Chapter 2, `Model-Specific Registers (MSRs)' of the Intel 64 and IA-32 Architectures
 * Software Developer's Manual, Volume 4, lists all the MSRs that can be read with this instruction and
 * their addresses. Note that each processor family has its own set of MSRs.
 */

/*
 * extern uint64_t __arch_x86_read_msr (unsigned long msr);
 */
	.globl __arch_x86_read_msr
	.type	__arch_x86_read_msr, @function
__arch_x86_read_msr:
/*
 * Return:
 *  %eax: the low order 32bit of the requested MSR
 *  %edx: the high order 32bit of the requested MSR
 */
	mov	%reg_di, %reg_cx
	rdmsr
#ifdef __x86_64__
	shl	$32, %rdx
	or		%rdx, %rax
#endif /* __x86_64__ */
	ret
	.size __arch_x86_read_msr, . - __arch_x86_read_msr

/*
 * _______________________________________________________________________________________________________
 * WRMSR writes the contents of registers EDX:EAX into the 64-bit model specific register (MSR) specified
 * in the ECX register. (On processors that support the Intel 64 architecture, the high-order 32 bits
 * of RCX are ignored.) The contents of the EDX register are copied to high-order 32 bits of the
 * selected MSR and the contents of the EAX register are copied to low-order 32 bits of the MSR. (On
 * processors that support the Intel 64 architecture, the high-order 32 bits of each of RAX and RDX
 * are ignored.) Undefined or reserved bits in an MSR should be set to values previously read.
 *
 * This instruction must be executed at privilege level 0 or in real-address mode; otherwise, a general
 * protection exception #GP(0) is generated. Specifying a reserved or unimplemented MSR address in ECX
 * will also cause a general protection exception. The processor will also generate a general protection
 * exception if software attempts to write to bits in a reserved MSR.
 *
 * When the WRMSR instruction is used to write to an MTRR, the TLBs are invalidated. This includes global
 * entries (see `Translation Lookaside Buffers (TLBs)' in Chapter 3 of the Intel 64 and IA-32 Architectures
 * Software Developer's Manual, Volume 3A).
 * MSRs control functions for testability, execution tracing, performance-monitoring and machine check errors.
 * Chapter 2, `Model-Specific Registers (MSRs)' of the Intel 64 and IA-32 Architectures Software Developer's
 * Manual, Volume 4, lists all MSRs that can be written.
 */

/*
 * extern void __arch_x86_write_msr (unsigned long msr, uint64_t value);
 */
	.globl __arch_x86_write_msr
	.type	__arch_x86_write_msr, @function
__arch_x86_write_msr:
/*
 * Parameters:
 *  @reg_di: the machine-specific register to write to.
 *  @reg_si: the 64bit of the value to write.
 */
	mov	%reg_di, %reg_cx
	mov	%esi, %eax
	shr	$32, %rsi
	mov	%esi, %edx
	wrmsr
	ret
	.size __arch_x86_write_msr, . - __arch_x86_write_msr

/*
 * extern void __arch_x86_write_msr2 (unsigned long msr, uint32_t low, uint32_t high);
 */
	.globl __arch_x86_write_msr2
	.type	__arch_x86_write_msr2, @function
__arch_x86_write_msr2:
/*
 * Parameters:
 *  @reg_di: the machine-specific register to write to.
 *  @reg_si: the low order 32bit of the value to write.
 *  @reg_dx: the high order 32bit of the value to write.
 */
	mov	%reg_di, %reg_cx
	mov	%reg_si, %reg_ax
	wrmsr
	ret
	.size __arch_x86_write_msr2, . - __arch_x86_write_msr2

/*
 * extern unsigned long __arch_x86_read_control_register_0/1/2/3/4/8 (void);
 */
	.globl __arch_x86_read_control_register_0
	.type	__arch_x86_read_control_register_0, @function
__arch_x86_read_control_register_0:
/*
Bit Name  Full Name             Description
 0   PE  Protected Mode Enable  If 1, system is in protected mode, else system is in real mode
 1   MP  Monitor co-processor   Controls interaction of WAIT/FWAIT instructions with TS flag in CR0
 2   EM  Emulation              If set, no x87 floating point unit present, if clear, x87 FPU present
 3   TS  Task switched          Allows saving x87 task context upon a task switch only after x87 instruction used.
 4   ET  Extension type         On the 386, it allowed to specify whether the external math coprocessor was an 80287 or 80387
 5   NE  Numeric error          Enable internal x87 floating point error reporting when set, else enables PC style x87 error detection.
 16  WP  Write protect          When set, the CPU cannot write to read-only pages when privilege level is 0
 18  AM  Alignment mask         Alignment check enabled if AM set, AC flag (in EFLAGS register) set, and privilege level is 3
 29  NW  Not-write through      Globally enables/disable write-through caching
 30  CD  Cache disable          Globally enables/disable the memory cache
 31  PG  Paging                 If 1, enable paging and use the CR3 register, else disable paging
*/
	mov	%cr0, %reg_ax
	ret
	.size __arch_x86_read_control_register_0, . - __arch_x86_read_control_register_0

	.globl __arch_x86_read_control_register_2
	.type	__arch_x86_read_control_register_2, @function
__arch_x86_read_control_register_2:
	mov	%cr2, %reg_ax
	ret
	.size __arch_x86_read_control_register_2, . - __arch_x86_read_control_register_2

	.pushsection .core.text, "ax"

	.globl __arch_x86_read_control_register_3
	.type	__arch_x86_read_control_register_3, @function
__arch_x86_read_control_register_3:
	mov	%cr3, %reg_ax
	ret
	.size __arch_x86_read_control_register_3, . - __arch_x86_read_control_register_3

	.popsection

	.globl __arch_x86_read_control_register_4
	.type	__arch_x86_read_control_register_4, @function
__arch_x86_read_control_register_4:
	mov	%cr4, %reg_ax
	ret
	.size __arch_x86_read_control_register_4, . - __arch_x86_read_control_register_4

/* CR8 is used to prioritize external interrupts and is referred to as the
 * task-priority register (TPR). */
	.globl __arch_x86_read_control_register_8
	.type	__arch_x86_read_control_register_8, @function
__arch_x86_read_control_register_8:
	REX mov	%cr8, %reg_ax
	ret
	.size __arch_x86_read_control_register_8, . - __arch_x86_read_control_register_8

/*
 * extern void __arch_x86_write_control_register_0/1/2/3/4/8 (unsigned long value);
 */
	.globl __arch_x86_write_control_register_0
	.type	__arch_x86_write_control_register_0, @function
__arch_x86_write_control_register_0:
/*
 * Parameters:
 *  @reg_di = @value: the value to write.
 */
	mov	%reg_di, %cr0
	ret
	.size __arch_x86_write_control_register_0, . - __arch_x86_write_control_register_0

	.globl __arch_x86_write_control_register_2
	.type	__arch_x86_write_control_register_2, @function
__arch_x86_write_control_register_2:
	mov	%reg_di, %cr2
	ret
	.size __arch_x86_write_control_register_2, . - __arch_x86_write_control_register_2

	.pushsection .core.text, "ax"

	.globl __arch_x86_write_control_register_3
	.type	__arch_x86_write_control_register_3, @function
__arch_x86_write_control_register_3:
	mov	%reg_di, %cr3
	/* Complete MMU page mappings load and possible TLB flushing and reloading before continuing. */
	ret
	.size __arch_x86_write_control_register_3, . - __arch_x86_write_control_register_3

	.popsection

	.globl __arch_x86_write_control_register_4
	.type	__arch_x86_write_control_register_4, @function
__arch_x86_write_control_register_4:
/*
Bit Name     Full Name                          Description
 0  VME      Virtual 8086 Mode Extensions       If set, enables support for the virtual interrupt flag (VIF) in virtual-8086 mode.
  1  PVI     Protected-mode Virtual Interrupts  If set, enables support for the virtual interrupt flag (VIF) in protected mode.
  2  TSD     Time-Stamp Disable                 If set, RDTSC instruction can only be executed when in ring 0, otherwise RDTSC can be used at any privilege level.
  3  DE      Debugging Extensions               If set, enables debug register based breaks on I/O space access
  4  PSE     Page Size Extension                If unset, page size is 4 KiB, else page size is increased to 4 MiB (if PAE is enabled or the processor is in Long Mode this bit is ignored[1]).
  5  PAE     Physical Address Extension         If set, changes page table layout to translate 32-bit virtual addresses into extended 36-bit physical addresses.
  6  MCE     Machine Check Exception            If set, enables machine check interrupts to occur.
  7  PGE     Page Global Enabled                If set, address translations (PDE or PTE records) may be shared between address spaces.
  8  PCE     Performance-Monitoring Counter enable  If set, RDPMC can be executed at any privilege level, else RDPMC can only be used in ring 0.
  9  OSFXSR  Operating system support for FXSAVE and FXRSTOR instructions  If set, enables SSE instructions and fast FPU save & restore
 10  OSXMMEXCPT  Operating System Support for Unmasked SIMD Floating-Point Exceptions  If set, enables unmasked SSE exceptions.
 13  VMXE    Virtual Machine Extensions Enable  see Intel VT-x
 14  SMXE    Safer Mode Extensions Enable  see Trusted Execution Technology (TXT)
 16  FSGSBASE  Enables the instructions RDFSBASE, RDGSBASE, WRFSBASE, and WRGSBASE.
 17  PCIDE    PCID Enable  If set, enables process-context identifiers (PCIDs).
 18  OSXSAVE  XSAVE and Processor Extended States Enable
 20  SMEP[2]  Supervisor Mode Execution Protection Enable  If set, execution of code in a higher ring generates a fault
 21  SMAP     Supervisor Mode Access Prevention Enable  If set, access of data in a higher ring generates a fault[3]
 22  PKE      Protection Key Enable  See Intel® 64 and IA-32 Architectures Software Developer’s Manual
*/
	mov	%reg_di, %cr4
	ret
	.size __arch_x86_write_control_register_4, . - __arch_x86_write_control_register_4

/* CR8 is used to prioritize external interrupts and is referred to as the
 * task-priority register (TPR). */
	.globl __arch_x86_write_control_register_8
	.type	__arch_x86_write_control_register_8, @function
__arch_x86_write_control_register_8:
	REX mov	%reg_di, %cr8
	ret
	.size __arch_x86_write_control_register_8, . - __arch_x86_write_control_register_8

/*
 * extern unsigned long __arch_x86_read_debug_register_0/1/2/3/4/6/7 (void);
 */
	.globl __arch_x86_read_debug_register_0
	.type	__arch_x86_read_debug_register_0, @function
__arch_x86_read_debug_register_0:
	mov	%dr0, %reg_ax
	ret
	.size __arch_x86_read_debug_register_0, . - __arch_x86_read_debug_register_0

	.globl __arch_x86_read_debug_register_1
	.type	__arch_x86_read_debug_register_1, @function
__arch_x86_read_debug_register_1:
	mov	%dr1, %reg_ax
	ret
	.size __arch_x86_read_debug_register_1, . - __arch_x86_read_debug_register_1

	.globl __arch_x86_read_debug_register_2
	.type	__arch_x86_read_debug_register_2, @function
__arch_x86_read_debug_register_2:
	mov	%dr2, %reg_ax
	ret
	.size __arch_x86_read_debug_register_2, . - __arch_x86_read_debug_register_2

	.globl __arch_x86_read_debug_register_3
	.type	__arch_x86_read_debug_register_3, @function
__arch_x86_read_debug_register_3:
	mov	%dr3, %reg_ax
	ret
	.size __arch_x86_read_debug_register_3, . - __arch_x86_read_debug_register_3

/* DR6 - Debug status */
	.globl __arch_x86_read_debug_register_6
	.type	__arch_x86_read_debug_register_6, @function
__arch_x86_read_debug_register_6:
	mov	%dr6, %reg_ax
	ret
	.size __arch_x86_read_debug_register_6, . - __arch_x86_read_debug_register_6

/* DR7 - Debug control */
	.globl __arch_x86_read_debug_register_7
	.type	__arch_x86_read_debug_register_7, @function
__arch_x86_read_debug_register_7:
	mov	%dr7, %reg_ax
	ret
	.size __arch_x86_read_debug_register_7, . - __arch_x86_read_debug_register_7

/*
 * extern void __arch_x86_write_debug_register_0/1/2/3/4/6/7 (unsigned long value);
 */
	.globl __arch_x86_write_debug_register_0
	.type	__arch_x86_write_debug_register_0, @function
__arch_x86_write_debug_register_0:
/*
 * Parameters:
 *  @reg_di = @value: the value to write.
 */
	mov %reg_di, %dr0
	ret
	.size __arch_x86_write_debug_register_0, . - __arch_x86_write_debug_register_0

	.globl __arch_x86_write_debug_register_1
	.type	__arch_x86_write_debug_register_1, @function
__arch_x86_write_debug_register_1:
	mov %reg_di, %dr1
	ret
	.size __arch_x86_write_debug_register_1, . - __arch_x86_write_debug_register_1

	.globl __arch_x86_write_debug_register_2
	.type	__arch_x86_write_debug_register_2, @function
__arch_x86_write_debug_register_2:
	mov %reg_di, %dr2
	ret
	.size __arch_x86_write_debug_register_2, . - __arch_x86_write_debug_register_2

	.globl __arch_x86_write_debug_register_3
	.type	__arch_x86_write_debug_register_3, @function
__arch_x86_write_debug_register_3:
	mov %reg_di, %dr3
	ret
	.size __arch_x86_write_debug_register_3, . - __arch_x86_write_debug_register_3

	.globl __arch_x86_write_debug_register_4
	.type	__arch_x86_write_debug_register_4, @function
__arch_x86_write_debug_register_4:
	mov %reg_di, %dr4
	ret
	.size __arch_x86_write_debug_register_4, . - __arch_x86_write_debug_register_4

	.globl __arch_x86_write_debug_register_6
	.type	__arch_x86_write_debug_register_6, @function
__arch_x86_write_debug_register_6:
	mov %reg_di, %dr6
	ret
	.size __arch_x86_write_debug_register_6, . - __arch_x86_write_debug_register_6

	.globl __arch_x86_write_debug_register_7
	.type	__arch_x86_write_debug_register_7, @function
__arch_x86_write_debug_register_7:
	mov %reg_di, %dr7
	ret
	.size __arch_x86_write_debug_register_7, . - __arch_x86_write_debug_register_7

/*
 * ______________________________________________________________________________________________________
 * XGETBV reads the contents of the extended control register (XCR) specified in the ECX register
 * into registers EDX:EAX. (On processors that support the Intel 64 architecture, the high-order
 * 32 bits of RCX are ignored.) The EDX register is loaded with the high-order 32 bits of the XCR
 * and the EAX register is loaded with the low-order 32 bits. (On processors that support the Intel 64
 * architecture, the high-order 32 bits of each of RAX and RDX are cleared.) If fewer than 64 bits are
 * implemented in the XCR being read, the values returned to EDX:EAX in unimplemented bit locations
 * are undefined.

/*
 * extern unsigned long __arch_x86_read_xcr (unsigned long num);
 */
	.globl __arch_x86_read_xcr
	.type	__arch_x86_read_xcr, @function
__arch_x86_read_xcr:
	mov	%reg_di, %reg_cx	/* extended control register number */
	xgetbv						/* read %{r|e}dx:%{r|e}ax */
	ret
	.size __arch_x86_read_xcr, . - __arch_x86_read_xcr

/*
 * ______________________________________________________________________________________________________
 * STMXCSR stores the contents of the MXCSR control and status register to the destination operand. The
 * destination operand is a 32-bit memory location. The reserved bits in the MXCSR register are stored as 0s.

/*
 * extern unsigned long __arch_x86_read_mxcsr (unsigned long* mxcsr);
 */
	.globl __arch_x86_read_mxcsr
	.type	__arch_x86_read_mxcsr, @function
__arch_x86_read_mxcsr:
	stmxcsr	(%reg_di)
	mov		(%reg_di), %reg_ax
	ret
	.size __arch_x86_read_mxcsr, . - __arch_x86_read_mxcsr

/*
 * _______________________________________________________________________________________________________________
 * LDMXCSR loads the source operand into the MXCSR control/status register. The source operand is a 32-bit
 * memory location.  See `MXCSR Control and Status Register' in Chapter 10, of the Intel 64 and IA-32
 * Architectures Software Developer's Manual, Volume 1, for a description of the MXCSR register and its contents.
 * The LDMXCSR instruction is typically used in conjunction with the (V)STMXCSR instruction, which stores the
 * contents of the MXCSR register in memory.

/*
 * extern void __arch_x86_write_mxcsr (const unsigned long* mxcsr);
 */
	.globl __arch_x86_write_mxcsr
	.type	__arch_x86_write_mxcsr, @function
__arch_x86_write_mxcsr:
	ldmxcsr	(%reg_di)
	ret
	.size __arch_x86_write_mxcsr, . - __arch_x86_write_mxcsr

/*
 * extern unsigned long __arch_x86_read_processor_id (void);
 */
	.globl __arch_x86_read_processor_id
	.type	__arch_x86_read_processor_id, @function
__arch_x86_read_processor_id:
	ret
	.size __arch_x86_read_processor_id, . - __arch_x86_read_processor_id

/*
 * extern unsigned long long __arch_x86_read_performance_counters (unsigned long counter);
 */
	.globl __arch_x86_read_performance_counters
	.type	__arch_x86_read_performance_counters, @function
__arch_x86_read_performance_counters:
/*
 * Parameters:
 *  @reg_di : The required counter to fetch.
 */
	mov	%reg_di, %reg_cx	/* counter register number */
	rdpmc							/* read the performance counter */
	ret
	.size __arch_x86_read_performance_counters, . - __arch_x86_read_performance_counters

/*
 * extern unsigned long __arch_x86_read_protection_keys (void);
 */
	.globl __arch_x86_read_protection_keys
	.type	__arch_x86_read_protection_keys, @function
__arch_x86_read_protection_keys:
	xor %reg_cx, %reg_cx		/* %{r|e}cx must be cleared or #GP will occur */
	rdpkru						/* read the performance counter */
	ret
	.size __arch_x86_read_protection_keys, . - __arch_x86_read_protection_keys

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
