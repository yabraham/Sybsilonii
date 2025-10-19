
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    function_invariants.h                                                           **
 **  Description: Macros and utilities to assure the invariants of a function.                    **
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

#if !defined ( __SYBSILONII_DEBUGGING_FUNCTION_INVARIANTS_H__ )
#define __SYBSILONII_DEBUGGING_FUNCTION_INVARIANTS_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <assertion.h>

/* ---------------------------------------------------------------------------------------------------- */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : function_condition / function_postcondition
 * -----------------------------------------------------------------------------------------------------
 * Description   : Assert the precondition / postcondition in the embodying function.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : condition - The condition (expression) that must be true.
 *******************************************************************************************************/

#if defined(DEBUG) || defined(UNIT_TEST)
#	define function_precondition(condition)				\
		__function_precondition__(condition, #condition, __func__, __FILE__, __LINE__)
#	define function_postcondition(condition)				\
		 __function_postcondition__(condition, #condition, __func__, __FILE__, __LINE__)
#	define function_precondition_loop(loop,condition)	\
		loop { __function_precondition__(condition, #condition, __func__, __FILE__, __LINE__); }
#	define function_postcondition_loop(loop,condition)	\
		loop { __function_postcondition__(condition, #condition, __func__, __FILE__, __LINE__); }
extern int __function_precondition__
	(int expr_result, const char* expr, const char* function, const char* filename, unsigned long line);
extern int __function_postcondition__
	(int expr_result, const char* expr, const char* function, const char* filename, unsigned long line);
#else
#	define function_precondition(condition)	{;}
#	define function_postcondition(condition)	{;}
#	define function_precondition_loop(loop,condition)	{;}
#	define function_postcondition_loop(loop,condition)	{;}
#endif /* defined(DEBUG) || defined(UNIT_TEST) */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : return_value_on / return_value_on_expected / return_value_on_unexpected
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return value if a / expected / unexpected condition is true.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : condition - The condition (expression).
 *                 value     - The value to return.
 *******************************************************************************************************/

#define return_value_on(condition,value) { if ( (condition) ) return (value); }
#define return_value_on_expected(condition,value) { if ( likely ( (condition) ) ) return (value); }
#define return_value_on_unexpected(condition,value) { if ( unlikely ( (condition) ) ) return (value); }

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : return_on / return_on_expected / return_on_unexpected
 * -----------------------------------------------------------------------------------------------------
 * Description   : Return void if a / expected / unexpected condition is true.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : condition - The condition (expression).
 *******************************************************************************************************/

#define return_on(condition) { if ( (condition) ) return; }
#define return_on_expected(condition,value) { if ( likely ( (condition) ) ) return; }
#define return_on_unexpected(condition,value) { if ( unlikely ( (condition) ) ) return; }

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DEBUGGING_FUNCTION_INVARIANTS_H__ */
