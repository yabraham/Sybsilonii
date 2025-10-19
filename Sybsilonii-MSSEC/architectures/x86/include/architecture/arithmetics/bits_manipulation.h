
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bits_manipulation.h                                                             **
 **  Description: Intel x86 architecture bit manipulation instructions.                           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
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
#if !defined ( __SYBSILONII_ARCHITECTURE_X86_BITS_MANIPULATION_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_BITS_MANIPULATION_H__ __FILE__

#ifndef __ASSEMBLY__
#	include <types.h>
#	include <system/configuration.h>
#	include <architecture/machine/machine_registers.h>
#	include <assembly/function_linkage.h>
#	include <debugging/function_invariants.h>
#	include <assertion.h>
#endif /* !__ASSEMBLY__ */

#define __ARCH_HAS_SCAN_BIT_FORWARD_SUPPORT__			/* __arch_x86_scan_bit_forward */
#define __ARCH_HAS_SCAN_BIT_BACKWARD_SUPPORT__			/* __arch_x86_scan_bit_backward */
#define __ARCH_HAS_BYTE_SWAP_SUPPORT__						/* __arch_x86_byte_swap */
#define __ARCH_HAS_BIT_TEST_SUPPORT__						/* __arch_x86_bit_test */
#define __ARCH_HAS_BIT_TEST_AND_COMPLEMENT_SUPPORT__	/* __arch_x86_bit_test_and_complement */
#define __ARCH_HAS_BIT_TEST_AND_SET_SUPPORT__			/* __arch_x86_bit_test_and_set */
#define __ARCH_HAS_BIT_TEST_AND_RESET_SUPPORT__			/* __arch_x86_bit_test_and_reset */
#define __ARCH_HAS_BSWAP_INSTRUCTIONS__					/* __arch_x86_bswap16|32|64bit */

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline unsigned long long __arch_x86_scan_bit_forward (const void* V, unsigned int length);
static inline unsigned long long __arch_x86_scan_bit_backward (const void* V, unsigned int length);
static inline unsigned long long __arch_x86_byte_swap (const void* V, unsigned int length);
static inline unsigned long long __arch_x86_bit_test (const void* V, unsigned int length, unsigned int bit);
static inline unsigned long long __arch_x86_bit_test_and_complement (const void* V, unsigned int length, unsigned int bit);
static inline unsigned long long __arch_x86_bit_test_and_set (const void* V, unsigned int length, unsigned int bit);
static inline unsigned long long __arch_x86_bit_test_and_reset (const void* V, unsigned int length, unsigned int bit);

static inline uint16_t bswap16bit (uint16_t x);
static inline uint32_t bswap32bit (uint32_t x);
static inline uint64_t bswap64bit (uint64_t x);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_scan_bit_forward_<len>
 * Description   : Searches a given bit-pattern parameter for the least significant set bit.
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_scan_bit_forward_word (unsigned short n) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_scan_bit_forward_doubleword (unsigned int n) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_scan_bit_forward_quadword (unsigned long long n) __asmlinkage;

#define __arch_scan_bit_forward_short	__arch_x86_scan_bit_forward_word
#define __arch_scan_bit_forward_long	__arch_x86_scan_bit_forward_doubleword
#define __arch_scan_bit_forward_llong	__arch_x86_scan_bit_forward_quadword

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_scan_bit_backward_<len>
 * Description   : Searches a given bit-pattern parameter for the most significant set bit.
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_scan_bit_backward_word (unsigned short n) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_scan_bit_backward_doubleword (unsigned int n) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_scan_bit_backward_quadword (unsigned long long n) __asmlinkage;

#define __arch_scan_bit_backward_short	__arch_x86_scan_bit_backward_word
#define __arch_scan_bit_backward_long	__arch_x86_scan_bit_backward_doubleword
#define __arch_scan_bit_backward_llong	__arch_x86_scan_bit_backward_quadword

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_byte_swap_<len>
 * Description   : Reverses the byte order of a 32-bit or 64-bit destination. This instruction is
 *                 provided for converting little-endian values to big-endian format and vice versa.
 ********************************************************************************************************/

extern asmlinkage unsigned int __arch_x86_byte_swap_doubleword (unsigned int n) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_byte_swap_quadword (unsigned long long n) __asmlinkage;

#define __arch_byte_swap_long __arch_x86_byte_swap_doubleword
#define __arch_byte_swap_llong __arch_x86_byte_swap_quadword

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_bit_test_<len>
 * Description   : Selects the bit in a bit string (called the bit base specified by the first parameter)
 *                 at the bit-position designated by the bit offset (specified by the second parameter).
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_bit_test_word (unsigned short n, unsigned short bit) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_bit_test_doubleword (unsigned int n, unsigned int bit) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_bit_test_quadword (unsigned long long n, unsigned long long bit) __asmlinkage;

#define __arch_bit_test_short	__arch_x86_bit_test_word
#define __arch_bit_test_long	__arch_x86_bit_test_doubleword
#define __arch_bit_test_llong	__arch_x86_bit_test_quadword

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_bit_test_and_complement_<len>
 * Description   : Selects the bit in a bit string (called the bit base specified by the first parameter)
 *                 at the bit-position designated by the bit offset (specified by the second parameter)
 *                 and complements the selected bit in the bit string.
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_bit_test_and_complement_word (unsigned short n, unsigned short bit) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_bit_test_and_complement_doubleword (unsigned int n, unsigned int bit) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_bit_test_and_complement_quadword (unsigned long long n, unsigned long long bit) __asmlinkage;

#define __arch_bit_test_and_complement_short	__arch_x86_bit_test_and_complement_word
#define __arch_bit_test_and_complement_long	__arch_x86_bit_test_and_complement_doubleword
#define __arch_bit_test_and_complement_llong	__arch_x86_bit_test_and_complement_llong

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_bit_test_and_set_<len>
 * Description   : Selects the bit in a bit string (called the bit base specified by the first parameter)
 *                 at the bit-position designated by the bit offset operand (specified by the second
 *                 parameter) and sets the selected bit in the bit string to 1.
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_bit_test_and_set_word (unsigned short n, unsigned short bit) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_bit_test_and_set_doubleword (unsigned int n, unsigned int bit) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_bit_test_and_set_quadword (unsigned long long n, unsigned long long bit) __asmlinkage;

#define __arch_bit_test_and_set_short	__arch_x86_bit_test_and_set_word
#define __arch_bit_test_and_set_long	__arch_x86_bit_test_and_set_doubleword
#define __arch_bit_test_and_set_llong	__arch_x86_bit_test_and_set_quadword

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_bit_test_and_reset_<len>
 * Description   : Selects the bit in a bit string (called the bit base specified by the first parameter)
 *                 at the bit-position designated by the bit offset operand (specified by the second
 *                 parameter) and clears the selected bit in the bit string to 0.
 ********************************************************************************************************/

extern asmlinkage unsigned short __arch_x86_bit_test_and_reset_word (unsigned short n, unsigned short bit) __asmlinkage;
extern asmlinkage unsigned int __arch_x86_bit_test_and_reset_doubleword (unsigned int n, unsigned int bit) __asmlinkage;
extern asmlinkage unsigned long long __arch_x86_bit_test_and_reset_quadword (unsigned long long n, unsigned long long bit) __asmlinkage;

#define __arch_bit_test_and_reset_short	__arch_x86_bit_test_and_reset_word
#define __arch_bit_test_and_reset_long		__arch_x86_bit_test_and_reset_doubleword
#define __arch_bit_test_and_reset_llong	__arch_x86_bit_test_and_reset_quadword

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline unsigned long long
__arch_x86_scan_bit_forward (const void* V, unsigned int length)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return __arch_x86_scan_bit_forward_quadword(value);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return __arch_x86_scan_bit_forward_doubleword(value);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return __arch_x86_scan_bit_forward_word(value);
	}

	case 1: {
		unsigned short value = * (unsigned char*) V & 0xff;
		return __arch_x86_scan_bit_forward_word(value);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_scan_bit_forward(V, length)	__arch_x86_scan_bit_forward((V), (length))

static inline unsigned long long
__arch_x86_scan_bit_backward (const void* V, unsigned int length)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return __arch_x86_scan_bit_backward_quadword(value);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return __arch_x86_scan_bit_backward_doubleword(value);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return __arch_x86_scan_bit_backward_word(value);
	}

	case 1: {
		unsigned short value = * (unsigned char*) V & 0xff;
		return __arch_x86_scan_bit_backward_word(value);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_scan_bit_backward(V, length)	__arch_x86_scan_bit_backward((V), (length))

static inline unsigned long long
__arch_x86_byte_swap (const void* V, unsigned int length)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return bswap64bit(value);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return bswap32bit(value);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return bswap16bit(value);
	}

	case 1: {
		unsigned char value = * (unsigned char*) V;
		return value;
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_byte_swap(V, length)	__arch_x86_byte_swap((V), (length))

static inline unsigned long long
__arch_x86_bit_test (const void* V, unsigned int length, unsigned int bit)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return __arch_x86_bit_test_quadword(value, bit);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return __arch_x86_bit_test_doubleword(value, bit);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return __arch_x86_bit_test_word(value, bit);
	}

	case 1: {
		unsigned char value = * (unsigned char*) V;
		return __arch_x86_bit_test_word(value, bit);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_bit_test(V, length, bit)	__arch_x86_bit_test((V), (length), (bit))

static inline unsigned long long
__arch_x86_bit_test_and_complement (const void* V, unsigned int length, unsigned int bit)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return __arch_x86_bit_test_and_complement_quadword(value, bit);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return __arch_x86_bit_test_and_complement_doubleword(value, bit);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return __arch_x86_bit_test_and_complement_word(value, bit);
	}

	case 1: {
		unsigned char value = * (unsigned char*) V;
		return __arch_x86_bit_test_and_complement_word(value, bit);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_bit_test_and_complement(V, length, bit)	__arch_x86_bit_test_and_complement((V), (length), (bit))

static inline unsigned long long
__arch_x86_bit_test_and_set (const void* V, unsigned int length, unsigned int bit)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return __arch_x86_bit_test_and_set_quadword(value, bit);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return __arch_x86_bit_test_and_set_doubleword(value, bit);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return __arch_x86_bit_test_and_set_word(value, bit);
	}

	case 1: {
		unsigned char value = * (unsigned char*) V;
		return __arch_x86_bit_test_and_set_word(value, bit);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_bit_test_and_set(V, length, bit)	__arch_x86_bit_test_and_set ((V), (length), (bit))

static inline unsigned long long
__arch_x86_bit_test_and_reset (const void* V, unsigned int length, unsigned int bit)
{
	function_precondition ( V != NULL );

	switch ( length ) {

	case sizeof(long long): {
		unsigned long long value = * (unsigned long long*) V;
		return __arch_x86_bit_test_and_reset_quadword(value, bit);
	}

	case sizeof(int): {
		unsigned int value = * (unsigned int*) V;
		return __arch_x86_bit_test_and_reset_doubleword(value, bit);
	}

	case sizeof(short): {
		unsigned short value = * (unsigned short*) V;
		return __arch_x86_bit_test_and_reset_word(value, bit);
	}

	case 1: {
		unsigned char value = * (unsigned char*) V;
		return __arch_x86_bit_test_and_reset_word(value, bit);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operand at %p (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, length);

	return length * BITS_IN_BYTE;
}

#define __arch_bit_test_and_reset(V, length, bit)	__arch_x86_bit_test_and_reset((V), (length), (bit))

static inline uint16_t
bswap16bit (uint16_t x)
{
   return ((x & 0xff) << 8) | ((x >> 8) & 0xff);
}

static inline uint32_t
bswap32bit (uint32_t x)
{
	return __arch_x86_byte_swap_doubleword (x);
}

static inline uint64_t
bswap64bit (uint64_t x)
{
	return __arch_x86_byte_swap_quadword (x);
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_BITS_MANIPULATION_H__ */
