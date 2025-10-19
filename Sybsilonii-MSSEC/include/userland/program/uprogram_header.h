
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    module/uprogram_header.h                                                        **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo>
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_USERLAND_UPROGRAM_HEADER_H__ )
#define __SYBSILONII_USERLAND_UPROGRAM_HEADER_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#if !defined __USERLAND__ && !defined __HOST__
#	include <types.h>
#	include <userland/program/uprogram.h>
#	include <utilities/function_macros.h>
#endif /* !STANDALONE */

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#define _uprog_USERSPACE_PROGRAM_HEADER_NAME(_uprog)	__uprog_header_ ## _uprog
#define __uprog_USERSPACE_PROGRAM_HEADER(_uprog)		_uprog_USERSPACE_PROGRAM_HEADER_NAME(_uprog)

#define __uprog_PROGRAM_VERSION_MAJOR(_progver)	((_progver) >> 16)
#define __uprog_PROGRAM_VERSION_MINOR(_progver)	(((_progver) >> 8) & 0xff)
#define __uprog_PROGRAM_VERSION_PATCH(_progver)	((_progver) & 0xff)

#define __uprog_PROGRAM_NAME_LENGTH				64
#define __uprog_PROGRAM_DESCRIPTION_LENGTH	128

/*
 * struct __uprog_userland_program_header - The header of a userland program object.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __uprog_userland_program_header {
	uint32_t	program_version;															/* version of the program */
	uint8_t	program_name [__uprog_PROGRAM_NAME_LENGTH];						/* the name of the program */
	uint8_t	program_description [__uprog_PROGRAM_DESCRIPTION_LENGTH];	/* textual description of the program */
} __uprog_userland_program_header_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_USERLAND_UPROGRAM_HEADER_H__ */
