
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ctype.h                                                                         **
 **  Description: Header file for C characters helper functions (isalnum, isalpha, etc.)          **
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

#if !defined ( __SYBSILONII_UTILITIES_CTYPE_H__ )
#define __SYBSILONII_UTILITIES_CTYPE_H__ __FILE__

#include <compiler/ctype.h>
#include <system/configuration.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifdef CONFIG_COMPILER_ENABLE_BUILTINS
#	define ENABLE_COMPILER_BUILTINS
#endif /* CONFIG_COMPILER_ENABLE_BUILTINS */

#if defined( __COMPILER_HAS_BUILTIN_ISSPACE_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isspace)
#		error ERROR: The compiler builtin isspace function (__compiler_builtin_isspace) is not available.
#	endif
#	define isspace __compiler_builtin_isspace
#else
static inline int
isspace(int ch)
{
	switch ( ch ) {
	case ' ':
	case '\t':
	case '\r':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return ch == ' ' || (ch >= '\t' && ch <= '\r');*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISSPACE_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISUPPER_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isupper)
#		error ERROR: The compiler builtin isupper function (__compiler_builtin_isupper) is not available.
#	endif
#	define isupper __compiler_builtin_isupper
#else
static inline int
isupper(int ch)
{
	switch ( ch ) {
	case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
	case 'G': case 'H': case 'I': case 'J': case 'K': case 'L':
	case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
	case 'S': case 'T': case 'U': case 'V': case 'W': case 'X':
	case 'Y': case 'Z':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return ch >= 'A' && ch <= 'Z';*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISUPPER_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISLOWER_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_islower)
#		error ERROR: The compiler builtin islower function (__compiler_builtin_islower) is not available.
#	endif
#	define islower __compiler_builtin_islower
#else
static inline int
islower(int ch)
{
	switch ( ch ) {
	case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
	case 'g': case 'h': case 'i': case 'j': case 'k': case 'l':
	case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
	case 's': case 't': case 'u': case 'v': case 'w': case 'x':
	case 'y': case 'z':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return ch >= 'a' && ch <= 'z';*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISLOWER_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISALPHA_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isalpha)
#		error ERROR: The compiler builtin isalpha function (__compiler_builtin_isalpha) is not available.
#	endif
#	define isalpha __compiler_builtin_isalpha
#else
static inline int
isalpha(int ch)
{
	switch ( ch ) {
	case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
	case 'G': case 'H': case 'I': case 'J': case 'K': case 'L':
	case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
	case 'S': case 'T': case 'U': case 'V': case 'W': case 'X':
	case 'Y': case 'Z':
	case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
	case 'g': case 'h': case 'i': case 'j': case 'k': case 'l':
	case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
	case 's': case 't': case 'u': case 'v': case 'w': case 'x':
	case 'y': case 'z':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return isupper(ch) || islower(ch);*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISALPHA_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISDIGIT_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isdigit)
#		error ERROR: The compiler builtin isdigi function (__compiler_builtin_isdigit) is not available.
#	endif
#define isdigit __compiler_builtin_isdigit
#else
static inline int
isdigit(int ch)
{
	switch ( ch ) {
	case '0': case '1': case '2': case '3':
	case '4': case '5': case '6': case '7':
	case '8': case '9':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return ch >= '0' && ch <= '9';*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISDIGIT_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISALNUM_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isalnum)
#		error ERROR: The compiler builtin isalnum function (__compiler_builtin_isalnum) is not available.
#	endif
#define isalnum __compiler_builtin_isalnum
#else
static inline int
isalnum(int ch)
{
	switch ( ch ) {
	case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
	case 'G': case 'H': case 'I': case 'J': case 'K': case 'L':
	case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
	case 'S': case 'T': case 'U': case 'V': case 'W': case 'X':
	case 'Y': case 'Z':
	case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
	case 'g': case 'h': case 'i': case 'j': case 'k': case 'l':
	case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
	case 's': case 't': case 'u': case 'v': case 'w': case 'x':
	case 'y': case 'z':
	case '0': case '1': case '2': case '3':
	case '4': case '5': case '6': case '7':
	case '8': case '9':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return isalpha(ch) || isdigit(ch);*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISALNUM_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISXDIGIT_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isxdigit)
#		error ERROR: The compiler builtin isxdigit function (__compiler_builtin_isxdigit) is not available.
#	endif
#define isxdigit __compiler_builtin_isxdigit
#else
static inline int
isxdigit(int ch)
{
	switch ( ch ) {
	case '0': case '1': case '2': case '3':
	case '4': case '5': case '6': case '7':
	case '8': case '9':
	case 'a': case 'b': case 'c': case 'd':
	case 'e': case 'f':
	case 'A': case 'B': case 'C': case 'D':
	case 'E': case 'F':
		return 1;
	default:
		return 0;
	}
	return 0;
	/*return isdigit(ch) || (ch >= 'A' && ch <= 'F') || (ch >= 'a' && ch <= 'f');*/
}
#endif /* __COMPILER_HAS_BUILTIN_ISXDIGIT_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISCNTRL_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_iscntrl)
#		error ERROR: The compiler builtin iscntrl function (__compiler_builtin_iscntrl) is not available.
#	endif
#define iscntrl __compiler_builtin_iscntrl
#else
static inline int
iscntrl(int ch)
{
	return (ch >= 0x00 && ch <= 0x1F) || ch == 0x7F;
}
#endif /* __COMPILER_HAS_BUILTIN_ISCNTRL_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISPRINT_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isprint)
#		error ERROR: The compiler builtin isprint function (__compiler_builtin_isprint) is not available.
#	endif
#	define isprint __compiler_builtin_isprint
#else
static inline int
isprint(int ch)
{
	return ch >= 0x20 && ch <= 0x7E;
}
#endif /* __COMPILER_HAS_BUILTIN_ISPRINT_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISGRAPH_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isgraph)
#		error ERROR: The compiler builtin isgraph function (__compiler_builtin_isgraph) is not available.
#	endif
#	define isgraph __compiler_builtin_isgraph
#else
static inline int
isgraph(int ch)
{
	return ch != ' ' && isprint(ch);
}
#endif /* __COMPILER_HAS_BUILTIN_ISGRAPH_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISPUNCT_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_ispunct)
#		error ERROR: The compiler builtin ispunct function (__compiler_builtin_ispunct) is not available.
#	endif
#	define ispunct __compiler_builtin_ispunct
#else
static inline int
ispunct(int ch)
{
	return isprint(ch) && ch != ' ' && !isalnum(ch);
}
#endif /* __COMPILER_HAS_BUILTIN_ISPUNCT_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_TOUPPER_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_toupper)
#		error ERROR: The compiler builtin toupper function (__compiler_builtin_toupper) is not available.
#	endif
#	define toupper __compiler_builtin_toupper
#else
static inline int
toupper(int ch)
{
	switch ( ch ) {
	case 'a': return 'A';
	case 'b': return 'B';
	case 'c': return 'C';
	case 'd': return 'D';
	case 'e': return 'E';
	case 'f': return 'F';
	case 'g': return 'G';
	case 'h': return 'H';
	case 'i': return 'I';
	case 'j': return 'J';
	case 'k': return 'K';
	case 'l': return 'L';
	case 'm': return 'M';
	case 'n': return 'N';
	case 'o': return 'O';
	case 'p': return 'P';
	case 'q': return 'Q';
	case 'r': return 'R';
	case 's': return 'S';
	case 't': return 'T';
	case 'u': return 'U';
	case 'v': return 'V';
	case 'w': return 'W';
	case 'x': return 'X';
	case 'y': return 'Y';
	case 'z': return 'Z';
	default: return ch;
	}
	/*if (islower(ch)) return ch + 'A' - 'a';*/
	return ch;
}
#endif /* __COMPILER_HAS_BUILTIN_TOUPPER_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_TOLOWER_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_tolower)
#		error ERROR: The compiler builtin tolower function (__compiler_builtin_tolower) is not available.
#	endif
#	define tolower __compiler_builtin_tolower
#else
static inline int
tolower(int ch)
{
	switch ( ch ) {
	case 'A': return 'a';
	case 'B': return 'b';
	case 'C': return 'c';
	case 'D': return 'd';
	case 'E': return 'e';
	case 'F': return 'f';
	case 'G': return 'g';
	case 'H': return 'h';
	case 'I': return 'i';
	case 'J': return 'j';
	case 'K': return 'k';
	case 'L': return 'l';
	case 'M': return 'm';
	case 'N': return 'n';
	case 'O': return 'o';
	case 'P': return 'p';
	case 'Q': return 'q';
	case 'R': return 'r';
	case 'S': return 's';
	case 'T': return 't';
	case 'U': return 'u';
	case 'V': return 'v';
	case 'W': return 'w';
	case 'X': return 'x';
	case 'Y': return 'y';
	case 'Z': return 'z';
	default: return ch;
	}
	/*if (isupper(ch)) return ch + 'a' - 'A';*/
	return ch;
}
#endif /* __COMPILER_HAS_BUILTIN_TOLOWER_FUNCTION__ */

#if defined( __COMPILER_HAS_BUILTIN_ISASCII_FUNCTION__) && defined(ENABLE_COMPILER_BUILTINS)
#	if !defined(__compiler_builtin_isascii)
#		error ERROR: The compiler builtin isascii function (__compiler_builtin_isascii) is not available.
#	endif
#	define isascii __compiler_builtin_isascii
#else
static inline int
isascii(int ch)
{
	return ch >= 0 && ch <= 127;
}
#endif /* __COMPILER_HAS_BUILTIN_ISASCII_FUNCTION__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_UTILITIES_CTYPE_H__ */
