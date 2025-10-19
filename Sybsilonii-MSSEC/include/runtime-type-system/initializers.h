
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    allocators_and_initializers.h                                                   **
 **  Description: This is the type descriptor structure definition for supporting object-oriented **
 **               programming in ANSI-C in runtime.                                               **
 **               Type is the basic class from which other inherit. Like in Smalltalk, classes    **
 **               are first-class objects, meanining every class defines the layout, behavior and **
 **               state of the singleton instance which it is.                                    **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conform to the ISO/IEC 9899:2024 (C23) and ANSI C standard.            **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_OOC_ALLOCATORS_AND_INITIALIZERS_H__ )
#define __SYBSILONII_OOC_ALLOCATORS_AND_INITIALIZERS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <stdarg.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <error-handling/error.h>
#include <compiler.h>
#include <debug/debug_trace_print.h>
#include <debug/debug_conditional.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef struct memory_allocator memory_allocator_t;

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : new
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Allocate memory for the object @p and call its constructor if it is available.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @p - The object's type to allocate memory for and construct (call its constructor method).
 * Return        : A pointer to the newly constructed object.
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The memory returned might be larger than requested (although not by much).
 *                 The proper alignment is that of the given memory allocator @A.
 ***********************************************************************************************************/

extern void* new (const void* tdp, const memory_allocator_t* A, status_t* status OPTIONAL, void* vargs);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Call the object's class destructor and release its resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p  - The object to delete.
 * Return        : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : If the object point to by @p is an object whose class has a destructor then that
 *                 destructor will be called to properly deinitialize and destroy the object @p and
 *                 finally the memory held by @p will be returned back to the system.
 ******************************************************************************************************/

extern void delete (void* object);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : init
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Initialize the object @object and call its constructor if it is available.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The object to initialize and construct (call its constructor method).
 *                 @tdp    - The class of the object to initialize.
 *                 @status - The status of the construction (passed by the constructors of @object).
 * Return        : A pointer to the initialized and constructed object.
 ***********************************************************************************************************/

extern void* init (void* object, const void* tdp, status_t* status OPTIONAL, void* vargs);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : clone
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Clone an object @object and call its constructor if it is available.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The source object to clone.
 *                 @A      - The memory allocator to use for cloning the source object.
 *                 @status - The status of the construction (passed by the constructors of @object).
 * Return        : A pointer to the initialized and constructed object.
 ***********************************************************************************************************/

extern void* clone (const void* object, const memory_allocator_t* A, status_t* status OPTIONAL);

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : init_superclass
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Initialize the class instances of an object alone without initializing the object itself.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The object to initialize.
 *                 @tdp    - The class of the object to initialize.
 *                 @status - The status of the construction (passed by the constructors of @object).
 * Return        : A pointer to the initialized object.
 ***********************************************************************************************************/

extern void* init_superclass (void* object, const void* tdp, status_t* status OPTIONAL, void* vargs);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : deinit
 * -----------------------------------------------------------------------------------------------------
 * Description   : Call the object's destructors (reversing any init calls).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p  - The object to destruct.
 * Return        : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : If the element point to by @p is an object whose class has a destructor then that
 *                 destructor will be called to properly deinitialize and destroy the object @p.
 ******************************************************************************************************/

extern void deinit (void* object);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_OOC_ALLOCATORS_AND_INITIALIZERS_H__ */
