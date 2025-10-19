
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: limits.h                                                                           **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_LIMITS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_LIMITS_H__ __FILE__

#ifdef __x86_64__

#	define CHAR_BITS	8		/* number of bits in a char */

#	define UCHAR_MAX	255					/* max value for an unsigned char */
#	define SCHAR_MAX	127					/* max value for a signed char */
#	define SCHAR_MIN	(-SCHAR_MAX - 1)	/* min value for a signed char */

#ifdef __CHAR_UNSIGNED__
#	define CHAR_MAX	UCHAR_MAX
#	define CHAR_MIN	0
#else
#	define CHAR_MAX	SCHAR_MAX
#	define CHAR_MIN	SCHAR_MIN
#endif

#	define USHRT_MAX	65535				/* max value for an unsigned short */
#	define SHRT_MAX	32767				/* max value for a short */
#	define SHRT_MIN	(-SHRT_MAX - 1)	/* min value for a short */

#	define UINT_MAX	4294967295U		/* max value for an unsigned int */
#	define INT_MAX		2147483647		/* max value for an int */
#	define INT_MIN		(-INT_MAX - 1)	/* min value for an int */

#	define ULONG_MAX	18446744073709551615UL	/* max value for an unsigned long */
#	define LONG_MAX	9223372036854775807L		/* max value for a long */
#	define LONG_MIN	(-LONG_MAX - 1L)			/* min value for a long */

#	define SSIZE_MAX	LONG_MAX		/* max value for a ssize_t */
#	define SSIZE_MIN	LONG_MIN		/* min value for a ssize_t */
#	define SIZE_T_MAX	ULONG_MAX	/* max value for a size_t */

#	define ULLONG_MAX	18446744073709551615ULL	/* max unsigned long long */
#	define LLONG_MAX	9223372036854775807LL	/* max signed long long */
#	define LLONG_MIN	(-LLONG_MAX - 1LL) /* min signed long long */

#	define UQUAD_MAX	0xffffffffffffffffULL		/* max unsigned quad */
#	define QUAD_MAX	0x7fffffffffffffffLL		/* max signed quad */
#	define QUAD_MIN	(-0x7fffffffffffffffLL-1)	/* min signed quad */

#	define LONG_BITS	64
#	define WORD_BITS	32

#	undef WCHAR_MIN
#	define WCHAR_MIN	(-0x7fffffff-1)	/* min value for a wchar_t */
#	undef WCHAR_MAX
#	define WCHAR_MAX	0x7fffffff			/* max value for a wchar_t */

#define DBL_DIG		__DBL_DIG__
#define DBL_MAX		__DBL_MAX__
#define DBL_MIN		__DBL_MIN__

#define FLT_DIG		__FLT_DIG__
#define FLT_MAX		__FLT_MAX__
#define FLT_MIN		__FLT_MIN__

#define PRECISION(value)								\
	_Generic(value,										\
				unsigned char			: 8,				\
				unsigned short			: 16,				\
				unsigned int 			: 32,				\
				unsigned long			: 64,				\
				unsigned long long	: 64,				\
				signed char				: 7,				\
				signed short			: 15,				\
				signed int				: 31,				\
				signed long				: 63,				\
				signed long long		: 63)

#elif defined(__x86_32__)	|| defined(__i386__)

#	define CHAR_BITS	8		/* number of bits in a char */

#	define UCHAR_MAX	255					/* max value for an unsigned char */
#	define SCHAR_MAX	127					/* max value for a signed char */
#	define SCHAR_MIN	(-SCHAR_MAX - 1)	/* min value for a signed char */

#ifdef __CHAR_UNSIGNED__
#	define CHAR_MAX	UCHAR_MAX
#	define CHAR_MIN	0
#else
#	define CHAR_MAX	SCHAR_MAX
#	define CHAR_MIN	SCHAR_MIN
#endif

#	define USHRT_MAX	65535					/* max value for an unsigned short */
#	define SHRT_MAX	32767					/* max value for a short */
#	define SHRT_MIN	(-SHRT_MAX - 1)	/* min value for a short */

#	define UINT_MAX	4294967295U			/* max value for an unsigned int */
#	define INT_MAX		2147483647			/* max value for an int */
#	define INT_MIN		(-INT_MAX - 1)		/* min value for an int */

#	define ULONG_MAX	4294967295UL		/* max value for an unsigned long */
#	define LONG_MAX	2147483647L			/* max value for a long */
#	define LONG_MIN	(-LONG_MAX - 1L)	/* min value for a long */

#	define SSIZE_MAX	LONG_MAX		/* max value for a ssize_t */
#	define SSIZE_MIN	LONG_MIN		/* min value for a ssize_t */
#	define SIZE_T_MAX	ULONG_MAX	/* max value for a size_t */

#	define ULLONG_MAX	18446744073709551615ULL	/* max unsigned long long */
#	define LLONG_MAX	9223372036854775807LL	/* max signed long long */
#	define LLONG_MIN	(-LLONG_MAX - 1LL)		/* min signed long long */

#	define UQUAD_MAX	0xffffffffffffffffULL		/* max unsigned quad */
#	define QUAD_MAX	0x7fffffffffffffffLL		/* max signed quad */
#	define QUAD_MIN	(-0x7fffffffffffffffLL-1)	/* min signed quad */

#	define LONG_BITS	64
#	define WORD_BITS	32

#	undef WCHAR_MIN
#	define WCHAR_MIN	(-0x7fffffff-1)	/* min value for a wchar_t */
#	undef WCHAR_MAX
#	define WCHAR_MAX	0x7fffffff			/* max value for a wchar_t */

#define DBL_DIG		__DBL_DIG__
#define DBL_MAX		__DBL_MAX__
#define DBL_MIN		__DBL_MIN__

#define FLT_DIG		__FLT_DIG__
#define FLT_MAX		__FLT_MAX__
#define FLT_MIN		__FLT_MIN__

#define PRECISION(value)								\
	_Generic(value,										\
				unsigned char			: 8,				\
				unsigned short			: 16,				\
				unsigned int 			: 32,				\
				unsigned long			: 32,				\
				unsigned long long	: 64,				\
				signed char				: 7,				\
				signed short			: 15,				\
				signed int				: 31,				\
				signed long				: 31,				\
				signed long long		: 63)

#else
#error Could not detect Intel/AMD x86 architecture - Either __x86_32__/__i386__ or __x86_64__ must be defined!
#endif /* __x86_64__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_LIMITS_H__ */
