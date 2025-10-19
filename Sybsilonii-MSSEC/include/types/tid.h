
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tid.h                                                                           **
 **  Description: The Thread ID data type defintion.                                              **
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

#if !defined ( __SYBSILONII_SYSTEM_TYPES_TID_H__ )
#define __SYBSILONII_SYSTEM_TYPES_TID_H__ __FILE__

/* ---------------------------------------------------------------------------------------------------- */

#include <types/boolean.h>

/* ---------------------------------------------------------------------------------------------------- */

typedef struct {
   unsigned long tid;		/* 0 and (MAX_UINT & ~0xF) are reserved numbers */
} tid_t;

#define tid_init(value)							{ .tid = (value), }
#define tid_value(tidobj)						((tidobj).tid)
#define tid_set(tidobj,value)					((tidobj).tid = (value))
#define tid_is_reserved(tidobj)				((tidobj).tid == 0 || (tidobj).tid >= ((~0U) & ~0xF))
#define tid_is_valid(tidobj)					(!tid_is_reserved(tidobj))
#define tid_is_equal(tid1,tid2)				((tid1).tid == (tid2).tid)
#define tid_is_different(tid1,tid2)			((tid1).tid != (tid2).tid)
#define tid_is_greater_than(tid1,tid2)		((tid1).tid > (tid2).tid)
#define tid_is_greatereq_than(tid1,tid2)	((tid1).tid >= (tid2).tid)
#define tid_is_less_than(tid1,tid2)			((tid1).tid < (tid2).tid)
#define tid_is_lesseq_than(tid1,tid2)		((tid1).tid <= (tid2).tid)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_TYPES_TID_H__ */
