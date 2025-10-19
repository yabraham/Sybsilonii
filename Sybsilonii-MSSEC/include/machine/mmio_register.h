
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mmio_register.h                                                                 **
 **  Description: Header file and a template (demonstrative) for defining the structure and the   **
 **               the layout of a memory-mapped register of an I/O periperhal device.             **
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
#if !defined ( __SYBSILONII_MACHINE_MMIO_REGISTER_H__ )
#define __SYBSILONII_MACHINE_MMIO_REGISTER_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <architecture/machine.h>

typedef volatile struct {

	struct control_and_status_t {
		unsigned char machine_state_register	[sizeof(long)];
		unsigned char device_configuration		[sizeof(long)];
		unsigned char device_control_register	[sizeof(long)];
		unsigned char device_status_register	[sizeof(long)];
	} control_and_status;

	const unsigned char _reserved1				[sizeof(long) * 4];

	struct bus_interface_t {
		unsigned char device_bus_ctrl				[sizeof(long) * 3];
		unsigned char device_bus_gating			[sizeof(long) * 3];
	} bus_interface;

	const unsigned char _reserved2				[sizeof(long) * 4];

	struct dma_t {
		unsigned char dma_control					[sizeof(long) * 3];
		unsigned char dma_configuration			[sizeof(long) * 3];
		unsigned char dma_status					[sizeof(long) * 3];
		unsigned char dma_memory_block1_addr	[sizeof(long) * 2];
		unsigned char dma_memory_block1_size	[sizeof(long)];
		unsigned char dma_memory_block2_addr	[sizeof(long) * 2];
		unsigned char dma_memory_block2_size	[sizeof(long)];
		unsigned char dma_memory_block3_addr	[sizeof(long) * 2];
		unsigned char dma_memory_block3_size	[sizeof(long)];
	} dma;

	const unsigned char _reserved3				[sizeof(long) * 2];

	struct interrupts_t {
		unsigned char interrupt_control_reg		[sizeof(long)];
		unsigned char interrupt_masking_reg		[sizeof(long)];
		unsigned char interrupt_status_reg		[sizeof(long)];
	} interrupts;

	const unsigned char _reserved4				[sizeof(long) * 2];

	struct clocks_t {
		unsigned char clocks_ctrl_register		[sizeof(long)];
		unsigned char pll_ctrl_register			[sizeof(long)];
		unsigned char _reserved3					[sizeof(long) * 2];
	} clocks;


} mmio_generic_io_register_layout_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_MACHINE_MMIO_REGISTER_H__ */
