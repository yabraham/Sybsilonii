
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/exceptions/exception_handlers.c                                         **
 **  Description: This code is the kernel's exception handlers.                                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code sets up the kernel Interrupt Descriptor Table (IDT) to be able to respond to       **
 **  exception, faults, aborts, traps and external interrupts.                                    **
 **                                                                                               **
 **  The interrupt descriptor table (IDT) associates each exception or interrupt vector with a    **
 **  gate descriptor for the procedure or task used to service the associated exception or        **
 **  interrupt. Like the GDT and LDTs, the IDT is an array of 8-byte descriptors (in protected    **
 **  mode). Unlike the GDT, the first entry of the IDT may contain a descriptor. To form an index **
 **  into the IDT, the processor scales the exception or interrupt vector by eight (the number of **
 **  bytes in a gate descriptor). Because there are only 256 interrupt or exception vectors, the  **
 **  IDT need not contain more than 256 descriptors. It can contain fewer than 256 descriptors,   **
 **  because descriptors are required only for the interrupt and exception vectors that may       **
 **  occur. All empty descriptor slots in the IDT should have the present flag for the descriptor **
 **  set to 0.                                                                                    **
 **                                                                                               **
 **  The following summarizes the possible exceptions on the x86/x86-64 architectures:            **
 **                                                                                               **
 **  VEC | Mnemonic | Description     | Type       | ECode | Source                               **
 **  ----+----------+-----------------+------------+-------+------------------------------------- **
 **   0  | #DE      | Divide Error    | Fault      | No    | DIV and IDIV instructions.           **
 **   1  | #DB      | Debug Exception | Fault/Trap | No    | Instruction/data/I/O breakpoints;    **
 **      |          |                 |            |       | single-step; and others.             **
 **   2  |   -      | NMI Interrupt   | Interrupt  | No    | Nonmaskable external interrupt.      **
 **   3  | #BP      | Breakpoint      | Trap       | No    | INT 3 instruction.                   **
 **   4  | #OF      | Overflow        | Trap       | No    | INTO instruction.                    **
 **   5  | #BR      | BOUND Range     | Fault      | No    | BOUND instruction.                   **
 **      |          | Exceeded        |            |       |                                      **
 **   6  | #UD      | Invalid Opcode  | Fault      | No    | UD2 instruction or reserved opcode.  **
 **      |          | Undefined Opcode|            |       |                                      **
 **   7  | #NM      | Device Not Ava- | Fault      | No    | Floating-Point or WAIT/FWAIT         **
 **      |          | ilable (No Math |            |       | instructions.                        **
 **      |          | Coprocessor)    |            |       |                                      **
 **   8  | #DF      | Double Fault    | Abort      | Yes   | Any instruction that can generate an **
 **      |          |                 |            | (zero)| exception, an NMI, or an INTR.       **
 **   9  | Coprocessor Segment Overrun| Fault      | No    | Floating-point instruction.          **
 **      | (reserved)                 |            |       |                                      **
 **   10 | #TS      | Invalid TSS     | Fault      | Yes   | Task switch or TSS access.           **
 **   11 | #NP      | Segment Not     | Fault      | Yes   | Loading segment registers or         **
 **      |          | Present         |            |       | accessing system segments.           **
 **   12 | #SS      | Stack-Segment   | Fault      | Yes   | Stack operations and SS register     **
 **      |          | Fault           |            |       | loads.                               **
 **   13 | #GP      | General         | Fault      | Yes   | Any memory reference and other       **
 **      |          | Protection      |            |       | protection checks.                   **
 **   14 | #PF      | Page Fault      | Fault      | Yes   | Any memory reference.                **
 **   16 | #MF      | x87 FPU         | Fault      | No    | x87 FPU floating-point or WAIT/FWAIT **
 **      |          | Floating-Point  |            |       | instruction.                         **
 **      |          | (Math Fault)    |            |       |                                      **
 **   17 | #AC      | Alignment Check | Fault      | Yes   | Any data reference in memory.        **
 **      |          |                 |            | (Zero)|                                      **
 **   18 | #MC      | Machine Check   | Abort      | No    | Error codes (if any) and source are  **
 **   19 | #XM      | SIMD Floating-  | Fault      | No    | model dependent SSE/SSE2/SSE3        **
 **      |          | Point Exception |            |       | floating-point instructions.         **
 **   20 | #VE      | Virtualization  | Fault      | No    | EPT violations.                      **
 **      |          | Exception       |            |       |                                      **
 **   21 | #CP      | Control-Flow    | Fault      | Yes   | Violation of the control flow        **
 **      |          | Protection      |            |       | enforcement technology constraints.  **
 **  -------------------------------------------------------------------------------------------- **
 **                                                                                               **
 **  The interrupts and exceptions are prioritized according to the table:                        **
 **                                                                                               **
 **              +----------------------------------------------------------------+               **
 **              |              |                                                 |               **
 **              |   Priority   | Description                                     |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Hardware Reset and Machine Checks               |               **
 **              |       1      | - RESET                                         |               **
 **              |              | - Machine Check                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Trap on Task Switch                             |               **
 **              |       2      | - T flag in TSS is set                          |               **
 **              |              |                                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | External Hardware Interventions                 |               **
 **              |              | - FLUSH                                         |               **
 **              |       3      | - STOPCLK                                       |               **
 **              |              | - SMI                                           |               **
 **              |              | - INIT                                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Traps on the Previous Instruction               |               **
 **              |       4      | - Breakpoints                                   |               **
 **              |              | - Debug Trap Exceptions                         |               **
 **              +--------------+-------------------------------------------------+               **
 **              |       5      | Nonmaskable Interrupts                          |               **
 **              +--------------+-------------------------------------------------+               **
 **              |       6      | Maskable Hardware Interrupts                    |               **
 **              +--------------+-------------------------------------------------+               **
 **              |       7      | Code Breakpoint Fault                           |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Fetching Next Instruction           |               **
 **              |       8      | Code-Segment Limit Violation                    |               **
 **              |              | Code Page Fault                                 |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults from Decoding the Next Instruction       |               **
 **              |       9      | Instruction length > 15 bytes                   |               **
 **              |              | Invalid Opcode                                  |               **
 **              |              | Coprocessor Not Available                       |               **
 **              +--------------+-------------------------------------------------+               **
 **              |              | Faults on Executing an Instruction              |               **
 **              |              | Overflow                                        |               **
 **              |              | Bound error                                     |               **
 **              |              | Invalid TSS                                     |               **
 **              |              | Segment Not Present                             |               **
 **              |              | Stack fault                                     |               **
 **              |      10      | General Protection                              |               **
 **              |              | Data Page Fault                                 |               **
 **              |              | Alignment Check                                 |               **
 **              |              | x87 FPU Floating-point exception                |               **
 **              |              | SIMD floating-point exception                   |               **
 **              |              | Virtualization exception                        |               **
 **              +--------------+-------------------------------------------------+               **
 **                                                                                               **
 **  The base addresses of the IDT should be aligned on an 8-byte boundary to maximize            **
 **  performance of cache line fills. The limit value is expressed in bytes and is added to the   **
 **  base address to get the address of the last valid byte. A limit value of 0 results in        **
 **  exactly 1 valid byte. Because IDT entries are always eight bytes long, the limit should      **
 **  always be one less than an integral multiple of eight (that is, 8N - 1).                     **
 **  The IDT may reside anywhere in the linear address space. As shown in Figure 6-1, the         **
 **  processor locates the IDT using the IDTR register. This register holds both a 32-bit base    **
 **  address and 16-bit limit for the IDT.                                                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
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

#include <system/configuration.h>
#include <architecture/assembler.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/descriptors.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/exceptions/exceptions.h>
#include <architecture/machine/exceptions/exception_handling.h>
#include <architecture/kernel/segments.h>
#include <architecture/kernel/tables.h>
#include <utilities/function_macros.h>
#include <syslogger.h>
#include <console.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <printf.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

extern const phys_addr_t __sys_kernel_page_tables_physaddr;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _                            //
 //  |  █▓▒▒░░░ Exception handlers for Driverland (prototypes) ░░░▒▒▓█  |                           //
 //  V                                                                  V                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern __x86_exception_return_t __arch_x86_driverland_exception_DivideError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Debug_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_NMI_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Breakpoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Overflow_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_BOUND_range_exceeded_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_InvalidOpcode_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_DeviceNotAvailable_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_DoubleFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_CoprocessorError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_InvalidTSS_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_SegmentNotPresent_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_StackFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_GeneralProtectionFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_PageFault_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_FPUError_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_AlignmentCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_MachineCheck_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_SIMDFloatingPoint_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_Virtualization_handler (const __arch_x86_exception_context_t* ctx);
extern __x86_exception_return_t __arch_x86_driverland_exception_ControlProtectionViolation_handler (const __arch_x86_exception_context_t* ctx);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                  _                          //
 //  |  █▓▒▒░░░ Exception handlers implementation for Driverland ░░░▒▒▓█  |                         //
 //  V                                                                    V                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_DivideError_handler
 * Description   : The procedure handler for the x86 Divide Error (#DE) Exception originated in driverland.
 ***********************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_DivideError_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_Debug_handler
 * Description   : The procedure handler for the x86 Debug (#DB) Exception originated in driverland.
 ***********************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_Debug_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_NMI_handler
 * Description   : The procedure handler for the x86 Nonmaskable Interrupt (NMI) originated in driverland.
 ***********************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_NMI_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_Breakpoint_handler
 * Description   : The procedure handler for the x86 Breakpoint (#BP) Exception originated in driverland.
 ***********************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_Breakpoint_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/***********************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_Overflow_handler
 * Description   : The procedure handler for the x86 Overflow (#OV) Exception originated in driverland.
 ***********************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_Overflow_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_BOUND_range_exceeded_handler
 * Description   : The procedure handler for the x86 BOUND Range Exceeded (#BR) Exception originated in driverland.
 *****************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_BOUND_range_exceeded_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_InvalidOpcode_handler
 * Description   : The procedure handler for the x86 Invalid Opcode (#UD) Exception originated in driverland.
 ************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_InvalidOpcode_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* ______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_DeviceNotAvailable_handler
 * Description   : The procedure handler for the x86 Device Not Available (#NM) Exception originated in driverland.
 *****************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_DeviceNotAvailable_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_DoubleFault_handler
 * Description   : The procedure handler for the x86 Double Fault (#DF) Exception originated in driverland.
 ************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_DoubleFault_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* __________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_CoprocessorError_handler
 * Description   : The procedure handler for the x86 Coprocessor Error Exception originated in driverland.
 ************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_CoprocessorError_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_InvalidTSS_handler
 * Description   : The procedure handler for the x86 Invalid TSS (#TS) Exception originated in driverland.
 ****************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_InvalidTSS_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _______________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_SegmentNotPresent_handler
 * Description   : The procedure handler for the x86 Segment Not Present (#NP) Exception originated in driverland.
 *****************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_SegmentNotPresent_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_StackFault_handler
 * Description   : The procedure handler for the x86 Stack Fault (#SS) Exception originated in driverland.
 ************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_StackFault_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* ______________________________________________________________________________________________________________ ░░░▒▒▓█ */
/************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_GeneralProtectionFault_handler
 * Description   : The procedure handler for the x86 General Protection (#GP) Exception originated in driverland.
 ***********************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_GeneralProtectionFault_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* ____________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_PageFault_handler
 * Description   : The procedure handler for the x86 Page Fault (#PF) Exception originated in driverland.
 *****************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_PageFault_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_FPUError_handler
 * Description   : The procedure handler for the x87 FPU Floating-Point Error (#MF) Exception originated in driverland.
 ***************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_FPUError_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_AlignmentCheck_handler
 * Description   : The procedure handler for the x86 Alignment Check (#AC) Exception originated in driverland.
 ***************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_AlignmentCheck_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_MachineCheck_handler
 * Description   : The procedure handler for the x86 Machine Check (#MC) Exception originated in driverland.
 ***************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_MachineCheck_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* ___________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/*****************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_SIMDFloatingPoint_driverland
 * Description   : The procedure handler for the x86 SIMD Floating-Point (#XM) Exception originated in driverland.
 *****************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_SIMDFloatingPoint_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_Virtualization_handler
 * Description   : The procedure handler for the x86 Virtualization Error (#VE) Exception originated in driverland.
 ***************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_Virtualization_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* _________________________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************************
 * Function Name : __arch_x86_driverland_exception_ControlProtectionViolation_handler
 * Description   : The procedure handler for the x86 Control Protection Violation (#CP) Exception originated in driverland.
 ***************************************************************************************************************************/

extern __x86_exception_return_t
__arch_x86_driverland_exception_ControlProtectionViolation_handler (const __arch_x86_exception_context_t *const ctx)
{
	debug_printf_function_trace("ctx=%p", ctx);

	function_precondition ( __arch_x86_CR3_PDBP(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PDBP(__sys_kernel_page_tables_physaddr) );
	function_precondition ( __arch_x86_CR3_PCID(__arch_x86_read_control_register_3()) == __arch_x86_CR3_PCID(__sys_kernel_page_tables_physaddr) );
	function_precondition ( (ctx->machine_context.cs & __arch_x86_SEGMENT_CPL_MASK) == __arch_x86_DPL_DRIVER );
	function_precondition ( SEGMENT_SELECTOR_IDX(ctx->machine_context.cs) == GDT_ENTRY_DRIVERLAND_CS_IDX );

	return Exception_Return_OK;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
