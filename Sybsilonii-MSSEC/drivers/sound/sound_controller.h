
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    sound_controller.h                                                              **
 **  Description: This is the abstract base class for sound interface controllers such as  the    **
 **               PATA/SATA, SCSI, Fibre-Channel.                                                 **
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
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS SOUNDION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_HAL_DEVICE_SOUND_CONTROLLER_H__ )
#define __SYBSILONII_HAL_DEVICE_SOUND_CONTROLLER_H__ __FILE__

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
 * struct sound_controller - the fundamental sound_controller type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the sound_controller
 * @lock: A lock to ensure exclusive access to the sound_controller.
 * @driver: The driver that controls this sound_controller.
 * @bus: The bus this sound_controller belongs to.
 * @suspend: A method that puts the sound_controller into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the sound_controller into a normal mode.
 */

typedef struct sound_controller {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * --------------------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* sound_controller : device (sound_controller is a device) */

	/* member variables
	 * --------------------------------------------------------------------------------------------------- */

	/* class methods
	 * --------------------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * --------------------------------------------------------------------------------------------------- */

} sound_controller_t;

/* ------------------------------------------------------------------------------------------------- */
extern const sound_controller_t *const __class_SoundController;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline sound_controller_t* sound_controller_allocate
	(const void *const sound_controller_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline sound_controller_t* sound_controller_initialize
	(void *const sound_controller, const_string name, const void *const sound_controller_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline sound_controller_t* create_sound_controller
	(const_string name, const void *const sound_controller_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_sound_controller (sound_controller_t * sound_controller);
extern sound_controller_t* init_sound_controller (sound_controller_t *const sound_controller);

static inline const object* sound_controller_type_of (const void *const sound_controller);
static inline const_string sound_controller_name (const void *const sound_controller);
static inline const reference_counter_t* sound_controller_refcounter (const void *const sound_controller);
static inline const object* sound_controller_parent (const void *const sound_controller);
static inline void* sound_controller_context_pointer (const void *const sound_controller);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline sound_controller_t*
sound_controller_allocate (const void *const sound_controller_class, const_string name, const memory_allocator_t *const A,
									status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_SoundController, sound_controller_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return new (sound_controller_class, A, status, &oca);
}

static inline sound_controller_t*
sound_controller_initialize (void *const sound_controller, const_string name, const void *const sound_controller_class,
									  status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_SoundController, sound_controller_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return init (sound_controller, sound_controller_class, status, &oca);
}

static inline sound_controller_t*
create_sound_controller (const_string name, const void *const sound_controller_class, const memory_allocator_t *const A,
								 status_t *const status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return sound_controller_allocate(name, sound_controller_class, A, status, parent, cookie);
}

static inline void
delete_sound_controller (sound_controller_t * sound_controller)
{
	object_delete(sound_controller);
}

static inline const object*
sound_controller_type_of (const void *const sound_controller)
{
	return object_type_of(sound_controller);
}

static inline const_string
sound_controller_name (const void *const sound_controller)
{
	return object_name(sound_controller);
}

static inline const reference_counter_t*
sound_controller_refcounter (const void *const sound_controller)
{
	return object_reference_counter(sound_controller);
}

static inline const object*
sound_controller_parent (const void *const sound_controller)
{
	return object_parent(sound_controller);
}

static inline void*
sound_controller_context_pointer (const void *const sound_controller)
{
	return object_context_pointer(sound_controller);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_SOUND_CONTROLLER_H__ */
