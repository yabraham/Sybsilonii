
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/syscall/syscall_entry.S                                                 **
 **  Description: The (assembly) entry point for the system call mechanism                        **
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

#if !defined(__USERLAND__) && !defined(STANDALONE)
#  error This is a Sybsilonii userland module and should NOT be compiled as kernel space code!
#endif

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_SYSCALL_trap
 * Description   : System call trapping for userspace (privilege ring 3) calling services from kernel.
 *******************************************************************************************************/

	.globl __arch_x86_SYSCALL_trap
	.type __arch_x86_SYSCALL_trap, @function
__arch_x86_SYSCALL_trap:
/*
 * Parameters:
 *  @rdi = @function  : The service index (function) associated with the system call.
 *  @rsi = @argument1 : 1st argument to the system call. Depended on @function.
 *  @rdx = @argument2 : 2nd argument to the system call. Depended on @function.
 *  @rcx = @argument3 : 3rd argument to the system call. Depended on @function.
 *  @r8  = @argument4 : 4th argument to the system call. Depended on @function.
 *  @r9  = @argument5 : 5th argument to the system call. Depended on @function.
 * STACK = @argumentN : The rest of the arguments are pushed onto the stack. Depended on @function.
 */
	/* The SYSCALL instruction modify the RCX register that is @argument 3 to the SYSCALL trap from userland.
	 * The SYSCALL expections (API) as implemented by the kernel are:
	 *  @rdi = @function  :  The service index (function) associated with the system call.
	 *  @rsi = @argument1 : 1st argument, if any. Depended on @function.
	 *  @rdi = @argument2 : 2nd argument, if any. Depended on @function.
	 *  @rcx = @RIP       : The saved Program Counter where execution should return to - Pushed by the processor.
	 *  @r8  = @argument3 : 4th argument, if any. Depended on @function.
	 *  @r9  = @argument4 : 5th argument, if any. Depended on @function.
	 *  @r10 = @argument5 : 3rd argument, if any. Depended on @function.
	 *  @r11 = @RFLAGS    : Saved state of the RFLAGS register - Pushed by the processor.
	 */
	/* Shuffle the SYSCALL instruction arguments to match the
	 * expected x86-64 System-V system call ABI: */
	mov	%r9, %r10
	mov	%r8, %r9
	mov	%rcx, %r8	/* R8 <- @argument3 */
	syscall
	ret
	.size __arch_x86_SYSCALL_trap, . - __arch_x86_SYSCALL_trap
