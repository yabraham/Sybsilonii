
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system/system_description.h                                                     **
 **  Description: This is the system description definition which is a table with several system  **
 **               kernel information and details, along with user's executable callbacks that is  **
 **               mapped into the address space of every thread in userland.                      **
 **               The system description holds information and parameters that a user thread can  **
 **               query without the need to trap into the kernel via the system call mechanism.   **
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

#if !defined ( __SYBSILONII_SYSTEM_DESCRIPTION_H__ )
#define __SYBSILONII_SYSTEM_DESCRIPTION_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <system/system_configuration.h>
#include <architecture/check_arch.h>
#include <page.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef struct system_configuration system_configuration_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct system_description {

	/* Special byte pattern to identify the system description block */
	const uint32_t	si_magic;

	/* Global operating system information
	 * ------------------------------------------------------------------------------------- */

	const unsigned long	si_OS_version;				/* OS version */

	/* The following members are not strings but rather offsets into a strings table
	 * that is located in the @sys_data area below.  For the actual strings use __sys_os_*() functions below.
	 */
	const unsigned short	si_OS_description;		/* OS description string (offset) */
	const unsigned short	si_OS_release_date;		/* OS release date string (offset) */
	const unsigned short	si_OS_toolchain_string;	/* The toolchain vendor and version used to build the OS (offset) */
	const unsigned short	si_OS_build_hostname;	/* The host name that built the OS (offset) */
	const unsigned short	si_OS_build_user;			/* The user name that built the OS (offset) */

	/* Global system information
	 * ------------------------------------------------------------------------------------- */

	unsigned long	si_timer_frequency;		/* The (current) frequncy of the system timer in Hz */

	/* Global machine and hardware information
	 * ------------------------------------------------------------------------------------- */

	const unsigned long	si_machine_pagesize;		/* CPU's MMU page size (global) */
	const unsigned long	si_machine_cacheline;	/* CPU cacheline size (global) */
	const unsigned long	si_machine_CPU_KHz;		/* The average internal clock frequency of a CPU in KHz */
	const unsigned short	si_machine_NR_CPUs;		/* The # of CPUs available in the host system */
	/* The following members are not strings but rather offsets into a strings table
	 * that is located in the @sys_data area below. */
	const unsigned short	si_machine_vendor;		/* The vendor name of the CPU (offset) */
	const unsigned short	si_machine_model;			/* The CPU model string (offset) */

	/* System parameters and thread information
	 * ------------------------------------------------------------------------------------- */

	unsigned long	si_CPU;	/* The CPU the querying thread is executing on */
	unsigned long	si_TID;	/* The thread ID of the querying thread */

	/* User executable methods
	 * ------------------------------------------------------------------------------------- */

	long	(*const syscall_Get_Current_Time) (unsigned long long*);
	long	(*const syscall_Set_Current_Time) (unsigned long long);
	long	(*const syscall_fn1) (void);
	long	(*const syscall_fnN) (void);

	/* Other mutable variable-length information (strings, thread-specific details, etc.)
	 * ------------------------------------------------------------------------------------- */
	unsigned char si_data [];

} system_description_t;

typedef system_description_t __sys_per_thread_system_description_t;

/* -------------------------------------------------------------------------- */
extern system_description_t* __sys_global_system_description;
/* -------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t __sys_init_global_system_description (const system_configuration_t *const sysconfig);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline unsigned long __sys_os_version (void)
{
	return __sys_global_system_description->si_OS_version;
}

static inline const char* __sys_os_description (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_OS_description];
}

static inline const char* __sys_os_release_date (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_OS_release_date];
}

static inline const char* __sys_os_toolchain_string (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_OS_toolchain_string];
}

static inline const char* __sys_os_build_hostname (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_OS_build_hostname];
}

static inline const char* __sys_os_build_user (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_OS_build_user];
}

static inline const char* __sys_machine_vendor (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_machine_vendor];
}

static inline const char* __sys_machine_model (void)
{
	return (char *) &__sys_global_system_description->si_data[__sys_global_system_description->si_machine_model];
}

static inline unsigned int __sys_machine_pagesize (void)
{
	return __sys_global_system_description->si_machine_pagesize;
}

static inline unsigned int __sys_machine_cacheline (void)
{
	return __sys_global_system_description->si_machine_cacheline;
}

static inline unsigned long __sys_machine_cpu_frequency (void)
{
	return __sys_global_system_description->si_machine_CPU_KHz;
}

static inline unsigned int __sys_machine_nr_cpus (void)
{
	return __sys_global_system_description->si_machine_NR_CPUs;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_DESCRIPTION_H__ */
