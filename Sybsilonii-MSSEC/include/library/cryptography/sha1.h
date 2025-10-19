
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename: sha1.h                                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*	$NetBSD: sha1.h,v 1.14 2009/11/06 20:31:19 joerg Exp $	*/

/*
 * SHA-1 in C
 * By Steve Reid <steve@edmweb.com>
 * 100% Public Domain
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_CRYPTOGRAPHY_SHA1_H__ )
#define __SYBSILONII_CRYPTOGRAPHY_SHA1_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>

#define SHA1_DIGEST_LENGTH				20
#define SHA1_DIGEST_STRING_LENGTH	41

typedef struct {
	uint32_t	state[5];
	uint32_t	count[2];
	uint8_t	buffer[64];
} SHA1_CTX;

extern void SHA1Transform	(uint32_t[5], const uint8_t[64]);
extern void SHA1Init			(SHA1_CTX * ctx);
extern void SHA1Update		(SHA1_CTX * ctx, const uint8_t * buffer, unsigned int length);
extern void SHA1Final		(uint8_t buffer[SHA1_DIGEST_LENGTH], SHA1_CTX * ctx);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_CRYPTOGRAPHY_SHA1_H__ */
