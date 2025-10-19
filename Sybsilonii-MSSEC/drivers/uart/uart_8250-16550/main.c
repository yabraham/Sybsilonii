
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  File name   : copyright.c                                                                    **
 **  Description : Default kernel module's copyright string.                                      **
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
#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii loadable kernel device driver (KDRV) and should NOT be compiled as any other type.
#endif

#include <kdriver.h>
#include <device-tree/libfdt.h>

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

typedef void (*func_t) (void);

extern status_t
uart_8250_16550_kdriver_main (void* context)
{
#if 1
	param1_t param1 = { 0x123456789ABCDEF9, 0x1111111122222222, };
	param2_t param2 = { 0x123456789ABCDEF8, 0x1111111122222225, 0x09090909090909090 };
	param3_t param3 = { 0x123456789ABCDEF7, 0x1111111122222227, 0x3333333333333337, 0x4444444444444444 };

	const char* prfmt = "Hello from driver's function '%s' line %d: param1=0x%lx, param2=0x%lx, param3=0x%lx, param4=0x%lx\n";

//	drivercall(13, param1, param2);
//	drivercall(17, param1, param2, param3);

#if 1
	char buffer[255];
	strncpy(buffer, prfmt, sizeof(buffer));
//	snprintf(buffer, sizeof(buffer), prfmt, __func__, __LINE__, 0x3333333333333337, 0x4444444444444444, 0x09090909090909090, 0xB, 0xC, 0xD, 0xE, 0xF, 0x77777777);
	for ( int i = 0; i < 7; ++i ) {
		drivercall(3, prfmt);
//		for ( unsigned long long i = 0; i < 1000000; ++i )
//			buffer[i % 255] = 'a';
	}
#endif

//	uint8_t buffer[16];
//	fdt_dump_blob(0x16ae000, 16384);

//	mmio_read((void*)0x168b000, buffer, sizeof(buffer));
//	mmio_write((void*)0x168b000, buffer, sizeof(buffer));

//	mmio_read((void*)0x1561000, buffer, sizeof(buffer));	/* data */
//	mmio_read((void*)0x12ad000, buffer, sizeof(buffer));	/* data */
//	mmio_read((void*)0x1282000, buffer, sizeof(buffer));	/* data */

//	mmio_read((void*)0x120e000, buffer, sizeof(buffer));	/* text */
//	mmio_read((void*)0x136e000, buffer, sizeof(buffer));	/* text */
//	mmio_read((void*)0x1207260, buffer, sizeof(buffer));	/* text */
//	mmio_read((void*)0x120d000, buffer, sizeof(buffer));	/* text */
//	mmio_read((void*)0x120ba40, buffer, sizeof(buffer));	/* text */

//	mmio_write((void*)0x1561000, buffer, sizeof(buffer));	/* data */
//	mmio_write((void*)0x12ad000, buffer, sizeof(buffer));	/* data */
//	mmio_write((void*)0x1282000, buffer, sizeof(buffer));	/* data */
//	mmio_write((void*)0x1281000, buffer, sizeof(buffer));	/* data */

//	mmio_write((void*)0x120e000, buffer, sizeof(buffer));	/* text */
//	mmio_write((void*)0x136e000, buffer, sizeof(buffer));	/* text */
//	mmio_write((void*)0x1207260, buffer, sizeof(buffer));	/* text */
//	mmio_write((void*)0x120d000, buffer, sizeof(buffer));	/* text */
//	mmio_write((void*)0x120ba40, buffer, sizeof(buffer));	/* text */

#if 0
	func_t func = (func_t) 0x1561000;	/* data */
	func();
#endif

#if 0
	func_t func = (func_t) 0x12ad000;	/* data */
	func();
#endif

#if 0
	func_t func = (func_t) 0x136e000;	/* data */
	func();
#endif

#if 0
	func_t func = (func_t) 0x1281000;	/* .lib.text */
	func();
#endif

#if 0
	func_t func = (func_t) 0x120e000;	/* text */
	func();
#endif

#if 0
	func_t func = (func_t) 0x1207260;	/* text */
	func();
#endif

#if 0
	func_t func = (func_t) 0x120d000;	/* text */
	func();
#endif

#if 0
	func_t func = (func_t) 0x120ba40;	/* text */
	func();
#endif

#endif
	for(;;);
	return SUCCESS;
}

extern status_t
uart_8250_16550_kdriver_unload (const void* params)
{
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
