
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    assertion.c                                                                     **
 **  Description: String manipulation and formatting (e.g. strncpy, strncat) functions for boot.  **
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
 * - Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 * - Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 * - The name of the author may not be used to endorse or promote products
 *   derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR “AS IS” AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <printf.h>
#include <stdarg.h>
#include <system.h>
#include <console.h>
#include <machine/processor.h>
#include <utilities/function_macros.h>
#include <architecture/assertion.h>
#ifdef CONFIG_KERNEL_DEBUGGING_STACKTRACE
#	include <debugging/stacktrace.h>
#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE */
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#undef __cpu_halt
#define __cpu_halt()

#define PRINT_HEADER	\
	printf(__CONSOLE_ENDL "_______________________________________________________________________________________________ " __CONSOLE_ENDL);	\
	printf("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! " __CONSOLE_ENDL "\n")

#define PRINT_FOOTER	\
	printf(__CONSOLE_ENDL "_______________________________________________________________________________________________ " __CONSOLE_ENDL "\n")

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void print_warning (const char* expr, const char* desc_fmt, const char* function, const char* filename, unsigned long line, va_list args);
static inline void print_error (const char* expr, const char* desc_fmt, const char* function, const char* filename, unsigned long line, va_list args);
static inline void print_bug (const char* expr, const char* desc_fmt, const char* function, const char* filename, unsigned long line, va_list args);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __assert__
 * ----------------------------------------------------------------------------------------------------
 * Description   : Validate the expression @expr_result is true, otherwise produce an error message
 *                 with information on the error and the offending code and halt the system.
 * Return        : Return the result of the expression (@expr_result).
 * ----------------------------------------------------------------------------------------------------
 * Notes         : This function halts the system.
 ******************************************************************************************************/

extern int
__assert__ (int expr_result, const char* expr, const char* function, const char* filename, unsigned long line)
{
	if ( unlikely (!expr_result) ) {
		printf("\n\r.-------------------------------------------------------------------------------------------------------------------------------."
				 __CONSOLE_ENDL "(!) FAILURE: The assertion of the expression - " __CONSOLE_ENDL "                ‘%s’ " __CONSOLE_ENDL "                 (line %lu in file ‘%s’) " __CONSOLE_ENDL "             FAILED during "
				 "execution of function ‘%s’ on CPU %u.\n",
				 expr, line, filename, function, __sys_current_cpu_index);
		__sys_disable_interrupts();
#if defined CONFIG_KERNEL_DEBUGGING_STACKTRACE && defined CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE
		__sys_print_stacktrace();
#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE && CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE */
		for (;;); __cpu_halt();
	}

	return !expr_result;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __function_precondition__ / __function_postcondition__
 * ----------------------------------------------------------------------------------------------------
 * Description   : Validate the expression @expr_result is true, otherwise produce an error message
 *                 with information on the error and the offending code and halt the system.
 * Return        : Return the result of the expression (@expr_result).
 * ----------------------------------------------------------------------------------------------------
 * Notes         : This function halts the system.
 ******************************************************************************************************/

extern int
__function_precondition__ (int expr_result, const char* expr, const char* function, const char* filename, unsigned long line)
{
	if ( unlikely (!expr_result) ) {
		printf("\n\r.-------------------------------------------------------------------------------------------------------------------------------."
				 __CONSOLE_ENDL "(!) FAILURE: The precondition of function ‘%s’ FAILED on CPU %d ! " __CONSOLE_ENDL "              : ‘%s’ (line %lu in file ‘%s’) " __CONSOLE_ENDL,
				 function, __sys_current_cpu_index, expr, line, filename);
		__sys_disable_interrupts();
#if defined CONFIG_KERNEL_DEBUGGING_STACKTRACE && defined CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE
		__sys_print_stacktrace();
#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE && CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE */
		for (;;) __cpu_halt();
	}

	return !expr_result;
}

extern int
__function_postcondition__ (int expr_result, const char* expr, const char* function, const char* filename, unsigned long line)
{
	if ( unlikely (!expr_result) ) {
		printf("\r.-------------------------------------------------------------------------------------------------------------------------------."
				 __CONSOLE_ENDL "(!) FAILURE: The postcondition of function ‘%s’ FAILED on CPU %d ! " __CONSOLE_ENDL "              : ‘%s’ (line %lu in file ‘%s’) " __CONSOLE_ENDL,
				 function, __sys_current_cpu_index, expr, line, filename);
		__sys_disable_interrupts();
#if defined CONFIG_KERNEL_DEBUGGING_STACKTRACE && defined CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE
		__sys_print_stacktrace();
#endif /* CONFIG_KERNEL_DEBUGGING_STACKTRACE && CONFIG_KERNEL_DEBUGGING_ASSERTION_STACKTRACE */
		for (;;) __cpu_halt();
	}

	return !expr_result;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __assert_warning_descriptive___
 * ----------------------------------------------------------------------------------------------------
 * Description   : Validate the expression @expr_result is true, otherwise produces an error message
 *                 with textual description supplied by the user.
 * Return        : Return the result of the expression (@expr_result).
 * ----------------------------------------------------------------------------------------------------
 * Notes         : This function does not halt the system.
 ******************************************************************************************************/

extern int
__assert_warning_descriptive__ (int expr_result, const char* expr, const char* desc_fmt,
										  const char* function, const char* filename, unsigned long line, ...)
{
	va_list args;
	va_start(args, line);

	if ( unlikely (!expr_result) )
		print_warning(expr, desc_fmt, function, filename, line, args);

	va_end(args);

	return !expr_result;
}

extern void
__print_warning_message__ (const char* expr, const char* desc_fmt,
									const char* function, const char* filename, unsigned long line, ...)
{
	va_list args;
	va_start(args, line);

	print_warning(expr, desc_fmt, function, filename, line, args);

	va_end(args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __assert_error_descriptive__
 * ----------------------------------------------------------------------------------------------------
 * Description   : Validate the expression @expr_result is true, otherwise produce an error message
 *                 with textual description supplied by the user and halt the system.
 * Return        : Return the result of the expression (@expr_result).
 * ----------------------------------------------------------------------------------------------------
 * Notes         : This function halts the system.
 ******************************************************************************************************/

extern int
__assert_error_descriptive__ (int expr_result, const char* expr, const char* desc_fmt,
										const char* function, const char* filename, unsigned long line, ...)
{
	va_list args;
	va_start(args, line);

	if ( unlikely (!expr_result) )
		print_warning(expr, desc_fmt, function, filename, line, args);

	va_end(args);

	return !expr_result;
}

extern void
__print_error_message__ (const char* expr, const char* desc_fmt,
								 const char* function, const char* filename, unsigned long line, ...)
{
	va_list args;
	va_start(args, line);

	print_error(expr, desc_fmt, function, filename, line, args);

	va_end(args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : __assert_bug_descriptive__
 * ----------------------------------------------------------------------------------------------------
 * Description   : Validate the expression @expr_result is true, otherwise produce an bug message
 *                 with textual description supplied by the user and halt the system.
 * Return        : Return the result of the expression (@expr_result).
 * ----------------------------------------------------------------------------------------------------
 * Notes         : This function halts the system.
 ******************************************************************************************************/

extern int
__assert_bug_descriptive__ (int expr_result, const char* expr, const char* desc_fmt,
									 const char* function, const char* filename, unsigned long line, ...)
{
	va_list args;
	va_start(args, line);

	if ( unlikely (!expr_result) )
		print_bug(expr, desc_fmt, function, filename, line, args);

	va_end(args);

	return !expr_result;
}

extern void
__print_bug_message__ (const char* expr, const char* desc_fmt,
							  const char* function, const char* filename, unsigned long line, ...)
{
	va_list args;
	va_start(args, line);

	print_bug(expr, desc_fmt, function, filename, line, args);

	va_end(args);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Private function implementation  |                                                          //
 //  V                                   V                                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
print_warning (const char* expr, const char* desc_fmt, const char* function,
					const char* filename, unsigned long line, va_list args)
{
	PRINT_HEADER;

	printf(" (!) WARNING in function ‘%s’ at line %lu in file ‘%s’ CPU %u" __CONSOLE_ENDL "  : ",
			 function, line, filename, __sys_current_cpu_index);

	vprintf(desc_fmt, args);

	puts(__CONSOLE_ENDL);

	__arch_warning_assert__();

	PRINT_FOOTER;
}

static inline void
print_error (const char* expr, const char* desc_fmt, const char* function,
					const char* filename, unsigned long line, va_list args)
{
	PRINT_HEADER;

	printf(" (!!) ERROR in function ‘%s’ at line %lu in file ‘%s’ CPU %u" __CONSOLE_ENDL "  : ",
			 function, line, filename, __sys_current_cpu_index);

	vprintf(desc_fmt, args);

	puts(__CONSOLE_ENDL);

	__arch_warning_assert__();

	PRINT_FOOTER;
}

static inline void
print_bug (const char* expr, const char* desc_fmt, const char* function,
			  const char* filename, unsigned long line, va_list args)
{
	PRINT_HEADER;

	printf(" (!!!) BUG in function ‘%s’ at line %lu in file ‘%s’ CPU %u" __CONSOLE_ENDL "  : ",
			 function, line, filename, __sys_current_cpu_index);

	vprintf(desc_fmt, args);

	puts(__CONSOLE_ENDL);

	__arch_warning_assert__();

	PRINT_FOOTER;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
