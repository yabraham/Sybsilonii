
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    acpi/osl/acpica_osl_synchronization.c                                           **
 **  Description: ACPICA Sybsilonii OS Services Layer (OSL) for synchronization.                  **
 **               These interfaces are required in order to compile the ASL compiler and the      **
 **               various ACPICA tools under Sybsilonii.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 ** The ACPI Component Architecture (also referred to by the term “ACPICA” in this document)      **
 ** defines and implements a group of software components that together create an implementation  **
 ** of the ACPI specification. A major goal of the architecture is to isolate all operating syst- **
 ** -em dependencies to a relatively small translation or conversion layer (the OS Services Laye- **
 ** -r) so that the bulk of the ACPICA code is independent of any individual operating system.    **
 ** Therefore, hosting the ACPICA code on new operating systems requires no source changes within **
 ** the ACPICA code itself.                                                                       **
 **                                                                                               **
 ** The components of the architecture include:                                                   **
 **                                                                                               **
 ** ○ An OS-independent, kernel-resident ACPICA Subsystem component that provides the             **
 **   fundamental ACPI services such as the AML interpreter and namespace management.             **
 ** ○ An OS-dependent OS Services Layer for each host operating system to provide OS support      **
 **   for the OS-independent ACPICA Subsystem.                                                    **
 ** ○ An ASL compiler-disassembler for translating ASL code to AML byte code and for              **
 **   disassembling existing binary ACPI tables back to ASL source code.                          **
 ** ○ Several ACPI utilities for executing the interpreter in ring 3 user space, extracting bin-  **
 **   -ary ACPI tables from the output of the AcpiDump utility, and translating the ACPICA sour-  **
 **   -ce code to Linux/Unix format.                                                              **
 **                                                                                               **
 **  (description taken from ACPICA Reference Manual - https://www.acpica.org/documentation       **
 ** ____________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the “ACPI Component Architecture User Guide and Programmer Reference,      **
 **  OS-IndependentKernel Subsystem, Debugger, and Utilities.” guide from https://acpica.org.     **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/* ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█ */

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
 ** _____________________________________________________________________________________________ **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <acpi.h>
#include <acpica/osl/acpica_osl_synchronization.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

ACPI_MODULE_NAME	("acpica_synchronization")

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsCreateSemaphore
 * Description   : Create a semaphore lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @InitialUnits       - Units to be assigned to the new semaphore lock.
 *                 @OutSemaphoreHandle - Where the semaphore lock handle will be returned.
 * Return        : AE_OK on success, otherwise AE_NO_MEMORY for lack of sufficient memory.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsCreateSemaphore (UINT32 MaxUnits, UINT32 InitialUnits, ACPI_SEMAPHORE* OutSemaphoreHandle)
{
	debug_printf_function_trace("MaxUnits=%lu,InitialUnits=%lu,OutSemaphoreHandle=%p", MaxUnits, InitialUnits, OutSemaphoreHandle);

	if ( OutSemaphoreHandle == NULL || InitialUnits > MaxUnits )
		return AE_BAD_PARAMETER;

	*OutSemaphoreHandle = acpi_semaphore_lock_allocate(__sys_kmem);

	return *OutSemaphoreHandle != NULL ? AE_OK : AE_NO_MEMORY;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsDeleteSemaphore
 * Description   : Delete a semaphore lock previously created by AcpiOsCreateSemaphore.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Semaphore - Handle returned by AcpiOsCreateSemaphore of semaphore lock to delete.
 * Return        : AE_OK except AE_BAD_PARAMETER if @Semaphore is invalid.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsDeleteSemaphore (ACPI_SEMAPHORE Semaphore)
{
	debug_printf_function_trace("Semaphore=%p", Semaphore);

	if ( !Semaphore )
		return AE_BAD_PARAMETER;

	acpi_semaphore_lock_delete(Semaphore, __sys_kmem);

	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsWaitSemaphore
 * Description   : Wait for units.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Semaphore   - Handle returned by AcpiOsCreateSemaphore.
 *                 @Units       - How many units to wait for.
 *                 @MsecTimeout - How long to wait (milliseconds).
 * Return        : AE_OK in case lock was taken (locked), or
 *                 AE_TIME on timeout, or
 *                 AE_BAD_PARAMETER if @Semaphore is invalid.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsWaitSemaphore (ACPI_SEMAPHORE Semaphore, UINT32 Units, UINT16 MsecTimeout)
{
	debug_printf_function_trace("Semaphore=%p,Units=%lu,MsecTimeout=%u", Semaphore, Units, MsecTimeout);

	if ( !Semaphore )
		return AE_BAD_PARAMETER;

	return acpi_semaphore_lock_down(Semaphore, Units, (time_t) { MsecTimeout }) == SUCCESS ? AE_OK : AE_TIME;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsSignalSemaphore
 * Description   : Send units.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Semaphore - Handle returned by AcpiOsCreateSemaphore.
 *                 @Units     - How many units to send.
 * Return        : AE_OK except AE_BAD_PARAMETER if @Semaphore is invalid.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsSignalSemaphore (ACPI_SEMAPHORE Semaphore, UINT32 Units)
{
	debug_printf_function_trace("Semaphore=%p,Units=%lu", Semaphore, Units);

	if ( !Semaphore )
		return AE_BAD_PARAMETER;

	acpi_semaphore_lock_up(Semaphore, Units);

	return AE_OK;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsCreateMutex
 * Description   : Create a mutex lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @OutMutexHandle - Where the mutex lock handle will be returned.
 * Return        : AE_OK on success, otherwise AE_NO_MEMORY for lack of sufficient memory.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsCreateMutex (ACPI_MUTEX* OutMutexHandle)
{
	debug_printf_function_trace("OutMutexHandle=%p", OutMutexHandle);

	if ( OutMutexHandle == NULL )
		return AE_BAD_PARAMETER;

	*OutMutexHandle = acpi_mutex_lock_allocate(__sys_kmem);

	return ( *OutMutexHandle != NULL ) ? AE_OK : AE_NO_MEMORY;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsDeleteMutex
 * Description   : Delete a mutex lock previously created by AcpiOsCreateMutex.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - Handle returned by AcpiOsCreateMutex of mutex lock to delete.
 * Return        : None.
 *******************************************************************************************************/

extern void
AcpiOsDeleteMutex (ACPI_MUTEX Mutex)
{
	debug_printf_function_trace("Mutex=%p", Mutex);

	if ( !Mutex )
		return;

	acpi_mutex_lock_delete(Mutex, __sys_kmem);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsAcquireMutex
 * Description   : Lock a mutex lock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Mutex - The mutex to lock.
 * Return        : AE_OK in case lock was taken (locked), or AE_TIME on timeout.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsAcquireMutex (ACPI_MUTEX Mutex, UINT16 Timeout)
{
	debug_printf_function_trace("Mutex=%p,Timeout=%u", Mutex, Timeout);
	return ( acpi_mutex_lock(Mutex, (time_t) { Timeout }) == SUCCESS ) ? AE_OK : AE_TIME;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsReleaseMutex
 * Description   : Unlock a mutex.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - The spinlock to unlock.
 * Return        : None.
 *******************************************************************************************************/

extern void
AcpiOsReleaseMutex (ACPI_MUTEX Mutex)
{
	debug_printf_function_trace("Mutex=%p", Mutex);
	acpi_mutex_unlock(Mutex);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsCreateLock
 * Description   : Create a spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @OutSpinlockHandle - The newly created spinlock.
 * Return        : AE_OK on success, otherwise AE_NO_MEMORY for lack of sufficient memory.
 *******************************************************************************************************/

extern ACPI_STATUS
AcpiOsCreateLock (ACPI_SPINLOCK* OutSpinlockHandle)
{
	debug_printf_function_trace("OuSpinlocktHandle=%p", OutSpinlockHandle);

	if ( OutSpinlockHandle == NULL )
		return AE_BAD_PARAMETER;

	*OutSpinlockHandle = acpi_spinlock_allocate(__sys_kmem);

	return ( *OutSpinlockHandle != NULL ) ? AE_OK : AE_NO_MEMORY;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsCreateLock
 * Description   : Delete a spinlock previously created by AcpiOsCreateLock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - The spinlock to delete that was previously created by AcpiOsCreateLock.
 * Return        : None.
 *******************************************************************************************************/

extern void
AcpiOsDeleteLock (ACPI_SPINLOCK Spinlock)
{
	debug_printf_function_trace("Spinlock=%p", Spinlock);
	acpi_spinlock_delete(Spinlock, __sys_kmem);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsAcquireLock
 * Description   : Lock a spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - The spinlock to lock.
 * Return        : ACPI CPU flags (0).
 *******************************************************************************************************/

extern ACPI_CPU_FLAGS
AcpiOsAcquireLock (ACPI_SPINLOCK Spinlock)
{
	debug_printf_function_trace("Spinlock=%p", Spinlock);
	acpi_spinlock_lock(Spinlock);
	return 0;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : AcpiOsReleaseLock
 * Description   : Unlock a spinlock.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @Handle - The spinlock to unlock.
 * Return        : None.
 *******************************************************************************************************/

extern void
AcpiOsReleaseLock (ACPI_SPINLOCK Spinlock, ACPI_CPU_FLAGS Flags)
{
	debug_printf_function_trace("Spinlock=%p,Flags=0x%lx", Spinlock, Flags);
	acpi_spinlock_unlock(Spinlock);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
