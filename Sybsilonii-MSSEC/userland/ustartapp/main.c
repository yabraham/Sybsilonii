
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : userland/ustartapp.c                                                           **
 **  Description : The main userland startup program.                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The __kernel_Start function establishes the kernel run-time environment and brings up the    **
 **  system: Initializing the architectural operating environment, configuring and bringing up    **
 **  the host processors, setting up the kernel address space, initializing the kernel OS data    **
 **  structures, system objects and low-level kernel subsystems, setting up the interrupt hardwa- **
 **  re and handling functionality, initializing the system timer, loading device and bus drivers **
 **  and perform peripheral devices enumeration, configuration and initialization and finally st- **
 **  arts up the user interfaces.                                                                 **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include <stddef.h>
#include <sys/syscall.h>
#include <malloc.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                    _                                                        //
 //  |  The userland startup program entry  |                                                       //
 //  V                                      V                                                       //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct param1 {
	unsigned long a;
	unsigned long b;
} param1_t;

typedef struct param2 {
	unsigned long a;
	unsigned long b;
	unsigned long c;
} param2_t;

typedef struct param3 {
	unsigned long a;
	unsigned long b;
	unsigned long c;
	unsigned long d;
} param3_t;

int
main (int argc, char ** argv)
{
#if 0
	syscall(0, 0, 0, 0, argc, argv);
	syscall(1, (long) argc, (long) argv, 0);
#endif
#if 0
	*(volatile long*) 0x70 = 0x8801;
#endif
#if 1
	param1_t param1 = { 0x123456789ABCDEF9, 0x1111111122222222, };
	param2_t param2 = { 0x123456789ABCDEF8, 0x1111111122222225, 0x09090909090909090 };
	param3_t param3 = { 0x123456789ABCDEF7, 0x1111111122222227, 0x3333333333333337, 0x4444444444444444 };

	syscall(92, param1, param2);
	syscall(93, param1, param2, param3);
//	syscall(3, (long) prfmt, (long) __func__, (long) __LINE__, 0x3333333333333337, 0x4444444444444444, 0x09090909090909090, 0xB, 0xC, 0xD, 0xE, 0xF, 0x77777777);

#if 0
	for(;;) {
		syscall(92, param1, param2);
		syscall(93, param1, param2, param3);
	}
#endif
#endif
#if 0
	extern int printf(const char*,...);
	printf("argc is %d and argv is %p.\n" , argc, argv);
	unsigned long size = 100;
	void* p = malloc(size);
	extern int printf(const char*,...);
	printf("Allocated %zu bytes from kernel at %p.\n" , size, p);
//	printf("Hello from the driver thread ‘%s’ (%p) on CPU %u (‘%s’) !\n",
//		thread_name(__sys_current_thread), __sys_current_thread, __sys_current_cpu_index, cpu_name(__sys_current_cpu));
#endif
#if 0
	syscall(2, 0x123456789ABCDEF1, 0x1111111122222222, 0x3333333333333333, argc, argv);
	param1_t param1 = { 0x123456789ABCDEF9, 0x1111111122222222 };
	param2_t param2 = { 0x123456789ABCDEF8, 0x1111111122222228, 0x3333333333333338 };
	param3_t param3 = { 0x123456789ABCDEF7, 0x1111111122222227, 0x3333333333333337, 0x4444444444444444 };
	syscall(3, 0, 1, 2, param1);
	syscall(4, 0, 1, 2, param2, argc);
	syscall(5, 0x123456789ABCDEF8, 0x1111111122222228, 0x3333333333333338, 0x4444444444444444, argc);
	syscall(6, param3);
	syscall(7, 0x123456789ABCDEF8, 0x1111111122222228, 0x3333333333333338, param1, argc);
	syscall(8, param1, param2, argc);
#if 1
	for(int fno = 9;; ++fno)
		syscall(fno, param1, param2, param3, argc, argv);
#endif

#else
	for(;;);
#endif
	return 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
