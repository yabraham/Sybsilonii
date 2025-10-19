
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  Filename:    syscall_descriptor.h                                                            **
 **  Description: The definition of the system call descriptor and table.                         **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_SYSCALL_DESCRIPTOR_H__ )
#define __SYBSILONII_SYSCALL_DESCRIPTOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <stdarg.h>
#include <memory_allocator.h>
#include <assertion.h>
#include <utilities/function_macros.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef struct __syscall_descriptor __syscall_descriptor_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef status_t (*__syscall_function_t) (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);
typedef status_t (*__syscall_validator_t) (const __syscall_descriptor_t* syscall, const thread_t* thread, const void* ctx, const void* arguments);
typedef status_t (*__syscall_sanitizer_t) (const __syscall_descriptor_t* syscall, thread_t* thread, const void* ctx, void* arguments);

typedef dynamic_bitmap_t syscall_descriptor_attributes_t;
typedef dynamic_bitmap_t syscall_table_attributes_t;

typedef struct __syscall_table __syscall_table_t;

typedef struct __syscall_descriptor {

	unsigned int				scd_fn_code;		/* The function code associated with the system call. */
	__syscall_function_t		scd_function;		/* The actual implementation of the system call function. */
	__syscall_validator_t	scd_fn_validate;	/* A function to verify the passed arguments. */
	__syscall_sanitizer_t	scd_fn_sanitize;	/* A function to sanitize the passed arguments. */

	va_list scd_arguments_list;

	int	scd_nr_arguments;	/* Number of arguments required by the syscall function (@scd_function). */
#define __SYSCALL_VARIABLE_LENGTH_ARGS	(-1)
	size_t	scd_output_size;	/* Number of bytes in the output (result) of the syscall function. */

	syscall_descriptor_attributes_t		scd_attributes;		/* Flags and other bit-marked information associated with the syscall. */
	const char								*	scd_name;				/* An UTF-8 string name of the syscall. */

} __syscall_descriptor_t;

typedef struct __syscall_table {
	const __syscall_descriptor_t __cacheline_aligned	*	sct_syscalls;			/* The table of system call descriptors. */
	unsigned int 						sct_nr_syscalls;		/* The number of system call descriptors in the table (@sct_syscalls). */
	syscall_table_attributes_t		sct_attributes;		/* Flags and other bit-based information associated with the syscall table. */
	const char						*	sct_name;				/* An UTF-8 string name of the syscall table. */
} __syscall_table_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline bool __syscall_verify_is_valid_syscall (long function, const __syscall_table_t* syscall_table);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_invoke_syscall_handler
 * Description   : Execute the system call associated with the syscall descriptor @syscall.
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @function  - The system call function (service number).
 *                 @thread    - The thread invoking (asking for) the system call.
 *                 @argument1 - The 1st argument passed with the syscall (hopefully in a register)
 *                 @argument2 - The 2nd argument passed with the syscall (hopefully in a register)
 *                 @argument3 - The 3rd argument passed with the syscall (hopefully in a register)
 *                 @arguments - The rest of arguments to the system call passed by the caller thread.
 *                 @output    - The result of the system call.
 * Return        : Status (SUCCESS if anything went well, otherwise __sys_Status_ERROR_xxxx)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Notes         : 1. @arguments and @output parameters may point to userland (swappable) memory.
 *                 2. @arguments may point to read-only memory.
 *******************************************************************************************************/

extern status_t __syscall_invoke_syscall_handler (long function, thread_t* thread, const void* ctx, void* arguments);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_validate_system_call
 * Description   : Validate the arguments and other information passed along with the system call.
 * Return        : TRUE in case the given syscall was validated successfully and the syscall request
 *                 can proceed, otherwise FALSE in which case the system call should be aborted.
 *******************************************************************************************************/

extern status_t
__syscall_validate_system_call (const __syscall_table_t* syscalls_table, const __syscall_descriptor_t* syscall,
										  const thread_t* thread, const void* ctx, const void* arguments);

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_sanitize_system_call
 * Description   : Santizie the arguments and other information passed along with the system call from
 *                 userland to the kernel in order to prevent kernel compromise and security breaches.
 * Return        : TRUE in case the given syscall was successfully sanitized and the syscall request
 *                 can proceed, otherwise FALSE in which case the system call should be aborted.
 *******************************************************************************************************/

extern status_t
__syscall_sanitize_system_call (const __syscall_table_t* syscalls_table, const __syscall_descriptor_t* syscall,
										  thread_t* thread, const void* ctx, void* arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __syscall_verify_is_valid_syscall
 * Description   : Simple testing to determine whether the the given syscall @function is within the
 *                 bounds of the specific system calls table @syscalls_table.
 *******************************************************************************************************/

static inline bool
__syscall_verify_is_valid_syscall (long function, const __syscall_table_t *const syscalls_table)
{
	function_precondition ( syscalls_table != NULL );
	function_precondition ( syscalls_table->sct_nr_syscalls > 0 );

	if ( unlikely ( function < 0 ) ) return false;
	if ( unlikely ( function >= syscalls_table->sct_nr_syscalls ) ) return false;

	return true;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSCALL_DESCRIPTOR_H__ */
