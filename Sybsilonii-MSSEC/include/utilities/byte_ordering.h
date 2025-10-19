
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    byte_ordering.h                                                                 **
 **  Description: Definition of the byte order data type and related endianess information.       **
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

#if !defined ( __SYBSILONII_UTILITIES_BYTE_ORDERING_H__ )
#define __SYBSILONII_UTILITIES_BYTE_ORDERING_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__
#	include <types.h>
#endif /* !__ASSEMBLY__ */

#ifndef __ASSEMBLY__
static inline unsigned short byteorder_swap_short (unsigned short v);
static inline unsigned int byteorder_swap_int (unsigned int v);
static inline unsigned long byteorder_swap_long (unsigned long v);
static inline unsigned long long byteorder_swap_llong (unsigned long long v);

static inline uint16_t byteorder_swap_16bit (uint16_t v);
static inline uint32_t byteorder_swap_32bit (uint32_t v);
static inline uint64_t byteorder_swap_64bit (uint64_t v);
#endif /* !__ASSEMBLY__ */

/*
 * Macros to convert to a specific byte order (endianness).
 * Macros for network/external number representation conversion.
 * ____________________________________________________________________ ░░░▒▒▓█ */

#if MACHINE_BYTE_ORDER == BIG_ENDIAN

#	ifndef htobe16
#		define htobe16(x)	(x)
#	endif
#	ifndef htobe32
#		define htobe32(x)	(x)
#	endif
#	ifndef htobe64
#		define htobe64(x)	(x)
#	endif
#	ifndef htole16
#		define htole16(x)	byteorder_swap_16bit(x)
#	endif
#	ifndef htole32
#		define htole32(x)	byteorder_swap_32bit(x)
#	endif
#	ifndef htole64
#		define htole64(x)	byteorder_swap_64bit(x)
#	endif

#	ifndef ntohl
#		define ntohl(x) (x)
#	endif
#	ifndef ntohs
#		define ntohs(x) (x)
#	endif
#	ifndef htonl
#		define htonl(x) (x)
#	endif
#	ifndef htons
#		define htons(x) (x)
#	endif

#	ifndef network_to_cpu16
#		define network_to_cpu16(x)	(x)
#	endif
#	ifndef network_to_cpu32
#		define network_to_cpu32(x)	(x)
#	endif
#	ifndef network_to_cpu164
#		define network_to_cpu64(x)	(x)
#	endif
#	ifndef cpu16_to_network
#		define cpu16_to_network(x)	(x)
#	endif
#	ifndef cpu32_to_network
#		define cpu32_to_network(x)	(x)
#	endif
#	ifndef cpu64_to_network
#		define cpu64_to_network(x)	(x)
#	endif

#elif MACHINE_BYTE_ORDER == LITTLE_ENDIAN

#	ifndef htobe16
#		define htobe16(x)	byteorder_swap_16bit(x)
#	endif
#	ifndef htobe32
#		define htobe32(x)	byteorder_swap_32bit(x)
#	endif
#	ifndef htobe64
#		define htobe64(x)	byteorder_swap_64bit(x)
#	endif
#	ifndef htole16
#		define htole16(x)	(x)
#	endif
#	ifndef htole32
#		define htole32(x)	(x)
#	endif
#	ifndef htole64
#		define htole64(x)	(x)
#	endif

#	ifndef ntohs
#		define ntohs(x) byteorder_swap_16bit(x)
#	endif
#	ifndef ntohl
#		define ntohl(x) byteorder_swap_32bit(x)
#	endif
#	ifndef htons
#		define htons(x) byteorder_swap_16bit((x))
#	endif
#	ifndef htonl
#		define htonl(x) byteorder_swap_32bit(x)
#	endif

#	ifndef network_to_cpu16
#		define network_to_cpu16(x)	byteorder_swap_16bit(x)
#	endif
#	ifndef network_to_cpu32
#		define network_to_cpu32(x)	byteorder_swap_32bit(x)
#	endif
#	ifndef network_to_cpu64
#		define network_to_cpu64(x)	byteorder_swap_64bit(x)
#	endif
#	ifndef cpu16_to_network
#		define cpu16_to_network(x)	byteorder_swap_16bit(x)
#	endif
#	ifndef cpu32_to_network
#		define cpu32_to_network(x)	byteorder_swap_32bit(x)
#	endif
#	ifndef cpu64_to_network
#		define cpu64_to_network(x)	byteorder_swap_64bit(x)
#	endif

#else
#  error Compile-time assertion: Neither big endian nor little endian has been specificed for the target machine.
#endif

#ifndef be16toh
#	define be16toh(x) htobe16(x)
#endif
#ifndef be32toh
#	define be32toh(x) htobe32(x)
#endif
#ifndef be64toh
#	define be64toh(x) htobe64(x)
#endif
#ifndef le16toh
#	define le16toh(x) htole16(x)
#endif
#ifndef le32toh
#	define le32toh(x) htole32(x)
#endif
#ifndef le64toh
#	define le64toh(x) htole64(x)
#endif

#ifndef cpu_to_be16
#	define cpu_to_be16(x) htobe16(x)
#endif
#ifndef cpu_to_be32
#	define cpu_to_be32(x) htobe32(x)
#endif
#ifndef cpu_to_be64
#	define cpu_to_be64(x) htobe64(x)
#endif
#ifndef cpu_to_le16
#	define cpu_to_le16(x) htole16(x)
#endif
#ifndef cpu_to_le32
#	define cpu_to_le32(x) htole32(x)
#endif
#ifndef cpu_to_le64
#	define cpu_to_le64(x) htole64(x)
#endif

#define cpu_to_be_short(x)	htobe16(x)
#define cpu_to_be_int(x)	htobe32(x)
#ifdef __ARCH_64BIT__
#	define cpu_to_be_long(x)	htobe64(x)
#else
#	define cpu_to_be_long(x)	htobe32(x)
#endif /* __ARCH_64BIT__ */
#define cpu_to_be_llong(x)	htobe64(x)

#define cpu_to_le_short(x)	htole16(x)
#define cpu_to_le_int(x)	htole32(x)
#ifdef __ARCH_64BIT__
#	define cpu_to_le_long(x)	htole64(x)
#else
#	define cpu_to_le_long(x)	htole32(x)
#endif /* __ARCH_64BIT__ */
#define cpu_to_le_llong(x)	htole64(x)

#ifndef be16_to_cpu
#	define be16_to_cpu(x) be16toh(x)
#endif
#ifndef be32_to_cpu
#	define be32_to_cpu(x) be32toh(x)
#endif
#ifndef be64_to_cpu
#	define be64_to_cpu(x) be64toh(x)
#endif
#ifndef le16_to_cpu
#	define le16_to_cpu(x) le16toh(x)
#endif
#ifndef le32_to_cpu
#	define le32_to_cpu(x) le32toh(x)
#endif
#ifndef le64_to_cpu
#	define le64_to_cpu(x) le64toh(x)
#endif

#define be_short_to_cpu(x) be16toh(x)
#define be_int_to_cpu(x)	be32toh(x)
#ifdef __ARCH_64BIT__
#	define be_long_to_cpu(x) be64toh(x)
#else
#	define be_long_to_cpu(x) be32toh(x)
#endif /* __ARCH_64BIT__ */
#define be_llong_to_cpu(x) be64toh(x)

#define le_short_to_cpu(x) le16toh(x)
#define le_int_to_cpu(x)	le32toh(x)
#ifdef __ARCH_64BIT__
#	define le_long_to_cpu(x) le64toh(x)
#else
#	define le_long_to_cpu(x) le32toh(x)
#endif /* __ARCH_64BIT__ */
#define le_llong_to_cpu(x) le64toh(x)

#ifndef __ASSEMBLY__

static inline uint16_t
byteorder_swap_16bit (uint16_t v)
{
	return ((v & 0xff) << 8) | ((v & 0xff00) >> 8);
}

static inline uint32_t
byteorder_swap_32bit (uint32_t v)
{
	return ((v & 0xff) << 24)
		| ((v & 0xff00) << 8)
		| ((v & 0xff0000) >> 8)
		| ((v & 0xff000000) >> 24);
}

static inline uint64_t
byteorder_swap_64bit (uint64_t v)
{
	return ((v & 0xff) << 56)
		| ((v & 0xff00) << 40)
		| ((v & 0xff0000) << 24)
		| ((v & 0xff000000LL) << 8)
		| ((v & 0xff00000000LL) >> 8)
		| ((v & 0xff0000000000LL) >> 24)
		| ((v & 0xff000000000000LL) >> 40)
		| ((v & 0xff00000000000000LL) >> 56);
}

static inline unsigned short
byteorder_swap_short (unsigned short v) { return byteorder_swap_16bit (v); }

static inline unsigned int
byteorder_swap_int (unsigned int v) { return byteorder_swap_32bit (v); }

static inline unsigned long
byteorder_swap_long (unsigned long v)
{
#ifdef __ARCH_64BIT__
	return byteorder_swap_64bit (v);
#else
	return byteorder_swap_32bit (v);
#endif /* __ARCH_64BIT__ */
}

static inline unsigned long long
byteorder_swap_llong (unsigned long long v) { return byteorder_swap_64bit (v); }

/*
 * Routines to encode/decode big- and little-endian multi-octet values to/from an octet stream.
 * ________________________________________________________________________________________ ░░░▒▒▓█ */

static inline void
be16enc(void *buf, register uint16_t u)
{
	register uint8_t *const p = buf;
	p[0] = (((uint16_t)u) >> 8) & 0xFF;
	p[1] = ((uint16_t)u) & 0xFF;
}

static inline void
le16enc(void *buf, register uint16_t u)
{
	register uint8_t *const p = buf;
	p[0] = u & 0xFF;
	p[1] = (((uint16_t)u) >> 8) & 0xFF;
}

static inline uint16_t
be16dec(const void *buf)
{
	register const uint8_t *const p = buf;
	return (((uint16_t)p[0]) << 8) | p[1];
}

static inline uint16_t
le16dec(const void *buf)
{
	const uint8_t *const p = buf;
	return p[0] | ((uint16_t)p[1]) << 8;
}

static inline void
be32enc(void *buf, uint32_t u)
{
	uint8_t *const p = buf;
	p[0] = (uint8_t) ((u >> 24) & 0xFF);
	p[1] = (uint8_t) ((u >> 16) & 0xFF);
	p[2] = (uint8_t) ((u >> 8) & 0xFF);
	p[3] = (uint8_t) (u & 0xFF);
}

static inline void
le32enc(void *buf, uint32_t u)
{
	uint8_t *const p = buf;
	p[0] = (uint8_t) (u & 0xFF);
	p[1] = (uint8_t) ((u >> 8) & 0xFF);
	p[2] = (uint8_t) ((u >> 16) & 0xFF);
	p[3] = (uint8_t) ((u >> 24) & 0xFF);
}

static inline uint32_t
be32dec(const void *buf)
{
	const uint8_t *const p = buf;
	return (((uint32_t)be16dec(p)) << 16) | be16dec(p + 2);
}

static inline uint32_t
le32dec(const void *buf)
{
	const uint8_t *const p = buf;
	return le16dec(p) | (((uint32_t)le16dec(p + 2)) << 16);
}

static inline void
be64enc(void *buf, uint64_t u)
{
	uint8_t *const p = buf;
	be32enc(p, (uint32_t)(u >> 32));
	be32enc(p + 4, (uint32_t)(u & 0xFFFFFFFFULL));
}

static inline void
le64enc(void *buf, uint64_t u)
{
	uint8_t *const p = buf;
	le32enc(p, (uint32_t)(u & 0xFFFFFFFFULL));
	le32enc(p + 4, (uint32_t)(u >> 32));
}

static inline uint64_t
be64dec(const void *buf)
{
	const uint8_t *const p = buf;
	return (((uint64_t)be32dec(p)) << 32) | be32dec(p + 4);
}

static inline uint64_t
le64dec(const void *buf)
{
	const uint8_t *p = (const uint8_t *)buf;

	return le32dec(p) | ((uint64_t)le32dec(p + 4) << 32);
}

#endif /* ! __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_BYTE_ORDERING_H__ */

