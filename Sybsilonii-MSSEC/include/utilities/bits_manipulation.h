
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bits_manipulation.h                                                             **
 **  Description: Manipulating bits and bytes in an efficient manner, coded in a way to allow     **
 **               even more efficient implementation of the assembler.                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   Most of the code, algorithms and ideas were taken from the book                             **
 **    "Hacks Delight" by Henry S. Warren, 2008. Addison Wesley ISBN 978-0-201-91465-8.           **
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

/* _____________________________________________________________________________________________
 *
 *                            --- NOTICE --- NOTICE --- NOTICE ---
 *
 * If your compiler refuses to inline the functions implemented here (you can inspect its
 * assembler output -- e.g. with GCC using the -S flag) you'll be better off copy-paste the
 * necessary functions you need directly into your code to avoid the function call overhead
 * which -- in the case of the functions here -- takes a considerable percentage of the
 * execution time (you can see this using a performance profiler such as the GNU gprofiler).
 * This is because the funtions here implemented mostly (if not fully) with bit-wise (OR, AND,
 * XOR, etc.) instructions which virtually on all machines are the fastest machine instructions
 * available in the CPU's ALU.
 * There is a function for each word length (byte, 16bit word, 32bit word and 64bit word)
 * because of performance consideration (some machines perform better on some length than
 * other lengths).
 * _____________________________________________________________________________________________
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_UTILITIES_BITS_MANIPULATION_H__ )
#define __SYBSILONII_UTILITIES_BITS_MANIPULATION_H__ __FILE__

#include <types.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* Flip bits */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t flip_bits_8bit (register uint8_t x);
static inline uint16_t flip_bits_16bit (register uint16_t x);
static inline uint32_t flip_bits_32bit (register uint32_t x);
static inline uint64_t flip_bits_64bit (register uint64_t x);

#define flip_bits(x) \
	_Generic((x), 																						\
		int8_t		: flip_bits_8bit(x),		uint8_t		: flip_bits_8bit(x),			\
		int16_t		: flip_bits_16bit(x),	uint16_t		: flip_bits_16bit(x),		\
		int32_t 		: flip_bits_32bit(x),	uint32_t 	: flip_bits_32bit(x),		\
		int64_t		: flip_bits_64bit(x),	uint64_t		: flip_bits_64bit(x),		\
		bool			: flip_bits_8bit(x)															\
	)

/* Rotate a bit-package left by n bits (e.g. 0100_1110 => 0111_0010) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t rotate_left_n_8bit (register uint8_t x, register int n);
static inline uint16_t rotate_left_n_16bit (register uint16_t x, register int n);
static inline uint32_t rotate_left_n_32bit (register uint32_t x, register int n);
static inline uint64_t rotate_left_n_64bit (register uint64_t x, register int n);

#define rotate_left_n(x,n) \
	_Generic((x), 																												\
		int8_t		: rotate_left_n_8bit((x),(n)),	uint8_t		: rotate_left_n_8bit((x),(n)),		\
		int16_t		: rotate_left_n_16bit((x),(n)),	uint16_t		: rotate_left_n_16bit((x),(n)),		\
		int32_t 		: rotate_left_n_32bit((x),(n)),	uint32_t 	: rotate_left_n_32bit((x),(n)),		\
		int64_t		: rotate_left_n_64bit((x),(n)),	uint64_t		: rotate_left_n_64bit((x),(n)),		\
		bool			: rotate_left_n_8bit((x),(n))																		\
	)

/* Rotate a bit-package right by n bits (e.g. 0100_1110 => 1100_1001) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t rotate_right_n_8bit (register uint8_t x, register int n);
static inline uint16_t rotate_right_n_16bit (register uint16_t x, register int n);
static inline uint32_t rotate_right_n_32bit (register uint32_t x, register int n);
static inline uint64_t rotate_right_n_64bit (register uint64_t x, register int n);

#define rotate_right_n(x,n) \
	_Generic((x), 																												\
		int8_t		: rotate_right_n_8bit((x),(n)),	uint8_t		: rotate_right_n_8bit((x),(n)),		\
		int16_t		: rotate_right_n_16bit((x),(n)),	uint16_t		: rotate_right_n_16bit((x),(n)),		\
		int32_t 		: rotate_right_n_32bit((x),(n)),	uint32_t 	: rotate_right_n_32bit((x),(n)),		\
		int64_t		: rotate_right_n_64bit((x),(n)),	uint64_t		: rotate_right_n_64bit((x),(n)),		\
		bool			: rotate_right_n_8bit((x),(n))																	\
	)

/* Turn the right-most 1bit off (e.g. 0110_0110 => 0110_0100) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t turnoff_rightmost_1bit_8bit (register uint8_t x);
static inline uint16_t turnoff_rightmost_1bit_16bit (register uint16_t x);
static inline uint32_t turnoff_rightmost_1bit_32bit (register uint32_t x);
static inline uint64_t turnoff_rightmost_1bit_64bit (register uint64_t x);

#define turnoff_rightmost_1bit(x) \
	_Generic((x), 																														\
		int8_t		: turnoff_rightmost_1bit_8bit(x),	uint8_t		: turnoff_rightmost_1bit_8bit(x),		\
		int16_t		: turnoff_rightmost_1bit_16bit(x),	uint16_t		: turnoff_rightmost_1bit_16bit(x),		\
		int32_t 		: turnoff_rightmost_1bit_32bit(x),	uint32_t 	: turnoff_rightmost_1bit_32bit(x),		\
		int64_t		: turnoff_rightmost_1bit_64bit(x),	uint64_t		: turnoff_rightmost_1bit_64bit(x),		\
		bool			: turnoff_rightmost_1bit_8bit(x)																			\
	)

/* Turn the right-most 0bit on (e.g. 1010_0111 => 1010_1111) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t turnon_rightmost_0bit_8bit (register uint8_t x);
static inline uint16_t turnon_rightmost_0bit_16bit (register uint16_t x);
static inline uint32_t turnon_rightmost_0bit_32bit (register uint32_t x);
static inline uint64_t turnon_rightmost_0bit_64bit (register uint64_t x);

#define turnon_rightmost_0bit(x) \
	_Generic((x), 																														\
		int8_t		: turnon_rightmost_0bit_8bit(x),		uint8_t		: turnon_rightmost_0bit_8bit(x),			\
		int16_t		: turnon_rightmost_0bit_16bit(x),	uint16_t		: turnon_rightmost_0bit_16bit(x),		\
		int32_t 		: turnon_rightmost_0bit_32bit(x),	uint32_t 	: turnon_rightmost_0bit_32bit(x),		\
		int64_t		: turnon_rightmost_0bit_64bit(x),	uint64_t		: turnon_rightmost_0bit_64bit(x),		\
		bool			: turnon_rightmost_0bit_8bit(x)																			\
	)

/* Isolate right-most 1bit (e.g. 1100_1100 => 0000_0100) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t isolate_rightmost_1bit_8bit (register uint8_t x);
static inline uint16_t isolate_rightmost_1bit_16bit (register uint16_t x);
static inline uint32_t isolate_rightmost_1bit_32bit (register uint32_t x);
static inline uint64_t isolate_rightmost_1bit_64bit (register uint64_t x);

#define isolate_rightmost_1bit(x) \
	_Generic((x), 																														\
		int8_t		: isolate_rightmost_1bit_8bit(x),	uint8_t		: isolate_rightmost_1bit_8bit(x),		\
		int16_t		: isolate_rightmost_1bit_16bit(x),	uint16_t		: isolate_rightmost_1bit_16bit(x),		\
		int32_t 		: isolate_rightmost_1bit_32bit(x),	uint32_t 	: isolate_rightmost_1bit_32bit(x),		\
		int64_t		: isolate_rightmost_1bit_64bit(x),	uint64_t		: isolate_rightmost_1bit_64bit(x),		\
		bool			: isolate_rightmost_1bit_8bit(x)																			\
	)

/* Isolate right-most 0bit (e.g. 1100_1111 => 0001_0000) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t isolate_rightmost_0bit_8bit (register uint8_t x);
static inline uint16_t isolate_rightmost_0bit_16bit (register uint16_t x);
static inline uint32_t isolate_rightmost_0bit_32bit (register uint32_t x);
static inline uint64_t isolate_rightmost_0bit_64bit (register uint64_t x);

#define isolate_rightmost_0bit(x) \
	_Generic((x), 																														\
		int8_t		: isolate_rightmost_0bit_8bit(x),	uint8_t		: isolate_rightmost_0bit_8bit(x),		\
		int16_t		: isolate_rightmost_0bit_16bit(x),	uint16_t		: isolate_rightmost_0bit_16bit(x),		\
		int32_t 		: isolate_rightmost_0bit_32bit(x),	uint32_t 	: isolate_rightmost_0bit_32bit(x),		\
		int64_t		: isolate_rightmost_0bit_64bit(x),	uint64_t		: isolate_rightmost_0bit_64bit(x),		\
		bool			: isolate_rightmost_0bit_8bit(x)																			\
	)

/* Form a mask which identifies the trailing zeros producing all ones if the parameter is zero
 *  (e.g. 0101_1000 => 0000_0111) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t form_mask_trail_0s_8bit (register uint8_t x);
static inline uint16_t form_mask_trail_0s_16bit (register uint16_t x);
static inline uint32_t form_mask_trail_0s_32bit (register uint32_t x);
static inline uint64_t form_mask_trail_0s_64bit(register uint64_t x);

#define form_mask_trail_0s(x) \
	_Generic((x), 																												\
		int8_t		: form_mask_trail_0s_8bit(x),		uint8_t		: form_mask_trail_0s_8bit(x),			\
		int16_t		: form_mask_trail_0s_16bit(x),	uint16_t		: form_mask_trail_0s_16bit(x),		\
		int32_t 		: form_mask_trail_0s_32bit(x),	uint32_t 	: form_mask_trail_0s_32bit(x),		\
		int64_t		: form_mask_trail_0s_64bit(x),	uint64_t		: form_mask_trail_0s_64bit(x),		\
		bool			: form_mask_trail_0s_8bit(x)																		\
	)

/* Form a mask which identifies the rightmost 1bit and the trailing zeros, producing all ones if
 * the parameter is zero (e.g. 0101_1000 => 0000_1111) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t form_mask_rightmost_1bit_trail_0s_8bit (register uint8_t x);
static inline uint16_t form_mask_rightmost_1bit_trail_0s_16bit (register uint16_t x);
static inline uint32_t form_mask_rightmost_1bit_trail_0s_32bit (register uint32_t x);
static inline uint64_t form_mask_rightmost_1bit_trail_0s_64bit (register uint64_t x);

#define form_mask_rightmost_1bit_trail_0s(x) \
	_Generic((x), 																																				\
		int8_t	: form_mask_rightmost_1bit_trail_0s_8bit(x),		uint8_t	: form_mask_rightmost_1bit_trail_0s_8bit(x),			\
		int16_t	: form_mask_rightmost_1bit_trail_0s_16bit(x),	uint16_t	: form_mask_rightmost_1bit_trail_0s_16bit(x),		\
		int32_t 	: form_mask_rightmost_1bit_trail_0s_32bit(x),	uint32_t : form_mask_rightmost_1bit_trail_0s_32bit(x),		\
		int64_t	: form_mask_rightmost_1bit_trail_0s_64bit(x),	uint64_t	: form_mask_rightmost_1bit_trail_0s_64bit(x),		\
		bool		: form_mask_rightmost_1bit_trail_0s_8bit(x)																						\
	)

/* Propagate the rightmost 1bit, producing all ones if the parameter is zero
 *  (e.g. 0101_1000 => 0101_1111) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t propagate_rightmost_1bit_8bit (register uint8_t x);
static inline uint16_t propagate_rightmost_1bit_16bit (register uint16_t x);
static inline uint32_t propagate_rightmost_1bit_32bit (register uint32_t x);
static inline uint64_t propagate_rightmost_1bit_64bit (register uint64_t x);

#define propagate_rightmost_1bit(x) \
	_Generic((x), 																															\
		int8_t		: propagate_rightmost_1bit_8bit(x),		uint8_t		: propagate_rightmost_1bit_8bit(x),		\
		int16_t		: propagate_rightmost_1bit_16bit(x),	uint16_t		: propagate_rightmost_1bit_16bit(x),	\
		int32_t 		: propagate_rightmost_1bit_32bit(x),	uint32_t 	: propagate_rightmost_1bit_32bit(x),	\
		int64_t		: propagate_rightmost_1bit_64bit(x),	uint64_t		: propagate_rightmost_1bit_64bit(x)	,	\
		bool			: propagate_rightmost_1bit_8bit(x)																			\
	)

/* Turn off contiguous rightmost string of 1bits (e.g. 0101_1000 => 0100_0000) */
/* --------------------------------------------------------------------------------------------------- */
static inline uint8_t turnoff_rightmost_string_1bit_8bit (register uint8_t x);
static inline uint16_t turnoff_rightmost_string_1bit_16bit (register uint16_t x);
static inline uint32_t turnoff_rightmost_string_1bit_32bit (register uint32_t x);
static inline uint64_t turnoff_rightmost_string_1bit_64bit (register uint64_t x);

#define turnoff_rightmost_string_1bit(x) \
	_Generic((x), 																																		\
		int8_t		: turnoff_rightmost_string_1bit_8bit(x),	uint8_t		: turnoff_rightmost_string_1bit_8bit(x),		\
		int16_t		: turnoff_rightmost_string_1bit_16bit(x),	uint16_t		: turnoff_rightmost_string_1bit_16bit(x),		\
		int32_t 		: turnoff_rightmost_string_1bit_32bit(x),	uint32_t 	: turnoff_rightmost_string_1bit_32bit(x),		\
		int64_t		: turnoff_rightmost_string_1bit_64bit(x),	uint64_t		: turnoff_rightmost_string_1bit_64bit(x),		\
		bool			: turnoff_rightmost_string_1bit_8bit(x)																				\
	)

/* Test whether the bit package (byte, word, etc.) is of the form 2^n (power of 2) */
/* --------------------------------------------------------------------------------------------------- */
static inline int test_powerof2_8bit (register uint8_t x);
static inline int test_powerof2_16bit (register uint16_t x);
static inline int test_powerof2_32bit (register uint32_t x);
static inline int test_powerof2_64bit (register uint64_t x);

#define test_powerof2(x) \
	_Generic((x), 																								\
		int8_t		: test_powerof2_8bit(x),	uint8_t		: test_powerof2_8bit(x),		\
		int16_t		: test_powerof2_16bit(x),	uint16_t		: test_powerof2_16bit(x),		\
		int32_t 		: test_powerof2_32bit(x),	uint32_t 	: test_powerof2_32bit(x),		\
		int64_t		: test_powerof2_64bit(x),	uint64_t		: test_powerof2_64bit(x),		\
		bool			: test_powerof2_8bit(x)																\
	)

/* Test whether the bit package (byte, word, etc.) is of the form 2^n -1 (all ones or zero) */
/* --------------------------------------------------------------------------------------------------- */
static inline int test_all_1s_or_0_8bit (register uint8_t x);
static inline int test_all_1s_or_0_16bit (register uint16_t x);
static inline int test_all_1s_or_0_32bit (register uint32_t x);
static inline int test_all_1s_or_0_64bit (register uint64_t x);

#define test_all_1s_or_0(x) \
	_Generic((x), 																										\
		int8_t		: test_all_1s_or_0_8bit(x),	uint8_t		: test_all_1s_or_0_8bit(x),		\
		int16_t		: test_all_1s_or_0_16bit(x),	uint16_t		: test_all_1s_or_0_16bit(x),		\
		int32_t 		: test_all_1s_or_0_32bit(x),	uint32_t 	: test_all_1s_or_0_32bit(x),		\
		int64_t		: test_all_1s_or_0_64bit(x),	uint64_t		: test_all_1s_or_0_64bit(x),		\
		bool			: test_all_1s_or_0_8bit(x)																	\
	)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : flip_bits_8bit
 * Description   : Reverse the bits in a 8 bits byte package.
 * -----------------------------------------------------------------------------------------------------
 * Input         : The byte value
 * Output        : The byte value with its bits reversed
 * -----------------------------------------------------------------------------------------------------
 * Notes         : On a RISC machine this algorithm might be implemented in 18 machine
 *                 instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                 For even faster implementation code the algorithm in Assembler using the
 *                 RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

static inline uint8_t
flip_bits_8bit(register uint8_t x)
{
	x = (x & 0x55) << 1 | (x & 0xAA) >> 1;
	x = (x & 0x33) << 2 | (x & 0xCC) >> 2;
	x = (x & 0x0F) << 4 | (x & 0xF0) >> 4;
	return x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : flip_bits_16bit
 * Description   : Reverse the bits in a 16 bits word package.
 * -----------------------------------------------------------------------------------------------------
 * Input         : The word value
 * Output        : The word value with its bits reversed
 * -----------------------------------------------------------------------------------------------------
 * Notes         : On a RISC machine this algorithm might be implemented in 24 machine
 *                 instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                 For even faster implementation code the algorithm in Assembler using the
 *                 RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

static inline uint16_t
flip_bits_16bit(register uint16_t x)
{
	x = (x & 0x5555) << 1 | (x & 0xAAAA) >> 1;
	x = (x & 0x3333) << 2 | (x & 0xCCCC) >> 2;
	x = (x & 0x0F0F) << 4 | (x & 0xF0F0) >> 4;
	x = (x & 0x00FF) << 8 | (x & 0xFF00) >> 8;
	return x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name  : flip_bits_32bit
 * Description    : Reverse the bits in a 32 bits double word package.
 * -----------------------------------------------------------------------------------------------------
 * Input          : The double word value
 * Output         : The double word value with its bits reversed
 * -----------------------------------------------------------------------------------------------------
 * Notes          : On a RISC machine this algorithm might be implemented in 30 machine
 *                  instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                  For even faster implementation code the algorithm in Assembler using the
 *                  RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

static inline uint32_t
flip_bits_32bit(register uint32_t x)
{
	x = (x & 0x55555555) << 1 	| (x & 0xAAAAAAAA) >> 1;
	x = (x & 0x33333333) << 2 	| (x & 0xCCCCCCCC) >> 2;
	x = (x & 0x0F0F0F0F) << 4 	| (x & 0xF0F0F0F0) >> 4;
	x = (x & 0x00FF00FF) << 8 	| (x & 0xFF00FF00) >> 8;
	x = (x & 0x0000FFFF) << 16 | (x & 0xFFFF0000) >> 16;
	return x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : flip_bits_64bit
 * Description   : Reverse the bits in a 64 bits quadword package.
 * -----------------------------------------------------------------------------------------------------
 * Input         : The quadword value
 * Output        : The quadword value with its bits reversed
 * -----------------------------------------------------------------------------------------------------
 * Notes         : On a RISC machine this algorithm might be implemented in 36 machine
 *                 instructions. For exact machine implementation, check the output of 'gcc -S'.
 *                 For even faster implementation code the algorithm in Assembler using the
 *                 RISC rlwimi (rotate left word immediate then mask insert) machine instruction.
 *******************************************************************************************************/

static inline uint64_t
flip_bits_64bit(register uint64_t x)
{
	x = (x & 0x5555555555555555LL) << 1 	| (x & 0xAAAAAAAAAAAAAAAALL) >> 1;
	x = (x & 0x3333333333333333LL) << 2 	| (x & 0xCCCCCCCCCCCCCCCCLL) >> 2;
	x = (x & 0x0F0F0F0F0F0F0F0FLL) << 4 	| (x & 0xF0F0F0F0F0F0F0F0LL) >> 4;
	x = (x & 0x00FF00FF00FF00FFLL) << 8 	| (x & 0xFF00FF00FF00FF00LL) >> 8;
	x = (x & 0x0000FFFF0000FFFFLL) << 16 	| (x & 0xFFFF0000FFFF0000LL) >> 16;
	x = (x & 0x00000000FFFFFFFFLL) << 32 	| (x & 0xFFFFFFFF00000000LL) >> 32;
	return x;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : turnoff_rightmost_1bit_8bit
 * Description   : Turns the right most 1bit off producing a zero if none (e.g. 0110_0110 => 0110_0100).
 ********************************************************************************************************/

static inline uint8_t
turnoff_rightmost_1bit_8bit(register uint8_t x)
{
	return x & (x - 1);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : turnoff_rightmost_1bit_16bit
 * Description   : Turns the right most 1bit off producing a zero if none (e.g. 0110_0110 => 0110_0100).
 ********************************************************************************************************/

static inline uint16_t
turnoff_rightmost_1bit_16bit(register uint16_t x)
{
	return x & (x - 1);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : turnoff_rightmost_1bit_32bit
 * Description   : Turns the right most 1bit off producing a zero if none (e.g. 0110_0110 => 0110_0100).
 ********************************************************************************************************/

static inline uint32_t
turnoff_rightmost_1bit_32bit(register uint32_t x)
{
	return x & (x - 1);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : turnoff_rightmost_1bit_64bit
 * Description   : Turns the right most 1bit off producing a zero if none (e.g. 0110_0110 => 0110_0100).
 ********************************************************************************************************/

static inline uint64_t
turnoff_rightmost_1bit_64bit(register uint64_t x)
{
	return x & (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnon_rightmost_0bit_8bit
 * Description   : Turn the right-most 0bit on (e.g. 1010_0111 => 1010_1111).
 *******************************************************************************************************/

static inline uint8_t
turnon_rightmost_0bit_8bit(register uint8_t x)
{
	return x | (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnon_rightmost_0bit_16bit
 * Description   : Turn the right-most 0bit on (e.g. 1010_0111 => 1010_1111).
 *******************************************************************************************************/

static inline uint16_t
turnon_rightmost_0bit_16bit(register uint16_t x)
{
	return x | (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnon_rightmost_0bit_32bit
 * Description   : Turn the right-most 0bit on (e.g. 1010_0111 => 1010_1111).
 *******************************************************************************************************/

static inline uint32_t
turnon_rightmost_0bit_32bit(register uint32_t x)
{
	return x | (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnon_rightmost_0bit_64bit
 * Description   : Turn the right-most 0bit on (e.g. 1010_0111 => 1010_1111).
 *******************************************************************************************************/

static inline uint64_t
turnon_rightmost_0bit_64bit(register uint64_t x)
{
	return x | (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_1bit_8bit
 * Description   : Isolate the right most 1bit producing zero if none (e.g. 1100_1100 => 0000_0100).
 *******************************************************************************************************/

static inline uint8_t
isolate_rightmost_1bit_8bit(register uint8_t x)
{
	return x & (-x);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_1bit_16bit
 * Description   : Isolate the right most 1bit producing zero if none (e.g. 1100_1100 => 0000_0100).
 *******************************************************************************************************/

static inline uint16_t
isolate_rightmost_1bit_16bit(register uint16_t x)
{
	return x & (-x);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_1bit_32bit
 * Description   : Isolate the right most 1bit producing zero if none (e.g. 1100_1100 => 0000_0100).
 *******************************************************************************************************/

static inline uint32_t
isolate_rightmost_1bit_32bit(register uint32_t x)
{
	return x & (-x);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_1bit_64bit
 * Description   : Isolate the right most 1bit producing zero if none (e.g. 1100_1100 => 0000_0100).
 *******************************************************************************************************/

static inline uint64_t
isolate_rightmost_1bit_64bit(register uint64_t x)
{
	return x & (-x);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_0bit_8bit
 * Description   : Isolate the right most 0bit producing zero if none (e.g. 1100_1111 => 0001_0000).
 *******************************************************************************************************/

static inline uint8_t
isolate_rightmost_0bit_8bit(register uint8_t x)
{
	return ~x & (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_0bit_16bit
 * Description   : Isolate the right most 0bit producing zero if none (e.g. 1100_1111 => 0001_0000).
 *******************************************************************************************************/

static inline uint16_t
isolate_rightmost_0bit_16bit(register uint16_t x)
{
	return ~x & (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_0bit_8bit
 * Description   : Isolate the right most 0bit producing zero if none (e.g. 1100_1111 => 0001_0000).
 *******************************************************************************************************/

static inline uint32_t
isolate_rightmost_0bit_32bit(register uint32_t x)
{
	return ~x & (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : isolate_rightmost_0bit_8bit
 * Description   : Isolate the right most 0bit producing zero if none (e.g. 1100_1111 => 0001_0000).
 *******************************************************************************************************/

static inline uint64_t
isolate_rightmost_0bit_64bit(register uint64_t x)
{
	return ~x & (x + 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_trail_0s_8bit
 * Description   : Form a mask which identifies the trailing zeros producing all ones if the parameter
 *                 is zero (e.g. 0101_1000 => 0000_0111).
 *******************************************************************************************************/

static inline uint8_t
form_mask_trail_0s_8bit(register uint8_t x)
{
	return ~x & (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_trail_0s_16bit
 * Description   : Form a mask which identifies the trailing zeros producing all ones if the parameter
 *                 is zero (e.g. 0101_1000 => 0000_0111).
 *******************************************************************************************************/

static inline uint16_t
form_mask_trail_0s_16bit(register uint16_t x)
{
	return ~x & (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_trail_0s_32bit
 * Description   : Form a mask which identifies the trailing zeros producing all ones if the parameter
 *                 is zero (e.g. 0101_1000 => 0000_0111).
 *******************************************************************************************************/

static inline uint32_t
form_mask_trail_0s_32bit(register uint32_t x)
{
	return ~x & (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_trail_0s_64bit
 * Description   : Form a mask which identifies the trailing zeros producing all ones if the parameter
 *                 is zero (e.g. 0101_1000 => 0000_0111).
 *******************************************************************************************************/

static inline uint64_t
form_mask_trail_0s_64bit(register uint64_t x)
{
	return ~x & (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_rightmost_1bit_trail_0s_8bit
 * Description   : Form a mask which identifies the rightmost 1bit and the trailing zeros, producing
 *                 all ones if the parameter is zero (e.g. 0101_1000 => 0000_1111).
 *******************************************************************************************************/

static inline uint8_t
form_mask_rightmost_1bit_trail_0s_8bit(register uint8_t x)
{
	return x ^ (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_rightmost_1bit_trail_0s_16bit
 * Description   : Form a mask which identifies the rightmost 1bit and the trailing zeros, producing
 *                 all ones if the parameter is zero (e.g. 0101_1000 => 0000_1111).
 *******************************************************************************************************/

static inline uint16_t
form_mask_rightmost_1bit_trail_0s_16bit(register uint16_t x)
{
	return x ^ (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_rightmost_1bit_trail_0s_32bit
 * Description   : Form a mask which identifies the rightmost 1bit and the trailing zeros, producing
 *                 all ones if the parameter is zero (e.g. 0101_1000 => 0000_1111).
 *******************************************************************************************************/

static inline uint32_t
form_mask_rightmost_1bit_trail_0s_32bit(register uint32_t x)
{
	return x ^ (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : form_mask_rightmost_1bit_trail_0s_64bit
 * Description   : Form a mask which identifies the rightmost 1bit and the trailing zeros, producing
 *                 all ones if the parameter is zero (e.g. 0101_1000 => 0000_1111).
 *******************************************************************************************************/

static inline uint64_t
form_mask_rightmost_1bit_trail_0s_64bit(register uint64_t x)
{
	return x ^ (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : propagate_rightmost_1bit_8bit
 * Description   : Propagate the rightmost 1bit, producing all ones if the parameter is zero
 *                 (e.g. 0101_1000 => 0101_1111).
 *******************************************************************************************************/

static inline uint8_t
propagate_rightmost_1bit_8bit(register uint8_t x)
{
	return x | (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : propagate_rightmost_1bit_16bit
 * Description   : Propagate the rightmost 1bit, producing all ones if the parameter is zero
 *                 (e.g. 0101_1000 => 0101_1111).
 *******************************************************************************************************/

static inline uint16_t
propagate_rightmost_1bit_16bit(register uint16_t x)
{
	return x | (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : propagate_rightmost_1bit_32bit
 * Description   : Propagate the rightmost 1bit, producing all ones if the parameter is zero
 *                 (e.g. 0101_1000 => 0101_1111).
 *******************************************************************************************************/

static inline uint32_t
propagate_rightmost_1bit_32bit(register uint32_t x)
{
	return x | (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : propagate_rightmost_1bit_64bit
 * Description   : Propagate the rightmost 1bit, producing all ones if the parameter is zero
 *                 (e.g. 0101_1000 => 0101_1111).
 *******************************************************************************************************/

static inline uint64_t
propagate_rightmost_1bit_64bit(register uint64_t x)
{
	return x | (x - 1);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnoff_rightmost_string_1bit_8bit
 * Description   : Turn off contiguous rightmost string of 1bits (e.g. 0101_1000 => 0100_0000).
 *******************************************************************************************************/

static inline uint8_t
turnoff_rightmost_string_1bit_8bit(register uint8_t x)
{
	return ((x | (x - 1)) + 1) & x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnoff_rightmost_string_1bit_16bit
 * Description   : Turn off contiguous rightmost string of 1bits (e.g. 0101_1000 => 0100_0000).
 *******************************************************************************************************/

static inline uint16_t
turnoff_rightmost_string_1bit_16bit(register uint16_t x)
{
	return ((x | (x - 1)) + 1) & x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnoff_rightmost_string_1bit_32bit
 * Description   : Turn off contiguous rightmost string of 1bits (e.g. 0101_1000 => 0100_0000).
 *******************************************************************************************************/

static inline uint32_t
turnoff_rightmost_string_1bit_32bit(register uint32_t x)
{
	return ((x | (x - 1)) + 1) & x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : turnoff_rightmost_string_1bit_64bit
 * Description   : Turn off contiguous rightmost string of 1bits (e.g. 0101_1000 => 0100_0000).
 *******************************************************************************************************/

static inline uint64_t
turnoff_rightmost_string_1bit_64bit(register uint64_t x)
{
	return ((x | (x - 1)) + 1) & x;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : test_powerof2_8bit
 * Description   : Test whether the given byte is power of 2.
 *******************************************************************************************************/

static inline int
test_powerof2_8bit(register uint8_t x)
{
	return (x & (x - 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : test_powerof2_16bit
 * Description   : Test whether the given word is power of 2.
 *******************************************************************************************************/

static inline int
test_powerof2_16bit(register uint16_t x)
{
	return (x & (x - 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : test_powerof2_32bit
 * Description   : Test whether the given double word is power of 2.
 *******************************************************************************************************/

static inline int
test_powerof2_32bit(register uint32_t x)
{
	return (x & (x - 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : test_powerof2_64bit
 * Description   : Test whether the given quadword is power of 2.
 *******************************************************************************************************/

static inline int
test_powerof2_64bit(register uint64_t x)
{
	return (x & (x - 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : test_all_1s_or_0_8bit
 * Description   : Test whether the given byte has all ones in it or it's zero.
 *******************************************************************************************************/

static inline int
test_all_1s_or_0_8bit(register uint8_t x)
{
	return (x & (x + 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name  : test_all_1s_or_0_16bit
 * Description    : Test whether the given word has all ones in it or it's zero.
 *******************************************************************************************************/

static inline int
test_all_1s_or_0_16bit(register uint16_t x)
{
	return (x & (x + 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name  : test_all_1s_or_0_32bit
 * Description    : Test whether the given double word has all ones in it or it's zero.
 *******************************************************************************************************/

static inline int
test_all_1s_or_0_32bit(register uint32_t x)
{
	return (x & (x + 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : test_all_1s_or_0_64bit
 * Description   : Test whether the given quadword has all ones in it or it's zero.
 *******************************************************************************************************/

static inline int
test_all_1s_or_0_64bit(register uint64_t x)
{
	return (x & (x + 1)) == 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_left_n_8bit
 * Description   : Rotate a 8bit datum left by n bits.
 *******************************************************************************************************/

static inline uint8_t
rotate_left_n_8bit(register uint8_t x, register int n)
{
	return (x << n) | (x >> (8 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_left_n_16bit
 * Description   : Rotate a 16bit datum left by n bits.
 *******************************************************************************************************/

static inline uint16_t
rotate_left_n_16bit(register uint16_t x, register int n)
{
	return (x << n) | (x >> (16 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_left_n_32bit
 * Description   : Rotate a 32bit datum left by n bits.
 *******************************************************************************************************/

static inline uint32_t
rotate_left_n_32bit(register uint32_t x, register int n)
{
	return (x << n) | (x >> (32 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_left_n_64bit
 * Description   : Rotate a 64bit datum left by n bits.
 *******************************************************************************************************/

static inline uint64_t
rotate_left_n_64bit(register uint64_t x, register int n)
{
	return (x << n) | (x >> (64 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_right_n_8bit
 * Description   : Rotate a 8bit datum right by n bits.
 *******************************************************************************************************/

static inline uint8_t
rotate_right_n_8bit(register uint8_t x, register int n)
{
	return (x >> n) | (x << (8 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_right_n_16bit
 * Description   : Rotate a 16bit datum right by n bits.
 *******************************************************************************************************/

static inline uint16_t
rotate_right_n_16bit(register uint16_t x, register int n)
{
	return (x >> n) | (x << (16 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_right_n_32bit
 * Description   : Rotate a 32bit datum right by n bits.
 *******************************************************************************************************/

static inline uint32_t
rotate_right_n_32bit(register uint32_t x, register int n)
{
	return (x >> n) | (x << (32 - n));
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : rotate_right_n_64bit
 * Description   : Rotate a 64bit datum right by n bits.
 *******************************************************************************************************/

static inline uint64_t
rotate_right_n_64bit(register uint64_t x, register int n)
{
	return (x >> n) | (x << (64 - n));
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITS_MANIPULATION_H__ */
