
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/apics/lapic.c                                                           **
 **  Description: Representation of and interface to the x86 i82489/DX Local APIC chip.           **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The local APIC performs two primary functions for the processor:                             **
 **                                                                                               **
 **  ○ Receives interrupts from the processor's interrupt pins, from internal sources and from    **
 **    an external I/O APIC (or other external interrupt controller). It sends these to the pro-  **
 **    cessor core for handling.                                                                  **
 **  ○ In multiple processor (MP) systems, it sends and receives interprocessor interrupt (IPI)   **
 **    messages to and from other logical processors on the system bus. IPI messages can be used  **
 **    to distribute interrupts among the processors in the system or to execute system wide fu-  **
 **    nctions (such as, booting up processors or distributing work among a group of processors)  **
 **                                                                                               **
 **  The most important interrupts the Local APICs receive are from the following sources:        **
 **                                                                                               **
 **  ○ Locally connected I/O devices -                                                            **
 **    These interrupts originate as an edge or level asserted by an I/O device that is connected **
 **    directly to the processor's local interrupt pins (LINT0 and LINT1) or indirectly via a     **
 **    8259-type interrupt controller.                                                            **
 **                                                                                               **
 **  ○ Externally connected I/O devices -                                                         **
 **    These interrupts originate as an edge or level asserted by an I/O device that is connected **
 **    to the interrupt input pins of an I/O APIC. Interrupts are sent as I/O interrupt messages  **
 **    from the I/O APIC to one or more of the processors in the system.                          **
 **                                                                                               **
 **  ○ Inter-processor interrupts (IPIs) -                                                        **
 **    An Intel 64 or IA-32 processor can use the IPI mechanism to interrupt another processor or **
 **    group of processors on the system bus. IPIs are used for software self-interrupts, interr- **
 **    upt forwarding, or preemptive scheduling.                                                  **
 **                                                                                               **
 **  ○ APIC timer generated interrupts -                                                          **
 **    The local APIC timer can be programmed to send a local interrupt to its associated proces- **
 **    sor when a programmed count is reached (see Section 10.5.4, “APIC Timer”).                 **
 **                                                                                               **
 **  ○ Thermal Sensor interrupts -                                                                **
 **    Pentium 4 and Intel Xeon processors provide the ability to send an interrupt to themselves **
 **    when the internal thermal sensor has been tripped (see Section 14.7.2, “Thermal Monitor”). **
 **                                                                                               **
 **  ○ APIC internal error interrupts -                                                           **
 **    When an error condition is recognized within the local APIC (such as an attempt to access  **
 **    an unimplemented register), the APIC can be programmed to send an interrupt to its associ- **
 **    ated processor (see Section 10.5.3, “Error Handling”).                                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”, Volume **
 **  3 (“System Programming Guide”), chapter 10 (“Advanced Programmable Interrupt Controller”),   **
 **  the 82093AA I/O Advanced Programmable Interrupt Controller (APIC) datasheet, and the Intel's **
 **  MultiProcessor Specification version 1.4 (May 1997).                                         **
 **                                                                                               **
 **  The Intel MultiProcessor Specification v1.4 covers PC/AT-compatible MP platform designs bas- **
 **  ed on Intel processor architectures and Advanced Programmable Interrupt Controller (APIC)    **
 **  architectures.                                                                               **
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

/* --------------------------------------------------------------------------------------------------- */

#include <architecture/machine/apics/lapic.h>
#include <memory-management/mm_mmio.h>
#include <kernel/kernel_address_space.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/delay.h>
#include <architecture/machine/interrupts/interrupt_handlers.h>
#include <kernel/cpu.h>
#include <boot/boot_print.h>
#include <assertion.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* --------------------------------------------------------------------------------------------------- */

#define BOOT_PRINTF_PREFIX_lapic	"x86-lapic"

/* According to the iMPS v1.1/4, a period of 20 microseconds should be sufficient for IPI dispatch
 * to complete under normal operating conditions. If the IPI is not successfully dispatched,
 * the operating system can abort the command. */
#define APIC_IDLE_TIMEOUT_USEC	(20 uSec)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static void*	__x86_lapic_constructor	(void *const self, status_t *const status OPTIONAL, va_list * vargs);
static void		__x86_lapic_destructor	(void *const self);

static __arch_x86_lapic_t* __x86_lapic_init
	(__arch_x86_lapic_t* lapic, const __arch_x86_oca_local_apic_construction_arguments_t* creation_arguments);

static status_t __x86_lapic_acknowledge_IRQ (interrupt_controller_t* apic, interrupt_t* irq);

/* The functions below are NOT the real ISRs for the various Local APIC's IRQs (timer, error and spurious).
 * Please follow ‘architectures/x86/machine/interrupts/interrupt_entry.S’
 * and ‘architectures/x86/machine/interrupts/interrupt_handlers.c’ for the actual handlers.
 */
static __interrupt_return_t __noop_arch_x86_kernel_System_IRQ_lapic_Timer (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);
static __interrupt_return_t __noop_arch_x86_kernel_System_IRQ_lapic_Error (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);
static __interrupt_return_t __noop_arch_x86_kernel_System_IRQ_lapic_Spurious (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);


  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern const object __arch_x86_APIC_Class__;

const interrupt_controller_t __arch_x86_Local_APIC_Class__ = {
	._baseclass_._baseclass_ = {
		.name				= "x86-lapic",
		._baseclass_ = { /* override the derived superclass object's methods and member variables */
			.construct	= __x86_lapic_constructor,
			.destruct	= __x86_lapic_destructor,
			.size			= sizeof(__arch_x86_lapic_t),
			.alignment	= alignof(__arch_x86_lapic_t),
			.base			= (type_descriptor_t *) &__arch_x86_APIC_Class__,
			.Type			= &__arch_x86_Local_APIC_Class__,
		},
	},
	/* Interrupt controller callbacks */
	.irqctrl_ack_irq = __x86_lapic_acknowledge_IRQ,
};

const interrupt_controller_t *const __arch_x86_class_Local_APIC = &__arch_x86_Local_APIC_Class__;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_start
 * Description   : Start the given local APIC @lapic after it was properly initialized.
 ********************************************************************************************************/

extern status_t
__arch_x86_lapic_start (__arch_x86_lapic_t* lapic)
{
	debug_printf_function_trace("lapic=%p", lapic);

	function_precondition ( lapic != NULL );

	uint64_t msr = __arch_x86_read_msr(__arch_x86_APIC_BASE_MSR);

	if ( unlikely ( !(msr & __arch_x86_APIC_BASE_MSR_global_enable) ) ) {
		syslog_printf_warning(BOOT_PRINTF_WARNING_FORMAT_SUBSYS("APIC has been disabled by the BIOS firmware -> Enabling...", lapic, 0));
		/* Try to re-enable the APIC via the MSR */
		__arch_x86_write_msr(__arch_x86_APIC_BASE_MSR, msr | __arch_x86_APIC_BASE_MSR_global_enable);
		/* Now check that it was indeed enabled */
		msr = __arch_x86_read_msr(__arch_x86_APIC_BASE_MSR);
		/* If not then I'm out of luck ;-( ... */
		if ( unlikely ( !(msr & __arch_x86_APIC_BASE_MSR_global_enable) ) ) {
			define_function_error(__x86_Status_X_lapic_APIC_disabled, "APIC is disabled (IA32_APIC_BASE[11]=0) and could not be enabled");
			return function_error_reference(__x86_Status_X_lapic_APIC_disabled);
		} else {
			syslog_printf_warning(BOOT_PRF_PREFIX(lapic) "The APIC has been successfully enabled again.\n");
		}
	}

	ON_DEBUG ( device_t *const dev = __hal_to_device(lapic) );
	ON_DEBUG ( mm_device_memory_segment_t *const dev_ctrl_regspace = dev->dev_addrspace.das_mmio_segtab[__ctrl_regspace] );
	assert ( __mm_to_memory_segment(dev_ctrl_regspace)->seg_address.virtual.base.pointer != NULL );

	/* _____________________________________________________________________________________________________________
	 * Mask the LVT interrupts (Timer, Performance Counters, LINT0 and LINT1, CMCI, Thermometer and error) until
	 * they are properly set up.
	 */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_TIMER,	__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_LINT0,	__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_LINT1,	__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_PMC, 	__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_THERMS,	__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_CMCI,	__arch_x86_LAPIC_LVT_MASK);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_ERROR,	__arch_x86_LAPIC_LVT_MASK);

	memory_barrier_mmio_write;

	/* _____________________________________________________________________________________
	 * Set up the APIC Error interrupt and enable the ESR
	 */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LVT_ERROR, x86_IRQ_Vector_APIC_Error);
	/* Clear ESR after enabling the error interrupt vector above */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ESR, 0);
	/* Acknowledge any stale pending interrupts */
	__arch_x86_lapic_EOI(lapic);

	__arch_x86_lapic_init_DFR(lapic, __x86_lapic_DFR_flat);
	__arch_x86_lapic_init_task_priority(lapic, 0, 0);

	uint32_t ldr = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_LDR);
	ldr &= 0x00ffffff;
	ldr |= 1;
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_LDR, ldr);

	memory_barrier_mmio_write;

	/* Enable the local APIC */
	uint32_t apic_sivr = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_SIVR);
#ifdef __x86_32__
	apic_sivr &= ~__arch_x86_LAPIC_FOCUS_DISABLED;
#endif /* __x86_32__ */
	apic_sivr |= __arch_x86_LAPIC_ENABLED | __arch_x86_LAPIC_SPURIOUS_VECTOR(x86_IRQ_Vector_APIC_Spurious);
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_SIVR, apic_sivr);

	memory_barrier_mmio_full;

	/* _____________________________________________________________________________________
	 * Save the APIC ID and its version
	 */
	lapic->apic_ID = lapic->reg_space->reg_APIC_ID.physical_apic_id;
	lapic->apic_Version = lapic->reg_space->reg_APIC_Version.version;

	syslog_printf_debug("lapic: [DEBUG]: The version and ID of the local APIC ‘%s’ of CPU (‘%s’, index %u) is (Ver=%Xh,ID=%Xh).\n",
		object_name(lapic), cpu_name(lapic->cpu), cpu_index(lapic->cpu), lapic->apic_Version, lapic->apic_ID);

	syslog_printf_debug("The local APIC ‘%s’ of CPU (‘%s’, index %u) was started successfully.\n",
		object_name(lapic), cpu_name(lapic->cpu), cpu_index(lapic->cpu));

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_send_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to a neighbor LAPIC (processor.)
 ********************************************************************************************************/

extern status_t
__arch_x86_lapic_send_ipi (const __arch_x86_lapic_t *const lapic, const __arch_x86_lapic_t *const target, const unsigned int vector,
									const unsigned int mode)
{
	debug_printf_function_trace("lapic=%p,target=%p,vector=0x%x,mode=0x%x", lapic, target, vector, mode);

	function_precondition ( lapic != NULL );
	function_precondition ( target != NULL );

	syslog_printf_debug(BOOT_PRF_PREFIX(lapic) "[DEBUG]: Sending IPI vector %lxh to %s APIC ID %u mode 0x%lx... ",
		vector, __x86_apic_name(target), target->apic_ID, mode);

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not poll ‘%s’ APIC ID %u for ICR Idle)\n", __x86_apic_name(lapic), lapic->apic_ID);
		define_function_error(__x86_Status_X_lapic_ICR_Timeout, "Local APIC is not ready");
		return function_error_reference(__x86_Status_X_lapic_ICR_Timeout);
	}

	/* ICRH is the target APIC ID */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRH, __arch_x86_LAPIC_ICR_DEST(target->apic_ID));

	/* The act of writing to the low double-word of the ICR (ICRL) causes the IPI to be sent. */
	memory_barrier_mmio_write;

	/* The IPI vector @vector is part of the message */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRL, __arch_x86_LAPIC_LVT_VECTOR(vector) | mode);

	memory_barrier_mmio_write;

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not assert IPI of %s APIC ID %u)\n", __x86_apic_name(target), target->apic_ID);
		define_function_error(__x86_Status_X_lapic_IPI_Assert_Failed, "Could not assert IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_lapic_IPI_Assert_Failed);
	}

	return SUCCESS;
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_broadcast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to -all- neighbor LAPICs (processors.)
 ********************************************************************************************************/

extern status_t
__arch_x86_lapic_broadcast_ipi (const __arch_x86_lapic_t *const lapic, const unsigned int vector, const unsigned int mode,
										  bool include_self)
{
	debug_printf_function_trace("lapic=%p,vector=0x%x,mode=0x%x,include_self=%d",
		lapic, vector, mode, include_self);

	function_precondition ( lapic != NULL );

	syslog_printf_debug(BOOT_PRF_PREFIX(lapic) "[DEBUG]: Broadcasting IPI vector %lxh to all processors... ", vector);

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not poll ‘%s’ APIC ID %u for ICR Idle)\n", __x86_apic_name(lapic), lapic->apic_ID);
		define_function_error(__x86_Status_X_lapic_ICR_Timeout, "Local APIC is not ready");
		return function_error_reference(__x86_Status_X_lapic_ICR_Timeout);
	}

	const unsigned int dest = (include_self ? __x86_lapic_Command_Broadcast_All : __x86_lapic_Command_Broadcast);

	/* ICRH is the target APIC ID */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRH, __arch_x86_LAPIC_ICR_DEST(dest));

	/* The act of writing to the low double-word of the ICR (ICRL) causes the IPI to be sent. */
	memory_barrier_mmio_write;

	/* The IPI vector @vector is part of the message */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRL, dest | __x86_lapic_Command_Level_Sensitive | mode);

	memory_barrier_mmio_write;

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not broadcast IPI vector %xh)\n", vector);
		define_function_error(__x86_Status_X_lapic_IPI_Assert_Failed, "Could not broadcast IPI");
		return function_error_reference(__x86_Status_X_lapic_IPI_Assert_Failed);
	}

	return SUCCESS;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function name : __arch_x86_lapic_multicast_ipi
 * Description   : Trigger an Inter-Processor Interrupt (IPI) to a group @mask of neighbor (LAPICs) (processors.)
 *****************************************************************************************************************/

extern status_t
__arch_x86_lapic_multicast_ipi (const __arch_x86_lapic_t *const lapic, const __x86_apic_mask_t *const mask,
										  const unsigned int vector, const unsigned int mode)
{
	debug_printf_function_trace("lapic=%p,mask=%p,vector=0x%x,mode=0x%lx",
		lapic, mask, vector, mode);

	function_precondition ( lapic != NULL );
	function_precondition ( mask != NULL );

	syslog_printf_debug(BOOT_PRF_PREFIX(lapic) "[DEBUG]: Multicasting IPI vector %lxh to processors mask %lxh... ",
		vector);

#if 0
	const __arch_x86_lapic_t* lapic_iter = NULL;
	unsigned int lapic_idx;

	for_each_apic_in_mask (lapic, lapic_idx, mask) {
	}
#endif

	return SUCCESS;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_lapic_send_ipi_INIT
 * Description   : Assert a INIT IPI to a specific Local APIC of a neighboring CPU (or the local one.)
 ***********************************************************************************************************/

extern status_t
__arch_x86_lapic_send_ipi_INIT (const __arch_x86_lapic_t *const lapic, const __arch_x86_lapic_t *const target)
{
	debug_printf_function_trace("lapic=%p,target=%p", lapic, target);

	function_precondition ( lapic != NULL );
	function_precondition ( target != NULL );

	syslog_printf_debug(BOOT_PRF_PREFIX(lapic) "[DEBUG]: Sending INIT IPI to ‘%s’ APIC ID %u... ",
		__x86_apic_name(target), target->apic_ID);

	/* Send INIT IPI to reset the remote CPU identified by its APIC ID @sibling_apic_id */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRH, __arch_x86_LAPIC_ICR_DEST(target->apic_ID));

	/* The act of writing to the low double-word of the ICR (ICRL) causes the IPI to be sent. */
	memory_barrier_mmio_write;

	/* Assert (level-triggered) INIT IPI to reset the remote CPU identified by its APIC ID @sibling_apic_id. */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRL,
		__x86_lapic_Command_INIT | __x86_lapic_Command_Level_Sensitive | __x86_lapic_Command_Assert_INT);

	memory_barrier_mmio_write;

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not assert INIT of %s APIC ID %u)\n", __x86_apic_name(target), target->apic_ID);
		define_function_error(__x86_Status_X_lapic_INIT_Assert_Failed, "Could not assert INIT IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_lapic_INIT_Assert_Failed);
	}

	/* Deassert the (level-triggered) INIT IPI */
	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRL,
		__x86_lapic_Command_INIT | __x86_lapic_Command_Level_Sensitive | __x86_lapic_Command_Deassert_INT);

	memory_barrier_mmio_write;

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not de-assert INIT of %s APIC ID %u)\n", __x86_apic_name(target), target->apic_ID);
		define_function_error(__x86_Status_X_lapic_INIT_Deassert_Failed, "Could not de-assert INIT IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_lapic_INIT_Deassert_Failed);
	}

	return SUCCESS;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function name : __arch_x86_lapic_send_ipi_STARTUP
 * Description   : Assert a STARTUP IPI to a specific Local APIC of a neighboring CPU (or the local one.)
 ***********************************************************************************************************/

extern status_t
__arch_x86_lapic_send_ipi_STARTUP (const __arch_x86_lapic_t *const lapic, const __arch_x86_lapic_t *const target,
											  const unsigned int vector)
{
	debug_printf_function_trace("lapic=%p,target=%p,vector=0x%x", lapic, target, vector);

	function_precondition ( lapic != NULL );
	function_precondition ( target != NULL );

	syslog_printf_debug(BOOT_PRF_PREFIX(lapic) "[DEBUG]: Sending STARTUP IPI (vector %lxh) to ‘%s’ APIC ID %u... ",
		vector, __x86_apic_name(target), target->apic_ID);

	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRH, __arch_x86_LAPIC_ICR_DEST(target->apic_ID));

	/* The act of writing to the low double-word of the ICR (ICRL) causes the IPI to be sent. */
	memory_barrier_mmio_write;

	/* The STARTUP IPI causes the target processor to start executing in Real Mode from address
	 * 000VV000h, where VV is an 8-bit vector that is part of the IPI message. Startup vectors are
	 * limited to a 4-kilobyte page boundary in the first megabyte of the address space. */

	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRL,
		__x86_lapic_Command_STARTUP | __x86_lapic_Command_Edge_Triggered | __arch_x86_IPI_STARTUP_VECTOR(vector));

	memory_barrier_mmio_write;

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not assert STARTUP of %s APIC ID %u)\n", __x86_apic_name(target), target->apic_ID);
		define_function_error(__x86_Status_X_lapic_STARTUP_Assert_Failed, "Could not assert STARTUP IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_lapic_STARTUP_Assert_Failed);
	}

	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRH, __arch_x86_LAPIC_ICR_DEST(target->apic_ID));

	/* The act of writing to the low double-word of the ICR (ICRL) causes the IPI to be sent. */
	memory_barrier_mmio_write;

	__arch_x86_lapic_write(lapic, __arch_x86_LAPIC_REG_ICRL,
		__x86_lapic_Command_STARTUP | __x86_lapic_Command_Edge_Triggered | __arch_x86_IPI_STARTUP_VECTOR(vector));

	if ( unlikely ( __arch_x86_lapic_poll_ICR_idle(lapic, APIC_IDLE_TIMEOUT_USEC) != SUCCESS ) ) {
		syslog_printf_debug("Failed! (Could not assert STARTUP of %s APIC ID %u)\n", __x86_apic_name(target), target->apic_ID);
		define_function_error(__x86_Status_X_lapic_STARTUP_Assert_Failed, "Could not assert STARTUP IPI of a Local APIC");
		return function_error_reference(__x86_Status_X_lapic_STARTUP_Assert_Failed);
	}

	return SUCCESS;
}

/* __________________________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************************
 * Function Name : __arch_x86_lapic_poll_ICR_idle
 * Description   : Poll the APIC Interrupt Command Register (ICR) for Delivey Status of Idle (0) or until timeout.
 ********************************************************************************************************************/

extern status_t
__arch_x86_lapic_poll_ICR_idle (const __arch_x86_lapic_t *const lapic, unsigned long timeout_usec)
{
	debug_printf_function_trace("lapic=%p,timeout_usec=%lu", lapic, timeout_usec);

	function_precondition ( lapic != NULL );

#define ICR_POLL_INTERVAL_USEC	1

	/* A local APIC unit indicates successful dispatch of an IPI by resetting the Delivery Status bit in the
	 * Interrupt Command Register (ICR). The operating system polls the delivery status bit after sending an
	 * INIT or STARTUP IPI until the command has been dispatched. */

	unsigned int delivery_status =
			__arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_ICRL) & __x86_lapic_Command_Delivery_Status;

	while ( delivery_status != __x86_lapic_Command_State_Idle ) {

		__arch_x86_tsc_delay_time(ICR_POLL_INTERVAL_USEC);
		delivery_status = __arch_x86_lapic_read(lapic, __arch_x86_LAPIC_REG_ICRL) & __x86_lapic_Command_Delivery_Status;

		timeout_usec -= min(timeout_usec, ICR_POLL_INTERVAL_USEC);
		if ( timeout_usec == 0 )
			break;
	}

#undef ICR_POLL_INTERVAL_USEC

	define_function_error(__x86_Status_X_lapic_ICR_Timeout, "Timeout waiting for local APIC ICR Idle");

	return (delivery_status == __x86_lapic_Command_State_Idle)
		? SUCCESS : function_error_reference(__x86_Status_X_lapic_ICR_Timeout);
}

/* _____________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function name : __arch_x86_lapic_EOI_cpu
 * Description   : Acknowledge an interrupt request to the local APIC of cpu @cpu.
 * Notes         : This function is mainly exist for calling from assembly ISR entry points.
 ********************************************************************************************************/

extern void
__arch_x86_lapic_EOI_cpu (const __arch_x86_cpu_t* x86cpu)
{
	debug_printf_function_trace("x86cpu=%p", x86cpu);
	function_precondition ( x86cpu != NULL );
	function_precondition ( x86cpu->local_apic != NULL );
	__arch_x86_lapic_EOI(x86cpu->local_apic);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : __x86_lapic_init
 * Description   : Initialize a newly allocated __arch_x86_lapic object.
 * ------------------------------------------------------------------------------------------------------
 * Notes         : Return NULL if there is not enough memory available for the new __arch_x86_lapic.
 ********************************************************************************************************/

static __arch_x86_lapic_t*
__x86_lapic_init (__arch_x86_lapic_t *const lapic, const __arch_x86_oca_local_apic_construction_arguments_t *const creation_arguments)
{
	debug_printf_function_trace("lapic=%p,creation_arguments=%p", lapic, creation_arguments);

	function_precondition ( lapic != NULL );
	function_precondition ( _isValid(lapic) );
	function_precondition ( creation_arguments != NULL );

	device_t *const dev = __hal_to_device(lapic);
	device_address_space_t *const dev_addrspace = &dev->dev_addrspace;

	mm_device_memory_segment_t *const dev_ctrl = dev_addrspace->das_mmio_segtab[__ctrl_regspace];
	mm_memory_segment_t *const dev_ctrl_regspace = __mm_to_memory_segment(dev_ctrl);

	dev_ctrl_regspace->seg_address.virtual.base.pointer = (void *) __arch_x86_SYSTEM_APIC_BASE_ADDR;
	dev_ctrl_regspace->seg_address.virtual.end.pointer = (void *) (__arch_x86_SYSTEM_APIC_BASE_ADDR + dev_ctrl_regspace->seg_size - 1);

	/* Map in the CPU local APIC's memory-mapped I/O address space. */
	status_t status = mm_mmio_device_map(dev_addrspace, __sys_kernel_addrspace);

	if ( unlikely ( status != SUCCESS ) )
		return _MkError(status);

	lapic->cpu = ( object_parent(lapic) != NULL ) ? object_parent(lapic) : __sys_current_cpu;
	lapic->reg_space = (__arch_x86_lapic_MMIO_registers_t *) dev_ctrl_regspace->seg_address.virtual.base.pointer;

	debug_printf_trace("The MMIO address space of Local APIC ‘%s’ (%p) is located at physaddr %pa (mapped to virtaddr %p) size %zu bytes.",
		object_name(lapic), lapic, dev_ctrl_regspace->seg_address.physical.base, dev_ctrl_regspace->seg_address.virtual.base, dev_ctrl_regspace->seg_size);

	debug_printf_trace("The parent %s of Local APIC ‘%s’ (%p) is (‘%s’ @ %p, index %u).",
		object_typename_of(lapic->cpu), object_name(lapic), lapic, cpu_name(lapic->cpu), lapic->cpu, cpu_index(lapic->cpu));

	const cpuidx_t cpu_idx = cpu_index(lapic->cpu);

#define irq_name_len       sizeof("cpuXXXXXXXX_lapic_XXXXXXXXXXXX_IRQ")
#define irq_name_template  "cpu%u_lapic_%.10s_IRQ"

	char* timer_irq_name = kmemallocate(irq_name_len);
	char* error_irq_name = kmemallocate(irq_name_len);
	char* spurious_irq_name = kmemallocate(irq_name_len);

	if ( likely ( timer_irq_name != NULL ) )	snprintf(timer_irq_name, irq_name_len, irq_name_template, cpu_idx, "Timer");
	else													timer_irq_name = "lapic_Timer_IRQ";

	if ( likely ( error_irq_name != NULL ) )	snprintf(error_irq_name, irq_name_len, irq_name_template, cpu_idx, "Error");
	else													error_irq_name = "lapic_Error_IRQ";

	if ( likely ( spurious_irq_name != NULL ) )	snprintf(spurious_irq_name, irq_name_len, irq_name_template, cpu_idx, "Spurious");
	else														spurious_irq_name = "lapic_Spurious_IRQ";

	/* Allocate architecturally-defined interrupt descriptors for:
	 *
	 * Timer (IRQ0) - The CPU's local APIC timer IRQ
	 * Error        - The CPU's local APIC error IRQ
	 * Spurious     - The CPU's local APIC spurious interrupt IRQ
	 */

	int error_level = ~0;
	const void* error = NULL;

	if ( memory_allocator_of(lapic) == NULL )
		memory_allocator_of(lapic) = __sys_kmem;

	do {

		debug_printf_trace("Initializing the Timer (IRQ0) interrupt ‘%s’ of Local APIC ‘%s’ (%p)...", timer_irq_name, object_name(lapic), lapic);

		lapic->lapic_timer_irq = __arch_x86_interrupt_allocate(timer_irq_name, x86_IRQ_Vector_APIC_Timer, IRQ_Type_Edge_Triggered,
																				 /* The real ISR is ‘__arch_x86_kernel_System_IRQ_lapic_Timer_entry’ */
																				 __noop_arch_x86_kernel_System_IRQ_lapic_Timer, NULL,
																				 memory_allocator_of(lapic), /*parent*/ lapic, /*cookie*/ NULL);

		if ( unlikely ( _isError(lapic->lapic_timer_irq) ) ) {
			error = lapic->lapic_timer_irq;
			error_level = 1;
			break;
		}

		debug_printf_trace("Initializing the Error interrupt ‘%s’ of Local APIC ‘%s’ (%p)...", error_irq_name, object_name(lapic), lapic);

		lapic->lapic_error_irq = __arch_x86_interrupt_allocate(error_irq_name, x86_IRQ_Vector_APIC_Error, IRQ_Type_Level_Sensitive,
																				 /* The real ISR is ‘__arch_x86_kernel_System_IRQ_lapic_Error_entry’ */
																				 __noop_arch_x86_kernel_System_IRQ_lapic_Error, NULL,
																				 memory_allocator_of(lapic), /*parent*/ lapic, /*cookie*/ NULL);

		if ( unlikely ( _isError(lapic->lapic_error_irq) ) ) {
			error = lapic->lapic_error_irq;
			error_level = 2;
			break;
		}

		debug_printf_trace("Initializing the Spurious interrupt ‘%s’ of Local APIC ‘%s’ (%p)...", spurious_irq_name, object_name(lapic), lapic);

		lapic->lapic_spurious_irq = __arch_x86_interrupt_allocate(spurious_irq_name, x86_IRQ_Vector_APIC_Spurious, IRQ_Type_Level_Sensitive,
																				 /* The real ISR is ‘__arch_x86_kernel_System_IRQ_lapic_Spurious_entry’ */
																					 __noop_arch_x86_kernel_System_IRQ_lapic_Spurious, NULL,
																					 memory_allocator_of(lapic), /*parent*/ lapic, /*cookie*/ NULL);

		if ( unlikely ( _isError(lapic->lapic_error_irq) ) ) {
			error = lapic->lapic_spurious_irq;
			error_level = 3;
			break;
		}

		error_level = 0;

	} while (0);

	switch ( error_level ) {
	case 0: break;
	case 1: delete(lapic->lapic_spurious_irq), lapic->lapic_spurious_irq = NULL;	/* fallthrough */
	case 2: delete(lapic->lapic_error_irq), lapic->lapic_error_irq = NULL;	/* fallthrough */
	case 3: delete(lapic->lapic_timer_irq), lapic->lapic_timer_irq = NULL;	/* fallthrough */
		mm_mmio_device_unmap(dev_addrspace, __sys_kernel_addrspace);
		return _MkError(error);
	} /* switch */

#undef irq_name_len
#undef irq_name_template

#ifdef FUNCTION_TRACE
	__arch_x86_lapic_MMIO_registers_t *const physbase = (__arch_x86_lapic_MMIO_registers_t *) dev_ctrl_regspace->seg_address.physical.base.address;
	debug_printf_trace("The Local APIC MMIO is located at physical address %pa and virtual address %p.", physbase, lapic->reg_space);
	debug_printf_trace("lapic->reg_space.reg_APIC_ID              : physaddr=%pa, virtaddr=%p.", &physbase->reg_APIC_ID, &lapic->reg_space->reg_APIC_ID);
	debug_printf_trace("lapic->reg_space.reg_APIC_Version         : physaddr=%pa, virtaddr=%p.", &physbase->reg_APIC_Version, &lapic->reg_space->reg_APIC_Version);
	debug_printf_trace("lapic->reg_space.reg_Task_Priority        : physaddr=%pa, virtaddr=%p.", &physbase->reg_Task_Priority, &lapic->reg_space->reg_Task_Priority);
	debug_printf_trace("lapic->reg_space.reg_Arbitration_Priority : physaddr=%pa, virtaddr=%p.", &physbase->reg_Arbitration_Priority ,&lapic->reg_space->reg_Arbitration_Priority);
	debug_printf_trace("lapic->reg_space.reg_Processor_Priority   : physaddr=%pa, virtaddr=%p.", &physbase->reg_Processor_Priority, &lapic->reg_space->reg_Processor_Priority);
	debug_printf_trace("lapic->reg_space.reg_EOI                  : physaddr=%pa, virtaddr=%p.", &physbase->reg_EOI, &lapic->reg_space->reg_EOI);
	debug_printf_trace("lapic->reg_space.reg_Remote_Read          : physaddr=%pa, virtaddr=%p.", &physbase->reg_Remote_Read, &lapic->reg_space->reg_Remote_Read);
	debug_printf_trace("lapic->reg_space.reg_Logical_Destination  : physaddr=%pa, virtaddr=%p.", &physbase->reg_Logical_Destination, &lapic->reg_space->reg_Logical_Destination);
	debug_printf_trace("lapic->reg_space.reg_Destination_Format   : physaddr=%pa, virtaddr=%p.", &physbase->reg_Destination_Format, &lapic->reg_space->reg_Destination_Format);
	debug_printf_trace("lapic->reg_space.reg_Spurious_INTR_Vector : physaddr=%pa, virtaddr=%p.", &physbase->reg_Spurious_INTR_Vector, &lapic->reg_space->reg_Spurious_INTR_Vector);
	debug_printf_trace("lapic->reg_space.reg_ISR0                 : physaddr=%pa, virtaddr=%p.", &physbase->reg_InService0, &lapic->reg_space->reg_InService0);
	debug_printf_trace("lapic->reg_space.reg_Trigger_Mode0        : physaddr=%pa, virtaddr=%p.", &physbase->reg_Trigger_Mode0, &lapic->reg_space->reg_Trigger_Mode0);
	debug_printf_trace("lapic->reg_space.reg_Error_Status         : physaddr=%pa, virtaddr=%p.", &physbase->reg_Error_Status, &lapic->reg_space->reg_Error_Status);
	debug_printf_trace("lapic->reg_space.reg_LVT_CMCI             : physaddr=%pa, virtaddr=%p.", &physbase->reg_LVT_CMCI, &lapic->reg_space->reg_LVT_CMCI);
	debug_printf_trace("lapic->reg_space.reg_INT_CommandLow       : physaddr=%pa, virtaddr=%p.", &physbase->reg_INT_CommandLow, &lapic->reg_space->reg_INT_CommandLow);
	debug_printf_trace("lapic->reg_space.reg_INT_CommandHi        : physaddr=%pa, virtaddr=%p.", &physbase->reg_INT_CommandHi, &lapic->reg_space->reg_INT_CommandHi);
	debug_printf_trace("lapic->reg_space.reg_Timer_Init_Counter   : physaddr=%pa, virtaddr=%p.", &physbase->reg_Timer_Init_Counter, &lapic->reg_space->reg_Timer_Init_Counter);
	debug_printf_trace("lapic->reg_space.reg_Timer_Counter        : physaddr=%pa, virtaddr=%p.", &physbase->reg_Timer_Counter, &lapic->reg_space->reg_Timer_Counter);
	debug_printf_trace("lapic->reg_space.reg_Timer_DivideConfig   : physaddr=%pa, virtaddr=%p.", &physbase->reg_Timer_DivideConfig, &lapic->reg_space->reg_Timer_DivideConfig);
#endif /* FUNTION_TRACE */

	status = __arch_x86_lapic_start(lapic);

	return likely ( status == SUCCESS ) ? lapic : _MkError(status);
}

static __interrupt_return_t
__noop_arch_x86_kernel_System_IRQ_lapic_Timer (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	/* THIS IS NOT THE REAL ISR OF THE LAPIC TIMER IRQ
	 * The real ISR is ‘__arch_x86_kernel_System_IRQ_lapic_Timer_entry’ */
	return __intret_Interrupt_HANDLED_Successfully;
}

static __interrupt_return_t
__noop_arch_x86_kernel_System_IRQ_lapic_Error (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	/* THIS IS NOT THE REAL ISR OF THE LAPIC ERROR IRQ
	 * The real ISR is ‘__arch_x86_kernel_System_IRQ_lapic_Error_entry’ */
	return __intret_Interrupt_HANDLED_Successfully;
}

static __interrupt_return_t
__noop_arch_x86_kernel_System_IRQ_lapic_Spurious (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	/* THIS IS NOT THE REAL ISR OF THE LAPIC SPURIOUS IRQ
	 * The real ISR is ‘__arch_x86_kernel_System_IRQ_lapic_Spurious_entry’ */
	return __intret_Interrupt_HANDLED_Successfully;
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
 * Function Name : __x86_lapic_constructor (__x86_lapic::constructor)
 * Description   : This is the constructor function for the __x86_lapic class.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the class __x86_lapic to be initialized (constructed).
 *                 @status - Status object to receive the status object of the object construction.
 *                 @name   - The name to give to the constructed __x86_lapic.
 *                 @parent - The parent of the constructed __x86_lapic or NULL if no parent.
 *                 @param  - Any parameter (usually a pointer) that is meaningful to the __x86_lapic.
 * Return        : A pointer to the newly initialized __x86_lapic.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : The constructor's main purpose is to initialize the allocated __x86_lapic and make it a
 *                 constructed __x86_lapic, therefore the __x86_lapic for the __x86_lapic (@self) itself
 *                 should have already been allocated before the constructor is called!
 *******************************************************************************************************/

static void*
__x86_lapic_constructor (void *const self, status_t *const status OPTIONAL, va_list* vargs)
{
	debug_printf_function_trace("self=%p,status=%p,vargs=%p", self, status, vargs);

	function_precondition ( self != NULL );
	function_precondition ( vargs != NULL );

	__arch_x86_lapic_t *const self_x86_lapic = self;

	const __arch_x86_oca_local_apic_construction_arguments_t *const creation_arguments =
		(__arch_x86_oca_local_apic_construction_arguments_t *) vargs;

	/* construction of the __x86_lapic's part of the object */
	return __x86_lapic_init (self_x86_lapic, creation_arguments);
}

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : __x86_lapic_destructor (__x86_lapic::destructor)
 * Description   : This is the destructor function for the class __x86_lapic.
 * -------------------------------------------------------------------------------------------------------------
 * Parameters    : @self   - The instance of the __x86_lapic class to be destroyed.
 * Return        : A pointer to a constructed __x86_lapic (__x86_lapic whose constructor was called successfully)
 * -------------------------------------------------------------------------------------------------------------
 * Notes         : The destructor does -NOT- release any __x86_lapic allocated for it (@self) by the user
 *                 rather only its own resources are released back to the system.
 ***************************************************************************************************************/

static void
__x86_lapic_destructor (void *const self)
{
	debug_printf_function_trace("self=%p", self);
}

static status_t
__x86_lapic_acknowledge_IRQ (interrupt_controller_t *const apic, interrupt_t *const irq)
{
	debug_printf_function_trace("apic=%p,irq=%p", apic, irq);
	function_precondition ( apic != NULL );
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
