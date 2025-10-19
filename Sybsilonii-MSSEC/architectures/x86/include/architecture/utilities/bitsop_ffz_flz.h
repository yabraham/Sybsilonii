
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_ffz_flz.h                                                                **
 **  Description: Defining bit ffz and flz machine primitives for returning the first bit that    **
 **               is cleared, or in other words zero (ffz) and the last such bit (flz) coded in   **
 **               a way to allow more efficient implementation by the underlying architecture     **
 **               and compiler.                                                                   **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_UTILITIES_BITSOP_FFZ_FLZ_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_UTILITIES_BITSOP_FFZ_FLZ_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <utilities/bits_n_bytes_arithmetics.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ffz (Find First Zero)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the first bit that is cleared (0).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the first bit is to be returned.
 * Return        : The number that designates the first bit that is set in @x.
 *******************************************************************************************************/

#define __ARCH_HAS_FFZ_INSTRUCTIONS__

#define __arch_ffz		__arch_x86_ffz
#define __arch_ffz_l		__arch_x86_ffzl
#define __arch_ffz_ll	__arch_x86_ffzll

static inline int __arch_x86_ffz (register unsigned int x) { return __arch_x86_ffs(~x); }
static inline int __arch_x86_ffzl (register unsigned long x) { return __arch_x86_ffsl(~x); }
static inline int __arch_x86_ffzll (register unsigned long long x) { return __arch_x86_ffsll(~x); }

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : flz (Find Last Zero)
 * -----------------------------------------------------------------------------------------------------
 * Description   : Find the last bit that is cleared (0).
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern of which the last bit is to be returned.
 * Return        : The number that designates the last bit that is set in @x.
 *******************************************************************************************************/

#define __ARCH_HAS_FLZ_INSTRUCTIONS__

#define __arch_flz		__arch_x86_flz
#define __arch_flz_l		__arch_x86_flzl
#define __arch_flz_ll	__arch_x86_flzll

static inline int __arch_x86_flz (register unsigned int x) { return __arch_x86_fls(~x); }
static inline int __arch_x86_flzl (register unsigned long x) { return __arch_x86_flsl(~x); }
static inline int __arch_x86_flzll (register unsigned long long x) { return __arch_x86_flsll(~x); }

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_ARCHITECTURE_X86_UTILITIES_BITSOP_FFZ_FLZ_H__ */
