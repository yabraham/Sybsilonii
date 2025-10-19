
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    strncat_64bit.S                                                                 **
 **  Description: Implementation of the strncat C string manipulation utility routine for x86-64. **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <assembler.h>
#include <system/configuration.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/string.h>

	.section .text
	.code64

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Parameters:
 *  @reg_di : the destination string pointer.
 *  @reg_si : the source string pointer.
 */

#ifdef __ARCH_HAS_STRNCAT_SUPPORT__

/*
 * extern char* __arch_x86_strncat
 * 	(char* dst, const char* src, size_t n)
 */
	.globl __arch_x86_strncat
	.type	__arch_x86_strncat, @function
__arch_x86_strncat:
	testq	%rdx, %rdx
	movq	%rdi, %rax
	je	.strncat.L3
	cmpb	$0, (%rdi)
	movq	%rdi, %rcx
	je	.strncat.L4
	.p2align 4,,10
	.p2align 3
.strncat.L5:
	addq	$1, %rcx
	cmpb	$0, (%rcx)
	jne	.strncat.L5
.strncat.L4:
	addq	%rcx, %rdx
	jmp	.strncat.L6
	.p2align 4,,10
	.p2align 3
.strncat.L7:
	cmpq	%rdx, %rcx
	je	.strncat.L13
.strncat.L6:
	addq	$1, %rsi
	movzbl	-1(%rsi), %r8d
	addq	$1, %rcx
	testb	%r8b, %r8b
	movb	%r8b, -1(%rcx)
	jne	.strncat.L7
.strncat.L3:
	rep ret
	.p2align 4,,10
	.p2align 3
.strncat.L13:
	movb	$0, (%rcx)
	ret
	.size __arch_x86_strncat, . - __arch_x86_strncat

#endif /* __ARCH_HAS_STRNCAT_SUPPORT__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
