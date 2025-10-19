
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: processor.S                                                                        **
 **  Description: CPUID returns the processor identification and feature information.             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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
#include <architecture/machine/processor.h>
#include <architecture/machine/cpuid.h>
#include <architecture/kernel/segments.h>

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
 * __________________________________________________________________________________________________________
 * HLT stops instruction execution and places the processor in a HALT state. An enabled interrupt (including
 * NMI and SMI), a debug exception, the BINIT# signal, the INIT# signal, or the RESET# signal will resume
 * execution. If an interrupt (including NMI) is used to resume execution after a HLT instruction, the
 * saved instruction pointer (CS:EIP) points to the instruction following the HLT instruction.
 * When a HLT instruction is executed on an Intel 64 or IA-32 processor supporting Intel Hyper-Threading
 * Technology, only the logical processor that executes the instruction is halted. The other logical
 * processors in the physical processor remain active, unless they are each individually halted by
 * executing a HLT instruction.
 */

/*
 * extern void __arch_x86_cpu_halt (void);
 */
	.globl __arch_x86_cpu_halt
	.type	__arch_x86_cpu_halt, @function
__arch_x86_cpu_halt:
	/* Set up a new stack frame and halt current logical processor waiting
	 * for an external interrupt (e.g. timer) to wake it up. */
	push	%reg_bp
	mov	%reg_sp, %reg_bp
	hlt
	leave
	ret
	.size __arch_x86_cpu_halt, . - __arch_x86_cpu_halt

/*
 * extern void __arch_x86_cpu_halt_enable_interrupts (void);
 */
	.globl __arch_x86_cpu_halt_enable_interrupts
	.type	__arch_x86_cpu_halt_enable_interrupts, @function
__arch_x86_cpu_halt_enable_interrupts:
	/* Set up a new stack frame and halt current logical processor waiting
	 * for an external interrupt (e.g. timer) wake it up. */
	push	%reg_bp
	mov	%reg_sp, %reg_bp
	sti
	hlt
	leave
	ret
	.size __arch_x86_cpu_halt_enable_interrupts, . - __arch_x86_cpu_halt_enable_interrupts

/*
 * extern void __arch_x86_cpu_halt_disable_interrupts (void);
 */
	.globl __arch_x86_cpu_halt_disable_interrupts
	.type	__arch_x86_cpu_halt_disable_interrupts, @function
__arch_x86_cpu_halt_disable_interrupts:
	cli
	hlt
	ret
	.size __arch_x86_cpu_halt_disable_interrupts, . - __arch_x86_cpu_halt_disable_interrupts

/*
 * extern void __arch_x86_cpu_pause (void);
 */
	.globl __arch_x86_cpu_pause
	.type	__arch_x86_cpu_pause, @function
__arch_x86_cpu_pause:
/*
 * ________________________________________________________________________________________________________________
 * The PAUSE instruction provides a hint to the processor that the code sequence is a spin-wait loop. The processor
 * uses this hint to avoid the memory order violation in most situations, which greatly improves processor
 * performance. For this reason, it is recommended that a PAUSE instruction be placed in all spin-wait loops.
 * An additional function of the PAUSE instruction is to reduce the power consumed by a processor while executing a
 * spin loop. A processor can execute a spin-wait loop extremely quickly, causing the processor to consume a lot of
 * power while it waits for the resource it is spinning on to become available. Inserting a pause instruction in a
 * spinwait loop greatly reduces the processor power consumption.
*/
	pause
	ret
	.size __arch_x86_cpu_pause, . - __arch_x86_cpu_pause

/*
 * extern unsigned long long  __arch_x86_read_timestamp_counter (void);
 */
	.globl __arch_x86_read_timestamp_counter
	.type	__arch_x86_read_timestamp_counter, @function
__arch_x86_read_timestamp_counter:
/*
 * _______________________________________________________________________________________________________________
 * RDTSC Reads the current value of the processor's time-stamp counter (a 64-bit MSR) into the EDX:EAX registers.
 * The EDX register is loaded with the high-order 32 bits of the MSR and the EAX register is loaded with the
 * low-order 32 bits.  (On processors that support the Intel 64 architecture, the high-order 32 bits of each of
 * RAX and RDX are cleared.)
 * The processor monotonically increments the time-stamp counter MSR every clock cycle
 * and resets it to 0 whenever the processor is reset. See `Time-Stamp Counter' in Chapter 17 of the Intel 64 and
 * IA-32 Architectures Software Developer's Manual, Volume 3B, for specific details of the time stamp counter
 * behavior.
 * The time stamp disable (TSD) flag in register CR4 restricts the use of the RDTSC instruction as follows. When the
 * flag is clear, the RDTSC instruction can be executed at any privilege level; when the flag is set, the instruction
 * can only be executed at privilege level 0.
 */
	rdtsc
	shlq	$32, %rdx
	orq	%rdx, %rax
	ret
	.size __arch_x86_read_timestamp_counter, . - __arch_x86_read_timestamp_counter

/*
 * extern unsigned long long __arch_x86_read_timestamp_counter_sync (void);
 */
	.globl __arch_x86_read_timestamp_counter_sync
	.type	__arch_x86_read_timestamp_counter_sync, @function
__arch_x86_read_timestamp_counter_sync:
	xor	%rax, %rax
	lfence
	rdtsc
	shlq	$32, %rdx
	orq	%rdx, %rax
	ret
	.size __arch_x86_read_timestamp_counter_sync, . - __arch_x86_read_timestamp_counter_sync

/*
 * extern unsigned long long __arch_x86_read_TSC_pid (unsigned long* processor_id);
 */
	.globl __arch_x86_read_TSC_pid
	.type	__arch_x86_read_TSC_pid, @function
__arch_x86_read_TSC_pid:
/*
 * ________________________________________________________________________________________________________________
 * Reads the current value of the processor's time-stamp counter (a 64-bit MSR) into the EDX:EAX registers and also
 * reads the value of the IA32_TSC_AUX MSR (address C0000103H) into the ECX register. The EDX register is loaded
 * with the high-order 32 bits of the IA32_TSC MSR; the EAX register is loaded with the low-order 32 bits of the
 * IA32_TSC MSR; and the ECX register is loaded with the low-order 32-bits of IA32_TSC_AUX MSR.
 * The processor monotonically increments the time-stamp counter MSR every clock cycle and resets it to 0 whenever
 * the processor is reset.
 * The RDTSCP instruction waits until all previous instructions have been executed before reading the counter.
 * However, subsequent instructions may begin execution before the read operation is performed.
 */
	xor	%rax, %rax
	rdtscp
	shlq	$32, %rdx
	orq	%rdx, %rax
	mov	%rcx, (%rdi)
	ret
	.size __arch_x86_read_TSC_pid, . - __arch_x86_read_TSC_pid

/*
 * _________________________________________________________________________________________________
 * WAIT causes the processor to check for and handle pending, unmasked, floating-point exceptions
 * before proceeding.  (FWAIT is an alternate mnemonic for WAIT.)
 * This instruction is useful for synchronizing exceptions in critical sections of code. Coding a WAIT
 * instruction after a floating-point instruction ensures that any unmasked floating-point exceptions
 * the instruction may raise are handled before the processor can modify the instruction's results. See
 * the section titled `Floating-Point Exception Synchronization' in Chapter 8 of the Intel 64 and IA-32
 * Architectures Software Developer's Manual, Volume 1, for more information on using the WAIT/FWAIT
 * instruction.
 */

/*
 * extern void __arch_x86_wait (void);
 */
	.globl __arch_x86_wait
	.type	__arch_x86_wait, @function
__arch_x86_wait:
	/* Set up a new stack frame and halt current logical processor waiting
	 * for an external event, exception, interrupt, etc. to wake it up. */
	push	%reg_bp
	mov	%reg_sp, %reg_bp
	wait
	leave
	ret
	.size __arch_x86_wait, . - __arch_x86_wait

/*
 * _________________________________________________________________________________________________
 * The MONITOR instruction arms address monitoring hardware using an address specified in EAX
 * (the address range that the monitoring hardware checks for store operations can be determined
 * by using CPUID). A store to an address within the specified address range triggers the monitoring
 * hardware. The state of monitor hardware is used by MWAIT.
 * The address is specified in RAX/EAX/AX and the size is based on the effective address size of the
 * encoded instruction. By default, the DS segment is used to create a linear address that is monitored.
 * Segment overrides can be used.
 * ECX and EDX are also used. They communicate other information to MONITOR. ECX specifies optional
 * extensions. EDX specifies optional hints; it does not change the architectural behavior of the
 * instruction. For the Pentium 4 processor (family 15, model 3), no extensions or hints are defined.
 * Undefined hints in EDX are ignored by the processor; undefined extensions in ECX raises a general
 * protection fault.
 * The address range must use memory of the write-back type. Only write-back memory will correctly trigger
 * the monitoring hardware. Additional information on determining what address range to use in order to
 * prevent false wake-ups is described in Chapter 8, Multiple-Processor Management of the Intel 64 and
 * IA-32 Architectures Software Developer's Manual, Volume 3A.
 */

/*
 * extern void __arch_x86_monitor (const void* addr, unsigned long extensions, unsigned long hints);
 */
	.globl __arch_x86_monitor
	.type	__arch_x86_monitor, @function
__arch_x86_monitor:
/*
 * Parameters:
 *  @reg_di = @addr: the write-back memory address.
 *  @reg_si = @extensions: optional extensions.
 *  @reg_dx = @hints: optional hints.
 */
	mov	%reg_di, %reg_ax
	mov	%reg_si, %reg_cx
	monitor
	ret
	.size __arch_x86_monitor, . - __arch_x86_monitor

/*
 * _________________________________________________________________________________________________
 * The MWAIT instruction provides hints to allow the processor to enter an implementation-dependent
 * optimized state. There are two principal targeted usages: address-range monitor and advanced
 * power management. Both usages of MWAIT require the use of the MONITOR instruction.
 */

/*
 * extern void __arch_x86_monitor_wait (const void* addr, unsigned long extensions, unsigned long hints);
 */
	.globl __arch_x86_monitor_wait
	.type	__arch_x86_monitor_wait, @function
__arch_x86_monitor_wait:
/*
 * Parameters:
 *  @reg_di = @addr: the write-back memory address.
 *  @reg_si = @extensions: optional extensions.
 *  @reg_dx = @hints: optional hints.
 */
	push	%reg_bp
	mov	%reg_sp, %reg_bp
	mov	%reg_di, %reg_ax
	mov	%reg_si, %reg_cx
	mwait	%reg_ax, %reg_cx
	leave
	ret
	.size __arch_x86_monitor_wait, . - __arch_x86_monitor_wait

/*
 * _________________________________________________________________________________________________
 * RDRAND loads a hardware generated random value and store it in the destination register.
 * The size of the random value is determined by the destination register size and operating mode.
 * The Carry Flag indicates whether a random value is available at the time the instruction is
 * executed. CF=1 indicates that the data in the destination is valid. Otherwise CF=0 and the data
 * in the destination operand will be returned as zeros for the specified width. All other flags
 * are forced to 0 in either situation. Software must check the state of CF=1 for determining if a
 * valid random value has been returned, otherwise it is expected to loop and retry execution of
 * RDRAND (see Intel 64 and IA-32 Architectures Software Developer's Manual, Volume 1, Section 7.3.17,
 * `Random Number Generator Instructions').

/*
 * extern unsigned short __arch_x86_read_random_number_word (void);
 */
	.globl __arch_x86_read_random_number_word
	.type	__arch_x86_read_random_number_word, @function
__arch_x86_read_random_number_word:
.L0:
	rdrand %ax
	jnc .L0		/* repeat rdrand if CF=0 as per the requirement */
	ret
	.size __arch_x86_read_random_number_word, . - __arch_x86_read_random_number_word

/*
 * extern unsigned int __arch_x86_read_random_number_doubleword (void);
 */
	.globl __arch_x86_read_random_number_doubleword
	.type	__arch_x86_read_random_number_doubleword, @function
__arch_x86_read_random_number_doubleword:
.L1:
	rdrand %eax
	jnc .L1		/* repeat rdrand if CF=0 as per the requirement */
	ret
	.size __arch_x86_read_random_number_doubleword, . - __arch_x86_read_random_number_doubleword

/*
 * extern unsigned long long __arch_x86_read_random_number_quadword (void);
 */
	.globl __arch_x86_read_random_number_quadword
	.type	__arch_x86_read_random_number_quadword, @function
__arch_x86_read_random_number_quadword:
.L2:
	rex rdrand %reg_ax
	jnc .L2		/* repeat rdrand if CF=0 as per the requirement */
	ret
	.size __arch_x86_read_random_number_quadword, . - __arch_x86_read_random_number_quadword

/*
 * _________________________________________________________________________________________________
 * RDSEED loads a hardware generated random value and store it in the destination register. The
 * random value is generated from an Enhanced NRBG (Non Deterministic Random Bit Generator) that is
 * compliant to NIST SP800-90B and NIST SP800-90C in the XOR construction mode. The size of the random
 * value is determined by the destination register size and operating mode. The Carry Flag indicates
 * whether a random value is available at the time the instruction is executed. CF=1 indicates that the
 * data in the destination is valid. Otherwise CF=0 and the data in the destination operand will be
 * returned as zeros for the specified width. All other flags are forced to 0 in either situation. Software
 * must check the state of CF=1 for determining if a valid random seed value has been returned, otherwise
 * it is expected to loop and retry execution of RDSEED (see Section 1.2).
 */

/*
 * extern unsigned short __arch_x86_read_random_seed_word (void);
 */
	.globl __arch_x86_read_random_seed_word
	.type	__arch_x86_read_random_seed_word, @function
__arch_x86_read_random_seed_word:
.L3:
	rdseed %ax
	jnc .L3		/* repeat rdseed if CF=0 as per the requirement */
	ret
	.size __arch_x86_read_random_seed_word, . - __arch_x86_read_random_seed_word

/*
 * extern unsigned int __arch_x86_read_random_seed_doubleword (void);
 */
	.globl __arch_x86_read_random_seed_doubleword
	.type	__arch_x86_read_random_seed_doubleword, @function
__arch_x86_read_random_seed_doubleword:
.L4:
	rdseed %eax
	jnc .L4		/* repeat rdseed if CF=0 as per the requirement */
	ret
	.size __arch_x86_read_random_seed_doubleword, . - __arch_x86_read_random_seed_doubleword

/*
 * extern unsigned long long __arch_x86_read_random_seed_quadword (void);
 */
	.globl __arch_x86_read_random_seed_quadword
	.type	__arch_x86_read_random_seed_quadword, @function
__arch_x86_read_random_seed_quadword:
.L5:
	rex rdseed %reg_ax
	jnc .L5		/* repeat rdseed if CF=0 as per the requirement */
	ret
	.size __arch_x86_read_random_seed_quadword, . - __arch_x86_read_random_seed_quadword

/*
 * extern void __arch_x86_check_fp_exceptions (void);
 */
	.globl __arch_x86_check_fp_exceptions
	.type	__arch_x86_check_fp_exceptions, @function
__arch_x86_check_fp_exceptions:
	wait
	ret
	.size __arch_x86_check_fp_exceptions, . - __arch_x86_check_fp_exceptions

#if 0
/*
 * ______________________________________________________________________________________________________________
 * CLTS clears the task-switched (TS) flag in the CR0 register. This instruction is intended for use
 * in operating-system procedures. It is a privileged instruction that can only be executed at a CPL of 0.
 * It is allowed to be executed in real-address mode to allow initialization for protected mode.
 * The processor sets the TS flag every time a task switch occurs. The flag is used to synchronize the
 * saving of FPU context in multitasking applications. See the description of the TS flag in the section
 * titled `Control Registers' in Chapter 2 of the Intel 64 and IA-32 Architectures Software Developer's
 * Manual, Volume 3A, for more information about this flag.
 */

/*
 * extern void __arch_x86_clear_CR0_task_switched_flag (void);
 */
	.globl __arch_x86_clear_CR0_task_switched_flag
	.type	__arch_x86_clear_CR0_task_switched_flag, @function
__arch_x86_clear_CR0_task_switched_flag:
	clts
	ret
	.size __arch_x86_clear_CR0_task_switched_flag, . - __arch_x86_clear_CR0_task_switched_flag
#endif

/*
 * extern void __arch_x86_flush_instruction_pipeline (void);
 */
	.globl __arch_x86_flush_instruction_pipeline
	.type	__arch_x86_flush_instruction_pipeline, @function
__arch_x86_flush_instruction_pipeline:
#ifdef __x86_64__
	popq	%rax	/* pop the return address off the stack */
	pushq $__KERNEL_CS
	pushq	%reg_ax
	lretq
#else
	popl	%eax	/* pop the return address off the stack */
	pushl $__KERNEL_CS
	pushl	%reg_ax
	lretl
#endif
	.size __arch_x86_flush_instruction_pipeline, . - __arch_x86_flush_instruction_pipeline

/*
 * extern void __arch_x86_flush_mmu_tlb (void);
 */
	.globl __arch_x86_flush_mmu_tlb
	.type	__arch_x86_flush_mmu_tlb, @function
__arch_x86_flush_mmu_tlb:
	mov	%cr3, %reg_ax
	mov	%reg_ax, %cr3
	ret
	.size __arch_x86_flush_mmu_tlb, . - __arch_x86_flush_mmu_tlb

/*
 * extern void __arch_x86_flush_mmu_tlb_global (void);
 */
	.globl __arch_x86_flush_mmu_tlb_global
	.type	__arch_x86_flush_mmu_tlb_global, @function
__arch_x86_flush_mmu_tlb_global:
	mov	%cr4, %reg_ax
	test	$__arch_x86_CR4_PGE, %reg_ax
	jz		__arch_x86_flush_mmu_tlb
	mov	%reg_ax, %reg_dx
	and	$(~__arch_x86_CR4_PGE), %reg_ax
	mov	%reg_ax, %cr4
	mov	%cr3, %reg_ax
	mov	%reg_ax, %cr3
	mov	%reg_dx, %cr4
	ret
	.size __arch_x86_flush_mmu_tlb_global, . - __arch_x86_flush_mmu_tlb_global

/*
 * ______________________________________________________________________________________________________________
 * The INT n instruction generates a call to the interrupt or exception handler specified with the destination operand
 * (see the section titled “Interrupts and Exceptions” in Chapter 6 of the Intel® 64 and IA-32 Architectures Software
 * Developer’s Manual, Volume 1). The destination operand specifies a vector from 0 to 255, encoded as an 8-bit
 * unsigned intermediate value. Each vector provides an index to a gate descriptor in the IDT. The first 32 vectors are
 * reserved by Intel for system use. Some of these vectors are used for internally generated exceptions.
 */

/*
 * extern void __arch_x86_trigger_software_interrupt (int intr);
 */
	.globl __arch_x86_trigger_software_interrupt
	.type	__arch_x86_trigger_software_interrupt, @function
__arch_x86_trigger_software_interrupt:
	int	$48
	ret
	.size __arch_x86_trigger_software_interrupt, . - __arch_x86_trigger_software_interrupt

/*
 * _________________________________________________________________________________________________
 * Generates an invalid opcode exception. This instruction is provided for software testing to explicitly
 * generate an invalid opcode exception. The opcodes for this instruction are reserved for this purpose.
 * Other than raising the invalid opcode exception, this instruction has no effect on processor state or
 * memory.
 */

/*
 * extern void __arch_x86_undefined_instruction (void);
 */
	.globl __arch_x86_undefined_instruction
	.type	__arch_x86_undefined_instruction, @function
__arch_x86_undefined_instruction:
	.byte 0x0f, 0xff
	ret
	.size __arch_x86_undefined_instruction, . - __arch_x86_undefined_instruction

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
