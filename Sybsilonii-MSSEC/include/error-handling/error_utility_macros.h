
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    error_utility_macros.h                                                          **
 **  Description: Utility macros for creating error and status objects from ordinary pointers.    **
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

#if !defined ( __SYBSILONII_ERROR_UTILITY_MACROS_H__ )
#define __SYBSILONII_ERROR_UTILITY_MACROS_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __ASSEMBLER__
#	include <types.h>
#	include <error-handling/status_information.h>
#	include <assertion.h>
#endif /* !__ASSEMBLER__ */

/* ---------------------------------------------------------------------------------------------------- */

#ifdef _isError
#	error _isError is already defined!
#endif /* _isError */

#ifdef _isValid
#	error _isValid is already defined!
#endif /* _isValid */

#ifdef _MkStatus
#	error _MkStatus is already defined!
#endif /* _MkStatus */

#ifdef _MkError
#	error _MkError is already defined!
#endif /* _MkError */

#ifdef _MkWarning
#	error _MkWarning is already defined!
#endif /* _MkWarning */

#ifdef _GetError
#	error _GetError is already defined!
#endif /* _GetError */

#ifdef _RmError
#	error _RmError is already defined!
#endif /* _RmError */

#define __sys_POINTER_STATUS_MARKER	(0x1ul)

#if !defined __ASSEMBLER__

#define _isStatusTagged(_ptr)			(((long)(_ptr)) & __sys_POINTER_STATUS_MARKER)

#define _isError(_ptr)			(_isStatusTagged(_ptr) && (_ptr) != SUCCESS)
#define _isValid(_ptr)			(!_isError(_ptr))

#define _isErrorOrNull(_ptr)	((_ptr) == NULL || _isError(_ptr))

#ifdef DEBUG
#	define _GetStatus(_ptr)			(assert(((unsigned long)(_ptr)) & __sys_POINTER_STATUS_MARKER), (status_t)((unsigned long)(_ptr) & ~__sys_POINTER_STATUS_MARKER))
#else /* !DEBUG */
#	define _GetStatus(_ptr)			((status_t)((unsigned long)(_ptr) & ~__sys_POINTER_STATUS_MARKER))
#endif /* DEBUG */

#define _MkStatus(_ptr)				((void*)(((unsigned long)(_ptr)) | __sys_POINTER_STATUS_MARKER))
#define _RmStatus(_ptr)				((void*)(((unsigned long)(_ptr)) & ~__sys_POINTER_STATUS_MARKER))
#define _status_of_Error(_ptr)	(_isStatusTagged(_ptr) ? _GetStatus(_ptr) : ((_ptr) == NULL ? NULL : SUCCESS))

#define _MkError(_ptr)		_MkStatus(_ptr)
#define _MkWarning(_ptr)	_MkStatus(_ptr)

#define _RmError(_ptr)		_RmStatus(_ptr)
#define _RmWarning(_ptr)	_RmStatus(_ptr)

#endif /* !__ASSEMBLER__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ERROR_UTILITY_MACROS_H__ */
