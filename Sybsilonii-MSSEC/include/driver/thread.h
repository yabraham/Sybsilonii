
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    driver/thread.h                                                                 **
 **  Description: Driver thread management.                                                       **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_DRIVERS_THREAD_H__ )
#define __SYBSILONII_DRIVERS_THREAD_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* --------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <time.h>
#include <hal/classes.h>
#include <classes/threads/driver_thread_class.h>
#include <library/formats/elf.h>
#include <driver/kdrv_module.h>
#include <module/kmod_types.h>
#include <kernel/cpu.h>
#include <kernel/stack.h>
#include <architecture/system/objects.h>
#include <boot/kernel_bootstrap_parameters.h>

/* --------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : create_driver_thread
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a driver thread and add it to the CPU runqueue. The caller or the CPU thread
 *                 scheduler are responsible for actually executing it. However, it is discourage for
 *                 the caller to directly execute the thread. This is best left to the CPU scheduler.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name       - The name of the new thread. If NULL a default name will be given.
 *                 @driver     - The backend driver module for the thread.
 *                 @scheduler  - The thread scheduler that will dictate the scheduling policy of this
 *                               driver thread's execution (unless changed).
 *                 @context    - The argument that will be passed as parameter to driver entry function
 *                               as if called directly as @unction(@context).
 *                 @stack      - The stack descriptor that describe the runtime stack to be assigned to
 *                               the new thread. If NULL a stack will be created for it.
 *                 @priority   - The priority of the new thread.
 *                 @parent_obj - The parent object of the new thread (can be NULL).
 * Return        : true if successful, false if the the slot in the system table is already taken.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : Refrain from directly execute the new thread. The thread will be executed by the
 *                 CPU thread scheduler whenever it decides (considering its priority.) according to
 *                 the scheduler's policy.
 *******************************************************************************************************/

extern driver_thread_t* __create_driver_thread
	(const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context, const memory_allocator_t* memory_allocator,
	 machine_stack_descriptor_t stack, machine_stack_descriptor_t syscall_stack, thread_priority_t priority);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __create_and_execute_driver_thread
 * Description   : Same as `__create_driver_thread' function but the thread is executed immediately
 *                 after its creation.
 *******************************************************************************************************/

extern driver_thread_t* __create_and_execute_driver_thread
	(const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context, const memory_allocator_t* memory_allocator,
	 machine_stack_descriptor_t stack, machine_stack_descriptor_t syscall_stack, thread_priority_t priority);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : create_driver_thread
 * Description   : A shorter version of the `__create_driver_thread' with some defaults parameters.
 * Return        : A driver thread object is successfull, otherwise NULL.
 *******************************************************************************************************/

extern driver_thread_t* create_driver_thread
	(const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context, thread_priority_t priority);

/* _____________________________________________________________________________________________________ ░░░▒▒▓█ */
/***************************************************************************************************************
 * Function Name : create_and_execute_driver_thread
 * Description   : A shorter version of the `__create_and_execute_driver_thread' with some defaults parameters.
 * Return        : A driver thread object is successfull, otherwise NULL.
 ***************************************************************************************************************/

extern driver_thread_t* create_and_execute_driver_thread
	(const char* name, driver_module_t* driver, thread_scheduler_t* scheduler, void* context, thread_priority_t priority);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DRIVERS_THREAD_H__ */
