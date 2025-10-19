
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: md4.h                                                                              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*	$NetBSD: md4.h,v 1.8 2016/07/01 16:43:16 christos Exp $	*/

/*
 * This file is derived from the RSA Data Security, Inc. MD4 Message-Digest
 * Algorithm and has been modified by Jason R. Thorpe <thorpej@NetBSD.org>
 * for portability and formatting.
 */

/*-
 * Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All
 * rights reserved.
 *
 * License to copy and use this software is granted provided that it
 * is identified as the "RSA Data Security, Inc. MD4 Message-Digest
 * Algorithm" in all material mentioning or referencing this software
 * or this function.
 *
 * License is also granted to make and use derivative works provided
 * that such works are identified as "derived from the RSA Data
 * Security, Inc. MD4 Message-Digest Algorithm" in all material
 * mentioning or referencing the derived work.
 *
 * RSA Data Security, Inc. makes no representations concerning either
 * the merchantability of this software or the suitability of this
 * software for any particular purpose. It is provided "as is"
 * without express or implied warranty of any kind.
 *
 * These notices must be retained in any copies of any part of this
 * documentation and/or software.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_MD4_H__ )
#define __SYBSILONII_LIBRARY_MD4_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>

#define MD4_DIGEST_LENGTH	16
#define MD4_BLOCK_LENGTH	64

/* MD4 context. */
typedef struct {
	uint32_t			state[4];						/* state (ABCD) */
	uint32_t			count[2];						/* number of bits, modulo 2^64 (lsb first) */
	unsigned char	buffer[MD4_BLOCK_LENGTH];	/* input buffer */
} MD4_CTX;

extern void MD4Init		(MD4_CTX * ctx);
extern void MD4Update	(MD4_CTX * ctx, const unsigned char * buffer, unsigned int length);
extern void MD4Final		(unsigned char buffer[MD4_DIGEST_LENGTH], MD4_CTX * ctx);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_MD4_H__ */
