
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    watchdog.h                                                                      **
 **  Description: This is the abstract base class of all other watchdog device classes.           **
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
#if !defined ( __SYBSILONII_HAL_DEVICE_WATCHDOG_H__ )
#define __SYBSILONII_HAL_DEVICE_WATCHDOG_H__ __FILE__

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
 * struct watchdog - the fundamental watchdog_device type structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct watchdog_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* watchdog : device (watchdog is a device) */

} watchdog_device_t;

/* ------------------------------------------------------------------------------------------------- */
extern const watchdog_device_t *const __class_WatchdogDevice;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline watchdog_device_t* watchdog_device_allocate
	(const void *const watchdog_device_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline watchdog_device_t* watchdog_device_initialize
	(void *const watchdog_device, const_string name, const void *const watchdog_device_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline watchdog_device_t* create_watchdog_device
	(const_string name, const void *const watchdog_device_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_watchdog_device (watchdog_device_t * watchdog);
extern watchdog_device_t* init_watchdog_device (watchdog_device_t *const watchdog);

static inline const object* watchdog_device_type_of (const void *const watchdog);
static inline const_string watchdog_device_name (const void *const watchdog);
static inline const reference_counter_t* watchdog_device_refcounter (const void *const watchdog);
static inline const object* watchdog_device_parent (const void *const watchdog);
static inline void* watchdog_device_context_pointer (const void *const watchdog);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline watchdog_device_t*
watchdog_device_allocate (const void *const watchdog_device_class, const_string name, const memory_allocator_t *const A,
								  status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_WatchdogDevice, watchdog_device_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return new (watchdog_device_class, A, status, &oca);
}

static inline watchdog_device_t*
watchdog_device_initialize (void *const watchdog_device, const_string name, const void *const watchdog_device_class,
									 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_WatchdogDevice, watchdog_device_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return init (watchdog_device, watchdog_device_class, status, &oca);
}

static inline watchdog_device_t*
create_watchdog_device (const_string name, const void *const watchdog_device_class, const memory_allocator_t *const A,
								status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return watchdog_device_allocate(name, watchdog_device_class, A, status, parent, cookie);
}

static inline void
delete_watchdog_device (watchdog_device_t * watchdog)
{
	object_delete(watchdog);
}

static inline const object*
watchdog_device_type_of (const void *const watchdog)
{
	return object_type_of(watchdog);
}

static inline const_string
watchdog_device_name (const void *const watchdog)
{
	return object_name(watchdog);
}

static inline const reference_counter_t*
watchdog_device_refcounter (const void *const watchdog)
{
	return object_reference_counter(watchdog);
}

static inline const object*
watchdog_device_parent (const void *const watchdog)
{
	return object_parent(watchdog);
}

static inline void*
watchdog_device_context_pointer (const void *const watchdog)
{
	return object_context_pointer(watchdog);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_WATCHDOG_H__ */
