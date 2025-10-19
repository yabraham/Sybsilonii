
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    alignment.h                                                                     **
 **  Description: Utility macros and functions for aligning variables and other data.             **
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

#if !defined ( __SYBSILONII_UTILITIES_ALIGNMENT_H__ )
#define __SYBSILONII_UTILITIES_ALIGNMENT_H__ __FILE__

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : align_to / align_down_to / align_to_low_address / align_pointer_down
 * Description : Align the given address to the nearest lower address.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @ptr   - Address to be aligned according to @align.
 *               @align - The required alignment in a power of 2 (undefined behavior otherwise).
 * Output      : The given address properly aligned to @align.
 * -----------------------------------------------------------------------------------------------------
 * Notes       : None.
 *******************************************************************************************************/

#define align_to(_addr,_align) 					((_addr) & (~((_align) - 1)))
#define align_down_to(_addr,_align)				align_to((_addr),(_align))
#define align_to_low_address(_addr,_align)  	align_to((_addr),(_align))
#ifndef align_pointer_down
#	define	align_pointer_down(_ptr,_align) ((void *) (((unsigned long)(_ptr)) & (~(((unsigned long)(_align)) - 1))))
#endif /* align_pointer_down */

#define align_address_to(_addr,_align)	align_to((_addr), (_align))
#define align_pointer_to(_ptr,_align)	align_pointer_down((_ptr),(_align))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : align_up_to / align_to_high_address / align_pointer_up
 * Description : Align the given address to the nearest higher address.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @ptr   - Address to be aligned according to @align.
 *               @align - The required alignment in a power of 2 (undefined behavior otherwise).
 * Output      : The given address properly aligned to @align.
 * -----------------------------------------------------------------------------------------------------
 * Notes       : None.
 *******************************************************************************************************/

#define align_up_to(_addr,_align)				(((_addr) + ((_align) - 1)) & (~((_align) - 1)))
#define align_to_high_address(_addr,_align)	align_up_to((_addr),(_align))
#ifndef align_pointer_up
#	define align_pointer_up(_ptr,_align)		((void *) align_up_to(((unsigned long)(_ptr)),((unsigned long)(_align))))
#endif /* align_pointer_up */

#define align_address_up_to(_addr,_align)		align_up_to((_addr), (_align))

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Macro Name  : is_aligned_to
 * Description : Test whether the given argument is aligned according to a given alignment requirement.
 * -----------------------------------------------------------------------------------------------------
 * Input       : @ptr   - Address to be aligned according to @align.
 *               @align - The required alignment in a power of 2 (undefined behavior otherwise).
 * Output      : The given address properly aligned to @align.
 * -----------------------------------------------------------------------------------------------------
 * Notes       : None.
 *******************************************************************************************************/

#define is_aligned_to(_addr,_align)				((((unsigned long)(_addr)) & ((_align) - 1)) == 0)
#ifndef is_pointer_aligned_to
#	define is_pointer_aligned_to(_addr,align)	((((unsigned long)(_addr)) & (((unsigned long)(align)) - 1)) == 0)
#endif /* is_pointer_aligned_to */

#define alignment_of_address(_addr)	(1UL << ffs(_addr))
#define alignment_of_pointer(_addr)	alignment_of_address((unsigned long)(_addr))

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_ALIGNMENT_H__*/
