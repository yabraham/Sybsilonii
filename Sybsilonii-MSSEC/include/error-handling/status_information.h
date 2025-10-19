
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    status_information.h                                                            **
 **  Description: Header file for including all Sybsilonii-defined error and abstract classes.    **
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

#if !defined ( __SYBSILONII_STATUS_INFORMATION_H__ )
#define __SYBSILONII_STATUS_INFORMATION_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __ASSEMBLER__
#	include <types.h>
#	include <debugging/function_invariants.h>
#	include <utilities/stringify.h>
#	include <debug/debug_trace_print.h>
#	include <assertion.h>
#endif /* !__ASSEMBLER__ */
#include <error-handling/error_utility_macros.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined __ASSEMBLER__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct status_traits {
	unsigned int success		: 1;	/* Success (1) or failure (0)    */
	unsigned int warning		: 1;	/* Warning (1) or no warning (0) */
	unsigned int function	: 1;	/* Function (1) or system (0)    */
	unsigned int subsystem	: 1;	/* Subsystem (1) or not (0)      */
	unsigned int stack		: 1; 	/* Stack-based (1) or static (0) */
} status_traits_t;

#define _status_traits_success	1
#define _status_traits_failure	0
#define _status_traits_warning	1
#define _status_traits_function	1
#define _status_traits_system		0
#define _status_traits_subsystem	1
#define _status_traits_stack		1
#define _status_traits_static		0

typedef struct status_information {
	unsigned int			status_code;
	const char			*	status_name;
	const char			*	code_name;
	status_traits_t		traits;
	const char			*	description;
} status_information_t;

typedef struct system_status_information {
	status_information_t				status;		 /* Must be the very first element (i.e. @ zero offset) */
} system_status_information_t;

typedef struct subsystem_status_information {
	status_information_t		status;				 /* Must be the very first element (i.e. @ zero offset) */
	const char				*	subsystem_name;
} subsystem_status_information_t;

typedef struct function_status_information {
	status_information_t		status;				/* Must be the very first element (i.e. @ zero offset) */
	const char				*	function_name;
#ifdef DEBUG
	unsigned long				source_line;
	const char				*	source_filename;
#endif
} function_status_information_t;

typedef const status_information_t				* status_t;
typedef const system_status_information_t		* system_status_t;
typedef const subsystem_status_information_t	* subsystem_status_t;
typedef const function_status_information_t	* function_status_t;

#define define_system_error(_code,_descr)															\
	const system_status_information_t ___system_Status_ERROR_ ## _code ## ___ = {		\
		.status = {																							\
			.status_code = (_code),																		\
			.code_name	 = # _code,																		\
			.status_name = __stringify(___system_Status_ERROR_ ## _code ## ___),			\
			.description = (_descr),																	\
		},																										\
	}

#define define_system_warning(_code,_descr)															\
	const system_status_information_t ___system_Status_WARNING_ ## _code ## ___ = {		\
		.status = {																								\
			.status_code = (_code),																			\
			.code_name	 = # _code,																			\
			.status_name = __stringify(___system_Status_WARNING_ ## _code ## ___),			\
			.traits		 = { .success = 1,	.warning = 1, },										\
			.description = (_descr),																		\
		},																											\
	}

#define define_system_success(_code,_descr)															\
	const system_status_information_t ___system_Status_SUCCESS_ ## _code ## ___ = {		\
		.status = {																								\
			.status_code = (_code),																			\
			.code_name	 = # _code,																			\
			.status_name = __stringify(___system_Status_SUCCESS_ ## _code ## ___),			\
			.traits		 = { .success = 1,	.success = 1, },										\
			.description = (_descr),																		\
		},																											\
	}

#define define_subsystem_error(_subsys,_code,_descr)																			\
	const subsystem_status_information_t ___subsystem_Status_ERROR_ ## _subsys ## _ ## _code ## ___ = {		\
		.status = {																															\
			.status_code = (_code),																										\
			.code_name	 = # _code,																										\
			.status_name = __stringify(___subsystem_Status_ERROR_ ## _subsys ## _code ## ___),						\
			.description = (_descr),																									\
			.traits		 = { .subsystem	= 1, },																					\
		},																																		\
		.subsystem_name = __stringify(_subsys),																					\
	}

#define define_subsystem_warning(_subsys,_code,_descr)																		\
	const subsystem_status_information_t ___subsystem_Status_WARNING_ ## _subsys ## _ ## _code ## ___ = {		\
		.status = {																															\
			.status_code = (_code),																										\
			.code_name	 = # _code,																										\
			.status_name = __stringify(___subsystem_Status_WARNING_ ## _subsys ## _code ## ___),					\
			.description = (_descr),																									\
			.traits		 = { .subsystem = 1, .success = 1, .warning = 1, },												\
		},																																		\
		.subsystem_name = __stringify(_subsys),																					\
	}

#define define_subsystem_success(_subsys,_code,_descr)																			\
	const subsystem_status_information_t ___subsystem_Status_SUCCESS_ ## ## _subsys ## _ ## _code ## ___ = {		\
		.status = {																																\
			.status_code = (_code),																											\
			.code_name	 = # _code,																											\
			.status_name = __stringify(___subsystem_Status_SUCCESS_ ## _subsys ## _code ## ___),						\
			.description = (_descr),																										\
			.traits		 = { .subsystem = 1, .success = 1, .warning = 0, },													\
		},																																			\
		.subsystem_name = __stringify(_subsys),																						\
	}

#define define_function_error(_code,_descr)																	\
	static const function_status_information_t ___function_error_ ## _code ## ___ = {			\
		.status = {																										\
			.status_code = (_code),																					\
			.code_name	 = # _code,																					\
			.status_name = __stringify(___function_error_ ## _code ## ___),							\
			.traits		 = { .function = 1, },																	\
			.description = (_descr),																				\
		},																													\
		.function_name	 = __func__,																				\
		SET_FUNCTION_DEBUG_INFO(__LINE__, __FILE__)															\
	}

#define define_function_warning(_code,_descr)																\
	static const function_status_information_t ___function_warning_ ## _code ## ___ = {			\
		.status = {																										\
			.status_code = (_code),																					\
			.code_name	 = # _code,																					\
			.status_name = __stringify(___function_warning_ ## _code ## ___),							\
			.traits		 = { .success = 0,	.function = 1, .warning = 1, },							\
			.description = (_descr),																				\
		},																													\
		.function_name	 = __func__,																				\
		SET_FUNCTION_DEBUG_INFO(__LINE__, __FILE__)															\
	}

#define define_function_success(_code,_descr)																\
	static const function_status_information_t ___function_success_ ## _code ## ___ = {			\
		.status = {																										\
			.status_code = (_code),																					\
			.code_name	 = # _code,																					\
			.status_name = __stringify(___function_success_ ## _code ## ___),							\
			.traits		 = { .success = 1,	.function = 1, .warning = 0, },							\
			.description = (_descr),																				\
		},																													\
		.function_name	 = __func__,																				\
		SET_FUNCTION_DEBUG_INFO(__LINE__, __FILE__)															\
	}

#ifdef DEBUG
#	define SET_FUNCTION_DEBUG_INFO(_line,_file)		\
		.source_line	  = (_line),						\
		.source_filename = (_file),
#else
#	define SET_FUNCTION_DEBUG_INFO(_line,_file)
#endif	/* DEBUG */

#define system_error_reference(_code)		((status_t) (&___system_Status_ERROR_ ## _code ## ___))
#define system_warning_reference(_code)	((status_t) (&___system_Status_WARNING_ ## _code ## ___))
#define system_success_reference(_code)	((status_t) (&___system_Status_SUCCESS_ ## _code ## ___))

#define subsystem_error_reference(_subsys,_code)	((status_t) (&___subsystem_Status_ERROR_ ## _subsys ## _ ## _code ## ___))
#define subsystem_warning_reference(_subsys,_code)	((status_t) (&___subsystem_Status_WARNING_ ## _subsys ## _ ## _code ## ___))
#define subsystem_success_reference(_subsys,_code)	((status_t) (&___subsystem_Status_SUCCESS_ ## _subsys ## _ ## _code ## ___))

#define function_error_reference(_code)	((status_t) (&___function_error_ ## _code ## ___))
#define function_warning_reference(_code)	((status_t) (&___function_warning_ ## _code ## ___))
#define function_success_reference(_code)	((status_t) (&___function_success_ ## _code ## ___))

#define _status_code(_status)																																									\
	((_status) == SUCCESS ? Status_Code_OK : ((_status) != NULL ? static_cast(status_information_t*,_RmError(_status))->status_code : ~0u))

#define _status_code_name(_status)																																							\
	((_status) == SUCCESS ? "Status_Code_OK" : ((_status) != NULL ? static_cast(status_information_t*,_RmError(_status))->code_name : "[invalid]"))

#define _status_name(_status)																																					\
	((_status) == SUCCESS ? "SUCCESS" : ((_status) != NULL ? static_cast(status_information_t*,_RmError(_status))->status_name : "[invalid]"))

#define _status_description(_status)																																		\
	((_status) == SUCCESS ? "Success" : ((_status) != NULL ? static_cast(status_information_t*,_RmError(_status))->description : "[invalid]"))

#define _status_is_success(_status)	(((_status) == SUCCESS || (static_cast(status_information_t*,_RmError(_status))->traits.success)) || (_status) != NULL)
#define _status_is_error(_status)	((_status) == NULL || ((_status) != SUCCESS && (!(static_cast(status_information_t*,_RmError(_status))->traits.success)) 	\
													&& (!(static_cast(status_information_t*,_RmError(_status))->traits.warning))))
#define _status_is_warning(_status)	(_status_is_success(_RmError(_status)) && static_cast(status_information_t*,_RmError(_status))->traits.warning)

#define _status_is_associate_system(_status)		(static_cast(status_information_t*,_RmError(_status))->traits.system)
#define _status_is_associate_subsystem(_status)	(static_cast(status_information_t*,_RmError(_status))->traits.subsystem)
#define _status_is_associate_function(_status)	(static_cast(status_information_t*,_RmError(_status))->traits.function)
#define _status_is_stacked(_status)					(static_cast(status_information_t*,_RmError(_status))->traits.stack)

#if defined(DEBUG) && defined(assert)
#	define _status_assertion_system(_status)																																	\
		assert ( (_status != SUCCESS && !(static_cast(status_information_t*,_RmError(_status))->traits.system)) || (_status == SUCCESS) ),
#	define _status_assertion_subsystem(_status)																																\
		assert ( (_status != SUCCESS && (static_cast(status_information_t*,_RmError(_status))->traits.subsystem)) || (_status == SUCCESS) ),
#	define _status_assertion_function(_status)																																\
		assert ( (_status != SUCESS && (static_cast(status_information_t*,_RmError(_status))->traits.function)) || (_status == SUCCESS) ),
#	define _status_assertion_stackable(_status)																																\
		assert ( (_status != SUCCESS && (static_cast(status_information_t*,_RmError(_status))->traits.stackable)) || (_status == SUCCESS) ),
#else
#	define _status_assertion_system(_status)		{;}
#	define _status_assertion_function(_status)	{;}
#endif /* DEBUG && assert */

#define _status_subsystem_name(_status)																												\
	(( _RmError(_status) == NULL ) ? NULL : (( static_cast(status_information_t*,_RmError(_status))->traits.subsystem )		\
		? static_cast(subsystem_status_information_t*,_RmError(_status))->subsystem_name : NULL))

#define _status_function_name(_status)																													\
	(( _RmError(_status) == NULL ) ? NULL : (( static_cast(status_information_t*,_RmError(_status))->traits.function )		\
		? static_cast(function_status_information_t*,_RmError(_status))->function_name : NULL))

#ifdef DEBUG
#	define _status_source_filename(_status)																											\
		(( _RmError(_status) == NULL ? ) NULL : (( static_cast(status_information_t*,_RmError(_status))->traits.function )	\
			? static_cast(function_status_information_t*,_RmError(_status))->source_filename : NULL))
#	define _status_source_line(_status)																													\
		(( _RmError(_status) == NULL ? 0 : (( static_cast(status_information_t*,_RmError(_status))->traits.function )			\
			? static_cast(function_status_information_t*,_RmError(_status))->source_line : 0))
#endif /* DEBUG */

#define _error_code(_status)						_status_code(_status)
#define _error_code_name(_status)				_status_code_name(_status)
#define _error_name(_status)						_status_name(_status)
#define _error_description(_status)				_status_description(_status)
#define _error_subsystem_name(_status)			_status_subsystem_name(_status)
#define _error_function_name(_status)			_status_function_name(_status)
#ifdef DEBUG
#	define _error_source_line(_status)			_status_source_line(_status)
#	define _error_source_filename(_status)		_status_source_filename(_status)
#endif /* DEBUG */

#define _warning_code(_status)					_status_code(_status)
#define _warning_code_name(_status)				_status_code_name(_status)
#define _warning_name(_status)					_status_name(_status)
#define _warning_description(_status)			_status_description(_status)
#define _warning_subsystem_name(_status)		_status_subsystem_name(_status)
#define _warning_function_name(_status)		_status_function_name(_status)
#ifdef DEBUG
#	define _warning_source_line(_status)		_status_source_line(_status)
#	define _warning_source_filename(_status)	_status_source_filename(_status)
#endif /* DEBUG */

#define _success_code(_status)					_status_code(_status)
#define _success_code_name(_status)				_status_code_name(_status)
#define _success_name(_status)					_status_name(_status)
#define _success_description(_status)			_status_description(_status)
#define _success_subsystem_name(_status)		_status_subsystem_name(_status)
#define _success_function_name(_status)		_status_function_name(_status)
#ifdef DEBUG
#	define _success_source_line(_status)		_status_source_line(_status)
#	define _success_source_filename(_status)	_status_source_filename(_status)
#endif /* DEBUG */

#define SUCCESS	(_MkStatus(NULL))

#else	/* __ASSEMBLER__ */

#define SUCCESS	(__sys_POINTER_STATUS_MARKER)

#endif /* !__ASSEMBLER__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_STATUS_INFORMATION_H__ */
