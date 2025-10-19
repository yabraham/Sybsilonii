
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    compiler-optimizations.h                                                        **
 **  Description: Special compile tweaks and hacks for code optimization.                         **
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

#if !defined ( __SYBSILONII_SYS_COMPILER_VENDOR_INTEL_OPTIMIZATIONS_H__ )
#define __SYBSILONII_SYS_COMPILER_VENDOR_INTEL_OPTIMIZATIONS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* Branch prediction
 * __________________________________________________________________ ░░░▒▒▓█ */

#define likely(expr)		(__builtin_expect((expr),1))
#define unlikely(expr)	(__builtin_expect((expr),0))

/* Cache prefetch and flush
 * __________________________________________________________________ ░░░▒▒▓█ */

#define compiler_cache_prefetch(addr,rw,locality)			(__builtin_prefetch((addr),(rw),(locality)))
#define compiler_cache_prefetch_rw(addr,locality)			(__compiler_cache_prefetch((addr),1,(locality)))
#define compiler_cache_prefetch_ro(addr,locality)			(__compiler_cache_prefetch((addr),0,(locality)))
#define compiler_cache_prefetch_rw_temporal(addr)			(__compiler_cache_prefetch((addr),1,3))
#define compiler_cache_prefetch_ro_temporal(addr)			(__compiler_cache_prefetch((addr),0,3))
#define compiler_cache_prefetch_rw_no_temporal(addr)		(__compiler_cache_prefetch((addr),1,0))
#define compiler_cache_prefetch_ro_no_temporal(addr)		(__compiler_cache_prefetch((addr),0,0))
#define compiler_cache_flush(addr,size)						(__builtin___clear_cache((addr),((addr)+(size))))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_COMPILER_VENDOR_INTEL_OPTIMIZATIONS_H__ */
