
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: humanize_number.h                                                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*	$NetBSD: subr_humanize.c,v 1.1 2009/10/02 15:48:41 pooka Exp $	*/

/*-
 * Copyright © 1997, 1998, 1999, 2002, 2007, 2008 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation
 * by Luke Mewburn.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE NETBSD FOUNDATION, INC. AND CONTRIBUTORS
 * “AS IS” AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_UTILITIES_HUMANIZE_NUMBER_H__ )
#define __SYBSILONII_UTILITIES_HUMANIZE_NUMBER_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern char* snprintf_humanize_number (char *const buffer, size_t buf_len, unsigned long number, const char *const sep);
extern char* snprintf_humanize_size (char *const buffer, size_t buf_len, xsize_t size, const char *const suffix, unsigned int divisor, const char* sep);
extern char* snprintf_humanize_size_short (char *const buffer, size_t buf_len, xsize_t size, const char *const suffix, unsigned int divisor, const char* sep);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_HUMANIZE_NUMBER_H__ */
