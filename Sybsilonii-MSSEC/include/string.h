
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.h                                                                        **
 **  Description: The string type and string manipulation functions.                              **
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

#if !defined ( __SYBSILONII_SYS_TYPES_STRING_H__ )
#define __SYBSILONII_SYS_TYPES_STRING_H__ __FILE__

#include <stdarg.h>
#include <compiler/string.h>
#include <architecture/string.h>

/* memcpy
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_MEMCPY_SUPPORT__
#  define memcpy __arch_memcpy
#elif defined(__COMPILER_HAS_BUILTIN_MEMCPY_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_MEMCPY__)
#	define memcpy __compiler_builtin_memcpy
#else
#	undef __COMPILER_HAS_BUILTIN_MEMCPY_FUNCTION__
extern void* memcpy (void *restrict dest, const void *restrict src, size_t size);
#endif /* __ARCH_HAS_MEMCPY_SUPPORT__ */

/* memmove
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_MEMMOVE_SUPPORT__
#  define memmove __arch_memmove
#elif defined(__COMPILER_HAS_BUILTIN_MEMMOVE_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_MEMMOVE__)
#	define memmove __compiler_builtin_memmove
#else
#	undef __COMPILER_HAS_BUILTIN_MEMMOVE_FUNCTION__
extern void* memmove (void * dest, const void * src, size_t size);
#endif /* __ARCH_HAS_MEMMOVE_SUPPORT__ */

/* memcmp
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_MEMCMP_SUPPORT__
#  define memcmp __arch_memcmp
#elif defined(__COMPILER_HAS_BUILTIN_MEMCMP_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_MEMCMP__)
#	define memcmp __compiler_builtin_memcmp
#else
#	undef __COMPILER_HAS_BUILTIN_MEMCMP_FUNCTION__
extern int memcmp (const void * p1, const void * p2, size_t size);
#endif /* __ARCH_HAS_MEMCMP_SUPPORT__ */

/* memset
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_MEMSET_SUPPORT__
#  define memset __arch_memset
#elif defined(__COMPILER_HAS_BUILTIN_MEMSET_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_MEMSET__)
#	define memset __compiler_builtin_memset
#else
#	undef __COMPILER_HAS_BUILTIN_MEMSET_FUNCTION__
extern void* memset (void * dest, unsigned char byte, size_t size);
#endif /* __ARCH_HAS_MEMSET_SUPPORT__ */

/* String copy (strncpy)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNCPY_SUPPORT__
#  define strncpy __arch_strncpy
#elif defined(__COMPILER_HAS_BUILTIN_STRNCPY_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNCPY__)
#	define strncpy __compiler_builtin_strncpy
#else
#	undef __COMPILER_HAS_BUILTIN_STRNCPY_FUNCTION__
extern char* strncpy (char * restrict dest, const char * restrict src, size_t size);
#endif /* __ARCH_HAS_STRNCPY_SUPPORT__ */

/* String concatenate (strncat)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNCAT_SUPPORT__
#  define strncat __arch_strncat
#elif defined(__COMPILER_HAS_BUILTIN_STRNCAT_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNCAT__)
#	define strncat __compiler_builtin_strncat
#else
#	undef __COMPILER_HAS_BUILTIN_STRNCAT_FUNCTION__
extern char* strncat (char * restrict dest, const char * restrict src, size_t size);
#endif /* __ARCH_HAS_STRNCAT_SUPPORT__ */

/* String comparison (strncmp)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNCMP_SUPPORT__
#  define strncmp __arch_strncmp
#elif defined(__COMPILER_HAS_BUILTIN_STRNCMP_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNCMP__)
#	define strncmp __compiler_builtin_strncmp
#else
#	undef __COMPILER_HAS_BUILTIN_STRNCMP_FUNCTION__
extern int strncmp (const char * s1, const char *s2, size_t);
#endif /* __ARCH_HAS_STRNCMP_SUPPORT__ */

/* String comparison case-insensitive (strncasecmp)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNCASECMP_SUPPORT__
#  define strncasecmp __arch_strncasecmp
#elif defined(__COMPILER_HAS_BUILTIN_STRNCASECMP_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNCASECMP__)
#	define strncasecmp __compiler_builtin_strncasecmp
#else
#	undef __COMPILER_HAS_BUILTIN_STRNCASECMP_FUNCTION__
extern int strncasecmp (const char * s1, const char *s2, size_t);
#endif /* __ARCH_HAS_STRNCASECMP_SUPPORT__ */

/* String length (strnlen)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNLEN_SUPPORT__
#  define strnlen __arch_strnlen
#elif defined(__COMPILER_HAS_BUILTIN_STRNLEN_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNLEN__)
#	define strnlen __compiler_builtin_strnlen
#else
#	undef __COMPILER_HAS_BUILTIN_STRNLEN_FUNCTION__
extern size_t strnlen (const char * string, size_t max_len);
#endif /* __ARCH_HAS_STRNLEN_SUPPORT__ */

/* Character search (strnchr)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNCHR_SUPPORT__
#  define strnlen __arch_strnchr
#elif defined(__COMPILER_HAS_BUILTIN_STRNCHR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNCHR__)
#	define strnchr __compiler_builtin_strnchr
#else
#	undef __COMPILER_HAS_BUILTIN_STRNCHR_FUNCTION__
extern char* strnchr (const char* s, char c, size_t n);
#endif /* __ARCH_HAS_STRNCHR_SUPPORT__ */

/* Character reverse search (strnrchr)
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNRCHR_SUPPORT__
#  define strnrchr __arch_strnrchr
#elif defined(__COMPILER_HAS_BUILTIN_STRNRCHR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNRCHR__)
#	define strnrchr __compiler_builtin_strnrchr
#else
#	undef __COMPILER_HAS_BUILTIN_STRNRCHR_FUNCTION__
extern char* strnrchr (const char* s, char c, size_t n);
#endif /* __ARCH_HAS_STRNRCHR_SUPPORT__ */

/* strchr
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRCHR_SUPPORT__
#  define strchr __arch_strchr
#elif defined(__COMPILER_HAS_BUILTIN_STRCHR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRCHR__)
#	define strchr __compiler_builtin_strchr
#else
#	undef __COMPILER_HAS_BUILTIN_STRCHR_FUNCTION__
extern char* strchr (const char * string, int ch);
#endif /* __ARCH_HAS_STRCHR_SUPPORT__ */

/* strrchr
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRRCHR_SUPPORT__
#  define strrchr __arch_strrchr
#elif defined(__COMPILER_HAS_BUILTIN_STRRCHR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRRCHR__)
#	define strrchr __compiler_builtin_strrchr
#else
#	undef __COMPILER_HAS_BUILTIN_STRRCHR_FUNCTION__
extern char* strrchr (const char * string, int ch);
#endif /* __ARCH_HAS_STRRCHR_SUPPORT__ */

/* strspn
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRSPN_SUPPORT__
#  define strspn __arch_strspn
#elif defined(__COMPILER_HAS_BUILTIN_STRSPN_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRSPN__)
#	define strspn __compiler_builtin_strspn
#else
#undef __COMPILER_HAS_BUILTIN_STRSPN_FUNCTION__
extern size_t strspn (const char * string, const char * accept);
#endif /* __ARCH_HAS_STRSPN_SUPPORT__ */

/* strcspn
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRCSPN_SUPPORT__
#  define strcspn __arch_strcspn
#elif defined(__COMPILER_HAS_BUILTIN_STRCSPN_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRCSPN__)
#	define strcspn __compiler_builtin_strcspn
#else
#	undef __COMPILER_HAS_BUILTIN_STRCSPN_FUNCTION__
extern size_t strcspn (const char * string, const char * reject);
#endif /* __ARCH_HAS_STRCSPN_SUPPORT__ */

/* strstr
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRSTR_SUPPORT__
#  define strstr __arch_strstr
#elif defined(__COMPILER_HAS_BUILTIN_STRSTR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRSTR__)
#	define strstr __compiler_builtin_strstr
#else
#	undef __COMPILER_HAS_BUILTIN_STRSTR_FUNCTION__
extern char* strstr (const char * haystack, const char * needle);
#endif /* __ARCH_HAS_STRSTR_SUPPORT__ */

/* strrstr
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRRSTR_SUPPORT__
#  define strrstr __arch_strrstr
#elif defined(__COMPILER_HAS_BUILTIN_STRRSTR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRRSTR__)
#	define strstr __compiler_builtin_strrstr
#else
#	undef __COMPILER_HAS_BUILTIN_STRRSTR_FUNCTION__
extern char* strrstr (const char * haystack, const char * needle);
#endif /* __ARCH_HAS_STRRSTR_SUPPORT__ */

/* strnstr
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNSTR_SUPPORT__
#  define strnstr __arch_strnstr
#elif defined(__COMPILER_HAS_BUILTIN_STRNSTR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNSTR__)
#	define strnstr __compiler_builtin_strnstr
#else
#	undef __COMPILER_HAS_BUILTIN_STRNSTR_FUNCTION__
extern char* strnstr (const char * haystack, const char * needle, size_t maxlen);
#endif /* __ARCH_HAS_STRNSTR_SUPPORT__ */

/* strreplace
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRREPLACE_SUPPORT__
#  define strreplace __arch_strreplace
#elif defined(__COMPILER_HAS_BUILTIN_STRREPLACE_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRREPLACE__)
#	define strreplace __compiler_builtin_strreplace
#else
#	undef __COMPILER_HAS_BUILTIN_STRREPLACE_FUNCTION__
extern char* strreplace (char* string, const char * haystack, const char * needle);
#endif /* __ARCH_HAS_STRREPLACE_SUPPORT__ */

/* strnreplace
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNREPLACE_SUPPORT__
#  define strnreplace __arch_strnreplace
#elif defined(__COMPILER_HAS_BUILTIN_STRNREPLACE_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNREPLACE__)
#	define strnreplace __compiler_builtin_strnreplace
#else
#	undef __COMPILER_HAS_BUILTIN_STRNREPLACE_FUNCTION__
extern char* strnreplace (char* string, size_t size, const char * haystack, const char * needle);
#endif /* __ARCH_HAS_STRNREPLACE_SUPPORT__ */

/* memchr
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_MEMCHR_SUPPORT__
#  define memchr __arch_memchr
#elif defined(__COMPILER_HAS_BUILTIN_MEMCHR_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_MEMCHR__)
#	define memchr __compiler_builtin_memchr
#else
#	undef __COMPILER_HAS_BUILTIN_MEMCHR_FUNCTION__
extern void* memchr (const void * s, int c, size_t maxlen);
#endif /* __ARCH_HAS_MEMCHR_SUPPORT__ */

/* strndup
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNDUP_SUPPORT__
#  define strndup __arch_strndup
#elif defined(__COMPILER_HAS_BUILTIN_STRNDUP_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNDUP__)
#	define strndup __compiler_builtin_strndup
#else
#	undef __COMPILER_HAS_BUILTIN_STRNDUP_FUNCTION__
extern char* strndup (const char* str, size_t length);
#endif /* __ARCH_HAS_STRNDUP_SUPPORT__ */

/* strdup
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRDUP_SUPPORT__
#  define strdup __arch_strdup
#elif defined(__COMPILER_HAS_BUILTIN_STRDUP_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRDUP__)
#	define strdup __compiler_builtin_strdup
#else
#	undef __COMPILER_HAS_BUILTIN_STRDUP_FUNCTION__
extern char* strdup (const char* str);
#endif /* __ARCH_HAS_STRNDUP_SUPPORT__ */

/* strnpbrk
 * --------------------------------------------------------------------------------------------------- */
#ifdef __ARCH_HAS_STRNPBRK_SUPPORT__
#  define strnpbrk __arch_strnpbrk
#elif defined(__COMPILER_HAS_BUILTIN_STRNPBRK_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_STRNPBRK__)
#	define strnpbrk __compiler_builtin_strnpbrk
#else
#	undef __COMPILER_HAS_BUILTIN_STRNPBRK_FUNCTION__
extern char* strnpbrk (const char * string, const char * accept, size_t maxlen);
#endif /* __ARCH_HAS_STRNPBRK_SUPPORT__ */

/* String formatting (snprintf)
 * --------------------------------------------------------------------------------------------------- */
#if defined( __COMPILER_HAS_BUILTIN_SNPRINTF_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_SPRINTF__)
#	define snprintf __compiler_builtin_snprintf
#else
#	undef __COMPILER_HAS_BUILTIN_SNPRINTF_FUNCTION__
extern int snprintf(char * restrict string, size_t size, const char * restrict format, ...);
#endif /* __COMPILER_HAS_BUILTIN_SNPRINTF_FUNCTION__ */

/* String formatting (vsnprintf)
 * --------------------------------------------------------------------------------------------------- */
#if defined(__COMPILER_HAS_BUILTIN_VSNPRINTF_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_VSNPRINTF__)
#	define vsnprintf __compiler_builtin_vnsprintf
#else
#	undef __COMPILER_HAS_BUILTIN_VSNPRINTF_FUNCTION__
extern int vsnprintf(char * restrict string, size_t size, const char * restrict format, va_list ap);
#endif /* __COMPILER_HAS_BUILTIN_VSNPRINTF_FUNCTION__ */

/* Input format conversion from string (sscanf)
 * --------------------------------------------------------------------------------------------------- */
#if defined(__COMPILER_HAS_BUILTIN_SSCANF_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_SSCANF__)
#	define sscanf __compiler_builtin_sscanf
#else
#	undef __COMPILER_HAS_BUILTIN_SSCANF_FUNCTION__
extern int sscanf(const char * restrict string, const char * restrict format, ...);
#endif /* __COMPILER_HAS_BUILTIN_SSCANF_FUNCTION__ */

/* Input format conversion from string (vsscanf)
 * --------------------------------------------------------------------------------------------------- */
#if defined(__COMPILER_HAS_BUILTIN_VSSCANF_FUNCTION__) && defined(__USE_COMPILER_BUILTIN_VSSCANF__)
#	define vsscanf __compiler_builtin_vsscanf
#else
#	undef __COMPILER_HAS_BUILTIN_VSSCANF_FUNCTION__
extern int vsscanf(const char *restrict string, const char * restrict format, va_list ap);
#endif /* __COMPILER_HAS_BUILTIN_VSSCANF_FUNCTION__ */

extern char* strip_leading_space (char* str, size_t maxlen);
extern char* strip_trailing_space (char* str, size_t maxlen);
extern char* strip_spaces (char* str, size_t maxlen);

extern char* strsep (char* s, const char* c, size_t maxlen);
extern char* strnsep (char* s, const char* c, size_t maxlen);
extern size_t strlen(const char* s);

extern unsigned long strtoul (const char* string, char** terminator, unsigned int base);

extern const char* match_string (const char * const * table, size_t tab_size, const char* str_to_match);
extern char* strip_string_consecutive_whitespaces (char* string);

extern char* strdup (const char*);
extern void strfree (char*);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_TYPES_STRING_H__ */
