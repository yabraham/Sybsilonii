
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_compare_exchange.h                                                       **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_ATOMIC_COMPARE_EXCHANGE_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_ATOMIC_COMPARE_EXCHANGE_H__ __FILE__

#ifndef __ASSEMBLY__
#	include <types.h>
#	include <system/configuration.h>
#	include <architecture/atomics/atomic_types.h>
#	include <assembly/function_linkage.h>
#	include <debugging/function_invariants.h>
#	include <assertion.h>
#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_SUPPORT__ /* atomic_compare_exchange */
#define __ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_V2_SUPPORT__

#define __ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_2LONGS_SUPPORT__ /* atomic_compare_exchange_2longs */
#ifdef __x86_64__
#	define __ARCH_HAS_ATOMIC_COMPARE_EXCHANGE_2LLONGS_SUPPORT__ /* atomic_compare_exchange_2llongs */
#endif /* __x86_64__ */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern asmlinkage unsigned char __arch_x86_atomic_compare_exchange_byte
	(unsigned char * V, const unsigned char expected, const unsigned char desired) __asmlinkage;

extern asmlinkage unsigned short __arch_x86_atomic_compare_exchange_word
	(unsigned short * V, const unsigned short expected, const unsigned short desired) __asmlinkage;

extern asmlinkage unsigned int __arch_x86_atomic_compare_exchange_doubleword
	(unsigned int * V, const unsigned int expected, const unsigned int desired) __asmlinkage;

#ifdef __x86_64__
extern asmlinkage unsigned long long __arch_x86_atomic_compare_exchange_quadword
	(unsigned long long * V, const unsigned long long expected, const unsigned long long desired) __asmlinkage;
#endif /* __x86_64__ */

extern asmlinkage bool __arch_x86_atomic_compare_exchange_8bytes
	(unsigned char* V, const unsigned char expected[8], const unsigned char desired[8]) __asmlinkage;

extern asmlinkage bool __arch_x86_atomic_compare_exchange_16bytes
	(unsigned char* V, const unsigned char expected[16], const unsigned char desired[16]) __asmlinkage;

#define __arch_atomic_compare_exchange_byte		__arch_x86_atomic_compare_exchange_byte
#define __arch_atomic_compare_exchange_short		__arch_x86_atomic_compare_exchange_word
#define __arch_atomic_compare_exchange_long		__arch_x86_atomic_compare_exchange_doubleword
#define __arch_atomic_compare_exchange_llong		__arch_x86_atomic_compare_exchange_quadword
#define __arch_atomic_compare_exchange_8bytes	__arch_x86_atomic_compare_exchange_8bytes
#define __arch_atomic_compare_exchange_16bytes	__arch_x86_atomic_compare_exchange_16bytes

static inline bool __arch_x86_atomic_compare_exchange (void * V, const void * expected, const void * desired, unsigned int length);
static inline unsigned long __arch_x86_atomic_compare_exchange_value (void * V, const void * expected, const void * desired, unsigned int length);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bool
__arch_x86_atomic_compare_exchange (void *const V, const void *const expected, const void *const desired, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( expected != NULL );
	function_precondition ( desired != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long): {
		const unsigned long _expected_value = * (volatile const unsigned long *) expected;
		const unsigned long _desired_value = * (volatile const unsigned long *) desired;
		return __arch_x86_atomic_compare_exchange_quadword(V, _expected_value, _desired_value) == _expected_value;
	}
#endif /* __x86_64__ */

	case sizeof(int): {
		const unsigned int _expected_value = * (volatile const unsigned int *) expected;
		const unsigned int _desired_value = * (volatile const unsigned int *) desired;
		return __arch_x86_atomic_compare_exchange_doubleword(V, _expected_value, _desired_value) == _expected_value;
	}

	case sizeof(short): {
		const unsigned short _expected_value = * (volatile const unsigned short *) expected;
		const unsigned short _desired_value = * (volatile const unsigned short *) desired;
		return __arch_x86_atomic_compare_exchange_word(V, _expected_value, _desired_value) == _expected_value;
	}

	case 1: {
		const unsigned char _expected_value = * (volatile const unsigned char *) expected;
		const unsigned char _desired_value = * (volatile const unsigned char *) desired;
		return __arch_x86_atomic_compare_exchange_byte(V, _expected_value, _desired_value) == _expected_value;
	}

#ifdef __i386__
	case sizeof(long long):
		return __arch_x86_atomic_compare_exchange_8bytes(V, expected, desired) == 0;
#endif /* __i386__ */

#ifdef __x86_64__
	case 2 * sizeof(long long):
		return __arch_x86_atomic_compare_exchange_16bytes(V, expected, desired) == 0;
#endif /* __x86_64__ */

	default:
		assert_bug_descriptive (0,, "The size of the operands at (%p,%p) (%zu bytes) is invalid! "
			"(not supported by the x86 architecture)", expected, desired, length);

	} /* switch */

	return 0;
}

#define __arch_atomic_compare_exchange								__arch_x86_atomic_compare_exchange
#define __x86_atomic_compare_exchange(X,expected,desired)	__arch_x86_atomic_compare_exchange((X),(expected),(desired),sizeof(*(X)))

static inline unsigned long
__arch_x86_atomic_compare_exchange_value (void *const V, const void *const expected, const void *const desired, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( expected != NULL );
	function_precondition ( desired != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long): {
		const unsigned long _expected_value = * (volatile const unsigned long *) expected;
		const unsigned long _desired_value = * (volatile const unsigned long *) desired;
		return (unsigned long) __arch_x86_atomic_compare_exchange_quadword(V, _expected_value, _desired_value);
	}
#endif /* __x86_64__ */

	case sizeof(int): {
		const unsigned int _expected_value = * (volatile const unsigned int *) expected;
		const unsigned int _desired_value = * (volatile const unsigned int *) desired;
		return (unsigned long) __arch_x86_atomic_compare_exchange_doubleword(V, _expected_value, _desired_value);
	}

	case sizeof(short): {
		const unsigned short _expected_value = * (volatile const unsigned short *) expected;
		const unsigned short _desired_value = * (volatile const unsigned short *) desired;
		return (unsigned long) __arch_x86_atomic_compare_exchange_word(V, _expected_value, _desired_value);
	}

	case 1: {
		const unsigned char _expected_value = * (volatile const unsigned char *) expected;
		const unsigned char _desired_value = * (volatile const unsigned char *) desired;
		return (unsigned long) __arch_x86_atomic_compare_exchange_byte(V, _expected_value, _desired_value);
	}

#ifdef __i386__
	case sizeof(long long):
		return __arch_x86_atomic_compare_exchange_8bytes(V, expected, desired);
#endif /* __i386__ */

#ifdef __x86_64__
	case 2 * sizeof(long long):
		return __arch_x86_atomic_compare_exchange_16bytes(V, expected, desired);
#endif /* __x86_64__ */

	default:
		assert_bug_descriptive (0,, "The size of the operands at (%p,%p) (%zu bytes) is invalid! "
			"(not supported by the x86 architecture)", expected, desired, length);

	} /* switch */

	return 0;
}

#define __arch_atomic_compare_exchange_value	__arch_x86_atomic_compare_exchange_value

static inline bool
__arch_x86_atomic_compare_exchange_2longs (unsigned char* V, const unsigned char expected[8], const unsigned char desired[8])
{
	return __arch_x86_atomic_compare_exchange_8bytes(V, expected, desired);
}

#define __arch_atomic_compare_exchange_2longs	__arch_x86_atomic_compare_exchange_2longs

#ifdef __x86_64__
static inline bool
__arch_x86_atomic_compare_exchange_2llongs (unsigned char* V, const unsigned char expected[16], const unsigned char desired[16])
{
	return __arch_x86_atomic_compare_exchange_16bytes(V, expected, desired);
}
#define __arch_atomic_compare_exchange_2llongs	__arch_x86_atomic_compare_exchange_2llongs
#endif /* __x86_64__ */

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_ATOMIC_COMPARE_EXCHANGE_H__ */
