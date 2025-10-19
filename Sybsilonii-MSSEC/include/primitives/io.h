
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    io.h                                                                            **
 **  Description: Generic memory access functions for read and write operations.                  **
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

#if !defined ( __SYBSILONII_HAL_PRIMITIVES_IO_H__ )
#define __SYBSILONII_HAL_PRIMITIVES_IO_H__ __FILE__

#if !defined(__KERNEL__) && !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/primitives/io.h>
#include <compiler/builtins/io.h>
#include <system/byte_ordering.h>
#include <debugging/function_invariants.h>

#if !defined(__ARCH_64BIT__) && !defined(__ARCH_32BIT__)
#	error Either __ARCH_64BIT__ or __ARCH_32BIT__ much be defined.
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void read (volatile const void *restrict mem_addr, void* buffer, size_t length);
static inline void write (volatile void *restrict mem_addr, const void* buffer, size_t length);
static inline void read_uncached (volatile const void *restrict mem_addr, void* buffer, size_t length);
static inline void write_uncached (volatile void *restrict mem_addr, const void* buffer, size_t length);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                           _                                                                 //
 //  |  Raw Memory READ Accessors  |                                                                //
 //  V                             V                                                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * readl
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LONG_INSTRUCTION__
#  define readl __arch_readl
extern unsigned long __arch_readl (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LONG_FUNCTION__)
#	define readl __compiler_builtin_readl
#else
static inline unsigned long readl (volatile const void *restrict mem_addr)
	{ return * (volatile const unsigned long*) mem_addr; }
#endif /* __ARCH_HAS_READ_LONG_INSTRUCTION__ */

/*
 * readll
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LLONG_INSTRUCTION__
#  define readl __arch_readll
extern unsigned long long __arch_readll (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LLONG_FUNCTION__)
#	define readl __compiler_builtin_readll
#else
static inline unsigned long long readll (volatile const void *restrict mem_addr)
	{ return * (volatile const unsigned long long*) mem_addr; }
#endif /* __ARCH_HAS_READ_LLONG_INSTRUCTION__ */

/*
 * readi
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_INT_INSTRUCTION__
#  define readi __arch_readi
extern unsigned int __arch_readi (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_INT_FUNCTION__)
#	define readi __compiler_builtin_readi
#else
static inline unsigned int readi (volatile const void *restrict mem_addr)
	{ return * (volatile const unsigned int*) mem_addr; }
#endif /* __ARCH_HAS_READ_INT_INSTRUCTION__ */

/*
 * readw
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_SHORT_INSTRUCTION__
#  define readw __arch_readw
extern unsigned short __arch_readw (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_SHORT_FUNCTION__)
#	define readw __compiler_builtin_readw
#else
static inline unsigned short readw (volatile const void *restrict mem_addr)
	{ return * (volatile const unsigned short*) mem_addr; }
#endif /* __ARCH_HAS_READ_SHORT_INSTRUCTION__ */

/*
 * readb
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_BYTE_INSTRUCTION__
#  define readb __arch_readb
extern unsigned char __arch_readb (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_BYTE_FUNCTION__)
#	define readb __compiler_builtin_readb
#else
static inline unsigned char readb (volatile const void *restrict mem_addr)
	{ return * (volatile const unsigned char*) mem_addr; }
#endif /* __ARCH_HAS_READ_BYTE_INSTRUCTION__ */

#define		read_8b		readb
#define		read_16b		readw
#ifdef __ARCH_64BIT__
#	define	read_32b	readi
#	define	read_64b 	readl
#else /* __ARCH_32BIT__ */
#	define	read_32b	readl
#	define	read_64b	readll
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                            _                                                                //
 //  |  Raw Memory WRITE Accessors  |                                                               //
 //  V                              V                                                               //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * writel
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LONG_INSTRUCTION__
#  define writel __arch_writel
extern void __arch_writel (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LONG_FUNCTION__)
#	define writel __compiler_builtin_writel
#else
static inline void writel (volatile void *restrict mem_addr, unsigned long value)
	{ (* (volatile unsigned long*) mem_addr) = value; }
#endif /* __ARCH_HAS_WRITE_LONG_INSTRUCTION__ */

/*
 * writell
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LLONG_INSTRUCTION__
#  define writel __arch_writell
extern void __arch_writell (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LLONG_FUNCTION__)
#	define writel __compiler_builtin_writell
#else
static inline void writell (volatile void *restrict mem_addr, unsigned long long value)
	{ (* (volatile unsigned long long*) mem_addr) = value; }
#endif /* __ARCH_HAS_WRITE_LLONG_INSTRUCTION__ */

/*
 * writei
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_INT_INSTRUCTION__
#  define writei __arch_writei
extern void __arch_writei (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_INT_FUNCTION__)
#	define writei __compiler_builtin_writei
#else
static inline void writei (volatile void *restrict mem_addr, unsigned int value)
	{ (* (volatile unsigned int*) mem_addr) = value; }
#endif /* __ARCH_HAS_WRITE_INT_INSTRUCTION__ */

/*
 * writew
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_SHORT_INSTRUCTION__
#  define writew __arch_writew
extern void __arch_writew (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_SHORT_FUNCTION__)
#	define writew __compiler_builtin_writew
#else
static inline void writew (volatile void *restrict mem_addr, unsigned short value)
	{ (* (volatile unsigned short*) mem_addr) = value; }
#endif /* __ARCH_HAS_WRITE_SHORT_INSTRUCTION__ */

/*
 * writeb
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_BYTE_INSTRUCTION__
#  define writeb __arch_writeb
extern void __arch_writeb (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define writeb __compiler_builtin_writeb
#else
static inline void writeb (volatile void *restrict mem_addr, unsigned char value)
	{ (* (volatile unsigned char*) mem_addr) = value; }
#endif /* __ARCH_HAS_WRITE_BYTE_INSTRUCTION__ */

#define		write_8b		writeb
#define		write_16b	writew
#ifdef __ARCH_64BIT__
#	define	write_32b	writei
#	define	write_64b	writel
#else /* __ARCH_32BIT__ */
#	define	write_32b	writel
#	define	write_64b	writell
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                  _                                                          //
 //  |  Translated Memory READ Accessors  |                                                         //
 //  V                                    V                                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Read data is transformed to little-endian if needed on the host platform
 * (i.e. on big-endian host platforms such as PowerPC byte swapping will take place,
 * otherwise, on little-endian host platforms such as Intel 86 no operation will
 * take place beyond the data transfer (read).)
 */

/*
 * readl_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LONG_LE_INSTRUCTION__
#  define readl_le __arch_readl_le
extern unsigned long __arch_readl_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LONG_LE_FUNCTION__)
#	define readl_le __compiler_builtin_readl_le
#else
static inline unsigned long readl_le (volatile const void *restrict mem_addr)
	{ return le_long_to_cpu(readl(mem_addr)); }
#endif /* __ARCH_HAS_READ_LONG_LE_INSTRUCTION__ */

/*
 * readll_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LLONG_LE_INSTRUCTION__
#  define readll_le __arch_readll_le
extern unsigned long long __arch_readll_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LLONG_LE_FUNCTION__)
#	define readll_le __compiler_builtin_readll_le
#else
static inline unsigned long long readll_le (volatile const void *restrict mem_addr)
	{ return le_llong_to_cpu(readll(mem_addr)); }
#endif /* __ARCH_HAS_READ_LLONG_LE_INSTRUCTION__ */

/*
 * readi_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_INT_LE_INSTRUCTION__
#  define readi_le __arch_readi_le
extern unsigned int __arch_readi_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_INT_LE_FUNCTION__)
#	define readi_le __compiler_builtin_readi_le
#else
static inline unsigned int readi_le (volatile const void *restrict mem_addr)
	{ return le_int_to_cpu(readi(mem_addr)); }
#endif /* __ARCH_HAS_READ_INT_LE_INSTRUCTION__ */

/*
 * readw_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_SHORT_LE_INSTRUCTION__
#  define readw_le __arch_readw_le
extern unsigned short __arch_readw_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_SHORT_LE_FUNCTION__)
#	define readw_le __compiler_builtin_readw_le
#else
static inline unsigned short readw_le (volatile const void *restrict mem_addr)
	{ return le_short_to_cpu(readw(mem_addr)); }
#endif /* __ARCH_HAS_READ_SHORT_LE_INSTRUCTION__ */

/*
 * readb_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_BYTE_LE_INSTRUCTION__
#  define readb_le __arch_readb_le
extern unsigned char __arch_readb_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_BYTE_LE_FUNCTION__)
#	define readb_le __compiler_builtin_readb_le
#else
static inline unsigned char readb_le (volatile const void *restrict mem_addr)
	{ return readb(mem_addr); }
#endif /* __ARCH_HAS_READ_BYTE_LE_INSTRUCTION__ */

#define		read_le8b	readb_le
#define		read_le16b	readw_le
#ifdef __ARCH_64BIT__
#	define	read_le32b	readi_le
#	define	read_le64b	readl_le
#else /* __ARCH_32BIT__ */
#	define	read_le32b	readl_le
#	define	read_le64b	readll_le
#endif /* __ARCH_64_BIT__ */

/*
 * Read data is transformed to big-endian if needed on the host platform
 * (i.e. on little-endian host platforms such as Intel x86 byte swapping will take place,
 * otherwise, on big-endian host platforms such as PowerPC no operation will take place
 * beyond the data transfer (read).)
 */

/*
 * readb_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LONG_BE_INSTRUCTION__
#  define readl_be __arch_readl_be
extern unsigned long __arch_readl_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LONG_BE_FUNCTION__)
#	define readl_be __compiler_builtin_readl_be
#else
static inline unsigned long readl_be (volatile const void *restrict mem_addr)
	{ return be_long_to_cpu(readl(mem_addr)); }
#endif /* __ARCH_HAS_READ_LONG_BE_INSTRUCTION__ */

/*
 * readll_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LLONG_BE_INSTRUCTION__
#  define readll_be __arch_readll_be
extern unsigned long long __arch_readll_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LLONG_BE_FUNCTION__)
#	define readll_be __compiler_builtin_readll_be
#else
static inline unsigned long long readll_be (volatile const void *restrict mem_addr)
	{ return be_llong_to_cpu(readll(mem_addr)); }
#endif /* __ARCH_HAS_READ_LLONG_BE_INSTRUCTION__ */

/*
 * readi_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_INT_BE_INSTRUCTION__
#  define readi_be __arch_readi_be
extern unsigned int __arch_readi_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_INT_BE_FUNCTION__)
#	define readi_be __compiler_builtin_readi_be
#else
static inline unsigned int readi_be (volatile const void *restrict mem_addr)
	{ return be_int_to_cpu(readi(mem_addr)); }
#endif /* __ARCH_HAS_READ_INT_BE_INSTRUCTION__ */

/*
 * readw_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_SHORT_BE_INSTRUCTION__
#  define readw_be __arch_readw_be
extern unsigned short __arch_readw_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_SHORT_BE_FUNCTION__)
#	define readw_be __compiler_builtin_readw_be
#else
static inline unsigned short readw_be (volatile const void *restrict mem_addr)
	{ return be_short_to_cpu(readw(mem_addr)); }
#endif /* __ARCH_HAS_READ_SHORT_BE_INSTRUCTION__ */

/*
 * readb_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_BYTE_BE_INSTRUCTION__
#  define readb_be __arch_readb_be
extern unsigned char __arch_readb_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_BYTE_BE_FUNCTION__)
#	define readb_be __compiler_builtin_readb_be
#else
static inline unsigned char readb_be (volatile const void *restrict mem_addr)
	{ return readb(mem_addr); }
#endif /* __ARCH_HAS_READ_BYTE_BE_INSTRUCTION__ */

#define		read_be8b	readb_be
#define		read_be16b	readw_be
#ifdef __ARCH_64BIT__
#	define	read_be32b	readi_be
#	define	read_be64b	readl_be
#else /* __ARCH_32BIT__ */
#	define	read_be32b	readl_be
#	define	read_be64b	readll_be
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                   _                                                         //
 //  |  Translated Memory WRITE Accessors  |                                                        //
 //  V                                     V                                                        //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Write data is transformed to little-endian if needed on the host platform
 * (i.e. on big-endian host platforms such as PowerPC byte swapping will take place,
 * otherwise, on little-endian host platforms such as Intel 86 no operation will
 * take place beyond the data transfer (write).)
 */

/*
 * writel_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LONG_LE_INSTRUCTION__
#  define writel __arch_writel_le
extern void __arch_writel_le (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LONG_LE_FUNCTION__)
#	define writel __compiler_builtin_writel_le
#else
static inline void writel_le (volatile void *restrict mem_addr, unsigned long value)
	{ writel(mem_addr, cpu_to_le_long(value)); }
#endif /* __ARCH_HAS_WRITE_LONG_LE_INSTRUCTION__ */

/*
 * writell_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LLONG_LE_INSTRUCTION__
#  define writel_le __arch_writell_le
extern void __arch_writell_le (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LLONG_LE_FUNCTION__)
#	define writel_le __compiler_builtin_writell_le
#else
static inline void writell_le (volatile void *restrict mem_addr, unsigned long long value)
	{ writell(mem_addr, cpu_to_le_llong(value)); }
#endif /* __ARCH_HAS_WRITE_LLONG_LE_INSTRUCTION__ */

/*
 * writei_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_INT_LE_INSTRUCTION__
#  define writei_le __arch_writei_le
extern void __arch_writei_le (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_INT_LE_FUNCTION__)
#	define writei_le __compiler_builtin_writei_le
#else
static inline void writei_le (volatile void *restrict mem_addr, unsigned int value)
	{ writei(mem_addr, cpu_to_le_int(value)); }
#endif /* __ARCH_HAS_WRITE_INT_LE_INSTRUCTION__ */

/*
 * writew_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_SHORT_LE_INSTRUCTION__
#  define writew_le __arch_writew_le
extern void __arch_writew_le (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_SHORT_LE_FUNCTION__)
#	define writew_le __compiler_builtin_writew_le
#else
static inline void writew_le (volatile void *restrict mem_addr, unsigned short value)
	{ writew(mem_addr, cpu_to_le_short(value)); }
#endif /* __ARCH_HAS_WRITE_SHORT_INSTRUCTION__ */

/*
 * writeb_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_BYTE_INSTRUCTION__
#  define writeb_le __arch_writeb_le
extern void __arch_writeb_le (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define writeb_le __compiler_builtin_writeb_le
#else
static inline void writeb_le (volatile void *restrict mem_addr, unsigned char value)
	{ writeb(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_BYTE_INSTRUCTION__ */

#define		write_le8b	writeb_le
#define		write_le16b	writew_le
#ifdef __ARCH_64BIT__
#	define	write_le32b	writei_le
#	define	write_le64b	writel_le
#else /* __ARCH_32BIT__ */
#	define	write_le32b	writel_le
#	define	write_le64b	writell_le
#endif /* __ARCH_64_BIT__ */

/*
 * Write data is transformed to big-endian if needed on the host platform
 * (i.e. on little-endian host platforms such as Intel x86 byte swapping will take place,
 * otherwise, on big-endian host platforms such as PowerPC no operation will take place
 * beyond the data transfer (write).)
 */

/*
 * writel_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LONG_BE_INSTRUCTION__
#  define writel __arch_writel_be
extern void __arch_writel_be (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LONG_BE_FUNCTION__)
#	define writel __compiler_builtin_writel_be
#else
static inline void writel_be (volatile void *restrict mem_addr, unsigned long value)
	{ writel(mem_addr, cpu_to_be_long(value)); }
#endif /* __ARCH_HAS_WRITE_LONG_BE_INSTRUCTION__ */

/*
 * writell_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LLONG_BE_INSTRUCTION__
#  define writel_be __arch_writell_be
extern void __arch_writell_be (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LLONG_BE_FUNCTION__)
#	define writel_be __compiler_builtin_writell_be
#else
static inline void writell_be (volatile void *restrict mem_addr, unsigned long long value)
	{ writell(mem_addr, cpu_to_be_llong(value)); }
#endif /* __ARCH_HAS_WRITE_LLONG_BE_INSTRUCTION__ */

/*
 * writei_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_INT_BE_INSTRUCTION__
#  define writei_be __arch_writei_be
extern void __arch_writei_be (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_INT_BE_FUNCTION__)
#	define writei_be __compiler_builtin_writei_be
#else
static inline void writei_be (volatile void *restrict mem_addr, unsigned int value)
	{ writei(mem_addr, cpu_to_be_int(value)); }
#endif /* __ARCH_HAS_WRITE_INT_BE_INSTRUCTION__ */

/*
 * writew_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_SHORT_BE_INSTRUCTION__
#  define writew_be __arch_writew_be
extern void __arch_writew_be (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_SHORT_BE_FUNCTION__)
#	define writew_be __compiler_builtin_writew_be
#else
static inline void writew_be (volatile void *restrict mem_addr, unsigned short value)
	{ writew(mem_addr, cpu_to_be_short(value)); }
#endif /* __ARCH_HAS_WRITE_SHORT_INSTRUCTION__ */

/*
 * writeb_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_BYTE_INSTRUCTION__
#  define writeb_be __arch_writeb_be
extern void __arch_writeb_be (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define writeb_be __compiler_builtin_writeb_be
#else
static inline void writeb_be (volatile void *restrict mem_addr, unsigned char value)
	{ writeb(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_BYTE_INSTRUCTION__ */

#define		write_be8b	writeb_be
#define		write_be16b	writew_be
#ifdef __ARCH_64BIT__
#	define	write_be32b	writei_be
#	define	write_be64b	writel_be
#else /* __ARCH_32BIT__ */
#	define	write_be32b	writel_be
#	define	write_be64b	writell_be
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                _                                                            //
 //  |  Uncached Memory READ Accessors  |                                                           //
 //  V                                  V                                                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * This function read memory area bypassing the cache units
 * if supported by the architecture (specifically the ISA).
 */

/*
 * readl_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_UNCACHED_LONG_INSTRUCTION__
#  define readl_uncached __arch_readl_uncached
extern unsigned long __arch_readl_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_UNCACHED_LONG_FUNCTION__)
#	define readl_uncached __compiler_builtin_uncached_readl
#else
static inline unsigned long readl_uncached (volatile const void *restrict mem_addr)
	{ return readl(mem_addr); }
#endif /* __ARCH_HAS_READ_UNCACHED_LONG_INSTRUCTION__ */

/*
 * readll_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_UNCACHED_LLONG_INSTRUCTION__
#  define readll_uncached __arch_readll_uncached
extern unsigned long long __arch_readll_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_UNCACHED_LLONG_FUNCTION__)
#	define readll_uncached __compiler_builtin_uncached_readll
#else
static inline unsigned long long readll_uncached (volatile const void *restrict mem_addr)
	{ return readll(mem_addr); }
#endif /* __ARCH_HAS_READ_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * readi_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_UNCACHED_INT_INSTRUCTION__
#  define readi_uncached __arch_readi_uncached
extern unsigned int __arch_readi_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_UNCACHED_INT_FUNCTION__)
#	define readi_uncached __compiler_builtin_uncached_readi
#else
static inline unsigned int readi_uncached (volatile const void *restrict mem_addr)
	{ return readi(mem_addr); }
#endif /* __ARCH_HAS_READ_UNCACHED_INT_INSTRUCTION__ */

/*
 * readw_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_UNCACHED_SHORT_INSTRUCTION__
#  define readw_uncached __arch_readw_uncached
extern unsigned short __arch_readw_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_UNCACHED_SHORT_FUNCTION__)
#	define readw_uncached __compiler_builtin_uncached_readw
#else
static inline unsigned short readw_uncached (volatile const void *restrict mem_addr)
	{ return readw(mem_addr); }
#endif /* __ARCH_HAS_READ_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * readb_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_UNCACHED_BYTE_INSTRUCTION__
#  define readb_uncached __arch_readb_uncached
extern unsigned char __arch_readb_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_UNCACHED_BYTE_FUNCTION__)
#	define readb_uncached __compiler_builtin_uncached_readb
#else
static inline unsigned char readb_uncached (volatile const void *restrict mem_addr)
	{ return readb(mem_addr); }
#endif /* __ARCH_HAS_READ_UNCACHED_BYTE_INSTRUCTION__ */

#define		read_8bits_uncached	readb_uncached
#define		read_16bits_uncached	readw_uncached
#ifdef __ARCH_64BIT__
#	define	read_32bits_uncached	readi_uncached
#	define	read_64bits_uncached	readl_uncached
#else /* __ARCH_32BIT__ */
#	define	read_32bits_uncached	readl_uncached
#	define	read_64bits_uncached	readll_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Uncached Memory WRITE Accessors  |                                                          //
 //  V                                   V                                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * This function write to memory area bypassing the cache units
 * if supported by the architecture (specifically the ISA).
 */

/*
 * writel_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_UNCACHED_LONG_INSTRUCTION__
#  define writel_uncached __arch_writel_uncached
extern void __arch_writel_uncached (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_UNCACHED_LONG_FUNCTION__)
#	define writel_uncached __compiler_builtin_writel_uncached
#else
static inline void writel_uncached (volatile void *restrict mem_addr, unsigned long value)
	{ writel(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_UNCACHED_LONG_INSTRUCTION__ */

/*
 * writell_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_UNCACHED_LLONG_INSTRUCTION__
#  define writell_uncached __arch_writell_uncached
extern void __arch_writell_uncached (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_UNCACHED_LLONG_FUNCTION__)
#	define writell_uncached __compiler_builtin_writell_uncached
#else
static inline void writell_uncached (volatile void *restrict mem_addr, unsigned long long value)
	{ writell(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * writei_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_UNCACHED_INT_INSTRUCTION__
#  define writei_uncached __arch_writei_uncached
extern void __arch_writei_uncached (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_UNCACHED_INT_FUNCTION__)
#	define writei_uncached __compiler_builtin_writei_uncached
#else
static inline void writei_uncached (volatile void *restrict mem_addr, unsigned int value)
	{ writei(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_UNCACHED_INT_INSTRUCTION__ */

/*
 * writew_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_UNCACHED_SHORT_INSTRUCTION__
#  define writew_uncached __arch_writew_uncached
extern void __arch_writew_uncached (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_UNCACHED_SHORT_FUNCTION__)
#	define writew_uncached __compiler_builtin_writew_uncached
#else
static inline void writew_uncached (volatile void *restrict mem_addr, unsigned short value)
	{ writew(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * writeb_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_UNCACHED_BYTE_INSTRUCTION__
#  define writeb_uncached __arch_writeb_uncached
extern void __arch_writeb_uncached (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_UNCACHED_BYTE_FUNCTION__)
#	define writeb_uncached __compiler_builtin_writeb_uncached
#else
static inline void writeb_uncached (volatile void *restrict mem_addr, unsigned char value)
	{ writeb(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_UNCACHED_BYTE_INSTRUCTION__ */

#define		write_8bits_uncached		writeb_uncached
#define		write_16bits_uncached	writew_uncached
#ifdef __ARCH_64BIT__
#	define	write_32bits_uncached	writei_uncached
#	define	write_64bits_uncached	writel_uncached
#else /* __ARCH_32BIT__ */
#	define	write_32bits_uncached	writel_uncached
#	define	write_64bits_uncached	writell_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                           _                                                 //
 //  |  Uncached Translated Memory READ Accessors  |                                                //
 //  V                                             V                                                //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * readl_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LONG_UNCACHED_LE_INSTRUCTION__
#  define readl_le_uncached __arch_readl_le_uncached
extern unsigned long __arch_readl_le_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LONG_UNCACHED_LE_FUNCTION__)
#	define readl_le_uncached __compiler_builtin_readl_le_uncached
#else
static inline unsigned long readl_le_uncached (volatile const void *restrict mem_addr)
	{ return le_long_to_cpu(readl_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_LONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * readll_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LLONG_UNCACHED_LE_INSTRUCTION__
#  define readll_le_uncached __arch_readll_le_uncached
extern unsigned long long __arch_readll_le_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LLONG_UNCACHED_LE_FUNCTION__)
#	define readll_le_uncached __compiler_builtin_readll_le_uncached
#else
static inline unsigned long long readll_le_uncached (volatile const void *restrict mem_addr)
	{ return le_llong_to_cpu(readll_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_LLONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * readi_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_INT_UNCACHED_LE_INSTRUCTION__
#  define readi_le_uncached __arch_readi_le_uncached
extern unsigned int __arch_readi_le_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_INT_UNCACHED_LE_FUNCTION__)
#	define readi_le_uncached __compiler_builtin_readi_le_uncached
#else
static inline unsigned int readi_le_uncached (volatile const void *restrict mem_addr)
	{ return le_int_to_cpu(readi_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_INT_UNCACHED_LE_INSTRUCTION__ */

/*
 * readw_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_SHORT_UNCACHED_LE_INSTRUCTION__
#  define readw_le_uncached __arch_readw_le_uncached
extern unsigned short __arch_readw_le_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_SHORT_UNCACHED_LE_FUNCTION__)
#	define readw_le_uncached __compiler_builtin_readw_le_uncached
#else
static inline unsigned short readw_le_uncached (volatile const void *restrict mem_addr)
	{ return le_short_to_cpu(readw_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_SHORT_UNCACHED_LE_INSTRUCTION__ */

/*
 * readb_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_BYTE_UNCACHED_LE_INSTRUCTION__
#  define readb_le_uncached __arch_readb_le_uncached
extern unsigned char __arch_readb_le_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_BYTE_UNCACHED_LE_FUNCTION__)
#	define readb_le_uncached __compiler_builtin_readb_le_uncached
#else
static inline unsigned char readb_le_uncached (volatile const void *restrict mem_addr)
	{ return readb_uncached(mem_addr); }
#endif /* __ARCH_HAS_READ_BYTE_UNCACHED_LE_INSTRUCTION__ */

#define		read_le_8bits_uncached	readb_le_uncached
#define		read_le_16bits_uncached	readw_le_uncached
#ifdef __ARCH_64BIT__
#	define	read_le_32bits_uncached	readi_le_uncached
#	define	read_le_64bits_uncached	readl_le_uncached
#else /* __ARCH_32BIT__ */
#	define	read_le_32bits_uncached	readl_le_uncached
#	define	read_le_64bits_uncached	readll_le_uncached
#endif /* __ARCH_64_BIT__ */

/*
 * readl_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LONG_UNCACHED_BE_INSTRUCTION__
#  define readl_be_uncached __arch_readl_be_uncached
extern unsigned long __arch_readl_be_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LONG_UNCACHED_BE_FUNCTION__)
#	define readl_be_uncached __compiler_builtin_readl_be_uncached
#else
static inline unsigned long readl_be_uncached (volatile const void *restrict mem_addr)
	{ return be_long_to_cpu(readl_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_LONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * readll_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_LLONG_UNCACHED_BE_INSTRUCTION__
#  define readll_be_uncached __arch_readll_be_uncached
extern unsigned long long __arch_readll_be_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_LLONG_UNCACHED_BE_FUNCTION__)
#	define readll_be_uncached __compiler_builtin_readll_be_uncached
#else
static inline unsigned long long readll_be_uncached (volatile const void *restrict mem_addr)
	{ return be_llong_to_cpu(readll_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_LLONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * readi_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_INT_UNCACHED_BE_INSTRUCTION__
#  define readi_be_uncached __arch_readi_be_uncached
extern unsigned int __arch_readi_be_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_INT_UNCACHED_BE_FUNCTION__)
#	define readi_be_uncached __compiler_builtin_readi_be_uncached
#else
static inline unsigned int readi_be_uncached (volatile const void *restrict mem_addr)
	{ return be_int_to_cpu(readi_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_INT_UNCACHED_BE_INSTRUCTION__ */

/*
 * readw_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_SHORT_UNCACHED_BE_INSTRUCTION__
#  define readw_be_uncached __arch_readw_be_uncached
extern unsigned short __arch_readw_be_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_SHORT_UNCACHED_BE_FUNCTION__)
#	define readw_be_uncached __compiler_builtin_readw_be_uncached
#else
static inline unsigned short readw_be_uncached (volatile const void *restrict mem_addr)
	{ return be_short_to_cpu(readw_uncached(mem_addr)); }
#endif /* __ARCH_HAS_READ_SHORT_UNCACHED_BE_INSTRUCTION__ */

/*
 * readb_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_READ_BYTE_UNCACHED_BE_INSTRUCTION__
#  define readb_be_uncached __arch_readb_be_uncached
extern unsigned char __arch_readb_be_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_BUILTIN_READ_BYTE_UNCACHED_BE_FUNCTION__)
#	define readb_be_uncached __compiler_builtin_readb_be_uncached
#else
static inline unsigned char readb_be_uncached (volatile const void *restrict mem_addr)
	{ return readb_uncached(mem_addr); }
#endif /* __ARCH_HAS_READ_BYTE_UNCACHED_BE_INSTRUCTION__ */

#define		read_be_8bits_uncached	readb_be_uncached
#define		read_be_16bits_uncached	readw_be_uncached
#ifdef __ARCH_64BIT__
#	define	read_be_32bits_uncached	readi_be_uncached
#	define	read_be_64bits_uncached	readl_be_uncached
#else /* __ARCH_32BIT__ */
#	define	read_be_32bits_uncached	readl_be_uncached
#	define	read_be_64bits_uncached	readll_be_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                                                //
 //  |  Uncached Translated Memory WRITE Accessors  |                                               //
 //  V                                              V                                               //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * writel_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LONG_UNCACHED_LE_INSTRUCTION__
#  define writel_le_uncached __arch_writel_le_uncached
extern void __arch_writel_le_uncached (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LONG_UNCACHED_LE_FUNCTION__)
#	define writel_le_uncached __compiler_builtin_writel_le_uncached
#else
static inline void writel_le_uncached (volatile void *restrict mem_addr, unsigned long value)
	{ writel_uncached(mem_addr, cpu_to_le_long(value)); }
#endif /* __ARCH_HAS_WRITE_LONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * writell_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LLONG_UNCACHED_LE_INSTRUCTION__
#  define writell_le_uncached __arch_writell_le_uncached
extern void __arch_writell_le_uncached (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LLONG_UNCACHED_LE_FUNCTION__)
#	define writell_le_uncached __compiler_builtin_writell_le_uncached
#else
static inline void writell_le_uncached (volatile void *restrict mem_addr, unsigned long long value)
	{ writell_uncached(mem_addr, cpu_to_le_llong(value)); }
#endif /* __ARCH_HAS_WRITE_LLONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * writei_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_INT_UNCACHED_LE_INSTRUCTION__
#  define writei_le_uncached __arch_writei_le_uncached
extern void __arch_writei_le_uncached (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_INT_UNCACHED_LE_FUNCTION__)
#	define writei_le_uncached __compiler_builtin_writei_le_uncached
#else
static inline void writei_le_uncached (volatile void *restrict mem_addr, unsigned int value)
	{ writei_uncached(mem_addr, cpu_to_le_int(value)); }
#endif /* __ARCH_HAS_WRITE_INT_UNCACHED_LE_INSTRUCTION__ */

/*
 * writew_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_SHORT_UNCACHED_LE_INSTRUCTION__
#  define writew_le_uncached __arch_writew_le_uncached
extern void __arch_writew_le_uncached (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_SHORT_UNCACHED_LE_FUNCTION__)
#	define writew_le_uncached __compiler_builtin_writew_le_uncached
#else
static inline void writew_le_uncached (volatile void *restrict mem_addr, unsigned short value)
	{ writew_uncached(mem_addr, cpu_to_le_short(value)); }
#endif /* __ARCH_HAS_WRITE_SHORT_INSTRUCTION__ */

/*
 * writeb_le_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_BYTE_INSTRUCTION__
#  define writeb_le_uncached __arch_writeb_le_uncached
extern void __arch_writeb_le_uncached (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define writeb_le_uncached __compiler_builtin_writeb_le_uncached
#else
static inline void writeb_le_uncached (volatile void *restrict mem_addr, unsigned char value)
	{ writeb_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_BYTE_INSTRUCTION__ */

#define		write_le_8bits_uncached	writeb_le_uncached
#define		write_le_16bits_uncached	writew_le_uncached
#ifdef __ARCH_64BIT__
#	define	write_le_32bits_uncached	writei_le_uncached
#	define	write_le_64bits_uncached	writel_le_uncached
#else /* __ARCH_32BIT__ */
#	define	write_le_32bits_uncached	writel_le_uncached
#	define	write_le_64bits_uncached	writell_le_uncached
#endif /* __ARCH_64_BIT__ */

/*
 * writel_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LONG_UNCACHED_BE_INSTRUCTION__
#  define writel_be_uncached __arch_writel_be_uncached
extern void __arch_writel_be_uncached (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LONG_UNCACHED_BE_FUNCTION__)
#	define writel_be_uncached __compiler_builtin_writel_be_uncached
#else
static inline void writel_be_uncached (volatile void *restrict mem_addr, unsigned long value)
	{ writel_uncached(mem_addr, cpu_to_be_long(value)); }
#endif /* __ARCH_HAS_WRITE_LONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * writell_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_LLONG_UNCACHED_BE_INSTRUCTION__
#  define writell_be_uncached __arch_writell_be_uncached
extern void __arch_writell_be_uncached (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_LLONG_UNCACHED_BE_FUNCTION__)
#	define writell_be_uncached __compiler_builtin_writell_be_uncached
#else
static inline void writell_be_uncached (volatile void *restrict mem_addr, unsigned long long value)
	{ writell_uncached(mem_addr, cpu_to_be_llong(value)); }
#endif /* __ARCH_HAS_WRITE_LLONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * writei_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_INT_UNCACHED_BE_INSTRUCTION__
extern void __arch_writei_be_uncached (volatile void *restrict mem_addr, unsigned int value);
#  define writei_be_uncached __arch_writei_be_uncached
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_INT_UNCACHED_BE_FUNCTION__)
#	define writei_be_uncached __compiler_builtin_writei_be_uncached
#else
static inline void writei_be_uncached (volatile void *restrict mem_addr, unsigned int value)
	{ writei_uncached(mem_addr, cpu_to_be_int(value)); }
#endif /* __ARCH_HAS_WRITE_INT_UNCACHED_BE_INSTRUCTION__ */

/*
 * writew_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_SHORT_UNCACHED_BE_INSTRUCTION__
#  define writew_be_uncached __arch_writew_be_uncached
extern void __arch_writew_be_uncached (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_SHORT_UNCACHED_BE_FUNCTION__)
#	define writew_be_uncached __compiler_builtin_writew_be_uncached
#else
static inline void writew_be_uncached (volatile void *restrict mem_addr, unsigned short value)
	{ writew_uncached(mem_addr, cpu_to_be_short(value)); }
#endif /* __ARCH_HAS_WRITE_SHORT_INSTRUCTION__ */

/*
 * writeb_be_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_WRITE_BYTE_INSTRUCTION__
#  define writeb_be_uncached __arch_writeb_be_uncached
extern void __arch_writeb_be_uncached (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define writeb_be_uncached __compiler_builtin_writeb_be_uncached
#else
static inline void writeb_be_uncached (volatile void *restrict mem_addr, unsigned char value)
	{ writeb_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_WRITE_BYTE_INSTRUCTION__ */

#define		write_be_8bits_uncached	writeb_be_uncached
#define		write_be_16bits_uncached	writew_be_uncached
#ifdef __ARCH_64BIT__
#	define	write_be_32bits_uncached	writei_be_uncached
#	define	write_be_64bits_uncached	writel_be_uncached
#else /* __ARCH_32BIT__ */
#	define	write_be_32bits_uncached	writel_be_uncached
#	define	write_be_64bits_uncached	writell_be_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Raw Memory Block READ Accessors  |                                                          //
 //  V                                   V                                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * readl_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_LONG_INSTRUCTION__
#  define readl_string __arch_readl_string
extern void __arch_readl_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_LONG_FUNCTION__)
#	define readl_string __compiler_builtin_readl_string
#else
static inline void readl_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned long* src = mem_addr;
	unsigned long* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readl(src++);
}
#endif /* __ARCH_HAS_STRING_READ_LONG_INSTRUCTION__ */

/*
 * readll_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_LLONG_INSTRUCTION__
#  define readl_string __arch_readll_string
extern void __arch_readll_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_LLONG_FUNCTION__)
#	define readl_string __compiler_builtin_readll_string
#else
static inline void readll_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned long long* src = mem_addr;
	unsigned long long* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readll(src++);
}
#endif /* __ARCH_HAS_STRING_READ_LLONG_INSTRUCTION__ */

/*
 * readi_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_INT_INSTRUCTION__
#  define readi_string __arch_readi_string
extern void __arch_readi_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_INT_FUNCTION__)
#	define readi_string __compiler_builtin_readi_string
#else
static inline void readi_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned int* src = mem_addr;
	unsigned int* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readi(src++);
}
#endif /* __ARCH_HAS_STRING_READ_INT_INSTRUCTION__ */

/*
 * readw_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_SHORT_INSTRUCTION__
#  define readw_string __arch_readw_string
extern void __arch_readw_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_SHORT_FUNCTION__)
#	define readw_string __compiler_builtin_readw_string
#else
static inline void readw_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned short* src = mem_addr;
	unsigned short* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readw(src++);
}
#endif /* __ARCH_HAS_STRING_READ_SHORT_INSTRUCTION__ */

/*
 * readb_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_BYTE_INSTRUCTION__
#  define readb_string __arch_readb_string
extern void __arch_readb_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_BYTE_FUNCTION__)
#	define readb_string __compiler_builtin_readb_string
#else
static inline void readb_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned char* src = mem_addr;
	unsigned char* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readb(src++);
}
#endif /* __ARCH_HAS_STRING_READ_BYTE_INSTRUCTION__ */

#define		read_string_8b		readb_string
#define		read_string_16b	readw_string
#ifdef __ARCH_64BIT__
#	define	read_string_32b	readi_string
#	define	read_string_64b 	readl_string
#else /* __ARCH_32BIT__ */
#	define	read_string_32b	readl_string
#	define	read_string_64b	readll_string
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                  _                                                          //
 //  |  Raw Memory Block WRITE Accessors  |                                                         //
 //  V                                    V                                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * writel_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_LONG_INSTRUCTION__
#  define writel_string __arch_writel_string
extern void __arch_writel_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_LONG_FUNCTION__)
#	define writel_string __compiler_builtin_writel_string
#else
static inline void writel_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned long* dest = mem_addr;
	const unsigned long* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writel(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_LONG_INSTRUCTION__ */

/*
 * writell_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_LLONG_INSTRUCTION__
#  define writel_string __arch_writell_string
extern void __arch_writell_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_LLONG_FUNCTION__)
#	define writel_string __compiler_builtin_writell_string
#else
static inline void writell_string
	(volatile void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned long long* dest = mem_addr;
	const unsigned long long* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writell(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_LLONG_INSTRUCTION__ */

/*
 * writei_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_INT_INSTRUCTION__
#  define writei_string __arch_writei_string
extern void __arch_writei_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_INT_FUNCTION__)
#	define writei_string __compiler_builtin_writei_string
#else
static inline void writei_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned int* dest = mem_addr;
	const unsigned int* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writei(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_INT_INSTRUCTION__ */

/*
 * writew_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_SHORT_INSTRUCTION__
#  define writew_string __arch_writew_string
extern void __arch_writew_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_SHORT_FUNCTION__)
#	define writew_string __compiler_builtin_writew_string
#else
static inline void writew_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned short* dest = mem_addr;
	const unsigned short* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writew(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_SHORT_INSTRUCTION__ */

/*
 * writeb_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_BYTE_INSTRUCTION__
#  define writeb_string __arch_writeb_string
extern void __arch_writeb_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_BYTE_FUNCTION__)
#	define writeb_string __compiler_builtin_writeb_string
#else
static inline void writeb_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned char* dest = mem_addr;
	const unsigned char* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writeb(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_BYTE_INSTRUCTION__ */

#define		write_string_8b	writeb_string
#define		write_string_16b	writew_string
#ifdef __ARCH_64BIT__
#	define	write_string_32b	writei_string
#	define	write_string_64b	writel_string
#else /* __ARCH_32BIT__ */
#	define	write_string_32b	writel_string
#	define	write_string_64b	writell_string
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                      _                                                      //
 //  |  Uncached Memory Block READ Accessors  |                                                     //
 //  V                                        V                                                     //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * readl_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_UNCACHED_LONG_INSTRUCTION__
#  define readl_string_uncached __arch_readl_string_uncached
extern void __arch_readl_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_UNCACHED_LONG_FUNCTION__)
#	define readl_string_uncached __compiler_builtin_readl_string_uncached
#else
static inline void readl_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned long* src = mem_addr;
	unsigned long* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readl_uncached(src++);
}
#endif /* __ARCH_HAS_STRING_READ_UNCACHED_LONG_INSTRUCTION__ */

/*
 * readll_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_UNCACHED_LLONG_INSTRUCTION__
#  define readl_string_uncached __arch_readll_string_uncached
extern void __arch_readll_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_UNCACHED_LLONG_FUNCTION__)
#	define readl_string_uncached __compiler_builtin_readll_string_uncached
#else
static inline void readll_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned long long* src = mem_addr;
	unsigned long long* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readll_uncached(src++);
}
#endif /* __ARCH_HAS_STRING_READ_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * readi_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_UNCACHED_INT_INSTRUCTION__
#  define readi_string_uncached __arch_readi_string_uncached
extern void __arch_readi_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_UNCACHED_INT_FUNCTION__)
#	define readi_string_uncached __compiler_builtin_readi_string_uncached
#else
static inline void readi_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned int* src = mem_addr;
	unsigned int* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readi_uncached(src++);
}
#endif /* __ARCH_HAS_STRING_READ_UNCACHED_INT_INSTRUCTION__ */

/*
 * readw_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_UNCACHED_SHORT_INSTRUCTION__
#  define readw_string_uncached __arch_readw_string_uncached
extern void __arch_readw_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_UNCACHED_SHORT_FUNCTION__)
#	define readw_string_uncached __compiler_builtin_readw_string_uncached
#else
static inline void readw_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned short* src = mem_addr;
	unsigned short* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readw_uncached(src++);
}
#endif /* __ARCH_HAS_STRING_READ_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * readb_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_READ_UNCACHED_BYTE_INSTRUCTION__
#  define readb_string_uncached __arch_readb_string_uncached
extern void __arch_readb_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_READ_UNCACHED_BYTE_FUNCTION__)
#	define readb_string_uncached __compiler_builtin_readb_string_uncached
#else
static inline void readb_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile const unsigned char* src = mem_addr;
	unsigned char* dest = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		*dest++ = readb_uncached(src++);
}
#endif /* __ARCH_HAS_STRING_READ_UNCACHED_BYTE_INSTRUCTION__ */

#define		read_string_uncached_8b		readb_string_uncached
#define		read_string_uncached_16b	readw_string_uncached
#ifdef __ARCH_64BIT__
#	define	read_string_uncached_32b	readi_string_uncached
#	define	read_string_uncached_64b 	readl_string_uncached
#else /* __ARCH_32BIT__ */
#	define	read_string_uncached_32b	readl_string_uncached
#	define	read_string_uncached_64b	readll_string_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Uncached Memory Block WRITE Accessors  |                                                    //
 //  V                                         V                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * writel_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_UNCACHED_LONG_INSTRUCTION__
#  define writel_string_uncached __arch_writel_string_uncached
extern void __arch_writel_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_UNCACHED_LONG_FUNCTION__)
#	define writel_string_uncached __compiler_builtin_writel_string_uncached
#else
static inline void writel_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned long* dest = mem_addr;
	const unsigned long* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writel_uncached(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_UNCACHED_LONG_INSTRUCTION__ */

/*
 * writell_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_UNCACHED_LLONG_INSTRUCTION__
#  define writell_string_uncached __arch_writell_string_uncached
extern void __arch_writell_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_UNCACHED_LLONG_FUNCTION__)
#	define writell_string_uncached __compiler_builtin_writell_string_uncached
#else
static inline void writell_string_uncached
	(volatile void *restrict mem_addr, void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned long long* dest = mem_addr;
	const unsigned long long* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writell_uncached(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * writei_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_UNCACHED_INT_INSTRUCTION__
#  define writei_string_uncached __arch_writei_string_uncached
extern void __arch_writei_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_UNCACHED_INT_FUNCTION__)
#	define writei_string_uncached __compiler_builtin_writei_string_uncached
#else
static inline void writei_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned int* dest = mem_addr;
	const unsigned int* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writei_uncached(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_UNCACHED_INT_INSTRUCTION__ */

/*
 * writew_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_UNCACHED_SHORT_INSTRUCTION__
#  define writew_string_uncached __arch_writew_string_uncached
extern void __arch_writew_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_UNCACHED_SHORT_FUNCTION__)
#	define writew_string_uncached __compiler_builtin_writew_string_uncached
#else
static inline void writew_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned short* dest = mem_addr;
	const unsigned short* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writew_uncached(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * writeb_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_STRING_WRITE_UNCACHED_BYTE_INSTRUCTION__
#  define writeb_string_uncached __arch_writeb_string_uncached
extern void __arch_writeb_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_BUILTIN_STRING_WRITE_UNCACHED_BYTE_FUNCTION__)
#	define writeb_string_uncached __compiler_builtin_writeb_string_uncached
#else
static inline void writeb_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
{
	function_precondition ( mem_addr != NULL );
	function_precondition ( buffer != NULL );

	volatile unsigned char* dest = mem_addr;
	const unsigned char* src = buffer;

	for ( register size_t idx = 0; idx < count; ++idx )
		writeb_uncached(dest++, *src++);
}
#endif /* __ARCH_HAS_STRING_WRITE_UNCACHED_BYTE_INSTRUCTION__ */

#define		write_string_uncached_8b	writeb_string_uncached
#define		write_string_uncached_16b	writew_string_uncached
#ifdef __ARCH_64BIT__
#	define	write_string_uncached_32b	writei_string_uncached
#	define	write_string_uncached_64b	writel_string_uncached
#else /* __ARCH_32BIT__ */
#	define	write_string_uncached_32b	writel_string_uncached
#	define	write_string_uncached_64b	writell_string_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/********************************************************************************************************
 * Function Name : read
 * Description   : Read data to @buffer from the memory area @mem_addr with a given length @length.
 ********************************************************************************************************/

static inline void
read (volatile const void *restrict mem_addr, void* buffer, size_t length)
{
	switch ( length ) {

	case 1:
		* (unsigned char*) buffer = readb(mem_addr);
		return;

	case sizeof(short):
		* (unsigned short*) buffer = readw(mem_addr);
		return;

	case sizeof(int):
		* (unsigned int*) buffer = readi(mem_addr);
		return;

	case sizeof(long long):
		* (unsigned long long*) buffer = readll(mem_addr);
		return;

	default:
		break;

	}

	const size_t n_longs = length / sizeof(long);
	const unsigned char n_bytes = length % sizeof(long);
	unsigned long* buflp = buffer;

	readl_string(mem_addr, buflp, n_longs);		/* read using the native word length */
	readb_string(mem_addr, buflp + n_longs, n_bytes);	/* and complete leftover bytes */
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : write
 * Description   : Write data from @buffer to the memory area @mem_addr with a given length @length.
 *******************************************************************************************************/

static inline void
write (volatile void *restrict mem_addr, const void* buffer, size_t length)
{
	switch ( length ) {

	case 1:
		writeb(mem_addr, * (unsigned char*) buffer);
		return;

	case sizeof(short):
		writew(mem_addr, * (unsigned short*) buffer);
		return;

	case sizeof(int):
		writei(mem_addr, * (unsigned int*) buffer);
		return;

	case sizeof(long long):
		writell(mem_addr, * (unsigned long long*) buffer);
		return;

	default:
		break;

	}

	const size_t n_longs = length / sizeof(long);
	const unsigned char n_bytes = length % sizeof(long);
	unsigned const long* buflp = buffer;

	writel_string(mem_addr, buflp, n_longs);		/* write using the native word length */
	writeb_string(mem_addr, buflp + n_longs, n_bytes);	/* and complete leftover bytes */
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : read_uncached
 * Description   : Read data to @buffer from the memory area @mem_addr with a given length @length
 *                 bypassing the (data) cache units (e.g. L1 and L2).
 *******************************************************************************************************/

static inline void
read_uncached (volatile const void *restrict mem_addr, void* buffer, size_t length)
{
	switch ( length ) {

	case 1:
		* (unsigned char*) buffer = readb_uncached(mem_addr);
		return;

	case sizeof(short):
		* (unsigned short*) buffer = readw_uncached(mem_addr);
		return;

	case sizeof(int):
		* (unsigned int*) buffer = readi_uncached(mem_addr);
		return;

	case sizeof(long long):
		* (unsigned long long*) buffer = readll_uncached(mem_addr);
		return;

	default:
		break;

	}

	const size_t n_longs = length / sizeof(long);
	const unsigned char n_bytes = length % sizeof(long);
	unsigned long* buflp = buffer;

	readl_string_uncached(mem_addr, buflp, n_longs);		/* read_uncached using the native word length */
	readb_string_uncached(mem_addr, buflp + n_longs, n_bytes);	/* and complete leftover bytes */
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : write_uncached
 * Description   : Write data from @buffer to the memory area @mem_addr with a given length @length
 *                 bypassing the (data) cache units (e.g. L1 and L2).
 *********************************************************************************************************/

static inline void
write_uncached (volatile void *restrict mem_addr, const void* buffer, size_t length)
{
	switch ( length ) {

	case 1:
		writeb_uncached(mem_addr, * (unsigned char*) buffer);
		return;

	case sizeof(short):
		writew_uncached(mem_addr, * (unsigned short*) buffer);
		return;

	case sizeof(int):
		writei_uncached(mem_addr, * (unsigned int*) buffer);
		return;

	case sizeof(long long):
		writell_uncached(mem_addr, * (unsigned long long*) buffer);
		return;

	default:
		break;

	}

	const size_t n_longs = length / sizeof(long);
	const unsigned char n_bytes = length % sizeof(long);
	unsigned const long* buflp = buffer;

	writel_string_uncached(mem_addr, buflp, n_longs);		/* write_uncached using the native word length */
	writeb_string_uncached(mem_addr, buflp + n_longs, n_bytes);	/* and complete leftover bytes */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_PRIMITIVES_IO_H__ */
