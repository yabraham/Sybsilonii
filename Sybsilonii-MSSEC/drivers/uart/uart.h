
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    devices/uart.h                                                                  **
 **  Description: This is the abstract base class of Universal Asynchronous Transmitter Receiver  **
 **               (UART) serial port devices.                                                     **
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
#if !defined ( __SYBSILONII_HAL_DEVICE_UART_H__ )
#define __SYBSILONII_HAL_DEVICE_UART_H__ __FILE__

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

typedef struct uart_port uart_port_t;

/*
 * struct uart_port - the fundamental UART devic structure
 * -------------------------------------------------------------------------------------------------
 */

typedef struct uart_port {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* uart_port : device (uart_port is a device) */

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	status_t	(* read)	 (uart_port_t*);
	status_t	(* write) (uart_port_t*, int);

	status_t (* activate) (uart_port_t*);
	status_t (* shutdown) (uart_port_t*);

	status_t (* set_divisor) (uart_port_t*, unsigned int baudrate);

} uart_port_t;

#define __hal_to_uart_port(_obj)		(upcast(uart_port_t,__class_UARTPort_Device,(_obj)))
#define __object_is_uart_port(_obj)	(dynamic_cast(uart_port_t,__class_UARTPort_Device,(_obj)) != NULL)

typedef struct __oca_uart_port_construction_arguments {
	__oca_device_construction_arguments_t	dca;
	hwirq_num_t										base_hwirq;
	unsigned int									nr_hwirqs;
} __oca_uart_port_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const uart_port_t *const __class_UARTPort_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline uart_port_t* uart_port_allocate
	(const void *const uart_port_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline uart_port_t* uart_port_initialize
	(void *const uart_port, const_string name, const void *const uart_port_class,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline uart_port_t*
uart_port_allocate (const void *const uart_port_class, const_string name, const memory_allocator_t *const A,
									status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_UARTPort_Device, uart_port_class) );

	const __oca_uart_port_construction_arguments upca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return new (uart_port_class, A, status, &upca);
}

static inline uart_port_t*
uart_port_initialize (void *const uart_port, const_string name, const void *const uart_port_class,
									  status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	function_precondition ( __ooc_check_upcast(__class_UARTPort_Device, uart_port_class) );

	const __oca_uart_port_construction_arguments upca = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
		},
	};

	return init (uart_port, uart_port_class, status, &upca);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_DEVICE_UART_H__ */
