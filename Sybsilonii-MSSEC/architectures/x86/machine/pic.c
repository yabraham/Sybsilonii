
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/pic.c                                                                   **
 **  Description: Interface to the x86 Programmable Interrupt Controller (PIC).                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The Intel 8259 is a Programmable Interrupt Controller (PIC) designed for the 8086 family of  **
 **  microprocessors. The PIC functions as an overall manager in an Interrupt-Driven system envi- **
 **  ronment. It accepts requests from the peripheral equipment, determines which of the incoming **
 **  requests is of the highest importance (priority), ascertains whether the incoming request    **
 **  has a higher priority value than the level currently being serviced, and issues an interrupt **
 **  to the CPU based on this determination.                                                      **
 **                                                                                               **
 **  Programming the i8259 PIC involves initializing and setting up four command word registers,  **
 **  the Initialization Command Word (ICW) and manipulating several other key registers:          **
 **                                                                                               **
 **  ○ Initialization Command Word 1 (ICW1) - Port 20h and A0h                                    **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | `--- D0[ IC4]: 1=ICW4 is needed, 0=ICW4 is NOT needed.                     **
 **      | | | | | | `----- D1[SNGL]: 1=Single mode, 0=Cascade mode.                              **
 **      | | | | | `------- D2[ ADI]: 1=4 byte interrupt vectors, 0=8 byte interrupt vectors.     **
 **      | | | | `--------- D3[LTIM]: 1=Level triggered, 0=Edge triggered.                        **
 **      | | | `----------- D4      : 1.                                                          **
 **      `-+-+------------- D5-D7   : A5-A7 of interrupt vector address (MCS-80/85 mode only).    **
 **                                                                                               **
 **  ○ Initialization Command Word 2 (ICW2) - Port 21h and A1h                                    **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | |                                                                          **
 **      `-+-+-+-+-+-+-+-- D0-D7: A15-A8 of the interrupt vector address for MCS-80/85 mode.      **
 **                                T7-T3 of the interrupt vector address for 8086/8088 mode.      **
 **                                                                                               **
 **  ○ Initialization Command Word 3 (ICW3) - Port 21h and A1h                                    **
 **    Master device:                                                                             **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | `---- D0: 1=Interrupt Request 0 (IRQ0) has a slave, 0=does not have slave  **
 **      | | | | | | `------ D1: 1=Interrupt Request 1 (IRQ1) has a slave, 0=does not have slave  **
 **      | | | | | `-------- D2: 1=Interrupt Request 2 (IRQ2) has a slave, 0=does not have slave  **
 **      | | | | `---------- D3: 1=Interrupt Request 3 (IRQ3) has a slave, 0=does not have slave  **
 **      | | | `------------ D4: 1=Interrupt Request 4 (IRQ4) has a slave, 0=does not have slave  **
 **      | | `-------------- D5: 1=Interrupt Request 5 (IRQ5) has a slave, 0=does not have slave  **
 **      | `---------------- D6: 1=Interrupt Request 6 (IRQ6) has a slave, 0=does not have slave  **
 **      `------------------ D7: 1=Interrupt Request 7 (IRQ7) has a slave, 0=does not have slave  **
 **    Save device:                                                                               **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | `------- D0-D2: The master interrupt request slave is attached to.             **
 **      `-+-+-+-+--------- D3-D7: 0.                                                             **
 **                                                                                               **
 **  ○ Initialization Command Word 4 (ICW4) - Port 21h and A1h                                    **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | `---- D0      : uPM: 1=for 8086/8088 mode, 0=MCS-80/85 mode.               **
 **      | | | | | | `------ D1      : AEOI: 1=Auto EOI, 0=Normal EOI.                            **
 **      | | | | | `-------- D2[ M/S]: Master/Slave mode selector.                                **
 **      | | | | `---------- D3[ BUF]: Buffered/non-buffered mode selector.                       **
 **      | | | `------------ D3[SNFM]: 1=Special fully nested mode (SFNM), 0=Not SFNM.            **
 **      `-+-+-------------- D5-D7   : 0.                                                         **
 **                                                                                               **
 **  ○ Operation Command Word 1 (OCW1)                                                            **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | |                                                                          **
 **      `-+-+-+-+-+-+-+---- D0-D7: 1=Mask set, 0=Mask reset.                                     **
 **                                                                                               **
 **  ○ Operation Command Word 2 (OCW2)                                                            **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | |                                                                          **
 **      | | | | | | | |                                                                          **
 **      | | | | | `-------- D0-D2  : L0-L2 IR Level.                                             **
 **      | | | `-+---------- D3-D4  : 0.                                                          **
 **      | | `-------------- D5[EOI]: End-Of-Interrupt: 1 1 1 0 0 1 0 0                           **
 **      | `---------------- D6[ SL]: Specifc Line    : 0 1 0 0 0 1 1 1                           **
 **      `------------------ D7[  R]: Rotation        : 0 0 1 1 0 1 1 0                           **
 **                                                     | | | | | | | `-- No operation.           **
 **                        Non-specific EOI command ----/ | | | | | `---- Set priority command.   **
 **                            Specific EOI command ------/ | | | `------ Rotate on specific EOI  **
 **              Rotate on non-specific EOI command --------/ | `-------- Rotate in automatic EOI **
 **            Rotate in automatic EOI mode (CLEAR) ----------/           mode (SET)              **
 **                                                                                               **
 **  ○ Operation Command Word 3 (OCW3)                                                            **
 **     |7|6|5|4|3|2|1|0|                                                                         **
 **      | | | | | | | `---- D0[ RIS]: 0 1 0 1                                                    **
 **      | | | | | | `------ D1[  RR]: 0 0 1 1                                                    **
 **      | | | | | |                   | | | `------ Read IS register on next RD# pule.           **
 **      | | | | | |                   | | `-------- Read IR register on next RD# pulse.          **
 **      | | | | | |                   | `---------- No action.                                   **
 **      | | | | | |                   `------------ No action.                                   **
 **      | | | | | `-------- D2[   P]: Poll command: 1=Poll command, 0=No poll command.           **
 **      | | | | `---------- D3      : 1.                                                         **
 **      | | | `------------ D4      : 0.                                                         **
 **      | | `-------------- D5[ SMM]: 0 1 0 1                                                    **
 **      | `---------------- D6[ESMM]: 0 0 1 1                                                    **
 **      |                             | | | `------ Set special mask.                            **
 **      |                             | | `-------- Reset special mask.                          **
 **      |                             | `---------- No action.                                   **
 **      |                             `------------ No action.                                   **
 **      `------------------ D7      : 0                                                          **
 **                                                                                               **
 **  ○ Interrupt Request Register (IRR)                                                           **
 **    The IRR is used to store all the interrupt levels which are requesting service.            **
 **                                                                                               **
 **  ○ In-Service Register (ISR)                                                                  **
 **    The ISR is used to store all the interrupt levels which are being serviced.                **
 **                                                                                               **
 **  ○ Interrupt Mask Register (IMR)                                                              **
 **    The IMR stores the bits which mask the interrupt lines to be masked. Masking of a higher   **
 **    priority input will not affect the interrupt request lines  of lower quality.              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual” and     **
 **  Intel 8259A Programmable Interrupt Controller (8259A/8259A-2) datasheet.                     **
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
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <architecture/machine/pic.h>
#include <memory-management/mm_mmio.h>
#include <kernel/kernel_address_space.h>
#include <boot/boot_print.h>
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

static void*	__x86_pic_constructor	(void* self, status_t* status OPTIONAL, va_list * vargs);
static void		__x86_pic_destructor		(void* self);

static inline __arch_x86_pic_t* __x86_pic_init
	(__arch_x86_pic_t* pic, status_t* status OPTIONAL, const __arch_x86_oca_pic_construction_arguments_t* creation_arguments);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const interrupt_controller_t _InterruptControllerClass_;

const object __arch_x86_PIC_Class__ = {
	.name				= "x86-pic",
	._baseclass_ = { /* override the derived superclass object's methods and member variables */
		.construct	= __x86_pic_constructor,
		.destruct	= __x86_pic_destructor,
		.size			= sizeof(__arch_x86_pic_t),
		.alignment	= alignof(__arch_x86_pic_t),
		.base			= (type_descriptor_t *) &_InterruptControllerClass_,
		.Type			= &__arch_x86_PIC_Class__,
	},
};

const object *const __arch_x86_class_PIC = &__arch_x86_PIC_Class__;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Type description implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __x86_pic_constructor (__x86_pic::constructor)
 * Description   : This is the constructor function for the __x86_pic class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __x86_pic to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __x86_pic.
 *                 @parent - The parent of the constructed __x86_pic or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __x86_pic.
 * Return        : A pointer to the newly initialized __x86_pic.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __x86_pic and make it a
 *                 constructed __x86_pic, therefore the __x86_pic for the __x86_pic (@self) itself
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__x86_pic_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_pic_t *const self_x86_pic = self;

	const __arch_x86_oca_pic_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_pic_construction_arguments_t *) vargs;

	/* construction of the __x86_pic's part of the object */
	return __x86_pic_init (self_x86_pic, status, creation_arguments);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __x86_pic_destructor (__x86_pic::destructor)
 * Description   : This is the destructor function for the class __x86_pic.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __x86_pic class to be destroyed.
 * Return        : A pointer to a constructed __x86_pic (__x86_pic whose constructor was called successfully)
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __x86_pic allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 ***************************************************************************************************************/

static void
__x86_pic_destructor (void *const self)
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

/* __________________________________________________________________________________________ ░░░▒▒▓█ */
/****************************************************************************************************
 * Function Name : __x86_pic_init
 * Description   : Initialize a newly allocated __x86_pic object.
 * --------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough interrupt_controller for the new __x86_pic.
 ****************************************************************************************************/

static inline __arch_x86_pic_t*
__x86_pic_init (__arch_x86_pic_t *const pic, status_t *const status OPTIONAL, const __arch_x86_oca_pic_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("pic=%p,status=%p,creation_arguments=%p", pic, status, creation_arguments);

	function_precondition ( pic != NULL );
	function_precondition ( creation_arguments != NULL );

	const __arch_x86_ioport_t	base_ioport	= creation_arguments->base_ioport;
	const bool						start			= creation_arguments->start;

	debug_printf_trace("pic=%p,status=%p,base_ioport=%u,start=%d", pic, status, base_ioport, start);


	pic->base_ioport = base_ioport;
	pic->enabled = start;
	pic->online = false;

	debug_printf_trace("The I/O port of PIC ‘%s’ (%p) is %u.", object_name(pic), pic, pic->base_ioport);

	debug_printf_trace("The parent %s of PIC ‘%s’ (%p) is (‘%s’ @ %p).",
		object_typename_of(object_parent(pic)), object_name(pic), pic, object_name(object_parent(pic)), object_parent(pic));

	if ( status != NULL )
		*status = SUCCESS;

	return pic;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
