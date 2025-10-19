
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    devices/uart_8250-16550.h                                                       **
 **  Description: This is the base class of the 8250/16550 type UART sreial port devices.         **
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
#if !defined ( __SYBSILONII_HAL_DEVICE_UART_8250_16550_H__ )
#define __SYBSILONII_HAL_DEVICE_UART_8250_16550_H__ __FILE__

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
 * struct uart - the fundamental uart_device type structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct uart_8250_16550 {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* uart : device (uart is a device) */

} uart_8250_16550 t;

/* ------------------------------------------------------------------------------------------------- */
extern const uart_t *const __class_UART_8250_16550_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline uart_t* uart_allocate
	(const void *const uart_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline uart_t* uart_initialize
	(void *const uart, const_string name, const void *const uart_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline uart_t* create_uart
	(const_string name, const void *const uart_class, const memory_allocator_t* A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void delete_uart (uart_t * uart);
extern uart_t* init_uart (uart_t *const uart);

static inline const object* uart_type_of (const void *const uart);
static inline const_string uart_name (const void *const uart);
static inline const reference_counter_t* uart_refcounter (const void *const uart);
static inline const object* uart_parent (const void *const uart);
static inline void* uart_context_pointer (const void *const uart);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline uart_t*
uart_allocate (const void *const uart_class, const_string name, const memory_allocator_t *const A,
								  status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_UART_8250_16550_Device, uart_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return new (uart_class, A, status, &oca, NULL, 0);
}

static inline uart_t*
uart_initialize (void *const uart, const_string name, const void *const uart_class,
									 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_UART_8250_16550_Device, uart_class) );

	const __oca_object_construction_arguments oca = {
		.name = name,
		.parent = parent,
		.cookie = cookie,
	};

	return init (uart, uart_class, status, &oca, NULL, 0);
}

static inline uart_t*
create_uart (const_string name, const void *const uart_class, const memory_allocator_t *const A,
								status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	return uart_allocate(name, uart_class, A, status, parent, cookie);
}

static inline void
delete_uart (uart_t * uart)
{
	object_delete(uart);
}

static inline const object*
uart_type_of (const void *const uart)
{
	return object_type_of(uart);
}

static inline const_string
uart_name (const void *const uart)
{
	return object_name(uart);
}

static inline const reference_counter_t*
uart_refcounter (const void *const uart)
{
	return object_reference_counter(uart);
}

static inline const object*
uart_parent (const void *const uart)
{
	return object_parent(uart);
}

static inline void*
uart_context_pointer (const void *const uart)
{
	return object_context_pointer(uart);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_UART_8250_16550_H__ */
