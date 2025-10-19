
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ooc/type_descriptor.h                                                           **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_OOC_TYPE_DESCRIPTOR_H__ )
#define __SYBSILONII_OOC_TYPE_DESCRIPTOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <string.h>
#include <stdarg.h>
#include <library/list.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <error-handling/error.h>
#include <compiler/optimizations.h>
#include <debug/debug_trace_print.h>
#include <debug/debug_conditional.h>

/* ---------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct type_descriptor type_descriptor_t;
typedef struct type_trait type_trait_t;
typedef struct memory_allocator memory_allocator_t;

/*
 * struct type_descriptor - the fundamental abstract (dynamic) type structure
 * -------------------------------------------------------------------------------------------------
 * DESCRIPTION: This is the superclass of all abstacted types defined in Sybsilonii.  It acts as both a recipe for
 * object instantiation and mechanism to identify and query objects during runtime.
 * PARAMETERS:
 * @base:      The base type descriptor (i.e. the superclasses) from which the type is derived from.
 * @construct: The constructor for the type used to turn raw memory area into a well-defined instance of the type.
 * @destruct:  The destructor for the type used to reverse the operations done by the constructor (@construct).
 * @Type:      A reference (pointer) to the type descriptor assoicated with the type.
 * @size:      The size of memory allocated for the instance of the type.
 * @alignment: The alignment requirement of each instance of the type.
 * @A:         The memory allocator used to allocate memory for the instances of the type.
 *
 * NOTE: The type descriptor's methods are dynamically-linked during run-time, i.e. the actual implementation
 * function is traced during run-time and selected according to the actual type involved.
 */

typedef struct type_descriptor {

	/* derivation hierarchy - the superclasses
	 * ----------------------------------------------------------------------------------------------- */
	const type_descriptor_t	*const base;

	/* dynamically-linked methods
	 * ----------------------------------------------------------------------------------------------- */
	void*	(*const construct)	(void* self, status_t* status, va_list * vargs);
	void	(*const destruct) 	(void* self);

	/* type traits
	 * ----------------------------------------------------------------------------------------------- */
	const void 						*const	Type;
	const memory_allocator_t	*			A;
	const unsigned int						size;
	const unsigned short						alignment;
	const unsigned char						nr_bases;

	/* Auxilary type traits */
	list_head_t(type_trait)	traits;

} type_descriptor_t;

#ifndef typeof
#	define typeof(_var)	__typeof__(_var)
#endif /* typeof */

#define TYPE_DESCRIPTOR_OF(_objp)						((type_descriptor_t*)(_objp))
#define TYPE_DESCRIPTOR_TYPE_OF(_objp)					((TYPE_DESCRIPTOR_OF(_objp))->Type)
#define TYPE_DESCRIPTOR_SIZE_OF(_objp)					((TYPE_DESCRIPTOR_OF(_objp))->size)
#define TYPE_DESCRIPTOR_ALIGN_OF(_objp)				((TYPE_DESCRIPTOR_OF(_objp))->alignment)
#define TYPE_DESCRIPTOR_BASE_OF(_objp)					((TYPE_DESCRIPTOR_OF(_objp))->base)
#define TYPE_DESCRIPTOR_MEMORY_ALLOCATOR_OF(_objp)	((TYPE_DESCRIPTOR_OF(_objp))->A)
#define TYPE_DESCRIPTOR_TRAITS_OF(_objp)				((TYPE_DESCRIPTOR_OF(_objp))->traits)

#define type_sizeof(_objp)				(TYPE_DESCRIPTOR_SIZE_OF(_objp))
#define type_dynamic_sizeof(_objp)	(TYPE_DESCRIPTOR_SIZE_OF(_objp))
#define type_dynamic_alignof(_objp)	(TYPE_DESCRIPTOR_ALIGN_OF(_objp))
#define memory_allocator_of(_objp)	(TYPE_DESCRIPTOR_MEMORY_ALLOCATOR_OF(_objp))
#define traits_of(_objp)				(TYPE_DESCRIPTOR_TRAITS_OF(_objp))

#define memory_allocator_or_default_of(_objp)	((memory_allocator_of(_objp) != NULL) ? memory_allocator_of(_objp) : __sys_kmem)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : typeid
 * Description : Return the runtime type identification (type descriptor) of a given object pointer.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @p  - The object of which type to check.
 * Output      : The type descriptor associated with the object pointed to by @p.
 * -----------------------------------------------------------------------------------------------------
 * Notes       : The object pointed to by @p -MUST- be of type type_descriptor_t (i.e. contain it at
 *               offset 0) otherwise the result is undefined.
 ******************************************************************************************************/

#define typeid(_objp)	((const void *)(TYPE_DESCRIPTOR_TYPE_OF(_objp)))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : typename
 * Description : Return the runtime type identification (type descriptor) of a given object pointer.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @p - The object of which type to check.
 * Output      : The type descriptor associated with the object pointed to by @p.
 * -----------------------------------------------------------------------------------------------------
 * Notes       : The object pointed to by @p -MUST- be of type type_descriptor_t (i.e. contain it at
 *               offset 0) otherwise the result is undefined.
 ******************************************************************************************************/

#define typename(x)																																	\
	_Generic((x),																																		\
																																							\
	              _Bool: "_Bool",                                       char: "char",											\
	        signed char: "char",                               unsigned char: "unsigned char",								\
	       signed short: "short",                             unsigned short: "unsigned short",								\
	         signed int: "int",                                 unsigned int: "unsigned int",									\
	        signed long: "long",                               unsigned long: "unsigned long",								\
      signed long long: "long long",                     unsigned long long: "unsigned long long",							\
																																							\
	              float: "float",                                     double: "double",											\
	        long double: "long double",                   																				\
																																							\
	             void *: "pointer to void",                     const void *: "pointer to const void",						\
	    volatile void *: "pointer to volatile void",   volatile const void *: "pointer to volatile const void",			\
																																							\
	             char *: "pointer to char",      																							\
	      signed char *: "pointer to signed char",            unsigned char *: "pointer to unsigned char",				\
	            short *: "pointer to signed short",          unsigned short *: "pointer to unsigned short",				\
	       signed int *: "pointer to signed int",              unsigned int *: "pointer to unsigned int",					\
	             long *: "pointer to signed long",            unsigned long *: "pointer to unsigned long",				\
	        long long *: "pointer to signed long long",  unsigned long long *: "pointer to unsigned long long",			\
																																							\
	       const char *: "pointer to const char",      																									\
	const signed char *: "pointer to const signed char",            const unsigned char *: "pointer to const unsigned char",		\
	      const short *: "pointer to const signed short",          const unsigned short *: "pointer to const unsigned short",		\
	 const signed int *: "pointer to const signed int",              const unsigned int *: "pointer to const unsigned int",			\
	       const long *: "pointer to const signed long",            const unsigned long *: "pointer to const unsigned long",		\
	  const long long *: "pointer to const signed long long",  const unsigned long long *: "pointer to const unsigned long long",	\
																																											\
	                   volatile char *: "pointer to volatile char",      						\
	            volatile signed char *: "pointer to volatile signed char",						\
             volatile unsigned char *: "pointer to volatile unsigned char",					\
	                  volatile short *: "pointer to volatile signed short",						\
            volatile unsigned short *: "pointer to volaile unsigned short",					\
	             volatile signed int *: "pointer to volatile signed int",  						\
              volatile unsigned int *: "pointer to volatile unsigned int",						\
	                   volatile long *: "pointer to volatile signed long",   					\
             volatile unsigned long *: "pointer to volatile unsigned long",					\
	              volatile long long *: "pointer to volatile signed long long",				\
        volatile unsigned long long *: "pointer to volatile unsigned long long",				\
																														\
	             volatile const char *: "pointer to volatile const char",      				\
	      volatile const signed char *: "pointer to volatile const signed char",				\
       volatile const unsigned char *: "pointer to volatile const unsigned char",			\
	            volatile const short *: "pointer to volatile const signed short",				\
      volatile const unsigned short *: "pointer to volaile unsigned short",					\
	       volatile const signed int *: "pointer to volatile const signed int",  				\
        volatile const unsigned int *: "pointer to volatile const unsigned int",				\
	             volatile const long *: "pointer to volatile const signed long",   			\
       volatile const unsigned long *: "pointer to volatile const unsigned long",			\
	        volatile const long long *: "pointer to volatile const signed long long",		\
  volatile const unsigned long long *: "pointer to volatile const unsigned long long",		\
																														\
	          default: object_typename_of(x)																\
	)

/* ____________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Macro Names : upcast / downcast / static_cast / dynamic_cast
 * Description : upcast: Simple C casting from subclass to its superclass.
 *               static_cast: Simple C casting to a specified type /
 *               dynamic_cast: Run-time casting to a type_descriptor_t types hierarchy similar to C++'s
 *                             dynamic_cast.
 * ------------------------------------------------------------------------------------------------------------
 * Input       : @type - The type target of the cast.
 *               @p    - The target casted type pointer to the variable/object.
 * Output      : static_cast: The pointer to the variable/object casted to the requested type.
 *               dynamic_cast: The type descriptor associated with the object pointed to by @p or NULL
 *               if the pointer @p does not point to a type_descriptor_t-derived object.
 * ------------------------------------------------------------------------------------------------------------
 * Notes       : For upcast and dynamic_cast, the object pointed to by @p -MUST- be of type type_descriptor_t
 *               (i.e. contain it at offset 0) otherwise the result is undefined.
 **************************************************************************************************************/

/* static_cast */
#define static_cast(type,p) ((type)p)

/* type cast check */
#if defined DEBUG
extern bool __ooc_check_cast (const void *const type_desc, const void *const object);
#define __ooc_check_upcast __ooc_check_cast
#define __ooc_check_downcast __ooc_check_cast
static inline const void * __upcast (const void *const type_desc, const void *const object)
{
	assert ( __ooc_check_upcast(type_desc, object) == true );
	return object;
}
static inline const void * __downcast (const void *const type_desc, const void *const object)
{
	assert ( __ooc_check_downcast(type_desc, object) == true );
	return object;
}
static inline const void * __dynamic_cast (const void *const type_desc, const void *const object)
{
	return (__ooc_check_cast(type_desc, object) == true) ? object : NULL;
}
#	define upcast(type,type_desc,p)			((type*)(__upcast((type_desc), (p))))
#	define downcast(type,type_desc,p)		((type*)(__downcast((type_desc), (p))))
#	define dynamic_cast(type,type_desc,p)	((type*)(__dynamic_cast((type_desc), (p))))
#else	/* !defined(DEBUG) */
#	define __ooc_check_cast(type_desc,object)			true
#	define __ooc_check_upcast(type_desc,object)		true
#	define __ooc_check_downcast(type_desc,object)	true
#	define upcast(type,type_desc,p)						((type*)(p))
#	define downcast(type,type_desc,p)					((type*)(p))
#	define dynamic_cast(type,type_desc,p)				((type*)(p))
#endif /* assert */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_OOC_TYPE_DESCRIPTOR_H__ */
