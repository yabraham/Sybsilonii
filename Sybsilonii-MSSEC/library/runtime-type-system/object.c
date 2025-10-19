
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    object_type_descriptor.c                                                        **
 **  Description: This is the implementation of the object class's methods (the constructor and   **
 **               destructor, etc.)                                                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <runtime-type-system/object.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	object_constructor	(void * self, status_t * status, va_list * vargs);
static void		object_destructor		(void * self);

static object* object_init (object* obj, status_t * status, const __oca_object_construction_arguments_t *const creation_arguments);

static inline status_t __call_initiators_recursively (const type_descriptor_t* tdp, object* object);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

const object _Object_Type_ = {
	.name				= "object",
	._baseclass_ = {
		.construct	= object_constructor,
		.destruct	= object_destructor,
		.size			= sizeof(_Object_Type_),
		.alignment	= alignof(object),
		.Type			= &_Object_Type_,
	},
};

const object_t *const __class_Object = &_Object_Type_;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : object_constructor (object::constructor)
 * Description   : This is the constructor function for the class object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the object class to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed object.
 *                 @parent - The parent of the constructed object or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the object.
 * Return        : A pointer to the newly initialized object.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Constructors main purpose is to initialize the allocated memory and make it a
 *                 constructed objects, therefore the memory for the object (@self) should have already
 *                 been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
object_constructor (void *const self, status_t *const status, va_list *const vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	object *const self_object = self;

	const __oca_object_construction_arguments_t *const creation_arguments =
		(__oca_object_construction_arguments_t *) vargs;

	function_precondition ( creation_arguments != NULL );

	/* construct the object (initialize) */
	return object_init (self_object, status, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : object_destructor (object::destructor)
 * Description   : This is the destructor function for the class object.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the object class to be destroyed.
 * Return        : A pointer to a constructed object (object whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
object_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);

	if ( unlikely ( self == NULL ) )
		return;

	object *const self_object = self;

	function_precondition ( static_cast(object*,self) != &_Object_Type_ );
	function_precondition ( static_cast(type_descriptor_t*,self_object)->destruct != NULL );
	function_precondition ( static_cast(type_descriptor_t*,self_object)->size >= sizeof(*self_object) );
	function_precondition ( static_cast(type_descriptor_t*,self_object)->Type != NULL );

	debug_printf_trace("destroying the object at %p (type ‘%s’ @ %p) of size %lu bytes... ",
							(void*)self_object, static_cast(object*,(static_cast(type_descriptor_t*,self)->Type))->name,
							(void*)static_cast(type_descriptor_t*,self)->Type, static_cast(type_descriptor_t*,self)->size);

	reference_counter_decrement (&self_object->reference_counter);
	if ( !reference_counter_is_zero(&self_object->reference_counter) )
		return;

	debug_printf_trace("reference counter reached zero -> deleting the object at %p", self);

	self_object->parent = NULL;
	self_object->cookie = NULL;
	/*	kstrfree(self_object->name), self_object->name = NULL; */

	reference_counter_init (&self_object->reference_counter);

	function_postcondition ( static_cast(type_descriptor_t*,self_object)->construct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,self_object)->destruct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,self_object)->size >= sizeof(*self_object) );
	function_postcondition ( static_cast(type_descriptor_t*,self_object)->Type != NULL );
}

/* ________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : initiate (object::initiate)
 * Description   : This is method starts up (initiate) any logic and mechanisms that required by a generic
 *                 object that is an instance of the object class.
 * ---------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the object class to be initiated.
 * Return        : A pointer to a constructed object (object whose constructor was called successfully)
 * ---------------------------------------------------------------------------------------------------------
 * Notes         : The initiator does -NOT- construct the object or allocated memory for it but rather
 *                 expectes the passed object to be well constructed. Call either new or init on the object
 *                 for properly allocating and initializing the object respectively.
 ************************************************************************************************************/

extern status_t
initiate (void *const _object)
{
	debug_printf_function_trace("object=%p", _object);

	function_precondition ( _object != NULL );

	object_t *const object = dynamic_cast(object_t,&_Object_Type_,_object);

	if ( object == NULL )
		return __sys_Status_ERROR_General_Fault;

	const type_descriptor_t *const tdp = TYPE_DESCRIPTOR_OF(_object);
	assert ( tdp != NULL );

	return __call_initiators_recursively(tdp, object);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************************
 * Function Name : terminate (object::terminate)
 * Description   : This is method calls any logic and mechanisms that required in order to shut down (terminate)
 *                 an object that is an instance of the object class.
 * --------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the object class to be terminated.
 * Return        : A pointer to a constructed object (object whose constructor was called successfully)
 * --------------------------------------------------------------------------------------------------------------
 * Notes         : The terminator does -NOT- destroy the object or release memory back to the system but rather
 *                 expectes the passed object to be well constructed. Call either delete or deinit on the object
 *                 for properly releasing and de-initializing the object respectively _after_ the call to the
 *                 terminate method.
 ****************************************************************************************************************/

extern status_t
terminate (void *const _object)
{
	debug_printf_function_trace("object=%p", _object);

	function_precondition ( _object != NULL );

	object_t *const object = dynamic_cast(object_t,&_Object_Type_,_object);

	if ( object == NULL )
		return __sys_Status_ERROR_General_Fault;

	status_t status = __sys_Status_ERROR_General_Fault;

	for ( const type_descriptor_t* tdp = TYPE_DESCRIPTOR_OF(object); tdp != NULL; tdp = tdp->base ) {
		object_t *const type = dynamic_cast(object_t,&_Object_Type_,tdp);
		assert ( type != NULL );
		if ( type->terminate != NULL )
			if ( unlikely ( (status = type->terminate(object)) != SUCCESS && !_status_is_warning(status) ) )
				return status;
	}

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : object_init
 * Description   : Initialize a newly allocated object and acquire memory.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory for creating the new object.
 ******************************************************************************************/

static object *
object_init (object *const obj, status_t *const status, const __oca_object_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("object=%p,status=%p,creation_arguments=%p", obj, status, creation_arguments);

	function_precondition ( obj != NULL );
	function_precondition ( creation_arguments != NULL );

	const_string name	  = creation_arguments->name;
	void*			 parent = creation_arguments->parent;
	void* 		 cookie = creation_arguments->cookie;

	debug_printf_trace("object=%p,name=%p,parent=%p,cookie=%p", obj, name, parent, cookie);

	debug_printf_trace("constructing the object ‘%s’ at %p (type ‘%s’ @ %p) of size %lu bytes... ",
							name, obj, static_cast(object*,(static_cast(type_descriptor_t*,obj)->Type))->name,
							static_cast(type_descriptor_t*,obj)->Type, static_cast(type_descriptor_t*,obj)->size);

	obj->name	= name;//strdup(name);
	obj->parent	= parent;
	obj->cookie	= cookie;

	if ( unlikely ( obj->name == NULL ) ) {
		if ( status != NULL ) {
			define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid object name (NULL)");
			*status = function_error_reference(Status_Code_ERROR_Invalid_Argument);
		}
		return NULL;
	}

	debug_printf_trace("the string ‘%s’ (@ %p) was successfully assigned as the object's name.", obj->name, obj->name);

	reference_counter_init (&obj->reference_counter);

	if ( status != NULL )
		*status = SUCCESS;

	function_postcondition ( static_cast(type_descriptor_t*,obj)->construct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,obj)->destruct != NULL );
	function_postcondition ( static_cast(type_descriptor_t*,obj)->size >= sizeof(*obj) );
	function_postcondition ( static_cast(type_descriptor_t*,obj)->Type != NULL );
	function_postcondition ( reference_counter_value(&obj->reference_counter) == 1 );
	function_postcondition ( obj->name != NULL );

	return obj;
}

/* ________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************
 * Function Name : __call_initiators_recursively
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

static inline status_t
__call_initiators_recursively (const type_descriptor_t *const tdp, object_t *const object)
{
	debug_printf_function_trace("tdp=%p,object=%p", tdp, object);

	function_precondition ( tdp != NULL );
	function_precondition ( object != NULL );

	object_t *const type = dynamic_cast(object_t,&_Object_Type_,tdp);
	assert ( type != NULL );

	if ( tdp->base == NULL ) {
		if ( type->initiate != NULL ) return type->initiate(object);
		return SUCCESS;
	}

	assert ( tdp->base != NULL );
	status_t status = __call_initiators_recursively(tdp->base, object);

	if ( unlikely ( status != SUCCESS && !_status_is_warning(status) ) )
		return status;

	if ( type->initiate != NULL )
		if ( unlikely ( (status = type->initiate(object)) != SUCCESS && !_status_is_warning(status) ) )
			return status;

	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
