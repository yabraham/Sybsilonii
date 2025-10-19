
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.c                                                                        **
 **  Description: Memory manipulation (e.g. memcpy, memmove) functions for boot time init.        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 "Architectures Software Developer's Manual":     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The "Intel 64 and IA-32 Architectures Software Developer's Manual", Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The "Intel and IA-32 Architectures Software Developer's Manual", Volumes 2A, 2B, 2C & 2D,    **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The "Intel 64 and IA-32 Architectures Software Developer's Manual", Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include <utilities/bitsop_ffs_fls.h>
#include <utilities/bitsop_doz_max_min.h>
#include <utilities/function_macros.h>
#include <debugging.h>
#include <debug/debug_trace_print.h>
#include <memory_allocator.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function name : memmove
 * Notes         : Unlike the memcpy function, the memory areas can overlap.
 *******************************************************************************************************/

#if !defined(__ARCH_HAS_MEMMOVE_SUPPORT__) && !defined(__COMPILER_HAS_BUILTIN_MEMMOVE_FUNCTION__)
#if 0
extern void *
memmove (void *const dest, const void *const src, size_t size)
{
	function_precondition ( (size > 0 && dest != NULL) || size == 0 );
	function_precondition ( (size > 0 && src != NULL) || size == 0 );

	if ( unlikely ( dest == src || size == 0 ) )
		return dest;

	char* dest_byte = dest;
	const char* src_byte = src;

	if ( src < dest ) {

		dest_byte += size - 1;
		src_byte += size - 1;

		if ( alignment_of_pointer(dest_byte) >= alignof(long) && alignment_of_pointer(src_byte) >= alignof(long) ) {

			long* dest_long = (long *) dest_byte;
			const long* src_long = (long *) src_byte;

			while ( size >= sizeof(long) ) {
				*dest_long-- = *src_long--;
				size -= sizeof(long);
			}

			dest_byte = (char *) dest_long;
			src_byte = (char *) src_long;
		}

		while ( size-- > 0 )
			*dest_byte-- = *src_byte--;

	} else { /* src >= dest */

		if ( alignment_of_pointer(dest_byte) >= alignof(long) && alignment_of_pointer(src_byte) >= alignof(long) ) {

			long* dest_long = (long *) dest_byte;
			const long* src_long = (long *) src_byte;

			while ( size >= sizeof(long) ) {
				*dest_long++ = *src_long++;
				size -= sizeof(long);
			}

			dest_byte = (char *) dest_long;
			src_byte = (char *) src_long;

		}

		while ( size-- > 0 )
			*dest_byte++ = *src_byte++;
	}

	return dest;
}
#else
void *
memmove(void *s1, const void *s2, size_t n)
{
	if ( unlikely ( s1 == s2 || n == 0 ) )
		return s1;

	const char *f = s2;
	char *t = s1;

	if (f < t) {
		f += n;
		t += n;
		while (n-- > 0)
			*--t = *--f;
	} else {
		while (n-- > 0)
			*t++ = *f++;
	}
	return s1;
}
#endif
#endif /* !__ARCH_HAS_MEMMOVE_SUPPORT__ && !__COMPILER_HAS_BUILTIN_MEMMOVE_FUNCTION__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
