
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    symbols.h                                                                       **
 **  Description: Locale symbols encoded and embedded for pretty printouts.                       **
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

#if !defined ( __SYBSILONII_SYMBOLS_H__ )
#define __SYBSILONII_SYMBOLS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <cpu.h>
#include <system/configuration.h>
#include <system/byte_ordering.h>
#include <system/system_features.h>
#include <compiler/features.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/* PLEASE NOTE: The symbols must be defined as arrays because code using them perform sizeof() on them
 *              to compute their length. */

#ifdef CONFIG_KERNEL_LOCALE_SYMBOLS_EXTENDED
#	define __encoding_symbol_COPYRIGHT			"\xC2\xA9"		/* Copyright (C) Symbol */
#	define __encoding_symbol_REGISTERED			"\xC2\xAE"		/* Registered (R) Symbol */
#	define __encoding_symbol_TRADEMARK			"\xE2\x84\xA2"	/* Trademark (TM) Symbol */
#	define __encoding_symbol_SECTION				"\xC2\xA7"		/* Section Sign */
#	define __encoding_symbol_MICRO				"\xC2\xB5"		/* Micro Sign */
#	define __encoding_symbol_DEGREE				"\xC2\xB0"		/* Degree Sign (superscript o) */
#	define __encoding_symbol_PLUS_MINUS			"\xC2\xB1"		/* Plus-Minus Sign (+-) */
#	define __encoding_symbol_MACRON				"\xC2\xAF"		/* Macron Sign */
#	define __encoding_symbol_SUPERSCRIPT_1		"\xC2\xB9"		/* Superscript One */
#	define __encoding_symbol_SUPERSCRIPT_2		"\xC2\xB2"		/* Superscript Two */
#	define __encoding_symbol_SUPERSCRIPT_3		"\xC2\xB3"		/* Superscript Three */
#	define __encoding_symbol_PILCROW_SIGN		"\xC2\xB6"		/* Pilcrow (aka Paragraph) Sign */
#	define __encoding_symbol_1_2					"\xC2\xBD"		/* One Half (1/2) Fraction */
#	define __encoding_symbol_1_4					"\xC2\xBC"		/* One Quarter (1/4) Fraction */
#	define __encoding_symbol_3_4					"\xC2\xBE"		/* Three Quarters (3/4) Fraction */
#	define __encoding_symbol_INFINITY			"∞"				/* Infinity */
#	define __encoding_symbol_IDENTITY			"≡"				/* Identity equal */
#	define __encoding_symbol_ALMOST_EQUAL		"≈"				/* Almost Identical equal */
#	define __encoding_symbol_NOT_EQAUL			"≠"				/* Not equal */
#	define __encoding_symbol_LESS_THAN_EQUAL	"≤"				/* Less than or equal */
#	define __encoding_symbol_GREAT_THAN_EQUAL	"≥"				/* Greater than or equal */
#	define __encoding_symbol_SQRT					"√"				/* Square root */
#	define __encoding_symbol_NUMERO				"№"				/* Numero sign */
#	define __encoding_symbol_BULLETIN_BIG		"●"				/* Big bulletin */
#	define __encoding_symbol_BULLETIN_SMALL	"•"				/* Small bulletin */
#	define __encoding_symbol_BULLETIN_TINY		"∙"				/* Tiny bulletin */
#else	/* !CONFIG_KERNEL_LOCALE_SYMBOLS_ENCODED */
#	define __encoding_symbol_COPYRIGHT			"(C)"		/* Copyright (C) Symbol */
#	define __encoding_symbol_REGISTERED			"(R)"		/* Registered (R) Symbol */
#	define __encoding_symbol_TRADEMARK			"(TM)"	/* Trademark (TM) Symbol */
#	define __encoding_symbol_SECTION				"S"		/* Section Sign */
#	define __encoding_symbol_MICRO				"u"		/* Micro Sign */
#	define __encoding_symbol_DEGREE				"o"		/* Degree Sign (superscript o) */
#	define __encoding_symbol_PLUS_MINUS			"+-"		/* Plus-Minus Sign (+-) */
#	define __encoding_symbol_MACRON				"-"		/* Macron Sign */
#	define __encoding_symbol_SUPERSCRIPT_1		"1"		/* Superscript One */
#	define __encoding_symbol_SUPERSCRIPT_2		"2"		/* Superscript Two */
#	define __encoding_symbol_SUPERSCRIPT_3		"3"		/* Superscript Three */
#	define __encoding_symbol_PILCROW_SIGN		"p"		/* Pilcrow (aka Paragraph) Sign */
#	define __encoding_symbol_1_2					"1/2"		/* One Half (1/2) Fraction */
#	define __encoding_symbol_1_4					"1/4"		/* One Quarter (1/4) Fraction */
#	define __encoding_symbol_3_4					"3/4"		/* Three Quarters (3/4) Fraction */
#	define __encoding_symbol_INFINITY			"inf"		/* Infinity */
#	define __encoding_symbol_IDENTITY			"="		/* Identity equal */
#	define __encoding_symbol_ALMOST_EQUAL		"~"		/* Almost Identical equal */
#	define __encoding_symbol_NOT_EQAUL			"!="		/* Not equal */
#	define __encoding_symbol_LESS_THAN_EQUAL	"<="		/* Less than or equal */
#	define __encoding_symbol_GREAT_THAN_EQUAL	"=>"		/* Greater than or equal */
#	define __encoding_symbol_SQRT					"sqrt"	/* Square root */
#	define __encoding_symbol_NUMERO				"#"		/* Numero sign */
#	define __encoding_symbol_BULLETIN_BIG		"O"		/* Big bulletin */
#	define __encoding_symbol_BULLETIN_SMALL	"o"		/* Small bulletin */
#	define __encoding_symbol_BULLETIN_TINTY	"∙"		/* Tiny bulletin */
#endif /* CONFIG_KERNEL_LOCALE_SYMBOLS_ENCODED */

#define __encoding_symbol_FULL_SQUARE			"■"		/* Full Square */
#define __encoding_symbol_HOLLOW_SQUARE		"□"		/* Hollow Square */
#define __encoding_symbol_INTERSECTION			"∩"		/* Intersection */
#define __encoding_symbol_UNION					"u"		/* Union */
#define __encoding_symbol_DELTA					"∆"		/* Delta */
#define __encoding_symbol_N_ARY_SUMMATION		"∑"		/* N-ary Summation */
#define __encoding_symbol_N_ARY_PRODUCT		"∏"		/* N-ary Product */
#define __encoding_symbol_1_3						"⅓"		/* One Thirds (1/3) Fraction */
#define __encoding_symbol_2_3						"⅔"		/* Two Thirds (2/3) Fraction */
#define __encoding_symbol_1_8						"⅛"		/* One Eighths (3/8) Fraction */
#define __encoding_symbol_3_8						"⅜"		/* Three Eighths (3/8) Fraction */
#define __encoding_symbol_5_8						"⅝"		/* Five Eighths (5/8) Fraction */
#define __encoding_symbol_7_8						"⅞"		/* Seven Eighths (7/8) Fraction */
#define __encoding_symbol_LIGHT_SHADE			"░"		/* Light shade */
#define __encoding_symbol_MEDIUM_SHADE			"▒"		/* Medium shade */
#define __encoding_symbol_DARK_SHADE			"▓"		/* Dark shade */
#define __encoding_symbol_SUPERSCRIPT_4		"⁴"		/* Superscript Four */
#define __encoding_symbol_SUPERSCRIPT_5		"⁵"		/* Superscript Five */
#define __encoding_symbol_SUPERSCRIPT_6		"⁶"		/* Superscript Six */
#define __encoding_symbol_SUPERSCRIPT_7		"⁷"		/* Superscript Seven */
#define __encoding_symbol_SUPERSCRIPT_8		"⁸"		/* Superscript Eight */
#define __encoding_symbol_SUPERSCRIPT_9		"⁹"		/* Superscript Nine */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYMBOLS_H__ */
