
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    crc32.h                                                                         **
 **  Description: Compute the CRC32 value of a 8/16/32/64bit message.                             **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_UTILITIES_CRC32_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_UTILITIES_CRC32_H__ __FILE__

#ifndef __ASSEMBLY__
#include <types.h>
#endif /* __ASSEMBLY__ */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : crc32
 * -----------------------------------------------------------------------------------------------------
 * Description: Compute CRC32 value (w/ polynomial of 11EDC6F41h) incrementally of a given message.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @message - The 8/16/32/64bit message to compute CRC32 value of.
 *                 @crc_value - A previous CRC32 value for incrementally computing CRC32 of arbitrary
 *                              sized message.
 * Return        : The CRC32 value of the given message @message.
 *******************************************************************************************************/

#define __ARCH_HAS_CRC32_INSTRUCTIONS__

#ifndef __ASSEMBLY__

extern asmlinkage leafcall uint8_t __arch_x86_crc32_byte (const uint8_t message, uint8_t crc_value) __asmlinkage __leafcall;
extern asmlinkage leafcall uint16_t __arch_x86_crc32_word (const uint16_t message, uint16_t crc_value) __asmlinkage __leafcall;
extern asmlinkage leafcall uint32_t __arch_x86_crc32_doubleword (const uint32_t message, uint32_t crc_value) __asmlinkage __leafcall;
extern asmlinkage leafcall uint64_t __arch_x86_crc32_quadword (const uint64_t message, uint64_t crc_value) __asmlinkage __leafcall;

#endif /* __ASSEMBLY__ */

#define __arch_crc32_byte	__arch_x86_crc32_byte
#define __arch_crc32_short	__arch_x86_crc32_word
#define __arch_crc32_long	__arch_x86_crc32_doubleword
#define __arch_crc32_llong	__arch_x86_crc32_quadword

#define __arch_crc32	__arch_x86_crc32

#ifndef __ASSEMBLY__

static inline unsigned long
__arch_x86_crc32 (const void *const V, void *const value, unsigned int length)
{
	assert ( V != NULL );
	assert ( value != NULL );

	switch ( length ) {

#ifdef __x86_64__
	case sizeof(uint64_t): {
		const uint64_t _V = V;
		uint64_t *const _value = value;
		return __arch_x86_crc32_quadword(_V, *_value);
	}
#endif /* __x86_64__ */

	case sizeof(uint32_t): {
		const uint32_t _V = V;
		uint32_t *const _value = value;
		return __arch_x86_crc32_doubleword(_V, *_value);
	}

	case sizeof(uint16_t): {
		const uint16_t _V = V;
		uint16_t *const _value = value;
		return __arch_x86_crc32_word(_V, *_value);
	}

	case 1: {
		const uint8_t _V = V;
		uint8_t *const _value = value;
		return _value = __arch_x86_crc32_byte(_V, *_value);
	}

	} /* switch */

	assert_bug_descriptive (0,, "The size of the operands at (%p,%p) (%zu bytes) is invalid! "
		"(not supported by the x86 architecture)", V, value, length);

	return 0;
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_ARCHITECTURE_X86_UTILITIES_CRC32_H__ */
