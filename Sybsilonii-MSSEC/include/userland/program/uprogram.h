
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    uprogram/uprogram.h                                                             **
 **  Description: Header file for including all userland program object related files.            **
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

#if !defined ( __SYBSILONII_USERLAND_UPROGRAM_H__ )
#define __SYBSILONII_USERLAND_UPROGRAM_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <userland/program/uprogram_format.h>
#include <userland/program/uprogram_header.h>
#include <userland/program/uprogram_signature.h>
#include <error-handling/error.h>
#include <reference_counter.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef status_t (*userland_program_entry_method_t) (void *);
typedef status_t (*userland_program_exit_method_t) (void *);

/*
 * struct __uprog_userland_program - The userland representation of a userland loadable program.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __uprog_userland_program {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const object _baseclass_;		/*  : object (__uprog_userland_program is an object) */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	uint32_t												uprog_program_version;		/* program version */
	const	char										*	uprog_program_name;			/* textual name of the program */
	__uprog_userland_program_signature_t		uprog_signature;				/* program digital signature (see `uprog_signature.h') */
	reference_counter_t								uprog_refcount;

	__mm_memory_segments_list_t	*	uprog_segments_list;	/* the list of segments making up the address space of the userland program */

	/* module methods
	 * ------------------------------------------------------------------------------------- */

	userland_program_entry_method_t		uprog_program_entry;		/* The program's main entry point */
	userland_program_exit_method_t		uprog_program_exit;		/* Called just before the program is about to be unloaded from memory */

} __uprog_userland_program_t;

#define __uprog_to_userland_program(_program) (upcast(__uprog_userland_program_t,__class_uprog_UserlandProgram,(_program)))
#define __uprog_is_userland_program(_program) (dynamic_cast(__uprog_userland_program_t,__class_uprog_UserlandProgram,(_program)) != NULL)

typedef struct __oca_uprog_userland_program_construction_arguments {
	__oca_object_construction_arguments_t	oca;
} __oca_uprog_userland_program_construction_arguments_t;

/* --------------------------------------------------------------------------------------------------- */
extern const __uprog_userland_program_t *const __class_uprog_UserlandProgram;
/* --------------------------------------------------------------------------------------------------- */

typedef __uprog_userland_program_t userland_program_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __uprog_userland_program_t * __uprog_userland_program_initialize (__uprog_userland_program_t* uprog, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);
static inline __uprog_userland_program_t * __uprog_userland_program_allocate (const memory_allocator_t* A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __uprog_userland_program_initialize
 * Description   : Initialize a newly allocated userland ELF program.
 * Notes         : Return NULL if there is not enough memory for the new program.
 ******************************************************************************************/

static inline __uprog_userland_program_t *
__uprog_userland_program_initialize (__uprog_userland_program_t *const uprog, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("uprog=%p,name=%p,parent=%p,cookie=%p", uprog, name, parent, cookie);

	function_precondition ( uprog != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_uprog_userland_program_construction_arguments_t upca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	__uprog_userland_program_t *const _uprog = init (uprog, __class_uprog_UserlandProgram, &status, &upca);

	return ( likely ( status == SUCCESS ) ) ? _uprog : _MkError(status);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : __uprog_userland_program_allocate
 * Description   : Allocate a new __uprog_userland_program and acquire needed resources.
 * Notes         : Return NULL if there is not enough memory for the new __uprog_userland_program.
 ******************************************************************************************/

static inline __uprog_userland_program_t *
__uprog_userland_program_allocate (const memory_allocator_t *const A, const char* name, void* parent OPTIONAL, void* cookie OPTIONAL)
{
	debug_printf_function_trace("allocator=%p,name=%p,parent=%p,cookie=%p", A, name, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL );
	function_precondition ( name[0] != '\0' );

	status_t status = __sys_Status_ERROR_General_Fault;

	__oca_uprog_userland_program_construction_arguments_t upca = {
		.oca = {
			.name = name,
			.parent = parent,
			.cookie = cookie,
		},
	};

	__uprog_userland_program_t *const uprog = new (__class_uprog_UserlandProgram, A, &status, &upca);

	return ( likely ( status == SUCCESS ) ) ? uprog : _MkError(status);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_USERLAND_UPROGRAM_H__ */
