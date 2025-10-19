
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    function_try_catch_block.h                                                      **
 **  Description: Macros for mimicking C++ try and catch exception handling in ANSI C.            **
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

#if !defined ( __SYBSILONII_UTILITIES_FUNCTION_TRY_CATCH_BLOCK_H__ )
#define __SYBSILONII_UTILITIES_FUNCTION_TRY_CATCH_BLOCK_H__ __FILE__

#include <types.h>
#include <standards.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct {
	int					error_code;
	unsigned int		line;
	const void		*	function;
} error_condition_t;

#define try_block											\
	{															\
		error_condition_t __error_status__ = {		\
				.error_code	= -1,							\
				.line			= 0,							\
				.function	= __func__,					\
			};													\
		do

#define try_enclose																						\
	while ( __error_status__.error_code = 0, __error_status__.line = __LINE__, 0 );

#define throw_error_code(code)							\
	{																\
		__error_status__.error_code	= (code);		\
		__error_status__.line			= __LINE__;		\
		__error_status__.function		= __func__;		\
		break;													\
	}

#define throw_generic_error								\
	{																\
		__error_status__.error_code	= 1;				\
		__error_status__.line			= __LINE__;		\
		__error_status__.function		= __func__;		\
		break;													\
	}

#define catch_block_errors				switch ( __error_status__.error_code )
#define catch_block_generic_error	if ( __error_status__.error_code != 0 )
#define catch_block_enclose			}

#define caught_error_value				(__error_status__.error_code)
#define caught_error_line				(__error_status__.line)
#define caught_error_function			(__error_status__.function)

#define case_error_code(code)			case (code)
#define case_error_unspecified()		default
#define error_case_end					break

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_FUNCTION_TRY_CATCH_BLOCK_H__ */
