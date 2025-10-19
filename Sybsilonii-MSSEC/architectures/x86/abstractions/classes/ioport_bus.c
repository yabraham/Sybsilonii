
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ioport_bus.c                                                                    **
 **  Description: This is the implementation of the x86 I/O port bus class used to communicate    **
 **               with devices over the x86's I/O port bus space.                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <system.h>
#include <architecture/ioport_bus.h>
#include <architecture/primitives/ioport.h>
#include <architecture/machine/timer.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	__x86_ioport_bus_constructor	(void *const self, status_t *const status OPTIONAL, va_list* vargs);
static void		__x86_ioport_bus_destructor	(void *const self);

static __arch_x86_ioport_bus_t* __x86_ioport_bus_init
	(__arch_x86_ioport_bus_t *const ioport_bus, const __arch_x86_oca_ioport_bus_construction_arguments_t* creation_arguments);

static status_t	__x86_ioport_bus_read_8bit (bus_t* bus, bus_addr_t from, uint8_t* buff);
static status_t	__x86_ioport_bus_read_16bit (bus_t* bus, bus_addr_t from, uint16_t* buff);
static status_t	__x86_ioport_bus_read_32bit (bus_t* bus, bus_addr_t from, uint32_t* buff);
static status_t	__x86_ioport_bus_read_string (bus_t* bus, bus_addr_t from, uint8_t* buff, size_t len);

static status_t	__x86_ioport_bus_write_8bit (bus_t* bus, bus_addr_t to, const uint8_t* buff);
static status_t	__x86_ioport_bus_write_16bit (bus_t* bus, bus_addr_t to, const uint16_t* buff);
static status_t	__x86_ioport_bus_write_32bit (bus_t* bus, bus_addr_t to, const uint32_t* buff);
static status_t	__x86_ioport_bus_write_string (bus_t* bus, bus_addr_t to, const uint8_t* buff, size_t len);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const bus_t _BusClass_;

const __arch_x86_ioport_bus_t __arch_x86_IOPort_Bus_Class__ = {
	._baseclass_ = {
		._baseclass_._baseclass_ = {
			.name				= "x86-ioport_bus",
			._baseclass_ = { /* override the derived superclass object's methods and member variables */
				.construct	= __x86_ioport_bus_constructor,
				.destruct	= __x86_ioport_bus_destructor,
				.size			= sizeof(__arch_x86_ioport_bus_t),
				.alignment	= alignof(__arch_x86_ioport_bus_t),
				.base			= (type_descriptor_t*) &_BusClass_,
				.Type			= &__arch_x86_IOPort_Bus_Class__,
			},
		},
		.read_8bit		= __x86_ioport_bus_read_8bit,
		.write_8bit		= __x86_ioport_bus_write_8bit,
		.read_16bit		= __x86_ioport_bus_read_16bit,
		.write_16bit	= __x86_ioport_bus_write_16bit,
		.read_32bit		= __x86_ioport_bus_read_32bit,
		.write_32bit	= __x86_ioport_bus_write_32bit,
		.read_string	= __x86_ioport_bus_read_string,
		.write_string	= __x86_ioport_bus_write_string,
	},
};

const __arch_x86_ioport_bus_t *const __arch_x86_class_IOPort_Class = &__arch_x86_IOPort_Bus_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __x86_ioport_bus_read_8bit
 * Description   : Read an 8bit data from the I/O bus port @bus address @from and copy it to @buff.
 *******************************************************************************************************/

static status_t
__x86_ioport_bus_read_8bit (bus_t* bus, bus_addr_t from, uint8_t* buff)
{
	debug_printf_function_trace("bus=%p,from=%p,buff=%p", bus, from, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	*buff = __arch_x86_read_io_port_byte(__arch_x86_bus_address_to_ioport(from));

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_ioport_bus_read_16bit
 * Description   : Read a 16bit data from the I/O bus port @bus address @from and copy it to @buff.
 **************************************************************************************************************/

static status_t
__x86_ioport_bus_read_16bit (bus_t* bus, bus_addr_t from, uint16_t* buff)
{
	debug_printf_function_trace("bus=%p,from=%p,buff=%p", bus, from, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	*buff = __arch_x86_read_io_port_word(__arch_x86_bus_address_to_ioport(from));

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __x86_ioport_bus_read_32bit
 * Description   : Read a 32bit data from the I/O bus port @bus address @from and copy it to @buff.
 *******************************************************************************************************/

static status_t
__x86_ioport_bus_read_32bit (bus_t* bus, bus_addr_t from, uint32_t* buff)
{
	debug_printf_function_trace("bus=%p,from=%p,buff=%p", bus, from, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	*buff = __arch_x86_read_io_port_doubleword(__arch_x86_bus_address_to_ioport(from));

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __x86_ioport_bus_read_string
 * Description   : Read a string of data of length @len bytes from the I/O bus port @bus address @from
 *                 and copy the result to the buffer pointed to by @buff.
 *******************************************************************************************************/

static status_t
__x86_ioport_bus_read_string (bus_t* bus, bus_addr_t from, uint8_t* buff, size_t len)
{
	debug_printf_function_trace("bus=%p,from=%p,buff=%p", bus, from, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	for ( size_t idx = 0; idx < len; ++idx, ++buff )
		*buff = __arch_x86_read_io_port_byte(__arch_x86_bus_address_to_ioport(from));

	return SUCCESS;
}

/* _________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************
 * Function Name : __x86_ioport_bus_write_8bit
 * Description   : Write an 8bit data at @buff to the I/O bus port @bus address @from.
 ********************************************************************************************/

static status_t
__x86_ioport_bus_write_8bit (bus_t* bus, bus_addr_t to, const uint8_t* buff)
{
	debug_printf_function_trace("bus=%p,to=%p,buff=%p", bus, to, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	__arch_x86_write_io_port_byte(__arch_x86_bus_address_to_ioport(to), *buff);

	return SUCCESS;
}

/* _________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************
 * Function Name : __x86_ioport_bus_write_16bit
 * Description   : Write a 16bit data at @buff to the I/O bus port @bus address @from.
 ********************************************************************************************/

static status_t
__x86_ioport_bus_write_16bit (bus_t* bus, bus_addr_t to, const uint16_t* buff)
{
	debug_printf_function_trace("bus=%p,to=%p,buff=%p", bus, to, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	__arch_x86_write_io_port_word(__arch_x86_bus_address_to_ioport(to), *buff);

	return SUCCESS;
}

/* _________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************
 * Function Name : __x86_ioport_bus_write_16bit
 * Description   : Write a 16bit data at @buff to the I/O bus port @bus address @from.
 ********************************************************************************************/

static status_t
__x86_ioport_bus_write_32bit (bus_t* bus, bus_addr_t to, const uint32_t* buff)
{
	debug_printf_function_trace("bus=%p,to=%p,buff=%p", bus, to, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	__arch_x86_write_io_port_doubleword(__arch_x86_bus_address_to_ioport(to), *buff);

	return SUCCESS;
}

/* ___________________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************************
 * Function Name : __x86_ioport_bus_write_string
 * Description   : Write a string of data of length @len bytes to the I/O bus port @bus address @to.
 **************************************************************************************************************/

static status_t
__x86_ioport_bus_write_string (bus_t* bus, bus_addr_t to, const uint8_t* buff, size_t len)
{
	debug_printf_function_trace("bus=%p,to=%p,buff=%p", bus, to, buff);

	function_precondition ( __arch_x86_object_is_ioport_bus(bus) );
	function_precondition ( buff != NULL );

	for ( size_t idx = 0; idx < len; ++idx, ++buff )
		__arch_x86_write_io_port_byte(__arch_x86_bus_address_to_ioport(to), *buff);

	return SUCCESS;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ioport_bus_constructor (ioport_bus::constructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the constructor function for the ioport_bus class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class ioport_bus to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed ioport_bus.
 *                 @parent - The parent of the constructed ioport_bus or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the ioport_bus.
 * Return        : A pointer to the newly initialized ioport_bus.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated memory and make it a
 *                 constructed ioport_bus, therefore the memory for the ioport_bus (@self) itself should have
 *                 already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__x86_ioport_bus_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_ioport_bus_t *const self_ioport_bus = self;

	const __arch_x86_oca_ioport_bus_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_ioport_bus_construction_arguments_t *) vargs;

	/* construction of the ioport_bus's part of the object */
	return __x86_ioport_bus_init (self_ioport_bus, creation_arguments);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ioport_bus_destructor (ioport_bus::destructor)
 * -----------------------------------------------------------------------------------------------------
 * Description   : This is the destructor function for the class ioport_bus.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the ioport_bus class to be destroyed.
 * Return        : A pointer to a constructed ioport_bus (ioport_bus whose constructor was called successfully)
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any memory allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 *******************************************************************************************************/

static void
__x86_ioport_bus_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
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
 * Function Name : __x86_ioport_bus_init
 * Description   : Initialize a newly allocated ioport_bus and acquire memory.
 * Notes         : Return NULL if there is not enough memory for the new ioport_bus.
 ******************************************************************************************/

static __arch_x86_ioport_bus_t*
__x86_ioport_bus_init (__arch_x86_ioport_bus_t *const ioport_bus, const __arch_x86_oca_ioport_bus_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("ioport_bus=%p,creation_arguments=%p", ioport_bus, creation_arguments);

	function_precondition ( ioport_bus != NULL );
	function_precondition ( creation_arguments != NULL );

	return ioport_bus;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
