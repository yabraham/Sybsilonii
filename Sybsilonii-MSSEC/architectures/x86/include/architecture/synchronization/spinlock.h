
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    spinlock.h                                                                      **
 **  Description: Definition of the spinlock synchronization lock.                                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **    Spinlock is a type of synchronization mechanism in which the thread attempting to get hold **
 **  of it (locking it) is looping endlessy in a tight loop ("spinning") until the lock is relea- **
 **  sed and which it point it might acquire it if no other thread has successfully acquired alr- **
 **  eady in between. The test for the lock availability is implemented by repeatedly checking if **
 **  it is available in each and every iteration of the loop thus the thread trying to acquire    **
 **  the spinlock is kept active (busy) executing on the CPU and does not make any other useful   **
 **  task.                                                                                        **
 **                                                                                               **
 **    Spinlocks are to be used only with (very) short time durations because they keep the CPU   **
 **  from servicing other threads while not contributing to system progress and achieving basica- **
 **  lly nothing. Spinlocks can also be easily contribute to deadlock situations if not used car- **
 **  efully.                                                                                      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_SYNCHRONIZATION_SPINLOCK_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_SYNCHRONIZATION_SPINLOCK_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/atomics/atomic_exchange.h>
#include <architecture/machine/processor.h>
#include <synchronization/memory_barriers.h>
#include <compiler.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define __arch_x86_SPINLOCK_LOCKED		1
#define __arch_x86_SPINLOCK_UNLOCKED	0

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __arch_x86_spinlock {
	unsigned long lock;
} __arch_x86_spinlock_t;

typedef __arch_x86_spinlock_t __arch_spinlock_t;

#define __arch_x86_spinlock_STATIC_INIT	{ .lock = __arch_x86_SPINLOCK_UNLOCKED, }
#define __arch_spinlock_STATIC_INIT			__arch_x86_spinlock_STATIC_INIT

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_spinlock_init
 * Description   : Initialize a x86 spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The x86 spinlock to initialize.
 * Return        : None.
 *******************************************************************************************************/

static inline void __arch_x86_spinlock_initialize (__arch_x86_spinlock_t* spinlock);
#define __arch_spinlock_initialize(spinlock) __arch_x86_spinlock_initialize(spinlock)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_spinlock_try_locking
 * Description   : Try to lock a x86 spinlock, returning immediately if failed instad of blocking.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The x86 spinlock to try locking.
 * Return        : true - If the spinlock was successfully locked (taken), false - otherwise.
 *******************************************************************************************************/

static inline bool  __arch_x86_spinlock_try_locking (__arch_x86_spinlock_t* spinlock);
#define __arch_spinlock_try_locking(spinlock) __arch_x86_spinlock_try_locking(spinlock)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_spinlock_lock / unlock
 * Description   : Lock a x86 spinlock, blocking until successful / Unlock a x86 spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The x86 spinlock to lock / unlock.
 * Return        : None.
 *******************************************************************************************************/

static inline void __arch_x86_spinlock_lock (__arch_x86_spinlock_t* spinlock);
static inline void __arch_x86_spinlock_unlock (__arch_x86_spinlock_t* spinlock);

#define __arch_spinlock_lock(spinlock) __arch_x86_spinlock_lock(spinlock)
#define __arch_spinlock_unlock(spinlock) __arch_x86_spinlock_unlock(spinlock)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __arch_x86_spinlock_is_locked
 * Description   : Test whether a x86 spinlock is locked or not.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @spinlock - The x86 spinlock to test for locking status.
 * Return        : true - if the spinlock is locked, false - otherwise.
 *******************************************************************************************************/

static inline bool __arch_x86_spinlock_is_locked (const __arch_x86_spinlock_t* spinlock);
#define __arch_spinlock_is_locked(spinlock) __arch_x86_spinlock_is_locked(spinlock)

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__arch_x86_spinlock_initialize (__arch_x86_spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	spinlock->lock = __arch_x86_SPINLOCK_UNLOCKED;
}

static inline bool
__arch_x86_spinlock_try_locking (__arch_x86_spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );

	const unsigned long unlocked = __arch_x86_SPINLOCK_UNLOCKED;
	const unsigned long locked = __arch_x86_SPINLOCK_LOCKED;

	bool result =__arch_x86_atomic_compare_exchange(&spinlock->lock, &unlocked, &locked, sizeof(spinlock->lock));

	__x86_memory_barrier_write;

	return result;
}

static inline void
__arch_x86_spinlock_lock (__arch_x86_spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );

	while ( !__arch_x86_spinlock_try_locking(spinlock) )
		__arch_x86_cpu_pause();

	__arch_x86_memory_barrier_store();
}

static inline void
__arch_x86_spinlock_unlock (__arch_x86_spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	WRITE_FORCED(spinlock->lock) = __arch_x86_SPINLOCK_UNLOCKED;
	__arch_x86_memory_barrier_store();
}

static inline bool
__arch_x86_spinlock_is_locked (const __arch_x86_spinlock_t *const spinlock)
{
	debug_printf_function_trace("spinlock=%p", spinlock);
	function_precondition ( spinlock != NULL );
	return READ_FORCED(spinlock->lock) == __arch_x86_SPINLOCK_LOCKED;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_SYNCHRONIZATION_SPINLOCK_H__ */
