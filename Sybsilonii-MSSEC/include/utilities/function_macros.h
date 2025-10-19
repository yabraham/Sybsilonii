
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    function_macros.h                                                               **
 **  Description: General macros and function utilities.                                          **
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

#if !defined ( __SYBSILONII_UTILITIES_FUNCTION_MACROS_H__ )
#define __SYBSILONII_UTILITIES_FUNCTION_MACROS_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined STANDALONE
#	include <debugging/function_invariants.h>
#	include <utilities/function_try_catch_block.h>
#endif /* !STANDALONE */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define array_capacity(array)	(sizeof((array)) / sizeof(*(array)))
#define __arraycount(array)	array_capacity(array)

#define ARRAY_CAPACITY(array)	array_capacity(array)
#define ARRAY_SIZE(array)		array_capacity(array)

/*
 * offsetof - Return the offset in bytes of a member field of a structure.
 */
#ifndef offsetof
#	if defined( __COMPILER_HAS_BUILTIN_OFFSETOF_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#		if !defined(__compiler_builtin_offsetof)
#			error ERROR: The compiler builtin offsetof function (__compiler_builtin_offsetof) is not available.
#		endif /* !__compiler_builtin_offsetof */
#		define offsetof __compiler_builtin_offsetof
#	else /* !__COMPILER_HAS_BUILTIN_OFFSETOF_FUNCTION__ || !ENABLE_COMPILER_BUILTINS */
#		define offsetof(type,member)	((size_t)(&(((type*)0)->member)))
#	endif /* __COMPILER_HAS_BUILTIN_OFFSETOF_FUNCTION__ */
#endif /* offsetof */

/*
 * structof - Return a pointer to the containing structure of a member field.
 */
#ifndef structof
#	if defined( __COMPILER_HAS_BUILTIN_STRUCTOF_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#		if !defined(__compiler_builtin_structof)
#			error ERROR: The compiler builtin structof function (__compiler_builtin_structof) is not available.
#		endif /* !__compiler_builtin_structof */
#		define structof __compiler_builtin_structof
#	else /* !__COMPILER_HAS_BUILTIN_STRUCTOF_FUNCTION__ || !ENABLE_COMPILER_BUILTINS */
#		define structof(pointer,member,type)	((type *)((char *)(pointer) - offsetof(type,member)))
#	endif
#endif /* structof */

/*
 * structof_offset - Return a pointer to the containing structure of a member field given its offset (instead of name).
 */
#ifndef structof_offset
#	if defined( __COMPILER_HAS_BUILTIN_STRUCTOF_OFFSET_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#		if !defined(__compiler_builtin_structof_offset)
#			error ERROR: The compiler builtin structof_offset function (__compiler_builtin_structof_offset) is not available.
#		endif /* !__compiler_builtin_structof_offset */
#		define structof_offset __compiler_builtin_structof_offset
#	else /* !__COMPILER_HAS_BUILTIN_STRUCTOF_FUNCTION__ || !ENABLE_COMPILER_BUILTINS */
#		define structof_offset(pointer,offset,type)	((type *)((char *)(pointer) - offset))
#	endif
#endif /* structof_offset */

/*
 * member_sizeof - Return the sizeof in bytes of a member field of a structure.
 */
#ifndef member_sizeof
#	if defined( __COMPILER_HAS_BUILTIN_MEMBER_SIZEOF_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#		if !defined(__compiler_builtin_member_sizeof)
#			error ERROR: The compiler builtin member_sizeof function (__compiler_builtin_member_sizeof) is not available.
#		endif /* !__compiler_builtin_member_sizeof */
#		define member_sizeof __compiler_builtin_member_sizeof
#	else /* !__COMPILER_HAS_BUILTIN_MEMBER_SIZEOF_FUNCTION__ || !ENABLE_COMPILER_BUILTINS */
#		define member_sizeof(type,member)	(sizeof(((type*)0)->member))
#	endif /* __COMPILER_HAS_BUILTIN_MEMBER_SIZEOF_FUNCTION__ */
#endif /* member_sizeof */

/*
 * member_array_capacity - Return the number of slots in a member array field of a structure.
 */
#ifndef member_array_capacity
#	if defined( __COMPILER_HAS_BUILTIN_MEMBER_SIZEOF_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#		if !defined(__compiler_builtin_member_array_capacity)
#			error ERROR: The compiler builtin member_array_capacity function (__compiler_builtin_member_array_capacity) is not available.
#		endif /* !__compiler_builtin_member_array_capacity */
#		define member_array_capacity __compiler_builtin_member_array_capacity
#	else /* !__COMPILER_HAS_BUILTIN_MEMBER_SIZEOF_FUNCTION__ || !ENABLE_COMPILER_BUILTINS */
#		define member_array_capacity(type,member)	array_capacity(((type*)0)->member)
#	endif /* __COMPILER_HAS_BUILTIN_MEMBER_SIZEOF_FUNCTION__ */
#endif /* member_array_capacity */

/*
 * __select_struct_member - Select a member field through two pointers based on conditional.
 */
#ifdef DEBUG
#	define __select_struct_member(_cond, _ptr_cond, _ptr_not_cond, _field)																		\
		((_cond) ? (assert(_ptr_cond != NULL), (_ptr_cond)->_field) : (assert(_ptr_not_cond != NULL), (_ptr_not_cond)->_field))
#else /* !DEBUG */
#	define __select_struct_member(_cond, _ptr_cond, _ptr_not_cond, _field)																		\
		((_cond) ? (_ptr_cond)->_field : (_ptr_not_cond)->_field)
#endif /* DEBUG */

#ifndef BREAK_ON_FUNCTION_ERROR
#	define BREAK_ON_FUNCTION_ERROR(func_call,status,stage)									\
	{																											\
		status = func_call;																				\
		if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) ) {		\
			stage;																							\
			break;																							\
		}																										\
	}
#endif /* BREAK_ON_FUNCTION_ERROR */

#ifndef BREAK_ON_INIT_FAILURE
#	define BREAK_ON_INIT_FAILURE(func_call,status,stage)																	\
	{																																			\
		if ( unlikely ( (func_call) == NULL || ((status) != SUCCESS && !_status_is_warning(status)) ) ) {		\
			stage;																															\
			break;																															\
		}																																		\
	}
#endif /* BREAK_ON_FUNCTION_FAILURE */

#ifndef BREAK_ON_ALLOCATION_FAILURE
#	define BREAK_ON_ALLOCATION_FAILURE	BREAK_ON_INIT_FAILURE
#endif /* BREAK_ON_INIT_FAILURE */

#ifndef BREAK_ON_FUNCTION_FAILURE
#	define BREAK_ON_FUNCTION_FAILURE(func_call,status,stage)																\
	{																																		\
		(status) = func_call;																										\
		if ( unlikely ( (status) == NULL || ((status) != SUCCESS && !_status_is_warning(status)) ) ) {		\
			stage;																														\
			break;																														\
		}																																	\
	}
#endif /* BREAK_ON_FUNCTION_FAILURE */

#ifndef BREAK_ON_FUNCTION_FALSE
#	define BREAK_ON_FUNCTION_FALSE(func_call,stage)				\
	{																			\
		if ( unlikely ( (func_call) == false ) ) {				\
			stage;															\
			break;															\
		}																		\
	}
#endif /* BREAK_ON_FUNCTION_FALSE */

#ifndef WARN_ON_FUNCTION_ERROR
#	define WARN_ON_FUNCTION_ERROR(func_call,status,warn,stage)								\
	{																											\
		status = func_call;																				\
		if ( unlikely ( (status) != SUCCESS && !_status_is_warning(status) ) ) {		\
			warn;																								\
			stage;																							\
		}																										\
	}
#endif /* WARN_ON_FUNCTION_ERROR */

#ifndef WARN_ON_FUNCTION_FAILURE
#	define WARN_ON_FUNCTION_FAILURE(func_call,status,warn,stage)															\
	{																																			\
		if ( unlikely ( (func_call) == NULL || ((status) != SUCCESS && !_status_is_warning(status)) ) ) {		\
			warn;																																\
			stage;																															\
		}																																		\
	}
#endif /* WARN_ON_FUNCTION_FAILURE */

#ifndef WARN_ON_FUNCTION_WARNING
#	define WARN_ON_FUNCTION_WARNING(func_call,status,warn,stage)							\
	{																											\
		status = func_call;																				\
		if ( unlikely ( (status) != SUCCESS && _status_is_warning(status) ) ) {			\
			warn;																								\
			stage;																							\
		}																										\
	}
#endif /* WARN_ON_FUNCTION_WARNING */

#ifndef WARN_ON_FUNCTION_FALSE
#	define WARN_ON_FUNCTION_FALSE(func_call,warn,stage)		\
	{																			\
		if ( unlikely ( (func_call) == false ) ) {				\
			warn;																\
			stage;															\
		}																		\
	}
#endif /* WARN_ON_FUNCTION_FALSE */

#define _fnerr_HANDLING_INIT(_var_name_stage)		\
	int _var_name_stage = 0

#define _fnerr_QUIT_ON_ERROR_specific(_func_call,_quit_action,_status,_stage,_error)				\
	{																															\
		bool _fn_return_status = false;																				\
		_Generic(_func_call,																								\
			status_t: _fn_return_status = true,																		\
			default:	 _fn_return_status = false																		\
		);																														\
		if ( _fn_return_status == true ) {																			\
			const status_t _ret_status = (status_t) (_func_call);												\
			if ( unlikely ( _ret_status != SUCCESS && !_status_is_warning(_ret_status) ) ) {			\
				(_status) = _ret_status;																				\
				++(_stage);																									\
				_quit_action;																								\
			}																													\
		} else {																												\
			const typeof(_status) _ret_value = (typeof(_status)) (_func_call);							\
			if ( unlikely ( _isErrorOrNull(_ret_value) ) ) {													\
				if ( _isError(_ret_value) ) (_status) = _ret_value;											\
				else (_status) = (void *) _error;																	\
				++(_stage);																									\
				_quit_action;																								\
			}																													\
		} 																														\
	}

#define _fnerr_QUIT_ON_ERROR(_func_call,_quit_action,_status,_stage)														\
	_fnerr_QUIT_ON_ERROR_specific(_func_call,_quit_action,_status,_stage,__sys_Status_ERROR_General_Fault)

#define _fnerr_QUIT_ON_STATUS_error(_func_call,_quit_action,_status,_stage)						\
	{																														\
		const status_t _ret_status = _func_call;																\
		if ( unlikely ( _ret_status != SUCCESS && !_status_is_warning(_ret_status) ) ) {			\
			(_status) = _ret_status;																				\
			++(_stage);																									\
			_quit_action;																								\
		}																													\
	}

/*
 * _fnerr_ROLLBACK_ON_ERROR_n
 * ----------------------------------------------------------------------------------
 * Macros for proper rolling back of a function in case of an error that
 * requires undoing action in stages (instead of using goto's statements).
 *
 * Use the following macros as follows:
 *
 *		_fnerr_ROLLBACK_ON_ERROR_n (error_stage,
 *			n  : <ROLLBACK_ACTION_n>
 *			n-1: <ROLLBACK_ACTION_n-1>
 *			n-2: <ROLLBACK_ACTION_n-2>
 *			...
 *			1  : <ROLLBACK_ACTION_1>
 *
 *	 (error_stage 0 is reserved and should not be used - USE the macro ‘_fnerr_INIT’ above)
 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_1
#	define _fnerr_ROLLBACK_ON_ERROR_1(_error_stage, _op_1)					\
		switch ( _error_stage ) {					\
			case 2: _op_1;								\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_1 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_2
#	define _fnerr_ROLLBACK_ON_ERROR_2(_error_stage, _op_1, _op_2)	\
		switch ( _error_stage ) {					\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1;								\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_2 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_3
#	define _fnerr_ROLLBACK_ON_ERROR_3(_error_stage, _op_1, _op_2, _op_3)		\
		switch ( _error_stage ) {					\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1; 							\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_3 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_4
#	define _fnerr_ROLLBACK_ON_ERROR_4(_error_stage, _op_1, _op_2, _op_3, _op_4)		\
		switch ( _error_stage ) {					\
			case 5: _op_4; [[fallthrough]];		\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1;								\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_4 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_5
#	define _fnerr_ROLLBACK_ON_ERROR_5(_error_stage, _op_1, _op_2, _op_3, _op_4, _op_5)	\
		switch ( _error_stage ) {					\
			case 6: _op_5; [[fallthrough]];		\
			case 5: _op_4; [[fallthrough]];		\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1; 							\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_5 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_6
#	define _fnerr_ROLLBACK_ON_ERROR_6(_error_stage, _op_1, _op_2, _op_3, _op_4, _op_5, _op_6)	\
		switch ( _error_stage ) {					\
			case 7: _op_6; [[fallthrough]];		\
			case 6: _op_5; [[fallthrough]];		\
			case 5: _op_4; [[fallthrough]];		\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1; 							\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_6 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_7
#	define _fnerr_ROLLBACK_ON_ERROR_7(_error_stage, _op_1, _op_2, _op_3, _op_4, _op_5, _op_6, _op_7)		\
		switch ( _error_stage ) {					\
			case 8: _op_7; [[fallthrough]];		\
			case 7: _op_6; [[fallthrough]];		\
			case 6: _op_5; [[fallthrough]];		\
			case 5: _op_4; [[fallthrough]];		\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1;								\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_7 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_8
#	define _fnerr_ROLLBACK_ON_ERROR_8(_error_stage, _op_1, _op_2, _op_3, _op_4, _op_5, _op_6, _op_7, _op_8)		\
		switch ( _error_stage ) {					\
			case 9: _op_8; [[fallthrough]];		\
			case 8: _op_7; [[fallthrough]];		\
			case 7: _op_6; [[fallthrough]];		\
			case 6: _op_5; [[fallthrough]];		\
			case 5: _op_4; [[fallthrough]];		\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1; 							\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_8 */

#ifndef _fnerr_ROLLBACK_ON_ERROR_9
#	define _fnerr_ROLLBACK_ON_ERROR_9(_error_stage, _op_1, _op_2, _op_3, _op_4, _op_5, _op_6, _op_7, _op_8, _op_9)		\
		switch ( _error_stage ) {					\
			case 10: _op_9; [[fallthrough]];		\
			case 9: _op_8; [[fallthrough]];		\
			case 8: _op_7; [[fallthrough]];		\
			case 7: _op_6; [[fallthrough]];		\
			case 6: _op_5; [[fallthrough]];		\
			case 5: _op_4; [[fallthrough]];		\
			case 4: _op_3; [[fallthrough]];		\
			case 3: _op_2; [[fallthrough]];		\
			case 2: _op_1; 							\
				break;									\
			case 1: [[fallthrough]];				\
			case 0:										\
				break;									\
			default:										\
				assert_bug_descriptive (0,, "Unhandled function error stage %d", _error_stage);	\
		}
#endif /* _fnerr_ROLLBACK_ON_ERROR_9 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_FUNCTION_MACROS_H__ */
