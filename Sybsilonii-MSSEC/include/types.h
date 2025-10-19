
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    types.h                                                                         **
 **  Description: Header file for including all Sybsilonii-defined types and abstract classes.    **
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

#if !defined ( __SYBSILONII_TYPES_H__ )
#define __SYBSILONII_TYPES_H__ __FILE__

#include <architecture.h>
#include <architecture/types.h>
#include <types/null.h>
#include <types/size.h>
#include <types/boolean.h>
#include <types/byte.h>
#include <types/string.h>
#include <types/time.h>
#include <types/timeout.h>
#include <types/frequency.h>
#include <types/tagged_pointer.h>
#include <types/tid.h>
#include <types/wchar.h>
#include <types/uuid.h>
#include <standards.h>
#include <vectorization/vector_types.h>
#include <compiler/optimizations.h>
#include <check_types.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef unsigned long			offset_t;
typedef unsigned long long		xoffset_t;
typedef unsigned long			uintptr_t;
typedef long 						ptrdiff_t;
typedef long long					xptrdiff_t;

typedef unsigned char			uchar;
typedef unsigned int				uint;
typedef unsigned long			ulong;
typedef unsigned long long		ullong;
typedef long long					llong;
typedef unsigned short			ushort;
typedef unsigned long			wint_t;

typedef long						idx_t;
typedef long						sidx_t;
typedef long long					xidx_t;	/* extended */
typedef unsigned long			uidx_t;
typedef unsigned long long		uxidx_t;	/* extended */
typedef unsigned short			cpuidx_t;
typedef unsigned short			irq_level_t;

/* Plain C char-based strings */
typedef char* 						string;
typedef const char*				const_string;
/* Unicode strings */
typedef unsigned int* 			unicode_string;
typedef const unsigned int*	const_unicode_string;

typedef unsigned long			virt_addr_t;				/* virtual address (CPU, post-MMU-translation) */
typedef unsigned long			mmio_virt_addr_t;			/* virtual address of MMIO address */

typedef union compound_virtual_address {
	void				*	pointer;
	const void		*	pointer_const;
	unsigned long		address;
} compound_virtual_address_t;

#define __to_compound_virtaddr(_addr)		((compound_virtual_address_t){ .address = (_addr)})
#define __from_compound_virtaddr_to_pointer(_addr)	((_addr).pointer)
#define __from_compound_virtaddr_to_address(_addr)	((_addr).address)

#if defined(CONFIG_SYSTEM_PHYSICAL_ADDR_64BIT)
typedef uint64_t			physical_address_t;		/* 64-bit physical address (pre-MMU-translation) */
#elif defined(CONFIG_SYSTEM_PHYSICAL_ADDR_32BIT)
typedef uint32_t			physical_address_t;		/* 32-bit physical address (pre-MMU-translation) */
#else
typedef unsigned long	physical_address_t;		/* physical address (pre-MMU-translation) */
#endif /* CONFIG_SYSTEM_PHYSICAL_ADDR_64BIT */

typedef physical_address_t	phys_addr_t;			/* physical address (shorthand) */
typedef unsigned long long	physical_xaddr_t;		/* extended physical address (pre-MMU-translation) */
typedef physical_xaddr_t	phys_xaddr_t;			/* extended physical address (shorthand) */

typedef union compound_physical_address {
	physical_address_t address;
} compound_physical_address_t;

#define __to_compound_physaddr(_addr)		((compound_physical_address_t){ .address = (_addr)})
#define __from_compound_physaddr_to_pointer(_addr)	((_addr).pointer)
#define __from_compound_physaddr_to_address(_addr)	((_addr).address)

#if defined(CONFIG_SYSTEM_BUS_ADDR_64BIT)
typedef uint64_t				bus_address_t;		/* 64-bit physical bus address */
#elif defined(CONFIG_SYSTEM_BUS_ADDR_32BIT)
typedef uint32_t		 		bus_address_t;		/* 32-bit physical bus address */
#else
typedef unsigned long 		bus_address_t;		/* physical bus address */
#endif /* CONFIG_SYSTEM_BUS_ADDR_64BIT */

typedef bus_address_t		bus_addr_t;		/* physical bus address (shorthand) */
typedef unsigned long long bus_xaddr_t;	/* extended physical dma address */

typedef union compound_bus_address {
	bus_address_t address;
} compound_bus_address_t;

#if defined(CONFIG_SYSTEM_DMA_ADDR_64BIT)
typedef uint64_t				dma_address_t;				/* 64-bit physical DMA-able address */
#elif defined(CONFIG_SYSTEM_DMA_ADDR_32BIT)
typedef uint32_t		 		dma_address_t;				/* 32-bit physical DMA-able address */
#else
typedef unsigned long 		dma_address_t;				/* physical DMA-able address */
#endif /* CONFIG_SYSTEM_DMA_ADDR_64BIT */

typedef dma_address_t		dma_addr_t;					/* physical DMA-able address (shorthand) */
typedef unsigned long long dma_xaddr_t;				/* extended physical DMA-able address */

typedef union compound_dma_address {
	dma_address_t address;
} compound_dma_address_t;

typedef unsigned long 		device_address_t;		/* physical memory-mapped I/O device registers address */
typedef unsigned long long	device_xaddr_t;		/* extended physical memory-mapped I/O device registers address */

typedef union compound_device_address {
	device_address_t address;
} compound_device_address_t;

typedef unsigned long long	disk_addr_t;	/* Flattened (hard-)disk block address (LBA) */
typedef unsigned long long	disc_addr_t;	/* Flattened compact-disc block address */

typedef unsigned int	irqnum_t;		/* irq domain-local logical interrupt number */
typedef unsigned int	hwirq_num_t;	/* hardware interrupt number */
typedef unsigned int	swirq_num_t;	/* software-triggered interrupt number */

#if !defined __ARCH_HAS_BASIC_TYPES__
typedef signed char int8_t;
typedef signed short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
#endif /* !__ARCH_HAS_BASIC_TYPES__ */

/* __________________________________________________________________
 * Big-Endian (BE) byte order data packages. */

typedef struct uint8_be_t {
	uint8_t	_padding	[sizeof(long long) - sizeof(uint8_t) /* 1 */];
	uint8_t	value;
} uint8_be_t;

typedef struct uint16_be_t {
	uint8_t	_padding	[sizeof(long long) - sizeof(uint16_t) /* 2 */];
	uint16_t	value;
} uint16_be_t;

typedef struct uint32_be_t {
	uint8_t	_padding	[sizeof(long long) - sizeof(uint32_t) /* 4 */];
	uint32_t	value;
} uint32_be_t;

typedef struct uint64_be_t {
	uint64_t	value;
} uint64_be_t;

typedef struct int8_be_t {
	int8_t	_padding	[sizeof(long long) - sizeof(int8_t) /* 1 */];
	int8_t	value;
} int8_be_t;

typedef struct int16_be_t {
	int8_t	_padding	[sizeof(long long) - sizeof(int16_t) /* 2 */];
	int16_t	value;
} int16_be_t;

typedef struct int32_be_t {
	int8_t	_padding	[sizeof(long long) - sizeof(int32_t) /* 4 */];
	int32_t	value;
} int32_be_t;

typedef struct int64_be_t {
	int64_t	value;
} int64_be_t;

/* __________________________________________________________________
 * Little-Endian (LE) byte order data packages. */

typedef struct uint8_le_t {
	uint8_t	value;
	uint8_t	_padding	[sizeof(long long) - sizeof(uint8_t) /* 1 */];
} uint8_le_t;

typedef struct uint16_le_t {
	uint16_t	value;
	uint8_t	_padding	[sizeof(long long) - sizeof(uint16_t) /* 2 */];
} uint16_le_t;

typedef struct uint32_le_t {
	uint32_t	value;
	uint8_t	_padding	[sizeof(long long) - sizeof(uint32_t) /* 4 */];
} uint32_le_t;

typedef struct uint64_le_t {
	uint64_t	value;
} uint64_le_t;

typedef struct int8_le_t {
	int8_t	value;
	int8_t	_padding	[sizeof(long long) - sizeof(int8_t) /* 1 */];
} int8_le_t;

typedef struct int16_le_t {
	int16_t	value;
	int8_t	_padding	[sizeof(long long) - sizeof(int16_t) /* 2 */];
} int16_le_t;

typedef struct int32_le_t {
	int32_t	value;
	int8_t	_padding	[sizeof(long long) - sizeof(int32_t) /* 4 */];
} int32_le_t;

typedef struct int64_le_t {
	int64_t	value;
} int64_le_t;

/* _________________________________________________________________________________________
 * Dual interpretation - Big-Endian (BE) / Little-Endian (LE) byte order data packages. */

typedef union uint8_ble_t {
	uint8_be_t	be;
	uint8_le_t	le;
} uint8_ble_t;

typedef union uint16_ble_t {
	uint16_be_t	be;
	uint16_le_t	le;
} uint16_ble_t;

typedef union uint32_ble_t {
	uint32_be_t	be;
	uint32_le_t	le;
} uint32_ble_t;

typedef union uint64_ble_t {
	uint64_be_t	be;
	uint64_le_t	le;
} uint64_ble_t;

typedef union int8_ble_t {
	int8_be_t	be;
	int8_le_t	le;
} int8_ble_t;

typedef union int16_ble_t {
	int16_be_t	be;
	int16_le_t	le;
} int16_ble_t;

typedef union int32_ble_t {
	int32_be_t	be;
	int32_le_t	le;
} int32_ble_t;

typedef union int64_ble_t {
	int64_be_t	be;
	int64_le_t	le;
} int64_ble_t;

typedef struct {
	union {
		size_t 			lower_i;
		size_t 			base;
		const void	*	base_p;
	};
	union {
		size_t 			upper_i;
		size_t 			size;
		const void	*	end_p;
	};
} range_t;

typedef void* virtual_address_t;
typedef const void* const_virtual_address_t;

typedef struct {
	virtual_address_t base;
	virtual_address_t end;
} virtual_address_range_t;

typedef struct {
	physical_address_t base;
	physical_address_t end;
} physical_address_range_t;

typedef struct {
	device_address_t base;
	device_address_t end;
} device_address_range_t;

#ifndef ARCH_HAS_ADDRESS_RANGE_TYPE
typedef virtual_address_range_t address_range_t;
#endif /* ARCH_HAS_ADDRESS_RANGE_TYPE */

#if 0
typedef struct {
	int q;	/* quotient */
	int r;	/* reminder */
} div_t;

typedef struct {
	long q;	/* quotient */
	long r;	/* reminder */
} ldiv_t;

typedef struct {
	long long q;	/* quotient */
	long long r;	/* reminder */
} lldiv_t;
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TYPES_H__ */
