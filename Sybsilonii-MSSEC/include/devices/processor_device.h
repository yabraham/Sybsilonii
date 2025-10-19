
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    processor_device.h                                                              **
 **  Description: This is the abstract base class of all other processor_device device classes.   **
 **                                                                                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_HAL_DEVICE_PROCESSOR_DEVICE_H__ )
#define __SYBSILONII_HAL_DEVICE_PROCESSOR_DEVICE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * struct processor_device - the fundamental processor_device_device type structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct processor_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* processor_device : device (processor_device is a device) */

} processor_device_t;

#define __hal_to_processor_device(_obj)		(upcast(processor_device_t,__class_ProcessorDeviceAbstact,(_obj)))
#define __object_is_processor_device(_obj)	(dynamic_cast(processor_device_t,__class_ProcessorDeviceAbstact,(_obj)) != NULL)

typedef struct __oca_processor_device_construction_arguments {
	__oca_device_construction_arguments_t	dca;
} __oca_processor_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const processor_device_t *const __class_ProcessorDeviceAbstact;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline processor_device_t* processor_device_allocate
	(const void *const processor_device_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline processor_device_t* processor_device_initialize
	(void *const processor_device, const_string name, const void *const processor_device_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline processor_device_t* create_processor_device
	(const_string name, const void *const processor_device_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_processor_device (processor_device_t * processor_device);
extern processor_device_t* init_processor_device (processor_device_t *const processor_device);

static inline const object* processor_device_type_of (const void *const processor_device);
static inline const_string processor_device_name (const void *const processor_device);
static inline const reference_counter_t* processor_device_refcounter (const void *const processor_device);
static inline const object* processor_device_parent (const void *const processor_device);
static inline void* processor_device_context_pointer (const void *const processor_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline processor_device_t*
processor_device_allocate (const void *const processor_device_class, const_string name, const memory_allocator_t *const A,
									status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_ProcessorDeviceAbstact, processor_device_class) );

	__oca_processor_device_construction_arguments_t pca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = NULL,
			.dev_nr_mmio_segs = 0,
		},
	};

	return new (processor_device_class, A, status, &pca);
}

static inline processor_device_t*
processor_device_initialize (void *const processor_device, const_string name, const void *const processor_device_class,
									  status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_ProcessorDeviceAbstact, processor_device_class) );

	__oca_processor_device_construction_arguments_t pca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = NULL,
			.dev_nr_mmio_segs = 0,
		},
	};

	return init (processor_device, processor_device_class, status, &pca);
}

static inline processor_device_t*
create_processor_device (const_string name, const void *const processor_device_class, const memory_allocator_t *const A,
								 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return processor_device_allocate(name, processor_device_class, A, status, parent, cookie);
}

static inline void
delete_processor_device (processor_device_t * processor_device)
{
	object_delete(processor_device);
}

static inline const object*
processor_device_type_of (const void *const processor_device)
{
	return object_type_of(processor_device);
}

static inline const_string
processor_device_name (const void *const processor_device)
{
	return object_name(processor_device);
}

static inline const reference_counter_t*
processor_device_refcounter (const void *const processor_device)
{
	return object_reference_counter(processor_device);
}

static inline const object*
processor_device_parent (const void *const processor_device)
{
	return object_parent(processor_device);
}

static inline void*
processor_device_context_pointer (const void *const processor_device)
{
	return object_context_pointer(processor_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_PROCESSOR_DEVICE_H__ */
