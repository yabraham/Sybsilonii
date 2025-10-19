
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_store.S                                                       **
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
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <assembler.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __ARCH_HAS_VECTORIZED_STORE_64BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l2 (void *restrict mem_addr, const vector_typename(uint8,2) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l2 (void *restrict mem_addr, const vector_typename(uint16,2) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l2 (void *restrict mem_addr, const vector_typename(uint32,2) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint8l4 (void *restrict mem_addr, const vector_typename(uint8,4) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l4 (void *restrict mem_addr, const vector_typename(uint16,4) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint8l8 (void *restrict mem_addr, const vector_typename(uint8,8) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_64BIT_INSTRUCTION__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_128BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l16 (void *restrict mem_addr, const vector_typename(uint8,16) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l8 (void *restrict mem_addr, const vector_typename(uint16,8) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l4 (void *restrict mem_addr, const vector_typename(uint32,4) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint64l2 (void *restrict mem_addr, const vector_typename(uint64,2) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_128BIT_INSTRUCTION__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l32 (void *restrict mem_addr, const vector_typename(uint8,32) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l16 (void *restrict mem_addr, const vector_typename(uint16,16) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l8 (void *restrict mem_addr, const vector_typename(uint32,8) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint64l4 (void *restrict mem_addr, const vector_typename(uint64,4) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTION__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_512BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l64 (void *restrict mem_addr, const vector_typename(uint8,64) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l32 (void *restrict mem_addr, const vector_typename(uint16,32) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l16 (void *restrict mem_addr, const vector_typename(uint32,16) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint64l8 (void *restrict mem_addr, const vector_typename(uint64,8) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_256BIT_INSTRUCTION__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_1024BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l128 (void *restrict mem_addr, const vector_typename(uint8,128) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l64 (void *restrict mem_addr, const vector_typename(uint16,64) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l32 (void *restrict mem_addr, const vector_typename(uint32,32) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint64l16 (void *restrict mem_addr, const vector_typename(uint64,16) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_1024BIT_INSTRUCTION__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_2048BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l256 (void *restrict mem_addr, const vector_typename(uint8,256) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l128 (void *restrict mem_addr, const vector_typename(uint16,128) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l64 (void *restrict mem_addr, const vector_typename(uint32,64) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint64l32 (void *restrict mem_addr, const vector_typename(uint64,32) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_2048BIT_INSTRUCTION__ */

#ifdef __ARCH_HAS_VECTORIZED_STORE_4096BIT_INSTRUCTION__

/* extern void
 * __arch_x86_vector_primitive_store_uint8l512 (void *restrict mem_addr, const vector_typename(uint8,512) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint16l256 (void *restrict mem_addr, const vector_typename(uint16,256) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint32l128 (void *restrict mem_addr, const vector_typename(uint32,128) *restrict vector); */

/* extern void
 * __arch_x86_vector_primitive_store_uint64l64 (void *restrict mem_addr, const vector_typename(uint64,64) *restrict vector); */

#endif /* __ARCH_HAS_VECTORIZED_STORE_4096BIT_INSTRUCTION__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
