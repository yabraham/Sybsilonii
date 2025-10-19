
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    units_conversion.h                                                              **
 **  Description: Utility macros for converting between units (e.g. bytes to and from KiB/MiB).   **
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

#if !defined ( __SYBSILONII_UTILITIES_UNITS_CONVERSION_H__ )
#define __SYBSILONII_UTILITIES_UNITS_CONVERSION_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/*
 *  Bytes conversion
 * ####################################################################################################
 */

/* Bytes conversion to International System of Units (SI) units */
#define Bytes_to_Kilobyte(value)		((value) / 1'000)
#define Bytes_to_KB(value)				Bytes_to_Kilobyte(value)
#define Bytes_to_Megabyte(value)		((value) / 1'000'000)
#define Bytes_to_MB(value)				Bytes_to_Megabyte(value)
#define Bytes_to_Gigabyte(value)		((value) / 1'000'000'000)
#define Bytes_to_GB(value)				Bytes_to_Gigabyte(value)
#define Bytes_to_Terabyte(value)		((value) / 1'000'000'000'000)
#define Bytes_to_TB(value)				Bytes_to_Terabyte(value)
#define Bytes_to_Petabyte(value)		((value) / 1'000'000'000'000'000)
#define Bytes_to_PB(value)				Bytes_to_Petabyte(value)
#define Bytes_to_Exabyte(value)		((value) / 1'000'000'000'000'000'000)
#define Bytes_to_EB(value)				Bytes_to_Exabyte(value)
#define Bytes_to_Zettabyte(value)	((value) / 1'000'000'000'000'000'000'000)
#define Bytes_to_ZB(value)				Bytes_to_Zettabyte(value)
#define Bytes_to_Yottabyte(value)	((value) / 1'000'000'000'000'000'000'000'000)
#define Bytes_to_YB(value)				Bytes_to_Yottabyte(value)

/* Bytes conversion from International System of Units (SI) units */
#define Kilobyte_to_Bytes(value)		((value) * 1'000)
#define KB_to_Bytes(value)				Kilobyte_to_Bytes(value)
#define Megabyte_to_Bytes(value)		((value) * 1'000'000)
#define MB_to_Bytes(value)				Megabyte_to_Bytes(value)
#define Gigabyte_to_Bytes(value)		((value) * 1'000'000'000)
#define GB_to_Bytes(value)				Gigabyte_to_Bytes(value)
#define Terabyte_to_Bytes(value)		((value) * 1'000'000'000'000)
#define TB_to_Bytes(value)				Terabyte_to_Bytes(value)
#define Petabyte_to_Bytes(value)		((value) * 1'000'000'000'000'000)
#define PB_to_Bytes(value)				Petabyte_to_Bytes(value)
#define Exabyte_to_Bytes(value)		((value) * 1'000'000'000'000'000'000)
#define EB_to_Bytes(value)				Exabyte_to_Bytes(value)
#define Zettabyte_to_Bytes(value)	((value) * 1'000'000'000'000'000'000'000)
#define ZB_to_Bytes(value)				Zettabyte_to_Bytes(value)
#define Yottabyte_to_Bytes(value)	((value) * 1'000'000'000'000'000'000'000'000)
#define YB_to_Bytes(value)				Yottabyte_to_Bytes(value)

/* Bytes conversion to International Electrotechnical Commission (IEC) ISO/IEC 80000 */
#define Bytes_to_Kibibyte(value)		((value) / 1'024)
#define Bytes_to_KiB(value)			Bytes_to_Kibibyte(value)
#define Bytes_to_Mebibyte(value)		((value) / 1'048'576)
#define Bytes_to_MiB(value)			Bytes_to_Mebibyte(value)
#define Bytes_to_Gibibyte(value)		((value) / 1'073'741'824)
#define Bytes_to_GiB(value)			Bytes_to_Gibibyte(value)
#define Bytes_to_Tebibyte(value)		((value) / 1'099'511'627'776)
#define Bytes_to_TiB(value)			Bytes_to_Tebibyte(value)
#define Bytes_to_Pebibyte(value)		((value) / 1'125'899'906'842'624)
#define Bytes_to_PiB(value)			Bytes_to_Pebibyte(value)
#define Bytes_to_Exbibyte(value)		((value) / 1'152'921'504'606'846'976)
#define Bytes_to_EiB(value)			Bytes_to_Exbibyte(value)
#define Bytes_to_Zebibyte(value)		((value) / 1'152'921'504'606'846'976 / 1'024)
#define Bytes_to_ZiB(value)			Bytes_to_Zebibyte(value)
#define Bytes_to_Yobibyte(value)		((value) / 1'152'921'504'606'846'976 / 1'048'576)
#define Bytes_to_YiB(value)			Bytes_to_Yobibyte(value)

/* Bytes conversion from International Electrotechnical Commission (IEC) ISO/IEC 80000 */
#define Kibibyte_To_Bytes(value)		((value) * 1'024)
#define KiB_To_Bytes(value)			Bytes_to_Kibibyte(value)
#define Mebibyte_To_Bytes(value)		((value) * 1'048'576)
#define MiB_To_Bytes(value)			Bytes_to_Mebibyte(value)
#define Gibibyte_To_Bytes(value)		((value) * 1'073'741'824)
#define GiB_To_Bytes(value)			Bytes_to_Gibibyte(value)
#define Tebibyte_To_Bytes(value)		((value) * 1'099'511'627'776)
#define TiB_To_Bytes(value)			Bytes_to_Tebibyte(value)
#define Pebibyte_To_Bytes(value)		((value) * 1'125'899'906'842'624)
#define PiB_To_Bytes(value)			Bytes_to_Pebibyte(value)
#define Exbibyte_To_Bytes(value)		((value) * 1'152'921'504'606'846'976)
#define EiB_To_Bytes(value)			Bytes_to_Exbibyte(value)
#define Zebibyte_To_Bytes(value)		((value) * 1'152'921'504'606'846'976 * 1'024)
#define ZiB_To_Bytes(value)			Bytes_to_Zebibyte(value)
#define Yobibyte_To_Bytes(value)		((value) * 1'152'921'504'606'846'976 * 1'048'576)
#define YiB_To_Bytes(value)			Bytes_to_Yobibyte(value)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_UNITS_CONVERSION_H__ */
