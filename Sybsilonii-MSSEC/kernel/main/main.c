
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : kernel/main.c                                                                  **
 **  Description : Main entry point for the kernel after basic execution environment has been     **
 **                set up by the bootstrap code.                                                  **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <system/configuration.h>
#include <boot/kernel_bootstrap_parameters.h>
#include <architecture/system/Startup.h>
#include <memory-management/mm_init.h>
#include <memory-management/mm_virtual_page_allocator.h>
#include <memory-management/translation.h>
#include <memory-management/mm_percpu_memory.h>
#include <kernel/kernel_address_space.h>
#include <kernel/kernel_standard_memory_allocators.h>
#include <kernel/objects.h>
#include <kernel/kernel_symbols_table.h>
#include <kernel/interrupt.h>
#include <ksymbols.h>
#include <interrupt/interrupt-mapping.h>
#include <interrupt/interrupt-domain.h>
#include <system/parameters.h>
#include <system/resources.h>
#include <system/physmemzones.h>
#include <memory.h>
#include <thread.h>
#include <timer.h>
#include <classes/thread.h>
#include <classes/threads/kernel_thread_class.h>
#include <classes/threads/thread_classes.h>
#include <drivers.h>
#include <machine/interrupt_handling.h>
#include <utilities/alignment.h>
#include <boot/boot_print.h>
#include <init/kframeunwind_init.h>
#include <init/machine_init.h>
#include <init/cpus_init.h>
#include <locale/symbols.h>
#include <compiler.h>
#ifdef CONFIG_KERNEL_DEBUGGING
#	include <debugging.h>
#endif /* CONFIG_KERNEL_DEBUGGING */
#include <stacktrace.h>
#include <system/version.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

//static __interrupt_return_t dummy_irq_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);
static __interrupt_return_t irq10_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);
static __interrupt_return_t irq11_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                  _                                                          //
 //  |  The kernel runtime main function  |                                                         //
 //  V                                    V                                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

int noprint(const char*,...) { return 0; }

status_t timer_callback (const timeout_t* timeout, void* cookie);

volatile bool global_push_timers = false;

#if 0
static status_t kthread_main(void *context)
{
	register int a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7, h = 8, i = 9;
	volatile int j = 10, k = 11, l = 12, m = 13, n = 14;

	printf("%s(context=%p) called." __CONSOLE_ENDL, __func__, context);

#if 0
	__thread_switch_to(__sys_syskthread);
	__thread_switch_to(__sys_syskthread);
	__thread_switch_to(__sys_syskthread);
#endif

	for(;;) {
		printf("%s: a=%d, b=%d, c=%d, d=%d, e=%d, f=%d, g=%d, h=%d, i=%d, j=%d, k=%d, l=%d, m=%d, n=%d." __CONSOLE_ENDL, __sys_current_thread_name, a, b, c, d, e, f, g, h, i, j, k, l, m, n);
		a++;
		b++;
		c++;
		d++;
		e++;
		f++;
		g++;
		h++;
		i++;
		j++;
		k++;
		l++;
		m++;
		n++;
		if ( !((a == b-1) && (b == c-1)  && (c == d-1) && (d == e-1) && (e == f-1) && (f == g-1) && (g == h-1) && (h == i-1) && (i == j-1) && (j == k-1) && (k == l-1) && (l == m-1) && (m == n-1)) ) {
			__arch_x86_disable_interrupts();
			printf("%s: ERROR!!" __CONSOLE_ENDL, __func__);
			for(;;);
		}
//		__thread_switch_to(__sys_syskthread);
	}

	return SUCCESS;
}
#endif

volatile long wait_before_alloc = 0;
volatile long wait_before_release = 0;
volatile long wait_after_release = 0;

//volatile int buf222[1377] = { 1, 0, 133, 90 };

extern _Noreturn status_t
__kernel_Main (void* context)
{
	debug_printf_function_trace("context=%p", context);

	function_precondition ( __sys_current_cpu != NULL );
	function_precondition ( __sys_current_thread != NULL );
	function_precondition ( object_type_of(__sys_current_thread) == __class_KernelThread );

	printf("Hello from the kernel thread ‘%s’ (%p) (context=%p) on CPU %u (‘%s’) !" __CONSOLE_ENDL,
		thread_name(__sys_current_thread), __sys_current_thread, context, __sys_current_cpu_index, cpu_name(__sys_current_cpu));

	status_t status = __sys_Status_ERROR_General_Fault;

#if 0
	__cpu_enable_interrupts();
	printf("%s: Enabled interrupts.\n", __func__);
#else
	__cpu_disable_interrupts();
	printf("%s: Disabled interrupts.\n", __func__);
#endif

#if 0
	__sys_loglevel = BOOTLOG_LEVEL_DEBUG;
	__cpu_enable_interrupts();
	printf("%s: Enabled interrupts.\n", __func__);
#endif

//#define printf(str, ...) do {} while(0);

#if 0
//	int (*_printf) (const char*, ...) = noprint;
	int (*_printf) (const char*, ...) = printf;

	[[maybe_unused]] unsigned long int cnt = 0;

	puts(":::::::::::: DONE ::::::::::::::::::::::\n");

	for(;;) {

#if 0
		cnt++;
		if ( cnt >= 100000 ) {
			_printf = printf;
		}
#endif

		_printf("%s.\n", "PHYSPAGEALLOC");

		mm_physpage_t* p1 = NULL;
		mm_physpage_t* p2 = NULL;
		mm_physpage_t* p3 = NULL;
		mm_physpage_t* p4 = NULL;
		mm_physpage_t* p5 = NULL;
		mm_physpage_t* p6 = NULL;

#if 1
		while ( wait_before_alloc );

		if ( __sys_current_cpu_index & 2 ) {

			p1 = __physpage_allocate (__sys_mm_physmemzone_normal, 1);

			if ( p1 ) {
				if ( p1 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p1 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p1);
				}
				assert ( mm_page_is_valid(p1) );
				assert ( mm_page_block_level(p1) >= 0);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p1), mm_physpageblock_length(p1));
			} else {
				_printf("%s: cpu%d: no more blklevel 0 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

#if 1
			p2 = __physpage_allocate (__sys_mm_physmemzone_normal, 2);

			if ( p2 ) {
				if ( p2 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p2 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p2);
				}
				assert ( mm_page_is_valid(p2) );
				assert ( mm_page_block_level(p2) >= 1);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p2), mm_physpageblock_length(p2));
			} else {
				_printf("%s: cpu%d: no more blklevel 1 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p3 = __physpage_allocate (__sys_mm_physmemzone_normal, 3);

			if ( p3 ) {
				if ( p3 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p3 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p3);
				}
				assert ( mm_page_is_valid(p3) );
				assert ( mm_page_block_level(p3) >= 2);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p3), mm_physpageblock_length(p3));
			} else {
				_printf("%s: cpu%d: no more blklevel 2 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p4 = __physpage_allocate (__sys_mm_physmemzone_normal, 4);

			if ( p4 ) {
				if ( p4 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p4 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p4);
				}
				assert ( mm_page_is_valid(p4) );
				assert ( mm_page_block_level(p4) >= 2);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p4), mm_physpageblock_length(p4));
			} else {
				_printf("%s: cpu%d: no more blklevel 2 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p5 = __physpage_allocate (__sys_mm_physmemzone_normal, 8);

			if ( p5 ) {
				if ( p5 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p5 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p5);
				}
				assert ( mm_page_is_valid(p5) );
				assert ( mm_page_block_level(p5) >= 3);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p5), mm_physpageblock_length(p5));
			} else {
				_printf("%s: cpu%d: no more blklevel 3 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p6 = __physpage_allocate (__sys_mm_physmemzone_normal, 16);

			if ( p6 ) {
				if ( p6 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p6 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p6);
				}
				assert ( mm_page_is_valid(p6) );
				assert ( mm_page_block_level(p6) >= 4);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p6), mm_physpageblock_length(p6));
			} else {
				_printf("%s: cpu%d: no more blklevel 4 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

#endif

		} else {

			p6 = __physpage_allocate (__sys_mm_physmemzone_normal, 16);

			if ( p6 ) {
				if ( p6 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p6 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p6);
				}
				assert ( mm_page_is_valid(p6) );
				assert ( mm_page_block_level(p6) >= 4);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p6), mm_physpageblock_length(p6));
			} else {
				_printf("%s: cpu%d: no more blklevel 4 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p5 = __physpage_allocate (__sys_mm_physmemzone_normal, 8);

			if ( p5 ) {
				if ( p5 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p5 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p5);
				}
				assert ( mm_page_is_valid(p5) );
				assert ( mm_page_block_level(p5) >= 3);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p5), mm_physpageblock_length(p5));
			} else {
				_printf("%s: cpu%d: no more blklevel 3 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p4 = __physpage_allocate (__sys_mm_physmemzone_normal, 4);

			if ( p4 ) {
				if ( p4 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p4 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p4);
				}
				assert ( mm_page_is_valid(p4) );
				assert ( mm_page_block_level(p4) >= 2);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p4), mm_physpageblock_length(p4));
			} else {
				_printf("%s: cpu%d: no more blklevel 2 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p3 = __physpage_allocate (__sys_mm_physmemzone_normal, 3);

			if ( p3 ) {
				if ( p3 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p3 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p3);
				}
				assert ( mm_page_is_valid(p3) );
				assert ( mm_page_block_level(p3) >= 2);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p3), mm_physpageblock_length(p3));
			} else {
				_printf("%s: cpu%d: no more blklevel 2 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p2 = __physpage_allocate (__sys_mm_physmemzone_normal, 2);

			if ( p2 ) {
				if ( p2 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p2 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p2);
				}
				assert ( mm_page_is_valid(p2) );
				assert ( mm_page_block_level(p2) >= 1);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p2), mm_physpageblock_length(p2));
			} else {
				_printf("%s: cpu%d: no more blklevel 1 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}

			p1 = __physpage_allocate (__sys_mm_physmemzone_normal, 1);

			if ( p1 ) {
				if ( p1 < &__sys_mm_physmemzone_normal->page_descriptors[0] || &__sys_mm_physmemzone_normal->page_descriptors[__sys_mm_physmemzone_normal->nr_pages - 1] < p1 ) {
					_printf("ERR allocating pg=%p" __CONSOLE_ENDL, p1);
				}
				assert ( mm_page_is_valid(p1) );
				assert ( mm_page_block_level(p1) >= 0);
				_printf("c%d:a%lu#%u." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p1), mm_physpageblock_length(p1));
			} else {
				_printf("%s: cpu%d: no more blklevel 0 pages left." __CONSOLE_ENDL, __func__, __sys_current_cpu_index);
			}
		}

#if 0
	static mm_physpage_t* parray[40000];
	static unsigned int psize = 0;

	if (p1) parray[psize++] = p1;
#if 1
	if (p2) parray[psize++] = p2;
	if (p3) parray[psize++] = p3;
	if (p4) parray[psize++] = p4;
	if (p5) parray[psize++] = p5;
	if (p6) parray[psize++] = p6;
#endif

	assert (psize < array_capacity(parray));

		if ( p1 == NULL ) {
			for ( unsigned int i = 0; i < psize; ++i ) {
				printf("%c:%d:f:%lu.\n", __sys_current_cpu_index, mm_physpage_ppn(parray[i]));
				__physpage_free(parray[i]);
			}
			psize = 0;
		}
#else
		while ( wait_before_release );

		if ( p1 ) { _printf("c%d:f:%lu." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p1)); __physpage_free(p1); }
#if 1
		if ( p2 ) { _printf("c%d:f:%lu." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p2)); __physpage_free(p2); }
		if ( p3 ) { _printf("c%d:f:%lu." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p3)); __physpage_free(p3); }
		if ( p4 ) { _printf("c%d:f:%lu." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p4)); __physpage_free(p4); }
		if ( p5 ) { _printf("c%d:f:%lu." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p5)); __physpage_free(p5); }
		if ( p6 ) { _printf("c%d:f:%lu." __CONSOLE_ENDL, __sys_current_cpu_index, mm_physpage_ppn(p6)); __physpage_free(p6); }

		while ( wait_after_release );
#endif
#endif
#endif

#if 0
		size_t nr_sets = 1 << __sys_current_cpu_index;
		mm_physpage_pageset_t pgset;
		if ( likely ( __physpage_allocate_pageblkset(__sys_mm_physmemzone_normal, nr_pages, nr_sets, &pgset) != NULL ) ) {
//			__physpage_free_pageset (&pgset);
		}
#endif

//		printf("cpu%d: allocated %d pages at %p." __CONSOLE_ENDL, __sys_current_cpu_index, nr_pages, p);

	}
#endif

#if 0
	mm_virtpage_t* p1, *p2, *p3, *p4;

	for (;;) {

		p1 = __virtpage_allocate_aligned(__sys_kernel_addrspace, 16, 1);
		if (!_isError(p1)) printf("c%d:a%d.\n", __sys_current_cpu_index, mm_virtpage_block_level(p1));
		else printf("%s: could not allocate virtpage of %'lu pages: %s !\n", __func__, 16, _error_description(p1));

		p2 = __virtpage_allocate_aligned(__sys_kernel_addrspace, 128, 1);
		if (!_isError(p2)) printf("c%d:a%d.\n", __sys_current_cpu_index, mm_virtpage_block_level(p2));
		else printf("%s: could not allocate virtpage of %'lu pages: %s !\n", __func__, 128, _error_description(p2));

		p3 = __virtpage_allocate_aligned(__sys_kernel_addrspace, 256, 1);
		if (!_isError(p3)) printf("c%d:a%d.\n", __sys_current_cpu_index, mm_virtpage_block_level(p3));
		else printf("%s: could not allocate virtpage of %'lu pages: %s !\n", __func__, 256, _error_description(p3));

		p4 = __virtpage_allocate_aligned(__sys_kernel_addrspace, 512, 1);
		if (!_isError(p4)) printf("c%d:a%d.\n", __sys_current_cpu_index, mm_virtpage_block_level(p4));
		else printf("%s: could not allocate virtpage of %'lu pages: %s !\n", __func__, 512, _error_description(p4));

		if ( p1 ) { __virtpage_free(p1); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, mm_virtpage_block_level(p1)); }
		if ( p2 ) { __virtpage_free(p2); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, mm_virtpage_block_level(p2)); }
		if ( p3 ) { __virtpage_free(p3); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, mm_virtpage_block_level(p3)); }
		if ( p4 ) { __virtpage_free(p4); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, mm_virtpage_block_level(p4)); }

	}
#endif

#if 0
	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x1000), 16, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x1000, 16, _error_description(p));
	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x300000), 128, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x300000, 128, _error_description(p));
	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x1500), 256, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: *allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x1500, 256, _error_description(p));
	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x2000), 512, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x2000, 512, _error_description(p));
	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0xFF0000), 4 * 1024, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0xFF0000, 4 * 1024, _error_description(p));

	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x1800000), 64, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x180000, 64, _error_description(p));

	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x18000000), 64, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x1800000, 64, _error_description(p));

	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0x18041000), 1, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0x18041000, 1, _error_description(p));

	s = p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0xFC0000), 48, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0xFC0000, 48, _error_description(p));

	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0xFC0000), 47, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0xFC0000, 47, _error_description(p));

	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0xFC0000), 1, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0xFC0000, 1, _error_description(p));

	if ( !_isError(s) ) {
		printf("%s: freeing the virtual page %p... \n", __func__, (void*)0xFC0000);
		__virtpage_free(s);
//		virtpage_free(__sys_kernel_addrspace, (void*)0xFC0000);
	}

	p = __virtpage_allocate_at(__sys_kernel_addrspace, mm_vpn_of_virtaddr(0xFC0000), 1, -1, __sys_mm_physmemzone_normal, __mm_page_default_permissions, __mm_page_default_attributes);
	if (!_isError(p)) printf("%s: allocated virtpage at %p: (virtaddr=0x%lx,vpn=%lu,size=%'ZHu).\n", __func__, p, mm_virtpage_virtual_address(p), mm_virtpage_vpn(p), mm_virtpage_size(p));
	else printf("%s: could not allocate virtpage at 0x%lx of %'lu pages: %s !\n", __func__, 0xFC0000, 1, _error_description(p));
#endif

#if 0
	for (;;) {
		void* kmemtab[100] = { NULL };
		unsigned int kmem_idx = 0;

		for ( unsigned int i = 0; i < array_capacity(kmemtab); ++i ) {
			size_t size = (i + 1) * 4;
			long* p = kmemallocate(size);
			if (p) {
				printf("cpu%u: Allocated %zu bytes of kmem memory at %p.\n", __sys_current_cpu_index, size, p);
				kmemtab[kmem_idx++] = p;
			} else {
				printf("cpu%u: ERROR: Failed to allocate %zu kmem memory.\n", __sys_current_cpu_index, size);
			}
		}

		for ( unsigned int i = 0; i < kmem_idx; ++i ) {
			assert (kmemtab[i] != NULL);
			void* p = kmemtab[i];
			kmemfree(kmemtab[i]);
			kmemtab[i] = NULL;
			printf("cpu%u: Freed kmem memory at %p.\n", __sys_current_cpu_index, p);
		}
	}
#endif



#if 0
	const int sizestab[] = { 1, 2, 4, 9, 70, 130, 850, 1770, 3000, 4000 };
	void* ptrs[array_capacity(sizestab)];

	for (;;) {
		for ( unsigned int i = 0; i < array_capacity(sizestab); ++i ) {
			void* p = ptrs[i] = kmemallocate(sizestab[i]);
			if (p != NULL) {
				printf("%s: cpu%d: allocated %zu bytes at %p..." __CONSOLE_ENDL, __func__, __sys_current_cpu_index, sizestab[i], p);
			} else {
				printf("%s: cpu%d: could not allocate %zu bytes: out of free space." __CONSOLE_ENDL, __func__, __sys_current_cpu_index, sizestab[i]);
			}
		}
#if 1
		for ( unsigned int i = 0; i < array_capacity(sizestab); ++i ) {
			kmemfree(ptrs[i]);
			printf("%s: cpu%d: freed %zu bytes at %p." __CONSOLE_ENDL, __func__, __sys_current_cpu_index, sizestab[i], ptrs[i]);
		}
#endif
	}
#endif

#if 0
	puts("Checking atomic_exchange primitive... \n");

	long var1 = 0x13aa;
	long var2 = 0x3155;

	assert ( var1 == 0x13aa );
	assert ( var2 == 0x3155 );

	atomic_exchange(&var1, &var2);

	assert ( var1 == 0x3155 );
	assert ( var2 == 0x13aa );

	puts("Checking atomic_pointers_exchange primitive... \n");

	long* ptr1 = &var1;
	long* ptr2 = &var2;

	assert ( ptr1 == &var1 );
	assert ( ptr2 == &var2 );

	atomic_pointers_exchange(&ptr1, &ptr2);

	assert ( ptr1 == &var2 );
	assert ( ptr2 == &var1 );
#endif

#if 0
	void* p1 = NULL;
	void* p2 = NULL;
	void* p3 = NULL;
	void* p4 = NULL;
	void* p5 = NULL;
	void* p6 = NULL;
	void* p7 = NULL;

	for (;;) {

		puts("KMEMALLOCATE.\n");

		p1 = NULL;
		p2 = NULL;
		p3 = NULL;
		p4 = NULL;
		p5 = NULL;
		p6 = NULL;
		p7 = NULL;

		if ( __sys_current_cpu_index & 2 ) {

			p1 = kmemallocate(16);
			if (!_isError(p1)) printf("c%d:a%d.\n", __sys_current_cpu_index, 16);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 16);

#if 1
			p2 = kmemallocate(128);
			if (!_isError(p2)) printf("c%d:a%d.\n", __sys_current_cpu_index, 128);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 128);

			p3 = kmemallocate(256);
			if (!_isError(p3)) printf("c%d:a%d.\n", __sys_current_cpu_index, 256);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 256);

			p4 = kmemallocate(512);
			if (!_isError(p4)) printf("c%d:a%d.\n", __sys_current_cpu_index, 512);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 512);

			p5 = kmemallocate(700);
			if (!_isError(p5)) printf("c%d:a%d.\n", __sys_current_cpu_index, 700);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 700);

			p6 = kmemallocate(800);
			if (!_isError(p6)) printf("c%d:a%d.\n", __sys_current_cpu_index, 800);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 800);

			p7 = kmemallocate(1010);
			if (!_isError(p7)) printf("c%d:a%d.\n", __sys_current_cpu_index, 1010);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 1010);

	} else {

			p7 = kmemallocate(1010);
			if (!_isError(p7)) printf("c%d:a%d.\n", __sys_current_cpu_index, 1010);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 1010);

			p6 = kmemallocate(800);
			if (!_isError(p6)) printf("c%d:a%d.\n", __sys_current_cpu_index, 800);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 800);

			p5 = kmemallocate(700);
			if (!_isError(p5)) printf("c%d:a%d.\n", __sys_current_cpu_index, 700);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 700);

			p4 = kmemallocate(512);
			if (!_isError(p4)) printf("c%d:a%d.\n", __sys_current_cpu_index, 512);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 512);

			p3 = kmemallocate(256);
			if (!_isError(p3)) printf("c%d:a%d.\n", __sys_current_cpu_index, 256);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 256);

			p2 = kmemallocate(128);
			if (!_isError(p2)) printf("c%d:a%d.\n", __sys_current_cpu_index, 128);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 128);

			p1 = kmemallocate(16);
			if (!_isError(p1)) printf("c%d:a%d.\n", __sys_current_cpu_index, 16);
			else printf("%s: could not allocate kmemblock of %'lu bytes !\n", __func__, 16);
#endif

	}

#if 1
		if ( p1 ) { kmemfree(p1); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 16); }
#if 1
		if ( p2 ) { kmemfree(p2); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 128); }
		if ( p3 ) { kmemfree(p3); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 256); }
		if ( p4 ) { kmemfree(p4); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 512); }
		if ( p5 ) { kmemfree(p5); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 700); }
		if ( p6 ) { kmemfree(p6); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 800); }
		if ( p7 ) { kmemfree(p7); printf("c%d:f%d." __CONSOLE_ENDL, __sys_current_cpu_index, 1010); }
#endif
#endif

	}
#endif

#if 0
	interrupt_domain_t* intr_domain = interrupt_domain_allocate("Interrupt-Domain_0", __sys_kmem, __sys_machine, NULL);

	if ( likely ( _isValid(intr_domain) ) ) {
		printf("%s: SUCCESS: Allocated the interrupt domain ‘%s’ at %p.\n", __func__, object_name(intr_domain), intr_domain);
		printf("%s: name of map is %s.\n", __func__, object_name(&intr_domain->irqdom_interrupt_mapping));
		hwirq_num_t hwirq = 10;
		irqnum_t irq = 200;
		status = interrupt_mapping_create_mapping(&intr_domain->irqdom_interrupt_mapping, irq, hwirq, NULL);
		printf("%s: Adding interrupt mapping entry, status is %s.\n", __func__, _error_description(status));
#if 1
		status = interrupt_mapping_delete_mapping(&intr_domain->irqdom_interrupt_mapping, 150);
		printf("%s: Removed interrupt mapping entry %lu, status is %s.\n", __func__, 150, _error_description(status));
		status = interrupt_mapping_delete_mapping(&intr_domain->irqdom_interrupt_mapping, lirq);
		printf("%s: Removed interrupt mapping entry %lu, status is %s.\n", __func__, lirq, _error_description(status));
#else
		deinit(&intr_domain->interrupt_mapping);
#endif
	}
	else
		printf("%s: ERROR: Could not allocate interrupt domain.\n", __func__, _error_description(status));
#endif

#if 0
	status = __intr_register_interrupt_simple(36, IRQ_Type_LevelHigh_Sensitive, "DummyIRQ",
															dummy_irq_handler, (void*)0x123400AB90);
#endif

#undef TEST_TIMER_QUEUE_NO_ISR

#if 1
#if !defined TEST_TIMER_QUEUE_NO_ISR
	__cpu_enable_interrupts();
	printf("%s: cpu%d: Enabled interrupts.\n", __func__, __sys_current_cpu_index);
#else
	__cpu_disable_interrupts();
	printf("%s: cpu%d: Disabled interrupts.\n", __func__, __sys_current_cpu_index);
#endif

	timer_handle_t timer1, timer2, timer3, timer4, timer5, timer6, timer7;
	timer_handle_t timer8, timer9, timer10, timer11, timer12, timer13, timer14, timer15, timer16, timer17;
	timeout_specifier_t timeout_spec;

	timer_expiration_attributes_t attribs = __TMOUTX_DEFAULT_ATTRIBUTES;
	timer_expiration_attributes_t attribs2 = __TMOUTX_DEFAULT_ATTRIBUTES;

#if !defined TEST_TIMER_QUEUE_NO_ISR
	attribs2.interval_usec = 1'000;	/* 1ms */
#else
	attribs2.interval_usec = 1;
#	define __SIM_TIMER_INTERVAL_NS 1000	/* 1usec */
#endif

#if 0
	for (;;) {
#endif

#if 1
	char timeout_string[64];

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 5, 0, 0, 0);

	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer1, &timeout_spec, attribs2, timer_callback, (void*)0x1113);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, _error_description(status));
#endif

#if 1
	__timeout_specifier_init(&timeout_spec, 0, 0, 1, 15, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer2, &timeout_spec, attribs, timer_callback, (void*)0x4421);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 2, 15, 3, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer3, &timeout_spec, attribs, timer_callback, (void*)0x7777);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 3, 15, 0, 10, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer4, &timeout_spec, attribs, timer_callback, (void*)0x8888);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

#if 1
	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 30, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer5, &timeout_spec, attribs, timer_callback, (void*)0x1010);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 1, 45, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer6, &timeout_spec, attribs, timer_callback, (void*)0x5562);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 4, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer7, &timeout_spec, attribs, timer_callback, (void*)0x8886);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

#if 1
	__timeout_specifier_init(&timeout_spec, 0, 0, 2, 17, 20, 10, 10);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer8, &timeout_spec, attribs, timer_callback, (void*)0x0017);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 3, 18, 8, 4, 2);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)), __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer9, &timeout_spec, attribs, timer_callback, (void*)0x0018);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 19, 20, 5, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer10, &timeout_spec, attribs, timer_callback, (void*)0x0019);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 20, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer11, &timeout_spec, attribs, timer_callback, (void*)0x0020);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 21, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer12, &timeout_spec, attribs, timer_callback, (void*)0x0021);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 22, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer13, &timeout_spec, attribs, timer_callback, (void*)0x0022);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 23, 0, 0, 0);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer14, &timeout_spec, attribs, timer_callback, (void*)0x0023);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 0, 0, 0, 600);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer15, &timeout_spec, attribs, timer_callback, (void*)0x0023);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 0, 0, 100, 800);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer16, &timeout_spec, attribs, timer_callback, (void*)0x0023);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));

	__timeout_specifier_init(&timeout_spec, 0, 0, 0, 0, 20, 200, 900);
	printf("%s: cpu%d: Adding timer %s...\n", __func__, __sys_current_cpu_index, __timeout_specifier_format_to_string(timeout_spec, timeout_string, sizeof(timeout_string)));
	status = add_timer (&timer17, &timeout_spec, attribs, timer_callback, (void*)0x0023);
	if ( status != SUCCESS )
		printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, __sys_current_cpu_index, _error_description(status));
#endif

#if 1
	[[maybe_unused]] char timeout_str[48];
	printf("%s: cpu%d: Canceled timer %s...\n", __func__, __sys_current_cpu_index, __timeout_format_to_string(__timer_handle_timeout(timer5), timeout_str, sizeof(timeout_str)));
	cancel_timer(timer5);
#endif
#endif

#endif

#if 0
	}	/* for (;;) */
#endif

#endif

#if 1
	void* ctx1 = (void*) 0x1234;
	void* ctx2 = (void*) 0xFEDC;

	__intr_register_interrupt_simple(10, IRQ_Type_LevelHigh_Sensitive, "IRQ_10", irq10_handler, ctx1);
	__intr_register_interrupt_simple(34, IRQ_Type_LevelHigh_Sensitive, "IRQ_34", irq11_handler, ctx2);
	__intr_register_interrupt_simple(10, IRQ_Type_LevelHigh_Sensitive, "IRQ_11", irq10_handler, ctx1);
#endif

	printf("%s: -------------------- CUT ----------------------------\n", __func__);

#if !defined TEST_TIMER_QUEUE_NO_ISR

	for(;;);

	extern userland_thread_t *const g_uthread;
	assert(g_uthread != NULL);
	__thread_switch_to(g_uthread);
#else
	for ( unsigned long long now = 0; now < ~0ull; now += __SIM_TIMER_INTERVAL_NS ) {
		const timeout_t timeout = __TIMEOUT_INIT(now);
		/* Process the system timer queues and execute the handlers of expired timers. */
		timer_queue_process_timers(__sys_current_cpu->timers_queues[__CPU_TMQ_REGULAR_TIMERS_Q], timeout, timeout, __TIME_INIT(now));
	}
#endif

#if 0
	timer_handle_t timer_iter;
	for (;;) {
//		if ( atomic_compare_exchange(&global_push_timers, true, false) ) {
		if ( global_push_timers == true ) {
			for(unsigned long i = 0; i < 5; ++i) {
				__timeout_specifier_init(&timeout_spec, 0, 0, 0, 1, 0, 0, 0);
				status = add_timer (&timer_iter, &timeout_spec, attribs, timer_callback, (void*)0x12345678);
				if ( status != SUCCESS )
					printf("\n%s: cpu%d: ERROR: COULD NOT ADD TIMER: %s.\n", __func__, _error_description(status));
				else printf("pushed timer.\n");
			}
			global_push_timers = false;
			puts("...\n");
		}
	}
#endif

#if 0
	for(;;) {
		printf("%s: context=0x%lx.\n", __func__, context);
	}
#endif

#if 0
	mm_program_memory_segment_t *text_memseg = mm_program_memory_segment_allocate(__sys_mm_physmemzone_normal, __sys_kmem, __sys_kernel_addrspace,
																											".text", /*virtbase*/__to_compound_virtaddr(/*0x13d7000*/ 0x180000), 1000, PAGE_SIZE);

	if ( _isValid(text_memseg) )
		printf("Allocated a %s of %lu bytes aligned at %lu bytes boundary at %p (backed by memory at virtaddr %p) for the address space ‘%s’ (%p)." __CONSOLE_ENDL,
			mm_memory_segment_typename(text_memseg), mm_memory_segment_size(text_memseg), mm_memory_segment_alignment(text_memseg),
			text_memseg, mm_prog_segment_virt_base_addr(text_memseg), mm_addrspace_name(mm_prog_segment_addrspace(text_memseg)), mm_prog_segment_addrspace(text_memseg));
	else
		printf("Failed to allocate a memory segment - %s" __CONSOLE_ENDL, _error_description(_status_of_Error(text_memseg)));
#endif

#if 0
	status = mm_map_objfmt_elf_object(elfobj, __sys_kernel_addrspace);

	if ( status != SUCCESS )
		printf("ERROR: Problem in mapping ELF object: %s" __CONSOLE_ENDL, _error_description(elfobj));
	else
		printf("Drivers ELF object mapping is OKAY!" __CONSOLE_ENDL);
#endif

#if 0
	kernel_thread_t *const kernel_thread =
		create_kernel_thread("kernel_thread", kthread_main, (void*)0xab12c, Thread_Priority_Low);

	if ( unlikely ( kernel_thread == NULL || _isError(kernel_thread) ) ) {
		printf("error: cannot spawn a kernel thread: %s." __CONSOLE_ENDL, _error_description(_status_of_Error(kernel_thread)));
		for(;;);
	}

	scheduler_enqueue_thread(kernel_thread);

	__cpu_enable_interrupts();

#if 0
	__thread_switch_to(kernel_thread);
	__thread_switch_to(kernel_thread);
	__thread_switch_to(kernel_thread);
	__thread_switch_to(kernel_thread);

	puts("End of thread initial loop.\n");
	for(;;)
		__thread_switch_to(kernel_thread);
#endif
#endif

	for(;;);
}

status_t timer_callback (const timeout_t* timeout, void* cookie)
{
	[[maybe_unused]] char timeout_str[48];
	printf("%s: cpu%d: called with (timeout=%s,cookie=0x%lx).\n", __func__, __sys_current_cpu_index,
		__timeout_format_to_string(*timeout, timeout_str, sizeof(timeout_str)), cookie);
	* (volatile uint32_t *) 0xffe00300 = 0x22;
//	if ( atomic_compare_exchange(&global_push_timers, false, true) ) puts("Successfully set to true.\n");
	if ( global_push_timers == false ) global_push_timers = true;
	return SUCCESS;
}

#if 0
static __interrupt_return_t dummy_irq_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	printf("%s: interrupt=%p, ctx=%p, argument=0x%lx.\n", __func__, interrupt, ctx, argument);
	return __intret_Interrupt_HANDLED_Successfully;
}
#endif

static __interrupt_return_t
irq10_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	printf("%s: cpu%d: interrupt=%p, ctx=%p, argument=%p.\n", __func__, __sys_current_cpu_index, interrupt, ctx, argument);
	return __intret_Interrupt_HANDLED_Successfully;
}

static __interrupt_return_t
irq11_handler (interrupt_t* interrupt, const interrupt_context_t* ctx, void* argument)
{
	printf("%s: cpu%d: interrupt=%p, ctx=%p, argument=%p.\n", __func__, __sys_current_cpu_index, interrupt, ctx, argument);
	return __intret_Interrupt_HANDLED_Successfully;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
