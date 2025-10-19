
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    atomic_bitops_primitives.h                                                      **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_ATOMIC_BITOPS_PRIMITIVES_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_ATOMIC_BITOPS_PRIMITIVES_H__ __FILE__

#ifndef __ASSEMBLY__
#	include <types.h>
#	include <system/configuration.h>
#	include <architecture/atomics/atomic_types.h>
#	include <assembly/function_linkage.h>
#	include <debugging/function_invariants.h>
#	include <assertion.h>
#endif /* __ASSEMBLY__ */

#define __ARCH_HAS_ATOMIC_FETCH_AND_AND_SUPPORT__			/* atomic_and */
#define __ARCH_HAS_ATOMIC_FETCH_AND_OR_SUPPORT__			/* atomic_or */
#define __ARCH_HAS_ATOMIC_FETCH_AND_NOT_SUPPORT__			/* atomic_not */
#define __ARCH_HAS_ATOMIC_FETCH_AND_XOR_SUPPORT__			/* atomic_xor */
#define __ARCH_HAS_ATOMIC_SET_BIT_SUPPORT__					/* atomic_set_bit */
#define __ARCH_HAS_ATOMIC_CLEAR_BIT_SUPPORT__				/* atomic_clear_bit */
#define __ARCH_HAS_ATOMIC_TEST_AND_SET_BIT_SUPPORT__		/* atomic_test_and_set_bit */
#define __ARCH_HAS_ATOMIC_TEST_AND_CLEAR_BIT_SUPPORT__	/* atomic_test_and_clear_bit */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern asmlinkage unsigned char __arch_x86_atomic_and_byte (unsigned char* V, unsigned char X) __asmlinkage;
extern asmlinkage unsigned short __arch_x86_atomic_and_word (unsigned short* V, unsigned short X) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_atomic_and_doubleword (unsigned int* V, unsigned int X) __asmlinkage;
#ifdef __x86_64__
extern asmlinkage unsigned long long __arch_x86_atomic_and_quadword (unsigned long long* V, unsigned long long X) __asmlinkage;
#endif /* __x86_64__ */

#define __arch_atomic_and_byte	__arch_x86_atomic_and_byte
#define __arch_atomic_and_short	__arch_x86_atomic_and_word
#define __arch_atomic_and_long	__arch_x86_atomic_and_doubleword
#define __arch_atomic_and_llong	__arch_x86_atomic_and_quadword

extern asmlinkage unsigned char __arch_x86_atomic_or_byte (unsigned char* V, unsigned char x) __asmlinkage;
extern asmlinkage unsigned short __arch_x86_atomic_or_word (unsigned short* V, unsigned short x) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_atomic_or_doubleword (unsigned int* V, unsigned int x) __asmlinkage;
#ifdef __x86_64__
extern asmlinkage unsigned long long __arch_x86_atomic_or_quadword (unsigned long long* V, unsigned long long x) __asmlinkage;
#endif /* __x86_64__ */

#define __arch_atomic_or_byte		__arch_x86_atomic_or_byte
#define __arch_atomic_or_short	__arch_x86_atomic_or_word
#define __arch_atomic_or_long		__arch_x86_atomic_or_doubleword
#define __arch_atomic_or_llong	__arch_x86_atomic_or_quadword

extern asmlinkage unsigned char __arch_x86_atomic_not_byte (unsigned char* V) __asmlinkage;
extern asmlinkage unsigned short __arch_x86_atomic_not_word (unsigned short* V) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_atomic_not_doubleword (unsigned int* V) __asmlinkage;
#ifdef __x86_64__
extern asmlinkage unsigned long long __arch_x86_atomic_not_quadword (unsigned long long* V) __asmlinkage;
#endif /* __x86_64__ */

#define __arch_atomic_not_byte	__arch_x86_atomic_not_byte
#define __arch_atomic_not_short	__arch_x86_atomic_not_word
#define __arch_atomic_not_long	__arch_x86_atomic_not_doubleword
#define __arch_atomic_not_llong	__arch_x86_atomic_not_quadword

extern asmlinkage unsigned char __arch_x86_atomic_xor_byte (unsigned char* V, unsigned char x) __asmlinkage;
extern asmlinkage unsigned short __arch_x86_atomic_xor_word (unsigned short* V, unsigned short x) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_atomic_xor_doubleword (unsigned int* V, unsigned int x) __asmlinkage;
#ifdef __x86_64__
extern asmlinkage unsigned long long __arch_x86_atomic_xor_quadword (unsigned long long* V, unsigned long long x) __asmlinkage;
#endif /* __x86_64__ */

#define __arch_atomic_xor_byte	__arch_x86_atomic_xor_byte
#define __arch_atomic_xor_short	__arch_x86_atomic_xor_word
#define __arch_atomic_xor_long	__arch_x86_atomic_xor_doubleword
#define __arch_atomic_xor_llong	__arch_x86_atomic_xor_quadword

extern asmlinkage int __arch_x86_atomic_test_and_set_bit_byte (unsigned char* V, unsigned int bit) __asmlinkage;
extern asmlinkage int __arch_x86_atomic_test_and_set_bit_word (unsigned short* V, unsigned int bit) __asmlinkage;
extern asmlinkage int __arch_x86_atomic_test_and_set_bit_doubleword (unsigned int* V, unsigned int bit) __asmlinkage;
#ifdef __x86_64__
extern asmlinkage int __arch_x86_atomic_test_and_set_bit_quadword (unsigned long long* V, unsigned int bit) __asmlinkage;
#endif /* __x86_64__ */

#define __arch_atomic_test_and_set_bit_byte			__arch_x86_atomic_test_and_set_bit_byte
#define __arch_atomic_test_and_set_bit_word			__arch_x86_atomic_test_and_set_bit_word
#define __arch_atomic_test_and_set_bit_doubleword	__arch_x86_atomic_test_and_set_bit_doubleword
#define __arch_atomic_test_and_set_bit_quadword		__arch_x86_atomic_test_and_set_bit_quadword

extern asmlinkage int __arch_x86_atomic_test_and_clear_bit_byte (unsigned char* V, unsigned int bit) __asmlinkage;
extern asmlinkage int __arch_x86_atomic_test_and_clear_bit_word (unsigned short* V, unsigned int bit) __asmlinkage;
extern asmlinkage int __arch_x86_atomic_test_and_clear_bit_doubleword (unsigned int* V, unsigned int bit) __asmlinkage;
#ifdef __x86_64__
extern asmlinkage int __arch_x86_atomic_test_and_clear_bit_quadword (unsigned long long* V, unsigned int bit) __asmlinkage;
#endif /* __x86_64__ */

#define __arch_atomic_test_and_clear_bit_byte			__arch_x86_atomic_test_and_clear_bit_byte
#define __arch_atomic_test_and_clear_bit_word			__arch_x86_atomic_test_and_clear_bit_word
#define __arch_atomic_test_and_clear_bit_doubleword	__arch_x86_atomic_test_and_clear_bit_doubleword
#define __arch_atomic_test_and_clear_bit_quadword		__arch_x86_atomic_test_and_clear_bit_quadword

#define __arch_x86_atomic_set_bit_byte			__arch_x86_atomic_test_and_set_bit_byte
#define __arch_x86_atomic_set_bit_word			__arch_x86_atomic_test_and_set_bit_word
#define __arch_x86_atomic_set_bit_doubleword	__arch_x86_atomic_test_and_set_bit_doubleword
#ifdef __x86_64__
#define __arch_x86_atomic_set_bit_quadword 	__arch_x86_atomic_test_and_set_bit_quadword
#endif /* __x86_64__ */

#define __arch_atomic_set_bit_byte			__arch_x86_atomic_set_bit_byte
#define __arch_atomic_set_bit_word			__arch_x86_atomic_set_bit_word
#define __arch_atomic_set_bit_doubleword	__arch_x86_atomic_set_bit_doubleword
#define __arch_atomic_set_bit_quadword		__arch_x86_atomic_set_bit_quadword

#define __arch_x86_atomic_clear_bit_byte			__arch_x86_atomic_test_and_clear_bit_byte
#define __arch_x86_atomic_clear_bit_word			__arch_x86_atomic_test_and_clear_bit_word
#define __arch_x86_atomic_clear_bit_doubleword	__arch_x86_atomic_test_and_clear_bit_doubleword
#ifdef __x86_64__
#define __arch_x86_atomic_clear_bit_quadword 	__arch_x86_atomic_test_and_clear_bit_quadword
#endif /* __x86_64__ */

#define __arch_atomic_clear_bit_byte			__arch_x86_atomic_clear_bit_byte
#define __arch_atomic_clear_bit_word			__arch_x86_atomic_clear_bit_word
#define __arch_atomic_clear_bit_doubleword	__arch_x86_atomic_clear_bit_doubleword
#define __arch_atomic_clear_bit_quadword		__arch_x86_atomic_clear_bit_quadword

#define __arch_atomic_and	__arch_x86_atomic_and
#define __arch_atomic_or	__arch_x86_atomic_or
#define __arch_atomic_not	__arch_x86_atomic_not
#define __arch_atomic_xor	__arch_x86_atomic_xor

#define __arch_atomic_set_bit		__arch_x86_atomic_set_bit
#define __arch_atomic_clear_bit	__arch_x86_atomic_clear_bit

#define __arch_atomic_test_and_set_bit		__arch_x86_atomic_test_and_set_bit
#define __arch_atomic_test_and_clear_bit	__arch_x86_atomic_test_and_clear_bit

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline unsigned long
__arch_x86_atomic_and (void* V, const void* X, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( X != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long): {
		const unsigned long long value = * (volatile const unsigned long long *) X;
		return __arch_x86_atomic_and_quadword(V, value);
		}
#endif /* __x86_64__ */

	case sizeof(int): {
		const unsigned int value = * (volatile const unsigned int *) X;
		return __arch_x86_atomic_and_doubleword(V, value);
	}

	case sizeof(short): {
		const unsigned short value = * (volatile const unsigned short *) X;
		return __arch_x86_atomic_and_word(V, value);
	}

	case 1: {
		const unsigned char value = * (volatile const unsigned char *) X;
		return __arch_x86_atomic_and_byte(V, value);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operands at (%p,%p) (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, X, length);

	return 0;
}

static inline unsigned long
__arch_x86_atomic_or (void* V, const void* X, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( X != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long): {
		const unsigned long long value = * (volatile const unsigned long long *) X;
		return __arch_x86_atomic_or_quadword(V, value);
		}
#endif /* __x86_64__ */

	case sizeof(int): {
		const unsigned int value = * (volatile const unsigned int *) X;
		return __arch_x86_atomic_or_doubleword(V, value);
	}

	case sizeof(short): {
		const unsigned short value = * (volatile const unsigned short *) X;
		return __arch_x86_atomic_or_word(V, value);
	}

	case 1: {
		const unsigned char value = * (volatile const unsigned char *) X;
		return __arch_x86_atomic_or_byte(V, value);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operands at (%p,%p) (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, X, length);

	return 0;
}

static inline unsigned long
__arch_x86_atomic_not (void* V, unsigned int length)
{
	function_precondition ( V != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long):	return __arch_x86_atomic_not_quadword(V);
#endif /* __x86_64__ */
	case sizeof(int):			return __arch_x86_atomic_not_doubleword(V);
	case sizeof(short):		return __arch_x86_atomic_not_word(V);
	case 1:						return __arch_x86_atomic_not_byte(V);

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return 0;
}

static inline unsigned long
__arch_x86_atomic_xor (void* V, const void* X, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( X != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long): {
		const unsigned long long value = * (volatile const unsigned long long *) X;
		return __arch_x86_atomic_xor_quadword(V, value);
		}
#endif /* __x86_64__ */

	case sizeof(int): {
		const unsigned int value = * (volatile const unsigned int *) X;
		return __arch_x86_atomic_xor_doubleword(V, value);
	}

	case sizeof(short): {
		const unsigned short value = * (volatile const unsigned short *) X;
		return __arch_x86_atomic_xor_word(V, value);
	}

	case 1: {
		const unsigned char value = * (volatile const unsigned char *) X;
		return __arch_x86_atomic_xor_byte(V, value);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operands at (%p,%p) (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, X, length);

	return 0;
}

static inline int
__arch_x86_atomic_set_bit (void* V, unsigned int bit, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( length > 0 );
	function_precondition ( bit < (length * BITS_IN_BYTE) );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long):	return __arch_x86_atomic_test_and_set_bit_quadword(V, bit);
#endif /* __x86_64__ */
	case sizeof(int):			return __arch_x86_atomic_test_and_set_bit_doubleword(V, bit);
	case sizeof(short):		return __arch_x86_atomic_test_and_set_bit_word(V, bit);
	/*
	 * TODO: Not available so do something sensible.
	case 1:						return __arch_x86_atomic_set_bit_byte(V, bit);
	*/

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return 0;
}

static inline int
__arch_x86_atomic_clear_bit (void* V, unsigned int bit, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( ((ulong)V & (length - 1)) == 0 );
	function_precondition ( length > 0 );
	function_precondition ( bit < (length * BITS_IN_BYTE) );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long):	return __arch_x86_atomic_test_and_clear_bit_quadword(V, bit);
#endif /* __x86_64__ */
	case sizeof(int):			return __arch_x86_atomic_test_and_clear_bit_doubleword(V, bit);
	case sizeof(short):		return __arch_x86_atomic_test_and_clear_bit_word(V, bit);
	/*
	 * TODO: Not available so do something sensible.
	case 1:						return __arch_x86_atomic_clear_bit_byte(V, bit);
	*/

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return 0;
}

static inline int
__arch_x86_atomic_test_and_set_bit (void* V, unsigned int bit, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( length > 0 );
	function_precondition ( bit < (length * BITS_IN_BYTE) );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long):	return __arch_x86_atomic_test_and_set_bit_quadword(V, bit);
#endif /* __x86_64__ */
	case sizeof(int):			return __arch_x86_atomic_test_and_set_bit_doubleword(V, bit);
	case sizeof(short):		return __arch_x86_atomic_test_and_set_bit_word(V, bit);
	/*
	 * TODO: Not available so do something sensible.
	case 1:						return __arch_x86_atomic_test_and_set_bit_byte(V, bit);
	*/

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return 0;
}

static inline int
__arch_x86_atomic_test_and_clear_bit (void* V, unsigned int bit, unsigned int length)
{
	function_precondition ( V != NULL );
	function_precondition ( length > 0 );
	function_precondition ( bit < (length * BITS_IN_BYTE) );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(long long):	return __arch_x86_atomic_test_and_clear_bit_quadword(V, bit);
#endif /* __x86_64__ */
	case sizeof(int):			return __arch_x86_atomic_test_and_clear_bit_doubleword(V, bit);
	case sizeof(short):		return __arch_x86_atomic_test_and_clear_bit_word(V, bit);
	/*
	 * TODO: Not available so do something sensible.
	case 1:						return __arch_x86_atomic_test_and_clear_bit_byte(V, bit);
	*/

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return 0;
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_ATOMIC_BITOPS_PRIMITIVES_H__ */
