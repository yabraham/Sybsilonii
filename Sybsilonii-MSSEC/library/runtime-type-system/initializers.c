
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    allocators_and_initializers.c                                                   **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <runtime-type-system.h>
#include <string.h>
#include <stdarg.h>
#include <assertion.h>
#include <utilities/stack_allocator.h>
#include <utilities/function_macros.h>
#include <memory_allocator.h>
#include <memallocate_aligned.h>
#include <error-handling/error.h>
#include <compiler/optimizations.h>
#include <debug/debug_trace_print.h>
#include <debug/debug_conditional.h>

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */

#define DEBUG_LOG_PREFIX	"ooc_init"

extern const object_t _Object_Type_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct tdps_list {
	const type_descriptor_t	**	tdps_tab;
	unsigned int	nr_tdps, capacity;
	unsigned int	reversed_bottom_idx;
} tdps_list_t;

typedef struct tdps_stack {
	tdps_list_t	list;
} tdps_stack_t;

typedef struct tdps_queue {
	tdps_list_t	list;
} tdps_queue_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void * __call_class_constructors (const type_descriptor_t* tdp, type_descriptor_t* object, status_t* out_status, void* vargs);
static void * __call_class_destructors (type_descriptor_t* object, status_t* out_status);

static inline void descend_single_inheritance_compute_num_bases (const type_descriptor_t ** tdp_walker, unsigned int *INOUT p_nr_bases);
static inline void descend_mutiple_inheritance_compute_num_bases (const type_descriptor_t ** tdp_walker, unsigned int *INOUT p_nr_bases);

static inline void descend_single_inheritance_push_base_stack (const type_descriptor_t ** tdp_walker, tdps_stack_t* tdps_stack);
static inline void descend_mutiple_inheritance_push_base_stack (const type_descriptor_t ** tdp_walker, tdps_stack_t* tdps_stack);

static inline void descend_single_inheritance_push_base_queue (const type_descriptor_t ** tdp_walker, tdps_queue_t* tdps_queue);
static inline void descend_mutiple_inheritance_push_base_queue (const type_descriptor_t ** tdp_walker, tdps_queue_t* tdps_queue);

static inline void __push_class_tdp (const type_descriptor_t* tdp, tdps_list_t* tdps_list);
static inline const type_descriptor_t* __find_class_tdp (const type_descriptor_t* tdp, const tdps_list_t* tdps_list);
static inline void __reverse_tdps_order (tdps_list_t* tdps_list);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : new
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Allocate memory for the element @p and call its constructor if it is available.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @class  - The object's type of which to construct (call its constructor method).
 *                 @A      - The memory allocator to use to allocate memory for the new object.
 *                 @status - Status object to receive the status object of the object construction.
 * Return        : A pointer to the newly constructed object.
 * ----------------------------------------------------------------------------------------------------------------
 * Notes         : The memory returned might be larger than requested (although not by much).
 *                 The proper alignment is that of the given memory allocator @A.
 ******************************************************************************************************************/

extern void *
new (const void* class, const memory_allocator_t* A, status_t* status, void* vargs)
{
	debug_printf_function_trace("class=%p,A=%p,status=%p,vargs=%p", class, A, status, vargs);

	function_precondition ( class != NULL );
	function_precondition ( vargs != NULL );
	function_precondition ( (A != NULL && A->allocate != NULL) || A == NULL );

	const memory_allocator_t *const allocator = (A != NULL) ? A : __sys_kmem;
	const type_descriptor_t *const tdp = (type_descriptor_t *) class;

	function_precondition ( tdp->size > 0 );

	debug_printf_trace("Allocating a new object of type ‘%s’ (%p) size %lu bytes aligned at %u-byte with allocator ‘%s’ (%p)...",
							 object_name(class), class, tdp->size, tdp->alignment, memory_allocator_name(A), A);

	assert ( tdp->size >= sizeof(*tdp) );

	/* allocate memory for the object */
	type_descriptor_t *const object =
		(tdp->alignment == 0)
			? memallocate(tdp->size, allocator)
			: memallocate_aligned(tdp->size, tdp->alignment, allocator);

	if ( unlikely ( object == NULL ) ) {
		if ( status != NULL ) *status = __sys_Status_ERROR_Out_Of_Memory;
		return NULL;
	}

	if ( status != NULL )
		*status = SUCCESS;

	debug_printf_trace("The new object of type ‘%s’ (%p) size %lu bytes was allocated successfully at %p with allocator ‘%s’ (%p).",
							 object_name(class), class, tdp->size, object, memory_allocator_name(A), A);

	/* @object should refer to writable memory */
	memcpy(object, tdp, tdp->size);
	list_init(&object->traits);
	object->A = A;

	assert ( object->size == tdp->size );
	assert ( object->alignment == tdp->alignment );
	assert ( object->Type == class );
	assert ( object->base == tdp->base );
	assert ( object->construct == tdp->construct );
	assert ( object->destruct == tdp->destruct );

	void *p = __call_class_constructors (tdp, object, status, vargs);

	if ( unlikely ( p == NULL ) )
		return NULL;

	function_postcondition ( object->size == tdp->size );
	function_postcondition ( object->alignment == tdp->alignment );
	function_postcondition ( object->Type == class );
	function_postcondition ( object->base == tdp->base );
	function_postcondition ( object->construct == tdp->construct );
	function_postcondition ( object->destruct == tdp->destruct );
	function_postcondition ( object->A != NULL );

	debug_printf_trace("Allocation and initialization of object ‘%s’ (%p) completed (status=%u).",
							 object_name(object), object, (status != NULL) ? _error_code(status) : ~0u);

	return object;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : init
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Initialize the object @object and call its constructor if it is available.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The object to initialize and construct (call its constructor method).
 *                 @class  - The class (type descriptor) of the object to initialize.
 *                 @status - The status of the construction (passed by the constructors of @object).
 * Return        : A pointer to the initialized and constructed object.
 ***********************************************************************************************************/

extern void *
init (void* object, const void* class, status_t* status, void* vargs)
{
	debug_printf_function_trace("object=%p,class=%p,status=%p,vargs=%p", object, class, status, vargs);

	function_precondition ( object != NULL );
	function_precondition ( class != NULL );
	function_precondition ( vargs != NULL );

	const type_descriptor_t *const tdp = (type_descriptor_t *) class;
	const type_descriptor_t *const basetdp = tdp->base;

	assert ( tdp->base != NULL );
	assert ( basetdp != NULL );

	type_descriptor_t *const objtdp = (type_descriptor_t *) object;

	function_precondition ( tdp->size > 0 );
	function_precondition ( basetdp->size > 0 );

	debug_printf_trace("Initializing the object at %p of type ‘%s’ (%p) size %zu bytes aligned at %lu-byte...",
							 object, object_name(class), class, tdp->size, tdp->alignment);

	/* @object should refer to writable memory */
	memset(object, 0, tdp->size);
	memcpy(object, tdp, basetdp->size);
	list_init(&objtdp->traits);
	objtdp->A = NULL;

	assert ( objtdp->size == tdp->size );
	assert ( objtdp->alignment == tdp->alignment );
	assert ( objtdp->base == tdp->base );
	assert ( objtdp->construct == tdp->construct );
	assert ( objtdp->destruct == tdp->destruct );

	if ( status != NULL )
		*status = SUCCESS;

	void *p = __call_class_constructors (tdp, object, status, vargs);

	if ( unlikely ( p == NULL ) )
		return NULL;

	function_postcondition ( objtdp->size == tdp->size );
	function_postcondition ( objtdp->alignment == tdp->alignment );
	function_postcondition ( objtdp->base == tdp->base );
	function_postcondition ( objtdp->construct == tdp->construct );
	function_postcondition ( objtdp->destruct == tdp->destruct );

	debug_printf_trace("Initialization of object ‘%s’ at %p completed (status=%u).",
							 object_name(object), object, (status != NULL) ? _error_code(status) : ~0u);

	return object;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Call the object's class destructor and release its resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @p  - The object to delete.
 * Return        : None.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : If the element point to by @p is an object whose class has a destructor then that
 *                 destructor will be called to properly deinitialize and destroy the object @p and
 *                 finally the memory held by @p will be returned back to the system.
 ******************************************************************************************************/

extern void
delete (void* p)
{
	debug_printf_function_trace("p=%p", p);

	if ( unlikely ( p == NULL ) )
		return;

	const type_descriptor_t *const tdp = (type_descriptor_t *) p;
	const memory_allocator_t *const A = ( tdp->A != NULL ) ? tdp->A : __sys_kmem;

	assert ( A->free != NULL );

	debug_printf_trace("deleting the object at %p type %p size %zu bytes aligned at %lu-byte with allocator ‘%s’ (%p)...",
							 p, tdp->Type, tdp->size, tdp->alignment, memory_allocator_name(tdp->A), tdp->A);

	status_t status;
	__call_class_destructors(p, &status);

	/* Reclaim the memory used by the object and return it
	 * back to the system's free memory pools. */
	A->free(A, p);

	debug_printf_trace("COMPLETED: The object at %p was deleted successfully with allocator ‘%s’ (%p).", p, memory_allocator_name(A), A);
}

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

extern void
deinit (void* p)
{
	debug_printf_function_trace("p=%p", p);

	if ( unlikely ( p == NULL ) )
		return;

	const type_descriptor_t *const tdp = (type_descriptor_t *) p;
	const memory_allocator_t *const A = ( tdp->A != NULL ) ? tdp->A : __sys_kmem;

	assert ( A->free != NULL );

	debug_printf_trace("De-initializing the object at %p...", p);

	status_t status;
	__call_class_destructors(p, &status);

	debug_printf_trace("COMPLETED: The object at %p was successfully deinitialized.", p);
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : clone
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Clone an object @object and call its constructor if it is available.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The object to initialize and construct (call its constructor method).
 *                 @A      - The memory allocator to use for cloning the source object.
 *                 @status - The status of the construction (passed by the constructors of @object).
 * Return        : A pointer to the initialized and constructed object.
 ***********************************************************************************************************/

extern void *
clone (const void* object, const memory_allocator_t* A, status_t* status)
{
	debug_printf_function_trace("object=%p,allocator=%p,status=%p", object, A, status);

	function_precondition ( object != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );

	const type_descriptor_t *const tdp = (type_descriptor_t *) object;

	debug_printf_trace("Cloning the object ‘%s’ (%p) of size %zu aligned at %lu-byte with allocator ‘%s’ (%p)...",
		object_name(object), object, tdp->size, tdp->alignment, memory_allocator_name(A), A);

	object_t *const cloned_object = memallocate_aligned(tdp->size, tdp->alignment, A);

	if ( unlikely ( cloned_object == NULL ) )
		return NULL;

	memcpy(cloned_object, object, tdp->size);

	debug_printf_trace("The object %p (type ‘%s’) was successfully cloned at %p with allocator ‘%s’ (%p).",
		object, typename(object), cloned_object, memory_allocator_name(A), A);

	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->construct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->destruct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->size >= tdp->size );
	function_postcondition ( static_cast(type_descriptor_t*,cloned_object)->alignment >= tdp->alignment );
	function_postcondition ( static_cast(type_descriptor_t*,object)->Type != tdp->Type );

	return cloned_object;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : init_superclass
 * ----------------------------------------------------------------------------------------------------------
 * Description   : Initialize the class instances of an object alone without initializing the object itself.
 * ----------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The object to initialize.
 *                 @class  - The class (type descriptor) of the object to initialize.
 *                 @status - The status of the construction (passed by the constructors of @object).
 * Return        : A pointer to the initialized object.
 ***********************************************************************************************************/

extern void *
init_superclass (void* object, const void* class, status_t* status, void* vargs)
{
	debug_printf_function_trace("object=%p,class=%p,status=%p,vargs=%p", object, class, status, vargs);

	function_precondition ( object != NULL );
	function_precondition ( class != NULL );
	function_precondition ( vargs != NULL );

	const type_descriptor_t *const tdp = (type_descriptor_t *) class;
	type_descriptor_t *const objtdp = (type_descriptor_t *) object;
	const type_descriptor_t *const basetdp = tdp->base;

	function_precondition ( tdp->size > 0 );
	function_precondition ( basetdp->size > 0 );

	debug_printf_trace("Initializing the object at %p of size %zu bytes aligned at %lu-byte...", object, tdp->size, tdp->alignment);

	/* @object should refer to writable memory */
	memcpy(object, tdp, basetdp->size);
	list_init(&objtdp->traits);
	objtdp->A = NULL;

	assert ( objtdp->size == tdp->size );
	assert ( objtdp->alignment == tdp->alignment );
	assert ( objtdp->base == tdp->base );
	assert ( objtdp->construct == tdp->construct );
	assert ( objtdp->destruct == tdp->destruct );

	if ( status != NULL )
		*status = SUCCESS;

	void *p = __call_class_constructors (tdp, object, status, vargs);

	if ( unlikely ( p == NULL ) )
		return NULL;

	function_postcondition ( objtdp->size == tdp->size );
	function_postcondition ( objtdp->alignment == tdp->alignment );
	function_postcondition ( objtdp->base == tdp->base );
	function_postcondition ( objtdp->construct == tdp->construct );
	function_postcondition ( objtdp->destruct == tdp->destruct );
	function_postcondition ( objtdp->A == NULL );

	debug_printf_trace("Initialization of object at %p completed (status=%u).", object, (status != NULL) ? _error_code(status) : ~0u);

	return object;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __call_class_constructors
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Walk the derivation tree of a class (type descriptor) and call the constructors in order of:
 *                 Base class's constructor first and derived class's constructor last.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @tdp    - The object's type descriptor of which to construct (call its constructor method).
 *                 @object - The object instance.
 *                 @status - Status object to receive the status object of the object construction.
 *                 @vargs  - A pointer to the variable array of arguments to pass to constructors.
 * Return        : A pointer to the newly constructed object (@object).
 ******************************************************************************************************************/

static void *
__call_class_constructors (const type_descriptor_t* tdp, type_descriptor_t* object, status_t* out_status, void* vargs)
{
	debug_printf_function_trace("tdp=%p,object=%p,out_status=%p,vargs=%p", tdp, object, out_status, vargs);

	function_precondition ( tdp != NULL );
	function_precondition ( tdp->size > 0 );
	function_precondition ( vargs != NULL );

	status_t status = SUCCESS;

	if ( out_status != NULL )
		*out_status = status;

	if ( tdp->base == NULL ) {
		if ( tdp->construct != NULL ) return tdp->construct(object, out_status, vargs);
		return object;
	}

	const type_descriptor_t* tdp_walker = tdp;
	unsigned int nr_bases = 0;

	while ( tdp_walker != NULL ) {
		if ( tdp_walker->nr_bases > 0 ) descend_mutiple_inheritance_compute_num_bases(&tdp_walker, &nr_bases);
		else									  descend_single_inheritance_compute_num_bases(&tdp_walker, &nr_bases);
	}

	if ( nr_bases <= 0 )
		return object;

	nr_bases++;	/* one more for the object's own tdp */

	tdps_stack_t tdps_stack = {
		.list.tdps_tab = __stack_memory_allocate(nr_bases * sizeof(type_descriptor_t*)),
		.list.capacity = nr_bases,
	};

	if ( unlikely ( tdps_stack.list.tdps_tab == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %zu bytes on the runtime stack.", sizeof(type_descriptor_t*) * nr_bases);
		if ( out_status != NULL ) *out_status = __sys_Status_ERROR_Out_Of_Memory;
		return NULL;
	}

	tdp_walker = tdp;

	while ( tdp_walker != NULL ) {
		if ( tdp_walker->nr_bases > 0 ) descend_mutiple_inheritance_push_base_stack(&tdp_walker, &tdps_stack);
		else									  descend_single_inheritance_push_base_stack(&tdp_walker, &tdps_stack);
	}

	/* The object's own tdp is the last in the calling chain. */
	__push_class_tdp(tdp, &tdps_stack.list);

	debug_printf_trace("The number of base classes of object %p is %u.", object, tdps_stack.list.nr_tdps);

	void* ret_value = object;

	for ( unsigned int i = 0; i < tdps_stack.list.nr_tdps; ++i ) {

		const type_descriptor_t *const tdp_entry = tdps_stack.list.tdps_tab[i];

		if ( tdp_entry->construct != NULL ) {

			debug_printf_trace("Calling the constructor function %p of class ‘%s’ (%p) for object %p...",
									 tdp_entry->construct, object_name(tdp_entry), tdp_entry, object);

			if ( tdp_entry->construct(object, &status, vargs) == NULL || (status != SUCCESS && !_status_is_warning(status)) ) {
				debug_printf_trace("The constructor function %p of class ‘%s’ (%p) returned an error %u (‘%s’) -> Halting constructors calling chain.",
										 tdp_entry->construct, object_name(tdp_entry), tdp_entry, _status_code(status), _status_description(status));
				ret_value = NULL;
				break;
			}
		}
	}

	if ( out_status != NULL )
		*out_status = status;

	return ret_value;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __call_class_destructors
 * ----------------------------------------------------------------------------------------------------------------
 * Description   : Walk the derivation tree of a class (type descriptor) and call the destructors in order of:
 *                 Derived class's destructor first and base class's destructor last.
 * ----------------------------------------------------------------------------------------------------------------
 * Parameters    : @object - The object instance.
 * Return        : None.
 ******************************************************************************************************************/

static void *
__call_class_destructors (type_descriptor_t *const object, status_t* out_status)
{
	debug_printf_function_trace("object=%p,out_status=%p", object, out_status);

	function_precondition ( object != NULL );

	status_t status = SUCCESS;

	if ( out_status != NULL )
		*out_status = status;

	const type_descriptor_t* tdp = (type_descriptor_t *) object;

	if ( tdp->base == NULL ) {
		if ( tdp->destruct != NULL ) tdp->destruct(object);
		return object;
	}

	const type_descriptor_t* tdp_walker = tdp;
	unsigned int nr_bases = 0;

	while ( tdp_walker != NULL ) {
		if ( tdp_walker->nr_bases > 0 ) descend_mutiple_inheritance_compute_num_bases(&tdp_walker, &nr_bases);
		else									  descend_single_inheritance_compute_num_bases(&tdp_walker, &nr_bases);
	}

	if ( nr_bases <= 0 )
		return object;

	nr_bases++;	/* one more for the object's own tdp */

	tdps_queue_t tdps_queue = {
		.list.tdps_tab = __stack_memory_allocate(nr_bases * sizeof(type_descriptor_t*)),
		.list.capacity = nr_bases,
	};

	if ( unlikely ( tdps_queue.list.tdps_tab == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %zu bytes on the runtime stack.", sizeof(type_descriptor_t*) * nr_bases);
		if ( out_status != NULL ) *out_status = __sys_Status_ERROR_Out_Of_Memory;
		return NULL;
	}

	/* The object's own tdp is the first in the calling chain. */
	__push_class_tdp(tdp, &tdps_queue.list);

	tdp_walker = tdp;

	while ( tdp_walker != NULL ) {
		if ( tdp_walker->nr_bases > 0 ) descend_mutiple_inheritance_push_base_queue(&tdp_walker, &tdps_queue);
		else									  descend_single_inheritance_push_base_queue(&tdp_walker, &tdps_queue);
	}

	debug_printf_trace("The number of base classes of object %p is %u.", object, tdps_queue.list.nr_tdps);

	for ( unsigned int i = 0; i < tdps_queue.list.nr_tdps; ++i ) {

		const type_descriptor_t *const tdp_entry = tdps_queue.list.tdps_tab[i];

		if ( tdp_entry->destruct != NULL ) {

			debug_printf_trace("Calling the destructor function %p of class ‘%s’ (%p) for object %p...",
									 tdp_entry->destruct, object_name(tdp_entry), tdp_entry, object);

			tdp_entry->destruct(object);
		}
	}

	return object;
}

/* ___________________________________________________________________________________________________░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : descend_single_inheritance_compute_num_bases
 * Description   : Walk down the inheritance chain of a class and computes the number of derived base classes
 *                 that were encountered.
 *************************************************************************************************************/

static inline void descend_single_inheritance_compute_num_bases (const type_descriptor_t** tdp_walker, unsigned int *INOUT p_nr_bases)
{
	debug_printf_function_trace("tdp_walker=%p,p_nr_bases=%p", tdp_walker, p_nr_bases);

	function_precondition ( tdp_walker != NULL );
	function_precondition ( p_nr_bases != NULL );
	function_precondition ( *tdp_walker != NULL );

	const type_descriptor_t* tdp = *tdp_walker;

	while ( tdp != NULL && tdp->nr_bases == 0 ) {
		assert ( tdp->Type != NULL );
		tdp = tdp->base;
		(*p_nr_bases)++;
		assert ( *p_nr_bases > 0 );
	}

	*tdp_walker = tdp;
}

/* ___________________________________________________________________________________________________░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : descend_mutiple_inheritance_compute_num_bases
 * Description   : Walk down the inheritance tree in multi-derivation classes and computes the number of
 *                 derived base classes that were encountered.
 *************************************************************************************************************/

static inline void descend_mutiple_inheritance_compute_num_bases (const type_descriptor_t** tdp_walker, unsigned int *INOUT p_nr_bases)
{
	debug_printf_function_trace("tdp_walker=%p,p_nr_bases=%p", tdp_walker, p_nr_bases);

	function_precondition ( tdp_walker != NULL );
	function_precondition ( p_nr_bases != NULL );
	function_precondition ( (*tdp_walker)->nr_bases > 0 );
	function_precondition ( (*tdp_walker)->base != NULL );

	const type_descriptor_t* tdp = NULL;

	for ( unsigned int base_i = 0; base_i < (*tdp_walker)->nr_bases; ++base_i ) {

		tdp = ((type_descriptor_t**) (*tdp_walker)->base) [base_i];
		assert ( tdp != NULL );

		descend_single_inheritance_compute_num_bases(&tdp, p_nr_bases);

		if ( tdp != NULL && tdp->nr_bases > 0 )
			descend_mutiple_inheritance_compute_num_bases(&tdp, p_nr_bases);
	}

	*tdp_walker = tdp;
}

/* ___________________________________________________________________________________________________░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : descend_single_inheritance_push_base_stack
 * Description   : Walk down the inheritance chain of a class and push every tdp encounter onto the top of
 *                 the tdps stack @tdps_stack.
 *************************************************************************************************************/

static inline void descend_single_inheritance_push_base_stack (const type_descriptor_t** tdp_walker, tdps_stack_t* tdps_stack)
{
	debug_printf_function_trace("tdp_walker=%p,tdps_stack=%p", tdp_walker, tdps_stack);

	function_precondition ( tdp_walker != NULL );
	function_precondition ( tdps_stack != NULL );
	function_precondition ( *tdp_walker != NULL );

	const type_descriptor_t* tdp = *tdp_walker;

	while ( tdp != NULL && tdp->nr_bases == 0 ) {
		__push_class_tdp(tdp->Type, &tdps_stack->list);
		tdp = tdp->base;
	}

	/* Make it look more like a stack than a queue... */
	__reverse_tdps_order(&tdps_stack->list);

	*tdp_walker = tdp;
}

/* ___________________________________________________________________________________________________░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : descend_mutiple_inheritance_push_base_stack
 * Description   : Walk down the inheritance tree in multi-derivation classes and push every tdp encounter
 *                 onto the top of the tdps stack @tdps_stack.
 *************************************************************************************************************/

static inline void descend_mutiple_inheritance_push_base_stack (const type_descriptor_t** tdp_walker, tdps_stack_t* tdps_stack)
{
	debug_printf_function_trace("tdp_walker=%p,tdps_stack=%p", tdp_walker, tdps_stack);

	function_precondition ( tdp_walker != NULL );
	function_precondition ( tdps_stack != NULL );
	function_precondition ( *tdp_walker != NULL );

	const type_descriptor_t* tdp = NULL;

	for ( unsigned int base_i = 0; base_i < (*tdp_walker)->nr_bases; ++base_i ) {

		tdp = ((type_descriptor_t**) (*tdp_walker)->base) [base_i];
		assert ( tdp != NULL );

		descend_single_inheritance_push_base_stack(&tdp, tdps_stack);

		if ( tdp != NULL && tdp->nr_bases > 0 )
			descend_mutiple_inheritance_push_base_stack(&tdp, tdps_stack);
	}

	*tdp_walker = tdp;
}

/* ___________________________________________________________________________________________________░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : descend_single_inheritance_push_base_queue
 * Description   : Walk down the inheritance chain of a class and push every tdp encounter onto a queue.
 *************************************************************************************************************/

static inline void descend_single_inheritance_push_base_queue (const type_descriptor_t** tdp_walker, tdps_queue_t* tdps_queue)
{
	debug_printf_function_trace("tdp_walker=%p,tdps_queue=%p", tdp_walker, tdps_queue);

	function_precondition ( tdp_walker != NULL );
	function_precondition ( tdps_queue != NULL );
	function_precondition ( *tdp_walker != NULL );

	const type_descriptor_t* tdp = *tdp_walker;

	while ( tdp != NULL && tdp->nr_bases == 0 ) {
		__push_class_tdp(tdp->Type, &tdps_queue->list);
		tdp = tdp->base;
	}

	*tdp_walker = tdp;
}

/* ___________________________________________________________________________________________________░░░▒▒▓█ */
/*************************************************************************************************************
 * Function Name : descend_mutiple_inheritance_push_base_queue
 * Description   : Walk down the inheritance tree in multi-derivation classes and push every tdp encounter
 *                 onto the queue @tdps_queue;
 *************************************************************************************************************/

static inline void descend_mutiple_inheritance_push_base_queue (const type_descriptor_t** tdp_walker, tdps_queue_t* tdps_queue)
{
	debug_printf_function_trace("tdp_walker=%p,tdps_queue=%p", tdp_walker, tdps_queue);

	function_precondition ( tdp_walker != NULL );
	function_precondition ( tdps_queue != NULL );
	function_precondition ( *tdp_walker != NULL );

	const type_descriptor_t* tdp = NULL;

	for ( unsigned int base_i = 0; base_i < (*tdp_walker)->nr_bases; ++base_i ) {

		tdp = ((type_descriptor_t**) (*tdp_walker)->base) [base_i];
		assert ( tdp != NULL );

		descend_single_inheritance_push_base_queue(&tdp, tdps_queue);

		if ( tdp != NULL && tdp->nr_bases > 0 )
			descend_mutiple_inheritance_push_base_queue(&tdp, tdps_queue);
	}

	*tdp_walker = tdp;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __push_class_tdp
 * Description   : Push a tdp onto the top of the tdps stack @tdps_stack;
 ******************************************************************************************************************/

static inline void __push_class_tdp (const type_descriptor_t* tdp, tdps_list_t* tdps_list)
{
	debug_printf_function_trace("tdp=%p,tdps_list=%p", tdp, tdps_list);

	function_precondition ( tdp != NULL );
	function_precondition ( tdp->Type != NULL );
	function_precondition ( tdps_list != NULL );
	function_precondition ( tdps_list->tdps_tab != NULL );
	function_precondition ( tdps_list->nr_tdps < tdps_list->capacity );
	function_precondition ( tdps_list->nr_tdps + 1 > tdps_list->nr_tdps );

	if ( __find_class_tdp(tdp, tdps_list) == NULL )
		tdps_list->tdps_tab[tdps_list->nr_tdps++] = tdp;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __find_class_tdp
 * Description   : Find a tdp in the given tdps stack and return it if found, otherwise return NULL.
 ******************************************************************************************************************/

static inline const type_descriptor_t* __find_class_tdp (const type_descriptor_t* tdp, const tdps_list_t* tdps_list)
{
	debug_printf_function_trace("tdp=%p,tdps_list=%p", tdp, tdps_list);

	function_precondition ( tdp != NULL );
	function_precondition ( tdps_list != NULL );
	function_precondition ( tdps_list->tdps_tab != NULL );
	function_precondition ( tdps_list->nr_tdps <= tdps_list->capacity );

	for ( unsigned int i = 0; i < tdps_list->nr_tdps; ++i )
		if ( tdps_list->tdps_tab[i] == tdp )
			return tdp;

	return NULL;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __reverse_tdps_order
 * Description   : Reverses the elements in the tdp list @tdps_list.
 ******************************************************************************************************************/

static inline void __reverse_tdps_order (tdps_list_t* tdps_list)
{
	debug_printf_function_trace("tdps_list=%p", tdps_list);

	function_precondition ( tdps_list != NULL );
	function_precondition ( tdps_list->nr_tdps <= tdps_list->capacity );
	function_precondition ( tdps_list->reversed_bottom_idx <= tdps_list->nr_tdps );

	for ( unsigned int i = tdps_list->reversed_bottom_idx, j = tdps_list->nr_tdps - 1; j > i; ++i, --j ) {
		const type_descriptor_t *const tdp_sav = tdps_list->tdps_tab[j];
		tdps_list->tdps_tab[j] = tdps_list->tdps_tab[i];
		tdps_list->tdps_tab[i] = tdp_sav;
	}

	tdps_list->reversed_bottom_idx = tdps_list->nr_tdps;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
