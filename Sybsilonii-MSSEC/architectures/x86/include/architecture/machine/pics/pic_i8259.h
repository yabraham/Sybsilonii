
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pic_i8259.h                                                                     **
 **  Description: Abstraction of Intel 8259/A Programmable Interrupt Controller (PIC).            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   The Intel 8259A is a Programmable Interrupt Controller (PIC) handling up to eight vectored  **
 **   priority interrupts for the CPU.                                                            **
 **   The i8259 PIC functions as an overall manager in an interrupt-driven system environment. It **
 **   accepts requests from theperipheral equipment, determines which of the in-coming requests   **
 **   is of the highest importance (priority), ascertains whether the incoming request has a hig- **
 **   -her priority value than the level currently being serviced, and issues an interrupt to the **
 **   CPU based on this determination.                                                            **
 **   The 8259A is designed to minimize the software and real time overhead in handling multi-le- **
 **   -vel priority inter-rupts. It has several modes, permitting optimization for a variety of   **
 **   system requirements.The 8259A is fully upward compatible with the Intel 8259. Software ori- **
 **   -ginally written for the 8259 will operatethe 8259A in all 8259 equivalent modes (MCS-80/85 **
 **   Non-Buffered, Edge Triggered).                                                              **
 **   The 8259A is a device specifically designed for usein real time, interrupt driven microcom- **
 **   puter systems.It manages eight levels or requests and has built-infeatures for expandabili- **
 **   -ty to other 8259A’s (up to 64levels). It is programmed by the system's software as an I/O  **
 **   peripheral. A selection of priority modes is available to the programmer so that the manner **
 **   in which the requests are processed by the 8259A can be configured to match system require- **
 **   -ments. The priority modes can be changed or reconfigured dynamically.                      **
 **                                                                                               **
 **   INTERRUPT REQUEST REGISTER (IRR) AND IN-SERVICE REGISTER (ISR):                             **
 **   The interrupts at the IR input lines are handled by two registers in cascade, the Interrupt **
 **   Request Register (IRR) and the In-Service (ISR). The IRR is used to store all the interrupt **
 **   levels which are requesting service and the ISR is used to store all the interruptlevels w- **
 **   -hich are being serviced.                                                                   **
 **                                                                                               **
 **   INTERRUPT MASK REGISTER (IMR):                                                              **
 **   The IMR stores the bits which mask the interrupt lines to be masked. The IMR operates on t- **
 **   he IRR. Masking of a higher priority input will not affect the interrupt request lines of   **
 **   lower quality.                                                                              **
 **                                                                                               **
 **   (Description taken from Intel 8259A PROGRAMMABLE INTERRUPT CONTROLLER (8259A/8259A-2) data- **
 **   -sheet.)                                                                                    **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_MACHINE_PIC_i8259_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_MACHINE_PIC_i8259_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/machine/pic.h>
#include <architecture/primitives/ioport.h>

#ifndef __ASSEMBLY__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                            _              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (private) ░░░▒▒▓█  |                               //
 //  V                                                              V             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum __arch_x86_pic_i8259_command {

	__x86_pic_i8259_Command_RESET			= 0x00,		/* Reset */
	__x86_pic_i8259_Command_EOI			= 0x20,		/* End-Of-Interrupt (EOI)  */
	__x86_pic_i8259_Command_Read_IRR		= 0x0a,		/* Read the Interrupt Request Register (IRR) */
	__x86_pic_i8259_Command_Read_ISR		= 0x0b,		/* Read the In-Service Register (ISR) */
	__x86_pic_i8259_ICW1_ICW4				= 0x01,		/* ICW4 (not) needed */
	__x86_pic_i8259_ICW1_Single			= 0x02,		/* Single (cascade) mode */
	__x86_pic_i8259_ICW1_Interval4		= 0x04,		/* Call address interval 4 (8) */
	__x86_pic_i8259_ICW1_Level				= 0x08,		/* Level triggered (edge) mode */
	__x86_pic_i8259_ICW1_Init				= 0x10,		/* Initialization - required! */
	__x86_pic_i8259_ICW4_8086				= 0x01,		/* 8086/88 (MCS-80/85) mode */
	__x86_pic_i8259_ICW4_Auto				= 0x02,		/* Auto (normal) EOI */
	__x86_pic_i8259_ICW4_Buf_Slave		= 0x08,		/* Buffered mode/slave */
	__x86_pic_i8259_ICW4_Buf_Master		= 0x0c,		/* Buffered mode/master */
	__x86_pic_i8259_ICW4_SFNM				= 0x10,		/* Special fully nested (not) */

} __arch_x86_pic_i8259_command_t;

/*
 * struct __arch_x86_pic_i8259 - The abstraction for a x86 I/O PIC interrupt controller.
 * -------------------------------------------------------------------------------------------------
 */
typedef struct __arch_x86_pic_i8259 {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const __arch_x86_pic_t _baseclass_;	/* __arch_x86_pic_i8259 :  (__arch_x86_pic_i8259 is a __arch_x86_pic */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	__arch_x86_ioport_t command_port;
	__arch_x86_ioport_t data_port;

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

} __arch_x86_pic_i8259_t;

#define __x86_hal_to_pic_i8259(_devobj)	(upcast(__arch_x86_pic_i8259_t,__arch_x86_class_PIC_i8259,(_devobj)))
#define __x86_object_is_iopic_i8259(_obj)	(dynamic_cast(__arch_x86_pic_i8259_t,__arch_x86_class_PIC_i8259,(_obj)) != NULL)

typedef struct __arch_x86_oca_pic_i8259_construction_arguments {
	__arch_x86_oca_pic_construction_arguments_t	x86pca;
	__arch_x86_ioport_t									command_port;
	__arch_x86_ioport_t									data_port;
} __arch_x86_oca_pic_i8259_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const object *const __arch_x86_class_PIC_i8259;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline __arch_x86_pic_i8259_t* __arch_x86_pic_i8259_allocate
	(const char* name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
	 __arch_x86_ioport_t command_port, __arch_x86_ioport_t data_port, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline __arch_x86_pic_i8259_t* __arch_x86_pic_i8259_initialize
	(__arch_x86_pic_i8259_t* pic, const char* name, status_t *const status OPTIONAL,
	 __arch_x86_ioport_t command_port, __arch_x86_ioport_t data_port, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline void __arch_x86_pic_i8259_delete (__arch_x86_pic_i8259_t *const pic);

static inline status_t __arch_x86_pic_i8259_remap (__arch_x86_pic_i8259_t* pic, unsigned int vector_base);
static inline status_t __arch_x86_pic_i8259_EOI (__arch_x86_pic_i8259_t* pic);

static inline status_t __arch_x86_pic_i8259_mask_irq (__arch_x86_pic_i8259_t* pic, unsigned int irq);
static inline status_t __arch_x86_pic_i8259_unmask_irq (__arch_x86_pic_i8259_t* pic, unsigned int irq);

static inline uint8_t __arch_x86_pic_i8259_read_IRR (__arch_x86_pic_i8259_t* pic);
static inline uint8_t __arch_x86_pic_i8259_read_ISR (__arch_x86_pic_i8259_t* pic);
static inline uint8_t __arch_x86_pic_i8259_read_IMR (__arch_x86_pic_i8259_t* pic);

static inline const object* __arch_x86_pic_i8259_type_of (const void *const pic_i8259);
static inline const_string __arch_x86_pic_i8259_name (const void *const pic_i8259);
static inline const object* __arch_x86_pic_i8259_parent (const void *const pic_i8259);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/********************************************************************************************************
 * Function Name : __arch_x86_pic_i8259_allocate
 * ------------------------------------------------------------------------------------------------------
 * Description   : Create a new i8259 PIC object and allocate required resources.
 * ------------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new i8259 PIC object.
 * Return        : The newly created i8259 PIC object or NULL in case of insufficient allocator's space.
 ********************************************************************************************************/

static inline __arch_x86_pic_i8259_t*
__arch_x86_pic_i8259_allocate (const char* name, const memory_allocator_t *const A, status_t *const status OPTIONAL,
										 __arch_x86_ioport_t command_port, __arch_x86_ioport_t data_port, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,A=%p,status=%p,command_port=0x%x,data_port=0x%x,parent=%p,cookie=%p",
		name, A, status, command_port, data_port, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__arch_x86_oca_pic_i8259_construction_arguments_t x86_PIC_i8259_ca = {
		.x86pca = {
			.icca = {
				.dca = {
					.oca = {
						.name = name,
						.parent = parent,
						.cookie = cookie,
					},
				},
			},
		},
		.command_port = command_port,
		.data_port = data_port,
	};

	return new (__arch_x86_class_PIC_i8259, A, status, &x86_PIC_i8259_ca);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_pic_i8259_initialize
 * Description   : Initialize a i8259 PIC @pic named @name.
 *******************************************************************************************************/

static inline __arch_x86_pic_i8259_t*
__arch_x86_pic_i8259_initialize (__arch_x86_pic_i8259_t* pic, const char* name, status_t *const status OPTIONAL,
											__arch_x86_ioport_t command_port, __arch_x86_ioport_t data_port, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,status=%p,command_port=0x%x,data_port=0x%x,parent=%p,cookie=%p",
		name, status, command_port, data_port, parent, cookie);

	function_precondition ( pic != NULL );
	function_precondition ( name != NULL );

	__arch_x86_oca_pic_i8259_construction_arguments_t x86_PIC_i8259_ca = {
		.x86pca = {
			.icca = {
				.dca = {
					.oca = {
						.name = name,
						.parent = parent,
						.cookie = cookie,
					},
				},
			},
		},
		.command_port = command_port,
		.data_port = data_port,
	};

	return init (pic, __arch_x86_class_PIC_i8259, status, &x86_PIC_i8259_ca);
}

/*******************************************************************************************************
 * Function Name : __arch_x86_pic_i8259_delete
 * Description   : Delete a i8259 PIC object and release associated resources back to the system.
 * Parameters    : @pic - The i8259 PIC object to delete.
 *******************************************************************************************************/

static inline void
__arch_x86_pic_i8259_delete (__arch_x86_pic_i8259_t *const pic)
{
	delete(pic);
}

/*******************************************************************************************************
 * Function Name : __arch_x86_pic_i8259_remap
 * Description   : Change the interrupt vector offsets for @pic to @vector_base.
 * Parameters    : @pic - The i8259 PIC object to remap its interrupt vector offsets.
 *******************************************************************************************************/

static inline status_t
__arch_x86_pic_i8259_remap (__arch_x86_pic_i8259_t* pic, unsigned int vector_base)
{
	debug_printf_function_trace("pic=%p,vector_base=%u", pic, vector_base);

	function_precondition ( pic != NULL );

	/* save interrupt mask */
	const uint8_t saved_mask = __arch_x86_read_io_port_byte(pic->data_port);

	/* starts the initialization sequence (in cascade mode) */
	__arch_x86_write_io_port_byte(pic->command_port, __x86_pic_i8259_ICW1_Init | __x86_pic_i8259_ICW1_ICW4);
	__arch_x86_io_port_wait();
	__arch_x86_write_io_port_byte(pic->data_port, vector_base);
	__arch_x86_io_port_wait();
	__arch_x86_write_io_port_byte(pic->data_port, __x86_pic_i8259_ICW4_8086);
	__arch_x86_io_port_wait();

	/* restore saved interrupt mask */
	__arch_x86_write_io_port_byte(pic->data_port, saved_mask);
	__arch_x86_io_port_wait();

	return SUCCESS;
}

/*******************************************************************************************************
 * Function Names : __arch_x86_pic_i8259_EOI_
 * Description    : Acknowledge an IRQ to the PIC @pic by sending an End-Of-Interrupt (EOI) message.
 * Parameters     : @pic - The i8259 PIC object of which the IRQ is associated (receiver of the EOI).
 *******************************************************************************************************/

static inline status_t
__arch_x86_pic_i8259_EOI (__arch_x86_pic_i8259_t* pic)
{
	debug_printf_function_trace("pic=%p", pic);
	function_precondition ( pic != NULL );
	__arch_x86_write_io_port_byte(pic->command_port, __x86_pic_i8259_Command_EOI);
	return SUCCESS;
}

/*******************************************************************************************************
 * Function Names : __arch_x86_pic_i8259_mask/unmask_irq_
 * Description    : Mask / unmask an interupt line (IRQ) @irq of @pic.
 * Parameters     : @pic - The i8259 PIC object which the IRQ is to mask / unmask.
 *******************************************************************************************************/

static inline status_t
__arch_x86_pic_i8259_mask_irq (__arch_x86_pic_i8259_t* pic, unsigned int irq)
{
	debug_printf_function_trace("pic=%p,irq=%u", pic, irq);

	function_precondition ( pic != NULL );

	if ( irq >= 8 ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid IRQ (irq >= 8)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	const uint8_t irq_mask = __arch_x86_read_io_port_byte(pic->data_port);
	__arch_x86_write_io_port_byte(pic->data_port, irq_mask | (1U << irq));

	return SUCCESS;
}

static inline status_t
__arch_x86_pic_i8259_unmask_irq (__arch_x86_pic_i8259_t* pic, unsigned int irq)
{
	debug_printf_function_trace("pic=%p,irq=%u", pic, irq);

	function_precondition ( pic != NULL );

	if ( irq >= 8 ) {
		define_function_error(Status_Code_ERROR_Invalid_Argument, "Invalid IRQ (irq >= 8)");
		return function_error_reference(Status_Code_ERROR_Invalid_Argument);
	}

	const uint8_t irq_mask = __arch_x86_read_io_port_byte(pic->data_port);
	__arch_x86_write_io_port_byte(pic->data_port, irq_mask & ~(1U << irq));

	return SUCCESS;
}

/*******************************************************************************************************
 * Function Names : __arch_x86_pic_i8259_read_IRR
 * Description    : Read the i8259 PIC's Interrupt Request Register (IRR) and return its value.
 * Parameters     : @pic - The i8259 PIC object which the IRR is to be read.
 * -----------------------------------------------------------------------------------------------------
 * Notes          : The IRR is a 8-bit register containing the levels requesting an interrupt to be
 *                  acknowledged. The highest request level is reset from the IRR when an interrupt is
 *                  acknowledged. (Not affected by IMR.)
 *******************************************************************************************************/

static inline uint8_t
__arch_x86_pic_i8259_read_IRR (__arch_x86_pic_i8259_t* pic)
{
	debug_printf_function_trace("pic=%p", pic);
	function_precondition ( pic != NULL );
	__arch_x86_write_io_port_byte(pic->command_port, __x86_pic_i8259_Command_Read_IRR);
	return __arch_x86_read_io_port_byte(pic->command_port);
}

/*******************************************************************************************************
 * Function Names : __arch_x86_pic_i8259_read_ISR
 * Description    : Read the i8259 PIC's In-Service Register (ISR) and return its value.
 * Parameters     : @pic - The i8259 PIC object which the ISR is to be read.
 * -----------------------------------------------------------------------------------------------------
 * Notes          : The ISR is 8-bit register containing the priority levels that are being serviced.
 *                  The ISR is updated when an End of Interrupt Commandis issued.
 *******************************************************************************************************/

static inline uint8_t
__arch_x86_pic_i8259_read_ISR (__arch_x86_pic_i8259_t* pic)
{
	debug_printf_function_trace("pic=%p", pic);
	function_precondition ( pic != NULL );
	__arch_x86_write_io_port_byte(pic->command_port, __x86_pic_i8259_Command_Read_ISR);
	return  __arch_x86_read_io_port_byte(pic->command_port);
}

/*******************************************************************************************************
 * Function Names : __arch_x86_pic_i8259_read_IMR
 * Description    : Read the i8259 PIC's Interrupt Mask Register (IMR) and return its value.
 * Parameters     : @pic - The i8259 PIC object which the IMR is to be read.
 * -----------------------------------------------------------------------------------------------------
 * Notes          : The IMR is 8-bit register containing the interrupt request lines which are masked.
 *******************************************************************************************************/

static inline uint8_t
__arch_x86_pic_i8259_read_IMR (__arch_x86_pic_i8259_t* pic)
{
	debug_printf_function_trace("pic=%p", pic);
	function_precondition ( pic != NULL );
	return __arch_x86_read_io_port_byte(pic->data_port);
}

static inline const object*
__arch_x86_pic_i8259_type_of (const void *const pic_i8259)
{
	return object_type_of(pic_i8259);
}

static inline const_string
__arch_x86_pic_i8259_name (const void *const pic_i8259)
{
	return object_name(pic_i8259);
}

static inline const object*
__arch_x86_pic_i8259_parent (const void *const pic_i8259)
{
	return object_parent(pic_i8259);
}

#endif /* !__ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_MACHINE_PIC_i8259_H__ */
