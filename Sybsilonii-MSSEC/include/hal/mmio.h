
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    mmio.h                                                                          **
 **  Description: Generic memory-mapped I/O (MMIO) access functions for reading from and writing  **
 **               into memory-mapped I/O and peripheral devices.                                  **
 ** _____________________________________________________________________________________________ **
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
#if !defined ( __SYBSILONII_HAL_MMIO_H__ )
#define __SYBSILONII_HAL_MMIO_H__ __FILE__

#if !defined(__KERNEL__) && !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <architecture/hal/mmio.h>
#include <compiler/builtins/mmio.h>
#include <primitives/io.h>
#include <system/byte_ordering.h>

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

static inline void mmio_read (volatile const void *restrict mem_addr, void* buffer, size_t length);
static inline void mmio_write (volatile void *restrict mem_addr, const void* buffer, size_t length);
static inline void mmio_read_uncached (volatile const void *restrict mem_addr, void* buffer, size_t length);
static inline void mmio_write_uncached (volatile void *restrict mem_addr, const void* buffer, size_t length);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Memory-mapped I/O READ data transfers  |                                                    //
 //  V                                         V                                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_readl
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LONG_INSTRUCTION__
#  define mmio_readl __arch_mmio_readl
extern unsigned long __arch_mmio_readl (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LONG_FUNCTION__)
#	define mmio_readl __compiler_builtin_mmio_readl
#else
static inline unsigned long mmio_readl (volatile const void *restrict mem_addr)
	{ return readl(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_LONG_INSTRUCTION__ */

/*
 * mmio_readll
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LLONG_INSTRUCTION__
#  define mmio_readl __arch_mmio_readll
extern unsigned long long __arch_mmio_readll (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LLONG_FUNCTION__)
#	define mmio_readl __compiler_builtin_mmio_readll
#else
static inline unsigned long long mmio_readll (volatile const void *restrict mem_addr)
	{ return readll(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_LLONG_INSTRUCTION__ */

/*
 * mmio_readi
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_INT_INSTRUCTION__
#  define mmio_readi __arch_mmio_readi
extern unsigned int __arch_mmio_readi (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_INT_FUNCTION__)
#	define mmio_readi __compiler_builtin_mmio_readi
#else
static inline unsigned int mmio_readi (volatile const void *restrict mem_addr)
	{ return readi(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_INT_INSTRUCTION__ */

/*
 * mmio_readw
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_SHORT_INSTRUCTION__
#  define mmio_readw __arch_mmio_readw
extern unsigned short __arch_mmio_readw (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_SHORT_FUNCTION__)
#	define mmio_readw __compiler_builtin_mmio_readw
#else
static inline unsigned short mmio_readw (volatile const void *restrict mem_addr)
	{ return readw(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_SHORT_INSTRUCTION__ */

/*
 * mmio_readb
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_BYTE_INSTRUCTION__
#  define mmio_readb __arch_mmio_readb
extern unsigned char __arch_mmio_readb (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_BYTE_FUNCTION__)
#	define mmio_readb __compiler_builtin_mmio_readb
#else
static inline unsigned char mmio_readb (volatile const void *restrict mem_addr)
	{ return readb(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_BYTE_INSTRUCTION__ */

#define		mmio_read_uint8bit	mmio_readb
#define		mmio_read_uint16bit	mmio_readw
#ifdef __ARCH_64BIT__
#	define	mmio_read_uint32bit	mmio_readi
#	define	mmio_read_uint64bit 	mmio_readl
#else /* __ARCH_32BIT__ */
#	define	mmio_read_uint32bit	mmio_readl
#	define	mmio_read_uint64bit	mmio_readll
#endif /* __ARCH_64_BIT__ */

#define		mmio_read_int8bit		mmio_readb
#define		mmio_read_int16bit	mmio_readw
#ifdef __ARCH_64BIT__
#	define	mmio_read_int32bit	mmio_readi
#	define	mmio_read_int64bit 	mmio_readl
#else /* __ARCH_32BIT__ */
#	define	mmio_read_int32bit	mmio_readl
#	define	mmio_read_int64bit	mmio_readll
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                 _                                                           //
 //  |  Raw Memory WRITE data transfers  |                                                          //
 //  V                                   V                                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_writel
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LONG_INSTRUCTION__
#  define mmio_writel __arch_mmio_writel
extern void __arch_mmio_writel (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LONG_FUNCTION__)
#	define mmio_writel __compiler_builtin_mmio_writel
#else
static inline void mmio_writel (volatile void *restrict mem_addr, unsigned long value)
	{ writel(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_LONG_INSTRUCTION__ */

/*
 * mmio_writell
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LLONG_INSTRUCTION__
#  define mmio_writel __arch_mmio_writell
extern void __arch_mmio_writell (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LLONG_FUNCTION__)
#	define mmio_writel __compiler_builtin_mmio_writell
#else
static inline void mmio_writell (volatile void *restrict mem_addr, unsigned long long value)
	{ writell(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_LLONG_INSTRUCTION__ */

/*
 * mmio_writei
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_INT_INSTRUCTION__
#  define mmio_writei __arch_mmio_writei
extern void __arch_mmio_writei (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_INT_FUNCTION__)
#	define mmio_writei __compiler_builtin_mmio_writei
#else
static inline void mmio_writei (volatile void *restrict mem_addr, unsigned int value)
	{ writei(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_INT_INSTRUCTION__ */

/*
 * mmio_writew
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_SHORT_INSTRUCTION__
#  define mmio_writew __arch_mmio_writew
extern void __arch_mmio_writew (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_SHORT_FUNCTION__)
#	define mmio_writew __compiler_builtin_mmio_writew
#else
static inline void mmio_writew (volatile void *restrict mem_addr, unsigned short value)
	{ writew(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__
#  define mmio_writeb __arch_mmio_writeb
extern void __arch_mmio_writeb (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define mmio_writeb __compiler_builtin_mmio_writeb
#else
static inline void mmio_writeb (volatile void *restrict mem_addr, unsigned char value)
	{ writeb(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__ */

#define		mmio_write_uint8bit	mmio_writeb
#define		mmio_write_uint16bit	mmio_writew
#ifdef __ARCH_64BIT__
#	define	mmio_write_uint32bit	mmio_writei
#	define	mmio_write_uint64bit	mmio_writel
#else /* __ARCH_32BIT__ */
#	define	mmio_write_uint32bit	mmio_writel
#	define	mmio_write_uint64bit	mmio_writell
#endif /* __ARCH_64_BIT__ */

#define		mmio_write_int8bit	mmio_writeb
#define		mmio_write_int16bit	mmio_writew
#ifdef __ARCH_64BIT__
#	define	mmio_write_int32bit	mmio_writei
#	define	mmio_write_int64bit	mmio_writel
#else /* __ARCH_32BIT__ */
#	define	mmio_write_int32bit	mmio_writel
#	define	mmio_write_int64bit	mmio_writell
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                       _                                                     //
 //  |  Transformed Memory READ data transfers  |                                                   //
 //  V                                          V                                                   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Read data is transformed to little-endian if needed on the host platform
 * (i.e. on big-endian host platforms such as PowerPC byte swapping will take place,
 * otherwise, on little-endian host platforms such as Intel 86 no operation will
 * take place beyond the data transfer (mmio_read).)
 */

/*
 * mmio_readl_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LONG_LE_INSTRUCTION__
#  define mmio_readl_le __arch_mmio_readl_le
extern unsigned long __arch_mmio_readl_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LONG_LE_FUNCTION__)
#	define mmio_readl_le __compiler_builtin_mmio_readl_le
#else
static inline unsigned long mmio_readl_le (volatile const void *restrict mem_addr)
	{ return le_long_to_cpu(mmio_readl(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LONG_LE_INSTRUCTION__ */

/*
 * mmio_readll_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LLONG_LE_INSTRUCTION__
#  define mmio_readll_le __arch_mmio_readll_le
extern unsigned long long __arch_mmio_readll_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LLONG_LE_FUNCTION__)
#	define mmio_readll_le __compiler_builtin_mmio_readll_le
#else
static inline unsigned long long mmio_readll_le (volatile const void *restrict mem_addr)
	{ return le_llong_to_cpu(mmio_readll(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LLONG_LE_INSTRUCTION__ */

/*
 * mmio_readi_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_INT_LE_INSTRUCTION__
#  define mmio_readi_le __arch_mmio_readi_le
extern unsigned int __arch_mmio_readi_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_INT_LE_FUNCTION__)
#	define mmio_readi_le __compiler_builtin_mmio_readi_le
#else
static inline unsigned int mmio_readi_le (volatile const void *restrict mem_addr)
	{ return le_int_to_cpu(mmio_readi(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_INT_LE_INSTRUCTION__ */

/*
 * mmio_readw_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_SHORT_LE_INSTRUCTION__
#  define mmio_readw_le __arch_mmio_readw_le
extern unsigned short __arch_mmio_readw_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_SHORT_LE_FUNCTION__)
#	define mmio_readw_le __compiler_builtin_mmio_readw_le
#else
static inline unsigned short mmio_readw_le (volatile const void *restrict mem_addr)
	{ return le_short_to_cpu(mmio_readw(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_SHORT_LE_INSTRUCTION__ */

/*
 * mmio_readb_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_BYTE_LE_INSTRUCTION__
#  define mmio_readb_le __arch_mmio_readb_le
extern unsigned char __arch_mmio_readb_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_BYTE_LE_FUNCTION__)
#	define mmio_readb_le __compiler_builtin_mmio_readb_le
#else
static inline unsigned char mmio_readb_le (volatile const void *restrict mem_addr)
	{ return mmio_readb(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_BYTE_LE_INSTRUCTION__ */

#define		mmio_read_le8b		mmio_readb_le
#define		mmio_read_le16b	mmio_readw_le
#ifdef __ARCH_64BIT__
#	define	mmio_read_le32b	mmio_readi_le
#	define	mmio_read_le64b	mmio_readl_le
#else /* __ARCH_32BIT__ */
#	define	mmio_read_le32b	mmio_readl_le
#	define	mmio_read_le64b	mmio_readll_le
#endif /* __ARCH_64_BIT__ */

/*
 * Read data is transformed to big-endian if needed on the host platform
 * (i.e. on little-endian host platforms such as Intel x86 byte swapping will take place,
 * otherwise, on big-endian host platforms such as PowerPC no operation will take place
 * beyond the data transfer (mmio_read).)
 */

/*
 * mmio_readl_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LONG_BE_INSTRUCTION__
#  define mmio_readl_be __arch_mmio_readl_be
extern unsigned long __arch_mmio_readl_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LONG_BE_FUNCTION__)
#	define mmio_readl_be __compiler_builtin_mmio_readl_be
#else
static inline unsigned long mmio_readl_be (volatile const void *restrict mem_addr)
	{ return be_long_to_cpu(mmio_readl(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LONG_BE_INSTRUCTION__ */

/*
 * mmio_readll_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LLONG_BE_INSTRUCTION__
#  define mmio_readll_be __arch_mmio_readll_be
extern unsigned long long __arch_mmio_readll_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LLONG_BE_FUNCTION__)
#	define mmio_readll_be __compiler_builtin_mmio_readll_be
#else
static inline unsigned long long mmio_readll_be (volatile const void *restrict mem_addr)
	{ return be_llong_to_cpu(mmio_readll(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LLONG_BE_INSTRUCTION__ */

/*
 * mmio_readi_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_INT_BE_INSTRUCTION__
#  define mmio_readi_be __arch_mmio_readi_be
extern unsigned int __arch_mmio_readi_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_INT_BE_FUNCTION__)
#	define mmio_readi_be __compiler_builtin_mmio_readi_be
#else
static inline unsigned int mmio_readi_be (volatile const void *restrict mem_addr)
	{ return be_int_to_cpu(mmio_readi(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_INT_BE_INSTRUCTION__ */

/*
 * mmio_readw_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_SHORT_BE_INSTRUCTION__
#  define mmio_readw_be __arch_mmio_readw_be
extern unsigned short __arch_mmio_readw_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_SHORT_BE_FUNCTION__)
#	define mmio_readw_be __compiler_builtin_mmio_readw_be
#else
static inline unsigned short mmio_readw_be (volatile const void *restrict mem_addr)
	{ return be_short_to_cpu(mmio_readw(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_SHORT_BE_INSTRUCTION__ */

/*
 * mmio_readb_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_BYTE_BE_INSTRUCTION__
#  define mmio_readb_be __arch_mmio_readb_be
extern unsigned char __arch_mmio_readb_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_BYTE_BE_FUNCTION__)
#	define mmio_readb_be __compiler_builtin_mmio_readb_be
#else
static inline unsigned char mmio_readb_be (volatile const void *restrict mem_addr)
	{ return mmio_readb(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_BYTE_BE_INSTRUCTION__ */

#define		mmio_read_be8b		mmio_readb_be
#define		mmio_read_be16b	mmio_readw_be
#ifdef __ARCH_64BIT__
#	define	mmio_read_be32b	mmio_readi_be
#	define	mmio_read_be64b	mmio_readl_be
#else /* __ARCH_32BIT__ */
#	define	mmio_read_be32b	mmio_readl_be
#	define	mmio_read_be64b	mmio_readll_be
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                        _                                                    //
 //  |  Transformed Memory WRITE data transfers  |                                                  //
 //  V                                           V                                                  //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * Write data is transformed to little-endian if needed on the host platform
 * (i.e. on big-endian host platforms such as PowerPC byte swapping will take place,
 * otherwise, on little-endian host platforms such as Intel 86 no operation will
 * take place beyond the data transfer (mmio_write).)
 */

/*
 * mmio_writel_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LONG_LE_INSTRUCTION__
#  define mmio_writel_le __arch_mmio_writel_le
extern void __arch_mmio_writel_le (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LONG_LE_FUNCTION__)
#	define mmio_writel_le __compiler_builtin_mmio_writel_le
#else
static inline void mmio_writel_le (volatile void *restrict mem_addr, unsigned long value)
	{ mmio_writel(mem_addr, cpu_to_le_long(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LONG_LE_INSTRUCTION__ */

/*
 * mmio_writell_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LLONG_LE_INSTRUCTION__
#  define mmio_writell_le __arch_mmio_writell_le
extern void __arch_mmio_writell_le (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LLONG_LE_FUNCTION__)
#	define mmio_writell_le __compiler_builtin_mmio_writell_le
#else
static inline void mmio_writell_le (volatile void *restrict mem_addr, unsigned long long value)
	{ mmio_writell(mem_addr, cpu_to_le_llong(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LLONG_LE_INSTRUCTION__ */

/*
 * mmio_writei_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_INT_LE_INSTRUCTION__
#  define mmio_writei_le __arch_mmio_writei_le
extern void __arch_mmio_writei_le (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_INT_LE_FUNCTION__)
#	define mmio_writei_le __compiler_builtin_mmio_writei_le
#else
static inline void mmio_writei_le (volatile void *restrict mem_addr, unsigned int value)
	{ mmio_writei(mem_addr, cpu_to_le_int(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_INT_LE_INSTRUCTION__ */

/*
 * mmio_writew_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_SHORT_LE_INSTRUCTION__
#  define mmio_writew_le __arch_mmio_writew_le
extern void __arch_mmio_writew_le (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_SHORT_LE_FUNCTION__)
#	define mmio_writew_le __compiler_builtin_mmio_writew_le
#else
static inline void mmio_writew_le (volatile void *restrict mem_addr, unsigned short value)
	{ mmio_writew(mem_addr, cpu_to_le_short(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__
#  define mmio_writeb_le __arch_mmio_writeb_le
extern void __arch_mmio_writeb_le (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define mmio_writeb_le __compiler_builtin_mmio_writeb_le
#else
static inline void mmio_writeb_le (volatile void *restrict mem_addr, unsigned char value)
	{ mmio_writeb(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__ */

#define		mmio_write_le8b	mmio_writeb_le
#define		mmio_write_le16b	mmio_writew_le
#ifdef __ARCH_64BIT__
#	define	mmio_write_le32b	mmio_writei_le
#	define	mmio_write_le64b	mmio_writel_le
#else /* __ARCH_32BIT__ */
#	define	mmio_write_le32b	mmio_writel_le
#	define	mmio_write_le64b	mmio_writell_le
#endif /* __ARCH_64_BIT__ */

/*
 * Write data is transformed to big-endian if needed on the host platform
 * (i.e. on little-endian host platforms such as Intel x86 byte swapping will take place,
 * otherwise, on big-endian host platforms such as PowerPC no operation will take place
 * beyond the data transfer (mmio_write).)
 */

/*
 * mmio_writel_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LONG_BE_INSTRUCTION__
#  define mmio_writel_be __arch_mmio_writel_be
extern void __arch_mmio_writel_be (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LONG_BE_FUNCTION__)
#	define mmio_writel_be __compiler_builtin_mmio_writel_be
#else
static inline void mmio_writel_be (volatile void *restrict mem_addr, unsigned long value)
	{ mmio_writel(mem_addr, cpu_to_be_long(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LONG_BE_INSTRUCTION__ */

/*
 * mmio_writell_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LLONG_BE_INSTRUCTION__
#  define mmio_writell_be __arch_mmio_writell_be
extern void __arch_mmio_writell_be (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LLONG_BE_FUNCTION__)
#	define mmio_writell_be __compiler_builtin_mmio_writell_be
#else
static inline void mmio_writell_be (volatile void *restrict mem_addr, unsigned long long value)
	{ mmio_writell(mem_addr, cpu_to_be_llong(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LLONG_BE_INSTRUCTION__ */

/*
 * mmio_writei_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_INT_BE_INSTRUCTION__
#  define mmio_writei_be __arch_mmio_writei_be
extern void __arch_mmio_writei_be (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_INT_BE_FUNCTION__)
#	define mmio_writei_be __compiler_builtin_mmio_writei_be
#else
static inline void mmio_writei_be (volatile void *restrict mem_addr, unsigned int value)
	{ mmio_writei(mem_addr, cpu_to_be_int(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_INT_BE_INSTRUCTION__ */

/*
 * mmio_writew_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_SHORT_BE_INSTRUCTION__
#  define mmio_writew_be __arch_mmio_writew_be
extern void __arch_mmio_writew_be (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_SHORT_BE_FUNCTION__)
#	define mmio_writew_be __compiler_builtin_mmio_writew_be
#else
static inline void mmio_writew_be (volatile void *restrict mem_addr, unsigned short value)
	{ mmio_writew(mem_addr, cpu_to_be_short(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__
#  define mmio_writeb_be __arch_mmio_writeb_be
extern void __arch_mmio_writeb_be (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define mmio_writeb_be __compiler_builtin_mmio_writeb_be
#else
static inline void mmio_writeb_be (volatile void *restrict mem_addr, unsigned char value)
	{ mmio_writeb(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__ */

#define		mmio_write_be8b	mmio_writeb_be
#define		mmio_write_be16b	mmio_writew_be
#ifdef __ARCH_64BIT__
#	define	mmio_write_be32b	mmio_writei_be
#	define	mmio_write_be64b	mmio_writel_be
#else /* __ARCH_32BIT__ */
#	define	mmio_write_be32b	mmio_writel_be
#	define	mmio_write_be64b	mmio_writell_be
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                     _                                                       //
 //  |  Uncached Memory READ data transfers  |                                                      //
 //  V                                       V                                                      //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * This function mmio_read memory area bypassing the cache units
 * if supported by the architecture (specifically the ISA).
 */

/*
 * mmio_readl_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_UNCACHED_LONG_INSTRUCTION__
#  define mmio_readl_uncached __arch_mmio_readl_uncached
extern unsigned long __arch_mmio_readl_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_UNCACHED_LONG_FUNCTION__)
#	define mmio_readl_uncached __compiler_builtin_uncached_mmio_readl
#else
static inline unsigned long mmio_readl_uncached (volatile const void *restrict mem_addr)
	{ return readl_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_UNCACHED_LONG_INSTRUCTION__ */

/*
 * mmio_readll_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_UNCACHED_LLONG_INSTRUCTION__
#  define mmio_readll_uncached __arch_mmio_readll_uncached
extern unsigned long long __arch_mmio_readll_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_UNCACHED_LLONG_FUNCTION__)
#	define mmio_readll_uncached __compiler_builtin_uncached_mmio_readll
#else
static inline unsigned long long mmio_readll_uncached (volatile const void *restrict mem_addr)
	{ return readll_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * mmio_readi_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_UNCACHED_INT_INSTRUCTION__
#  define mmio_readi_uncached __arch_mmio_readi_uncached
extern unsigned int __arch_mmio_readi_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_UNCACHED_INT_FUNCTION__)
#	define mmio_readi_uncached __compiler_builtin_uncached_mmio_readi
#else
static inline unsigned int mmio_readi_uncached (volatile const void *restrict mem_addr)
	{ return readi_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_UNCACHED_INT_INSTRUCTION__ */

/*
 * mmio_readw_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_UNCACHED_SHORT_INSTRUCTION__
#  define mmio_readw_uncached __arch_mmio_readw_uncached
extern unsigned short __arch_mmio_readw_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_UNCACHED_SHORT_FUNCTION__)
#	define mmio_readw_uncached __compiler_builtin_uncached_mmio_readw
#else
static inline unsigned short mmio_readw_uncached (volatile const void *restrict mem_addr)
	{ return readw_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * mmio_readb_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_UNCACHED_BYTE_INSTRUCTION__
#  define mmio_readb_uncached __arch_mmio_readb_uncached
extern unsigned char __arch_mmio_readb_uncached (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_UNCACHED_BYTE_FUNCTION__)
#	define mmio_readb_uncached __compiler_builtin_uncached_mmio_readb
#else
static inline unsigned char mmio_readb_uncached (volatile const void *restrict mem_addr)
	{ return readb_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_UNCACHED_BYTE_INSTRUCTION__ */

#define		mmio_read_8bits_uncached	mmio_readb_uncached
#define		mmio_read_16bits_uncached	mmio_readw_uncached
#ifdef __ARCH_64BIT__
#	define	mmio_read_32bits_uncached	mmio_readi_uncached
#	define	mmio_read_64bits_uncached	mmio_readl_uncached
#else /* __ARCH_32BIT__ */
#	define	mmio_read_32bits_uncached	mmio_readl_uncached
#	define	mmio_read_64bits_uncached	mmio_readll_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                      _                                                      //
 //  |  Uncached Memory WRITE data transfers  |                                                     //
 //  V                                        V                                                     //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * This function mmio_write to memory area bypassing the cache units
 * if supported by the architecture (specifically the ISA).
 */

/*
 * mmio_writel_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_UNCACHED_LONG_INSTRUCTION__
#  define mmio_writel_uncached __arch_mmio_writel_uncached
extern void __arch_mmio_writel_uncached (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_UNCACHED_LONG_FUNCTION__)
#	define mmio_writel_uncached __compiler_builtin_mmio_writel_uncached
#else
static inline void mmio_writel_uncached (volatile void *restrict mem_addr, unsigned long value)
	{ writel_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_UNCACHED_LONG_INSTRUCTION__ */

/*
 * mmio_writell_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_UNCACHED_LLONG_INSTRUCTION__
#  define mmio_writell_uncached __arch_mmio_writell_uncached
extern void __arch_mmio_writell_uncached (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_UNCACHED_LLONG_FUNCTION__)
#	define mmio_writell_uncached __compiler_builtin_mmio_writell_uncached
#else
static inline void mmio_writell_uncached (volatile void *restrict mem_addr, unsigned long long value)
	{ writell_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * mmio_writei_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_UNCACHED_INT_INSTRUCTION__
#  define mmio_writei_uncached __arch_mmio_writei_uncached
extern void __arch_mmio_writei_uncached (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_UNCACHED_INT_FUNCTION__)
#	define mmio_writei_uncached __compiler_builtin_mmio_writei_uncached
#else
static inline void mmio_writei_uncached (volatile void *restrict mem_addr, unsigned int value)
	{ writei_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_UNCACHED_INT_INSTRUCTION__ */

/*
 * mmio_writew_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_UNCACHED_SHORT_INSTRUCTION__
#  define mmio_writew_uncached __arch_mmio_writew_uncached
extern void __arch_mmio_writew_uncached (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_UNCACHED_SHORT_FUNCTION__)
#	define mmio_writew_uncached __compiler_builtin_mmio_writew_uncached
#else
static inline void mmio_writew_uncached (volatile void *restrict mem_addr, unsigned short value)
	{ writew_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_UNCACHED_BYTE_INSTRUCTION__
#  define mmio_writeb_uncached __arch_mmio_writeb_uncached
extern void __arch_mmio_writeb_uncached (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_UNCACHED_BYTE_FUNCTION__)
#	define mmio_writeb_uncached __compiler_builtin_mmio_writeb_uncached
#else
static inline void mmio_writeb_uncached (volatile void *restrict mem_addr, unsigned char value)
	{ writeb_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_UNCACHED_BYTE_INSTRUCTION__ */

#define		mmio_write_8bits_uncached	mmio_writeb_uncached
#define		mmio_write_16bits_uncached	mmio_writew_uncached
#ifdef __ARCH_64BIT__
#	define	mmio_write_32bits_uncached	mmio_writei_uncached
#	define	mmio_write_64bits_uncached	mmio_writel_uncached
#else /* __ARCH_32BIT__ */
#	define	mmio_write_32bits_uncached	mmio_writel_uncached
#	define	mmio_write_64bits_uncached	mmio_writell_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                _                                            //
 //  |  Uncached Transformed Memory READ data transfers  |                                          //
 //  V                                                   V                                          //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_readl_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LONG_UNCACHED_LE_INSTRUCTION__
#  define mmio_readl_uncached_le __arch_mmio_readl_uncached_le
extern unsigned long __arch_mmio_readl_uncached_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LONG_UNCACHED_LE_FUNCTION__)
#	define mmio_readl_uncached_le __compiler_builtin_mmio_readl_uncached_le
#else
static inline unsigned long mmio_readl_uncached_le (volatile const void *restrict mem_addr)
	{ return le_long_to_cpu(mmio_readl_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_readll_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LLONG_UNCACHED_LE_INSTRUCTION__
#  define mmio_readll_uncached_le __arch_mmio_readll_uncached_le
extern unsigned long long __arch_mmio_readll_uncached_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LLONG_UNCACHED_LE_FUNCTION__)
#	define mmio_readll_uncached_le __compiler_builtin_mmio_readll_uncached_le
#else
static inline unsigned long long mmio_readll_uncached_le (volatile const void *restrict mem_addr)
	{ return le_llong_to_cpu(mmio_readll_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LLONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_readi_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_INT_UNCACHED_LE_INSTRUCTION__
#  define mmio_readi_uncached_le __arch_mmio_readi_uncached_le
extern unsigned int __arch_mmio_readi_uncached_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_INT_UNCACHED_LE_FUNCTION__)
#	define mmio_readi_uncached_le __compiler_builtin_mmio_readi_uncached_le
#else
static inline unsigned int mmio_readi_uncached_le (volatile const void *restrict mem_addr)
	{ return le_int_to_cpu(mmio_readi_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_INT_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_readw_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_SHORT_UNCACHED_LE_INSTRUCTION__
#  define mmio_readw_uncached_le __arch_mmio_readw_uncached_le
extern unsigned short __arch_mmio_readw_uncached_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_SHORT_UNCACHED_LE_FUNCTION__)
#	define mmio_readw_uncached_le __compiler_builtin_mmio_readw_uncached_le
#else
static inline unsigned short mmio_readw_uncached_le (volatile const void *restrict mem_addr)
	{ return le_short_to_cpu(mmio_readw_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_SHORT_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_readb_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_BYTE_UNCACHED_LE_INSTRUCTION__
#  define mmio_readb_uncached_le __arch_mmio_readb_uncached_le
extern unsigned char __arch_mmio_readb_uncached_le (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_BYTE_UNCACHED_LE_FUNCTION__)
#	define mmio_readb_uncached_le __compiler_builtin_mmio_readb_uncached_le
#else
static inline unsigned char mmio_readb_uncached_le (volatile const void *restrict mem_addr)
	{ return mmio_readb_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_BYTE_UNCACHED_LE_INSTRUCTION__ */

#define		mmio_read_le8bits_uncached		mmio_readb_uncached_le
#define		mmio_read_le16bits_uncached	mmio_readw_uncached_le
#ifdef __ARCH_64BIT__
#	define	mmio_read_le32bits_uncached	mmio_readi_uncached_le
#	define	mmio_read_le64bits_uncached	mmio_readl_uncached_le
#else /* __ARCH_32BIT__ */
#	define	mmio_read_le32bits_uncached	mmio_readl_uncached_le
#	define	mmio_read_le64bits_uncached	mmio_readll_uncached_le
#endif /* __ARCH_64_BIT__ */

/*
 * mmio_readl_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LONG_UNCACHED_BE_INSTRUCTION__
#  define mmio_readl_uncached_be __arch_mmio_readl_uncached_be
extern unsigned long __arch_mmio_readl_uncached_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LONG_UNCACHED_BE_FUNCTION__)
#	define mmio_readl_uncached_be __compiler_builtin_mmio_readl_uncached_be
#else
static inline unsigned long mmio_readl_uncached_be (volatile const void *restrict mem_addr)
	{ return be_long_to_cpu(mmio_readl_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_readll_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_LLONG_UNCACHED_BE_INSTRUCTION__
#  define mmio_readll_uncached_be __arch_mmio_readll_uncached_be
extern unsigned long long __arch_mmio_readll_uncached_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_LLONG_UNCACHED_BE_FUNCTION__)
#	define mmio_readll_uncached_be __compiler_builtin_mmio_readll_uncached_be
#else
static inline unsigned long long mmio_readll_uncached_be (volatile const void *restrict mem_addr)
	{ return be_llong_to_cpu(mmio_readll_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_LLONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_readi_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_INT_UNCACHED_BE_INSTRUCTION__
#  define mmio_readi_uncached_be __arch_mmio_readi_uncached_be
extern unsigned int __arch_mmio_readi_uncached_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_INT_UNCACHED_BE_FUNCTION__)
#	define mmio_readi_uncached_be __compiler_builtin_mmio_readi_uncached_be
#else
static inline unsigned int mmio_readi_uncached_be (volatile const void *restrict mem_addr)
	{ return be_int_to_cpu(mmio_readi_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_INT_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_readw_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_SHORT_UNCACHED_BE_INSTRUCTION__
#  define mmio_readw_uncached_be __arch_mmio_readw_uncached_be
extern unsigned short __arch_mmio_readw_uncached_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_SHORT_UNCACHED_BE_FUNCTION__)
#	define mmio_readw_uncached_be __compiler_builtin_mmio_readw_uncached_be
#else
static inline unsigned short mmio_readw_uncached_be (volatile const void *restrict mem_addr)
	{ return be_short_to_cpu(mmio_readw_uncached(mem_addr)); }
#endif /* __ARCH_HAS_MMIO_READ_SHORT_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_readb_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_READ_BYTE_UNCACHED_BE_INSTRUCTION__
#  define mmio_readb_uncached_be __arch_mmio_readb_uncached_be
extern unsigned char __arch_mmio_readb_uncached_be (volatile const void *restrict mem_addr);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_READ_BYTE_UNCACHED_BE_FUNCTION__)
#	define mmio_readb_uncached_be __compiler_builtin_mmio_readb_uncached_be
#else
static inline unsigned char mmio_readb_uncached_be (volatile const void *restrict mem_addr)
	{ return mmio_readb_uncached(mem_addr); }
#endif /* __ARCH_HAS_MMIO_READ_BYTE_UNCACHED_BE_INSTRUCTION__ */

#define		mmio_read_be8bits_uncached		mmio_readb_uncached_be
#define		mmio_read_be16bits_uncached	mmio_readw_uncached_be
#ifdef __ARCH_64BIT__
#	define	mmio_read_be32bits_uncached	mmio_readi_uncached_be
#	define	mmio_read_be64bits_uncached	mmio_readl_uncached_be
#else /* __ARCH_32BIT__ */
#	define	mmio_read_be32bits_uncached	mmio_readl_uncached_be
#	define	mmio_read_be64bits_uncached	mmio_readll_uncached_be
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                                           //
 //  |  Uncached Transformed Memory WRITE data transfers  |                                         //
 //  V                                                    V                                         //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_writel_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LONG_UNCACHED_LE_INSTRUCTION__
#  define mmio_writel_uncached_le __arch_mmio_writel_uncached_le
extern void __arch_mmio_writel_uncached_le (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LONG_UNCACHED_LE_FUNCTION__)
#	define mmio_writel_uncached_le __compiler_builtin_mmio_writel_uncached_le
#else
static inline void mmio_writel_uncached_le (volatile void *restrict mem_addr, unsigned long value)
	{ mmio_writel_uncached(mem_addr, cpu_to_le_long(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_writell_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LLONG_UNCACHED_LE_INSTRUCTION__
#  define mmio_writell_uncached_le __arch_mmio_writell_uncached_le
extern void __arch_mmio_writell_uncached_le (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LLONG_UNCACHED_LE_FUNCTION__)
#	define mmio_writell_uncached_le __compiler_builtin_mmio_writell_uncached_le
#else
static inline void mmio_writell_uncached_le (volatile void *restrict mem_addr, unsigned long long value)
	{ mmio_writell_uncached(mem_addr, cpu_to_le_llong(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LLONG_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_writei_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_INT_UNCACHED_LE_INSTRUCTION__
#  define mmio_writei_uncached_le __arch_mmio_writei_uncached_le
extern void __arch_mmio_writei_uncached_le (volatile void *restrict mem_addr, unsigned int value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_INT_UNCACHED_LE_FUNCTION__)
#	define mmio_writei_uncached_le __compiler_builtin_mmio_writei_uncached_le
#else
static inline void mmio_writei_uncached_le (volatile void *restrict mem_addr, unsigned int value)
	{ mmio_writei_uncached(mem_addr, cpu_to_le_int(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_INT_UNCACHED_LE_INSTRUCTION__ */

/*
 * mmio_writew_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_SHORT_UNCACHED_LE_INSTRUCTION__
#  define mmio_writew_uncached_le __arch_mmio_writew_uncached_le
extern void __arch_mmio_writew_uncached_le (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_SHORT_UNCACHED_LE_FUNCTION__)
#	define mmio_writew_uncached_le __compiler_builtin_mmio_writew_uncached_le
#else
static inline void mmio_writew_uncached_le (volatile void *restrict mem_addr, unsigned short value)
	{ mmio_writew_uncached(mem_addr, cpu_to_le_short(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_uncached_le
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__
#  define mmio_writeb_uncached_le __arch_mmio_writeb_uncached_le
extern void __arch_mmio_writeb_uncached_le (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define mmio_writeb_uncached_le __compiler_builtin_mmio_writeb_uncached_le
#else
static inline void mmio_writeb_uncached_le (volatile void *restrict mem_addr, unsigned char value)
	{ mmio_writeb_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__ */

#define		mmio_write_le8bits_uncached	mmio_writeb_uncached_le
#define		mmio_write_le16bits_uncached	mmio_writew_uncached_le
#ifdef __ARCH_64BIT__
#	define	mmio_write_le32bits_uncached	mmio_writei_uncached_le
#	define	mmio_write_le64bits_uncached	mmio_writel_uncached_le
#else /* __ARCH_32BIT__ */
#	define	mmio_write_le32bits_uncached	mmio_writel_uncached_le
#	define	mmio_write_le64bits_uncached	mmio_writell_uncached_le
#endif /* __ARCH_64_BIT__ */

/*
 * mmio_writel_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LONG_UNCACHED_BE_INSTRUCTION__
#  define mmio_writel_uncached_be __arch_mmio_writel_uncached_be
extern void __arch_mmio_writel_uncached_be (volatile void *restrict mem_addr, unsigned long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LONG_UNCACHED_BE_FUNCTION__)
#	define mmio_writel_uncached_be __compiler_builtin_mmio_writel_uncached_be
#else
static inline void mmio_writel_uncached_be (volatile void *restrict mem_addr, unsigned long value)
	{ mmio_writel_uncached(mem_addr, cpu_to_be_long(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_writell_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_LLONG_UNCACHED_BE_INSTRUCTION__
#  define mmio_writell_uncached_be __arch_mmio_writell_uncached_be
extern void __arch_mmio_writell_uncached_be (volatile void *restrict mem_addr, unsigned long long value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_LLONG_UNCACHED_BE_FUNCTION__)
#	define mmio_writell_uncached_be __compiler_builtin_mmio_writell_uncached_be
#else
static inline void mmio_writell_uncached_be (volatile void *restrict mem_addr, unsigned long long value)
	{ mmio_writell_uncached(mem_addr, cpu_to_be_llong(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_LLONG_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_writei_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_INT_UNCACHED_BE_INSTRUCTION__
extern void __arch_mmio_writei_uncached_be (volatile void *restrict mem_addr, unsigned int value);
#  define mmio_writei_uncached_be __arch_mmio_writei_uncached_be
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_INT_UNCACHED_BE_FUNCTION__)
#	define mmio_writei_uncached_be __compiler_builtin_mmio_writei_uncached_be
#else
static inline void mmio_writei_uncached_be (volatile void *restrict mem_addr, unsigned int value)
	{ mmio_writei_uncached(mem_addr, cpu_to_be_int(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_INT_UNCACHED_BE_INSTRUCTION__ */

/*
 * mmio_writew_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_SHORT_UNCACHED_BE_INSTRUCTION__
#  define mmio_writew_uncached_be __arch_mmio_writew_uncached_be
extern void __arch_mmio_writew_uncached_be (volatile void *restrict mem_addr, unsigned short value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_SHORT_UNCACHED_BE_FUNCTION__)
#	define mmio_writew_uncached_be __compiler_builtin_mmio_writew_uncached_be
#else
static inline void mmio_writew_uncached_be (volatile void *restrict mem_addr, unsigned short value)
	{ mmio_writew_uncached(mem_addr, cpu_to_be_short(value)); }
#endif /* __ARCH_HAS_MMIO_WRITE_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_uncached_be
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__
#  define mmio_writeb_uncached_be __arch_mmio_writeb_uncached_be
extern void __arch_mmio_writeb_uncached_be (volatile void *restrict mem_addr, unsigned char value);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_WRITE_BYTE_FUNCTION__)
#	define mmio_writeb_uncached_be __compiler_builtin_mmio_writeb_uncached_be
#else
static inline void mmio_writeb_uncached_be (volatile void *restrict mem_addr, unsigned char value)
	{ mmio_writeb_uncached(mem_addr, value); }
#endif /* __ARCH_HAS_MMIO_WRITE_BYTE_INSTRUCTION__ */

#define		mmio_write_be8bits_uncached	mmio_writeb_uncached_be
#define		mmio_write_be16bits_uncached	mmio_writew_uncached_be
#ifdef __ARCH_64BIT__
#	define	mmio_write_be32bits_uncached	mmio_writei_uncached_be
#	define	mmio_write_be64bits_uncached	mmio_writel_uncached_be
#else /* __ARCH_32BIT__ */
#	define	mmio_write_be32bits_uncached	mmio_writel_uncached_be
#	define	mmio_write_be64bits_uncached	mmio_writell_uncached_be
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                                      //
 //  |  Memory-mapped I/O string (block) READ data transfers  |                                     //
 //  V                                                        V                                     //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_readl_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_LONG_INSTRUCTION__
#  define mmio_readl_string __arch_mmio_readl_string
extern void __arch_mmio_readl_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_LONG_FUNCTION__)
#	define mmio_readl_string __compiler_builtin_mmio_readl_string
#else
static inline void mmio_readl_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readl_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_LONG_INSTRUCTION__ */

/*
 * mmio_readll_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_LLONG_INSTRUCTION__
#  define mmio_readll_string __arch_mmio_readll_string
extern void __arch_mmio_readll_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_LLONG_FUNCTION__)
#	define mmio_readll_string __compiler_builtin_mmio_readll_string
#else
static inline void mmio_readll_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readll_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_LLONG_INSTRUCTION__ */

/*
 * mmio_readi_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_INT_INSTRUCTION__
#  define mmio_readi_string __arch_mmio_readi_string
extern void __arch_mmio_readi_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_INT_FUNCTION__)
#	define mmio_readi_string __compiler_builtin_mmio_readi_string
#else
static inline void mmio_readi_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readi_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_INT_INSTRUCTION__ */

/*
 * mmio_readw_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_SHORT_INSTRUCTION__
#  define mmio_readw_string __arch_mmio_readw_string
extern void __arch_mmio_readw_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_SHORT_FUNCTION__)
#	define mmio_readw_string __compiler_builtin_mmio_readw_string
#else
static inline void mmio_readw_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readw_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_SHORT_INSTRUCTION__ */

/*
 * mmio_readb_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_BYTE_INSTRUCTION__
#  define mmio_readb_string __arch_mmio_readb_string
extern void __arch_mmio_readb_string (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_BYTE_FUNCTION__)
#	define mmio_readb_string __compiler_builtin_mmio_readb_string
#else
static inline void mmio_readb_string
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readb_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_BYTE_INSTRUCTION__ */

#define		mmio_read_8bit_string	mmio_readb_string
#define		mmio_read_16bit_string	mmio_readw_string
#ifdef __ARCH_64BIT__
#	define	mmio_read_32bit_string	mmio_readi_string
#	define	mmio_read_64bit_string	mmio_readl_string
#else /* __ARCH_32BIT__ */
#	define	mmio_read_32bit_string	mmio_readl_string
#	define	mmio_read_64bit_string	mmio_readll_string
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                       _                                     //
 //  |  Memory-mapped I/O string (block) WRITE data transfers  |                                    //
 //  V                                                         V                                    //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_writel_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_LONG_INSTRUCTION__
#  define mmio_writel_string __arch_mmio_writel_string
extern void __arch_mmio_writel_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_LONG_FUNCTION__)
#	define mmio_writel_string __compiler_builtin_mmio_writel_string
#else
static inline void mmio_writel_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writel_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_LONG_INSTRUCTION__ */

/*
 * mmio_writell_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_LLONG_INSTRUCTION__
#  define mmio_writell_string __arch_mmio_writell_string
extern void __arch_mmio_writell_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_LLONG_FUNCTION__)
#	define mmio_writell_string __compiler_builtin_mmio_writell_string
#else
static inline void mmio_writell_string
	(volatile void *restrict mem_addr, void *restrict buffer, size_t count)
		{ writell_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_LLONG_INSTRUCTION__ */

/*
 * mmio_writei_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_INT_INSTRUCTION__
#  define mmio_writei_string __arch_mmio_writei_string
extern void __arch_mmio_writei_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_INT_FUNCTION__)
#	define mmio_writei_string __compiler_builtin_mmio_writei_string
#else
static inline void mmio_writei_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writei_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_INT_INSTRUCTION__ */

/*
 * mmio_writew_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_SHORT_INSTRUCTION__
#  define mmio_writew_string __arch_mmio_writew_string
extern void __arch_mmio_writew_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_SHORT_FUNCTION__)
#	define mmio_writew_string __compiler_builtin_mmio_writew_string
#else
static inline void mmio_writew_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writew_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_string
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_BYTE_INSTRUCTION__
#  define mmio_writeb_string __arch_mmio_writeb_string
extern void __arch_mmio_writeb_string (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_BYTE_FUNCTION__)
#	define mmio_writeb_string __compiler_builtin_mmio_writeb_string
#else
static inline void mmio_writeb_string
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writeb_string(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_BYTE_INSTRUCTION__ */

#define		mmio_write_8bit_string		mmio_writeb_string
#define		mmio_write_16bit_string		mmio_writew_string
#ifdef __ARCH_64BIT__
#	define	mmio_write_32bit_string		mmio_writei_string
#	define	mmio_write_64bit_string		mmio_writel_string
#else /* __ARCH_32BIT__ */
#	define	mmio_write_32bit_string		mmio_writel_string
#	define	mmio_write_64bit_string		mmio_writell_string
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                               _                             //
 //  |  Uncached Memory-mapped I/O string (block) READ data transfers  |                            //
 //  V                                                                 V                            //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_readl_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_UNCACHED_LONG_INSTRUCTION__
#  define mmio_readl_string_uncached __arch_mmio_readl_string_uncached
extern void __arch_mmio_readl_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_UNCACHED_LONG_FUNCTION__)
#	define mmio_readl_string_uncached __compiler_builtin_mmio_readl_string_uncached
#else
static inline void mmio_readl_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readl_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_UNCACHED_LONG_INSTRUCTION__ */

/*
 * mmio_readll_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_UNCACHED_LLONG_INSTRUCTION__
#  define mmio_readl_string_uncached __arch_mmio_readll_string_uncached
extern void __arch_mmio_readll_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_UNCACHED_LLONG_FUNCTION__)
#	define mmio_readl_string_uncached __compiler_builtin_mmio_readll_string_uncached
#else
static inline void mmio_readll_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readll_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * mmio_readi_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_UNCACHED_INT_INSTRUCTION__
#  define mmio_readi_string_uncached __arch_mmio_readi_string_uncached
extern void __arch_mmio_readi_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_UNCACHED_INT_FUNCTION__)
#	define mmio_readi_string_uncached __compiler_builtin_mmio_readi_string_uncached
#else
static inline void mmio_readi_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readi_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_UNCACHED_INT_INSTRUCTION__ */

/*
 * mmio_readw_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_UNCACHED_SHORT_INSTRUCTION__
#  define mmio_readw_string_uncached __arch_mmio_readw_string_uncached
extern void __arch_mmio_readw_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_UNCACHED_SHORT_FUNCTION__)
#	define mmio_readw_string_uncached __compiler_builtin_mmio_readw_string_uncached
#else
static inline void mmio_readw_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readw_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * mmio_readb_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_READ_UNCACHED_BYTE_INSTRUCTION__
#  define mmio_readb_string_uncached __arch_mmio_readb_string_uncached
extern void __arch_mmio_readb_string_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_READ_UNCACHED_BYTE_FUNCTION__)
#	define mmio_readb_string_uncached __compiler_builtin_mmio_readb_string_uncached
#else
static inline void mmio_readb_string_uncached
	(volatile const void *restrict mem_addr, void *restrict buffer, size_t count)
		{ readb_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_READ_UNCACHED_BYTE_INSTRUCTION__ */

#define		mmio_read_8bit_string_uncached	mmio_readb_string_uncached
#define		mmio_read_16bit_string_uncached	mmio_readw_string_uncached
#ifdef __ARCH_64BIT__
#	define	mmio_read_32bit_string_uncached	mmio_readi_string_uncached
#	define	mmio_read_64bit_string_uncached	mmio_readl_string_uncached
#else /* __ARCH_32BIT__ */
#	define	mmio_read_32bit_string_uncached	mmio_readl_string_uncached
#	define	mmio_read_64bit_string_uncached	mmio_readll_string_uncached
#endif /* __ARCH_64_BIT__ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                                _                            //
 //  |  Uncached Memory-mapped I/O string (block) WRITE data transfers  |                           //
 //  V                                                                  V                           //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * mmio_writel_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_LONG_INSTRUCTION__
#  define mmio_writel_string_uncached __arch_mmio_writel_string_uncached
extern void __arch_mmio_writel_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_UNCACHED_LONG_FUNCTION__)
#	define mmio_writel_string_uncached __compiler_builtin_mmio_writel_string_uncached
#else
static inline void mmio_writel_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writel_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_LONG_INSTRUCTION__ */

/*
 * mmio_writell_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_LLONG_INSTRUCTION__
#  define mmio_writel_string_uncached __arch_mmio_writell_string_uncached
extern void __arch_mmio_writell_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_UNCACHED_LLONG_FUNCTION__)
#	define mmio_writel_string_uncached __compiler_builtin_mmio_writell_string_uncached
#else
static inline void mmio_writell_string_uncached
	(volatile void *restrict mem_addr, void *restrict buffer, size_t count)
		{ writell_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_LLONG_INSTRUCTION__ */

/*
 * mmio_writei_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_INT_INSTRUCTION__
#  define mmio_writei_string_uncached __arch_mmio_writei_string_uncached
extern void __arch_mmio_writei_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_UNCACHED_INT_FUNCTION__)
#	define mmio_writei_string_uncached __compiler_builtin_mmio_writei_string_uncached
#else
static inline void mmio_writei_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writei_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_INT_INSTRUCTION__ */

/*
 * mmio_writew_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_SHORT_INSTRUCTION__
#  define mmio_writew_string_uncached __arch_mmio_writew_string_uncached
extern void __arch_mmio_writew_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_UNCACHED_SHORT_FUNCTION__)
#	define mmio_writew_string_uncached __compiler_builtin_mmio_writew_string_uncached
#else
static inline void mmio_writew_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writew_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_SHORT_INSTRUCTION__ */

/*
 * mmio_writeb_string_uncached
 * --------------------------------------------------------------------------------------------
 */
#ifdef __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_BYTE_INSTRUCTION__
#  define mmio_writeb_string_uncached __arch_mmio_writeb_string_uncached
extern void __arch_mmio_writeb_string_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t count);
#elif defined(__COMPILER_HAS_MMIO_BUILTIN_STRING_WRITE_UNCACHED_BYTE_FUNCTION__)
#	define mmio_writeb_string_uncached __compiler_builtin_mmio_writeb_string_uncached
#else
static inline void mmio_writeb_string_uncached
	(volatile void *restrict mem_addr, const void *restrict buffer, size_t count)
		{ writeb_string_uncached(mem_addr, buffer, count); }
#endif /* __ARCH_HAS_MMIO_STRING_WRITE_UNCACHED_BYTE_INSTRUCTION__ */

#define		mmio_write_8bit_string_uncached		mmio_writeb_string_uncached
#define		mmio_write_16bit_string_uncached		mmio_writew_string_uncached
#ifdef __ARCH_64BIT__
#	define	mmio_write_32bit_string_uncached		mmio_writei_string_uncached
#	define	mmio_write_64bit_string_uncached		mmio_writel_string_uncached
#else /* __ARCH_32BIT__ */
#	define	mmio_write_32bit_string_uncached		mmio_writel_string_uncached
#	define	mmio_write_64bit_string_uncached		mmio_writell_string_uncached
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
 * Function Name : mmio_read
 * Description   : Read data to @buffer from the memory-mapped I/O @mem_addr with a given length @length.
 ********************************************************************************************************/

static inline void
mmio_read (volatile const void *restrict mem_addr, void *restrict buffer, size_t length)
{
	switch ( length ) {

	case sizeof(long long): * (unsigned long long *) buffer = mmio_readll(mem_addr); return;
	case sizeof(int):			* (unsigned int *) buffer = mmio_readi(mem_addr); return;
	case sizeof(short):		* (unsigned short *) buffer = mmio_readw(mem_addr); return;
	case 1:						* (unsigned char *) buffer = mmio_readb(mem_addr); return;
	default:
		break;

	} /* switch */

	const size_t nr_longs = length / sizeof(long);
	const unsigned char nr_bytes = length & (sizeof(long) - 1);
	unsigned long* buflp = buffer;

	mmio_readl_string(mem_addr, buflp, nr_longs);									/* read using the native word length */
	mmio_readb_string(mem_addr, buflp + nr_longs * sizeof(long), nr_bytes);	/* and complete leftover bytes */
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mmio_write
 * Description   : Write data from @buffer to a memory-mapped I/O @mem_addr with a given length @length.
 *******************************************************************************************************/

static inline void
mmio_write (volatile void *restrict mem_addr, const void *restrict buffer, size_t length)
{
	switch ( length ) {

	case sizeof(long long): mmio_writell(mem_addr, * (unsigned long long *) buffer); return;
	case sizeof(int): 		mmio_writei(mem_addr, * (unsigned int *) buffer); return;
	case sizeof(short): 		mmio_writew(mem_addr, * (unsigned short *) buffer); return;
	case 1:						mmio_writeb(mem_addr, * (unsigned char *) buffer); return;
	default:
		break;

	} /* switch */

	const size_t nr_longs = length / sizeof(long);
	const unsigned char nr_bytes = length & (sizeof(long) - 1);
	unsigned const long* buflp = buffer;

	mmio_writel_string(mem_addr, buflp, nr_longs);										/* write using the native word length */
	mmio_writeb_string(mem_addr, buflp + nr_longs * sizeof(long), nr_bytes);	/* and complete leftover bytes */
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : mmio_read_uncached
 * Description   : Read data to @buffer from the memory-mapped I/O @mem_addr with a given length @length
 *                 bypassing the (data) cache units (e.g. L1 and L2).
 *******************************************************************************************************/

static inline void
mmio_read_uncached (volatile const void *restrict mem_addr, void *restrict buffer, size_t length)
{
	switch ( length ) {

	case sizeof(long long): * (unsigned long long *) buffer = mmio_readll_uncached(mem_addr); return;
	case sizeof(int):			* (unsigned int *) buffer = mmio_readi_uncached(mem_addr); return;
	case sizeof(short):		* (unsigned short *) buffer = mmio_readw_uncached(mem_addr); return;
	case 1:						* (unsigned char *) buffer = mmio_readb_uncached(mem_addr); return;
	default:
		break;

	} /* switch */

	const size_t nr_longs = length / sizeof(long);
	const unsigned char nr_bytes = length & (sizeof(long) - 1);
	unsigned long* buflp = buffer;

	mmio_readl_string_uncached(mem_addr, buflp, nr_longs);									/* read_uncached using the native word length */
	mmio_readb_string_uncached(mem_addr, buflp + nr_longs * sizeof(long), nr_bytes);	/* and complete leftover bytes */
}

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Name : mmio_write_uncached
 * Description   : Write data from @buffer to the memory-mapped I/O @mem_addr with a given length @length
 *                 bypassing the (data) cache units (e.g. L1 and L2).
 *********************************************************************************************************/

static inline void
mmio_write_uncached (volatile void *restrict mem_addr, const void *restrict buffer, size_t length)
{
	switch ( length ) {

	case sizeof(long long): mmio_writell_uncached(mem_addr, * (unsigned long long *) buffer); return;
	case sizeof(short):		mmio_writew_uncached(mem_addr, * (unsigned short *) buffer); return;
	case sizeof(int):			mmio_writei_uncached(mem_addr, * (unsigned int *) buffer); return;
	case 1:						mmio_writeb_uncached(mem_addr, * (unsigned char *) buffer); return;
	default:
		break;

	} /* switch */

	const size_t nr_longs = length / sizeof(long);
	const unsigned char nr_bytes = length & (sizeof(long) - 1);
	unsigned const long* buflp = buffer;

	mmio_writel_string_uncached(mem_addr, buflp, nr_longs);										/* write_uncached using the native word length */
	mmio_writeb_string_uncached(mem_addr, buflp + nr_longs * sizeof(long), nr_bytes);	/* and complete leftover bytes */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_MMIO_H__ */
