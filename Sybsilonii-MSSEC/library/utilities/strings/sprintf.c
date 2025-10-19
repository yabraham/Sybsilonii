
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    sprintf.c                                                                       **
 **  Description: String manipulation and formatting (sprintf/snprintf/etc.)                      **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2001-2004 Jakub Jermar
 * Copyright © 2006 Josef Cejka
 * Copyright © 2009 Martin Decky
 * Copyright © 2017-2026 Yaniv Abraham-Rabinovitch
 *
 * Modified by Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * - Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 * - Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 * - The name of the author may not be used to endorse or promote products
 *   derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR “AS IS” AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <printf.h>
#include <string.h>
#include <stdarg.h>
#include <cache.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <library/bitmap.h>
#include <debug/debug_trace_print.h>
#include <utilities/humanize_number.h>
#include <utilities/bitsop_doz_max_min.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef struct {
	char *const		buffer;
	size_t			length;	/* current string length */
	const size_t	size;		/* the size of the buffer (i.e. maximum number of chars that can be hold) */
} printf_buffer_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int print_str (const char *str, int width, unsigned int precision, uint32_t flags, printf_buffer_t* buffer);
static int print_wstr (const wchar_t *str, int width, unsigned int precision, uint32_t flags, printf_buffer_t* buffer);
static int print_number (uint64_t num, int width, int precision, int base, uint32_t flags, printf_buffer_t* buffer);
static int print_char (char ch, int width, uint32_t flags, printf_buffer_t* buffer);

static int printf_putnchars (const char *buf, size_t size, printf_buffer_t* buffer);
static inline int printf_putchar (const char ch, printf_buffer_t* buffer);
static inline int printf_putstr (const char *str, printf_buffer_t* buffer);

static int printf_putnwchars (const wchar_t *str, size_t size, printf_buffer_t* data);

static inline size_t str_size (const char *str);
static inline size_t str_length (const char *str, size_t max_len);
static inline size_t wstr_size (const wchar_t *str);
static inline size_t wstr_length (const wchar_t *str, size_t max_len);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern int vsnprintf (char *buffer, size_t size, const char *fmt, va_list ap);
extern int snprintf (char* buffer, size_t size, const char *fmt, ...);
extern int vprintf (const char *fmt, va_list ap);
extern int printf (const char *fmt, ...);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                     _                                                                       //
 //  |  Macros and Metadata  |                                                                      //
 //  V                       V                                                                      //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum {
	PrintfFlag_Prefix					= 0x1, /** show prefixes 0x or 0 */
	PrintfFlag_Suffix					= 0x2, /** show suffix */
	PrintfFlag_Signed					= 0x4, /** signed / unsigned number */
	PrintfFlag_ZeroPadded			= 0x8, /** print leading zeroes */
	PrintfFlag_LeftAligned			= 0x10, /** align to left */
	PrintfFlag_ShowPlus				= 0x20, /** always show + sign */
	PrintfFlag_SpaceSign				= 0x40, /** print space instead of plus */
	PrintfFlag_UpperCharacters		= 0x80, /** show big characters */
	PrintfFlag_Negative				= 0x100, /** number has - sign */
	PrintfFlag_DigitsGrouping		= 0x200, /** number has - sign */
	PrintfFlag_BitmapRange			= 0x400, /** Bitmap */
	PrintfFlag_SizeShortNotation	= 0x800,
} flags_t;

/**
 * Buffer big enough for 64-bit number printed in base 2, sign, prefix and 0
 * to terminate string... (last one is only for better testing end of buffer by
 * zero-filling subroutine)
 */
#define PRINT_NUMBER_BUFFER_SIZE  (64 + 5)

/** Get signed or unsigned integer argument */
#define PRINTF_GET_INT_ARGUMENT(type, ap, flags, res) \
	{ \
		if ((flags) & PrintfFlag_Signed) { \
			signed type arg = va_arg((ap), signed type); \
			\
			if (arg < 0) { \
				(res) = -arg; \
				(flags) |= PrintfFlag_Negative; \
			} else \
				(res) = arg; \
		} else \
			(res) = va_arg((ap), unsigned type); \
	}

/** Enumeration of possible arguments types.
 */
typedef enum {
	PrintfQualifier_Byte						= 0,
	PrintfQualifier_Short,
	PrintfQualifier_Int,
	PrintfQualifier_Long,
	PrintfQualifier_LongLong,
	PrintfQualifier_Pointer,
	PrintfQualifier_Symbol,
	PrintfQualifier_Function,
	PrintfQualifier_Physical_Address,
	PrintfQualifier_Virtual_Address,
	PrintfQualifier_DMA_Address,
	PrintfQualifier_Bitmap,
	PrintfQualifier_Object,
	PrintfQualifier_Clock,
	PrintfQualifier_Time,
	PrintfQualifier_Frequency,
	PrintfQualifier_Size,
	PrintfQualifier_SizeHumanize1000,
	PrintfQualifier_SizeHumanize1024,
} qualifier_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/** Print formatted string.
 *
 * Print string formatted according to the fmt parameter and variadic arguments.
 * Each formatting directive must have the following form:
 *
 *  \% [ FLAGS ] [ WIDTH ] [ .PRECISION ] [ TYPE ] CONVERSION
 *
 * FLAGS:@n
 *  - "#" Force to print prefix. For \%o conversion, the prefix is 0, for
 *        \%x and \%X prefixes are 0x and 0X and for conversion \%b the
 *        prefix is 0b.
 *
 *  - "-" Align to left.
 *
 *  - "+" Print positive sign just as negative.
 *
 *  - " " If the printed number is positive and "+" flag is not set,
 *        print space in place of sign.
 *
 *  - "0" Print 0 as padding instead of spaces. Zeroes are placed between
 *        sign and the rest of the number. This flag is ignored if "-"
 *        flag is specified.
 *
 *  - "'" Print a separator character (according to locale configuration) between
 *        each group of thousands (e.g. 349971006 -> 349,971,006)
 *
 * WIDTH:@n
 *  - Specify the minimal width of a printed argument. If it is bigger,
 *    width is ignored. If width is specified with a "*" character instead of
 *    number, width is taken from parameter list. And integer parameter is
 *    expected before parameter for processed conversion specification. If
 *    this value is negative its absolute value is taken and the "-" flag is
 *    set.
 *
 * PRECISION:@n
 *  - Value precision. For numbers it specifies minimum valid numbers.
 *    Smaller numbers are printed with leading zeroes. Bigger numbers are not
 *    affected. Strings with more than precision characters are cut off. Just
 *    as with width, an "*" can be used used instead of a number. An integer
 *    value is then expected in parameters. When both width and precision are
 *    specified using "*", the first parameter is used for width and the
 *    second one for precision.
 *
 * TYPE:@n
 *  - "hh" Signed or unsigned char.@n
 *  - "h"  Signed or unsigned short.@n
 *  - ""   Signed or unsigned int (default value).@n
 *  - "l"  Signed or unsigned long int.@n
 *         If conversion is "c", the character is wint_t (wide character).@n
 *         If conversion is "s", the string is wchar_t * (wide string).@n
 *  - "ll" Signed or unsigned long long int.@n
 *  - "z"  Signed or unsigned ssize_t or site_t.@n
 *
 * CONVERSION:@n
 *  - % Print percentile character itself.
 *
 *  - c Print single character. The character is expected to be plain
 *      ASCII (e.g. only values 0 .. 127 are valid).@n
 *      If type is "l", then the character is expected to be wide character
 *      (e.g. values 0 .. 0x10ffff are valid).
 *
 *  - s Print zero terminated string. If a NULL value is passed as
 *      value, "(NULL)" is printed instead.@n
 *      If type is "l", then the string is expected to be wide string.
 *
 *  - P, p Print value of a pointer. Void * value is expected and it is
 *         printed in hexadecimal notation with prefix (as with
 *         \%#0.8X / \%#0.8x for 32-bit or \%#0.16lX / \%#0.16lx for 64-bit
 *         long pointers).
 *
 *  - b Print value as unsigned binary number. Prefix is not printed by
 *      default. (Nonstandard extension.)
 *
 *  - o Print value as unsigned octal number. Prefix is not printed by
 *      default.
 *
 *  - d, i Print signed decimal number. There is no difference between d
 *         and i conversion.
 *
 *  - u Print unsigned decimal number.
 *
 *  - X, x Print hexadecimal number with upper- or lower-case. Prefix is
 *         not printed by default.
 *
 * All other characters from fmt except the formatting directives are printed
 * verbatim.
 *
 * @param fmt Format NULL-terminated string.
 *
 * @return Number of characters printed, negative value on failure.
 *
 */

static int
printf_core (const char *fmt, printf_buffer_t* buffer, va_list ap)
{
	size_t i = 0;		/* Index of the currently processed character from fmt */
	size_t j = 0;		/* Index to the first not printed nonformating character */
	size_t nxt = 0;	/* Index of the next character from fmt */

	size_t counter = 0;   /* Number of characters printed */
	int retval;           /* Return values from nested functions */

	while (true) {
		i = nxt;
		char uc = fmt[nxt++];

		if (uc == '\0')
			break;

		/* Control character */
		if (uc == '%') {
			/* Print common characters if any processed */
			if (i > j) {
				if ((retval = printf_putnchars(&fmt[j], i - j, buffer)) < 0) {
					/* Error */
					counter = -counter;
					goto out;
				}
				counter += retval;
			}

			j = i;

			/* Parse modifiers */
			uint32_t flags = 0;
			bool end = false;

			do {
				i = nxt;
				uc = fmt[nxt++];
				switch (uc) {
				case '#':
					flags |= PrintfFlag_Prefix;
					break;
				case '-':
					flags |= PrintfFlag_LeftAligned;
					break;
				case '+':
					flags |= PrintfFlag_ShowPlus;
					break;
				case ' ':
					flags |= PrintfFlag_SpaceSign;
					break;
				case '0':
					flags |= PrintfFlag_ZeroPadded;
					break;
				case '\'':
					flags |= PrintfFlag_DigitsGrouping;
					break;
				default:
					end = true;
				};
			} while (!end);

			/* Width and '*' operator */
			int width = 0;
			if (isdigit(uc)) {
				while (true) {
					width *= 10;
					width += uc - '0';

					i = nxt;
					uc = fmt[nxt++];
					if (uc == 0)
						break;
					if (!isdigit(uc))
						break;
				}
			} else if (uc == '*') {
				/* Get width value from argument list */
				i = nxt;
				uc = fmt[nxt++];
				width = (int) va_arg(ap, int);
				if (width < 0) {
					/* Negative width sets '-' flag */
					width *= -1;
					flags |= PrintfFlag_LeftAligned;
				}
			}

			/* Precision and '*' operator */
			int precision = 0;
			if (uc == '.') {
				i = nxt;
				uc = fmt[nxt++];
				if (isdigit(uc)) {
					while (true) {
						precision *= 10;
						precision += uc - '0';

						i = nxt;
						uc = fmt[nxt++];
						if (uc == 0)
							break;
						if (!isdigit(uc))
							break;
					}
				} else if (uc == '*') {
					/* Get precision value from the argument list */
					i = nxt;
					uc = fmt[nxt++];
					precision = (int) va_arg(ap, int);
					if (precision < 0) {
						/* Ignore negative precision */
						precision = 0;
					}
				}
			}

			qualifier_t qualifier;

			switch (uc) {
			case 't':
				/* ptrdiff_t */
				if (sizeof(ptrdiff_t) == sizeof(int32_t))
					qualifier = PrintfQualifier_Int;
				else
					qualifier = PrintfQualifier_LongLong;
				i = nxt;
				uc = fmt[nxt++];
				break;
			case 'h':
				/* Char or short */
				qualifier = PrintfQualifier_Short;
				i = nxt;
				uc = fmt[nxt++];
				if (uc == 'h') {
					i = nxt;
					uc = fmt[nxt++];
					qualifier = PrintfQualifier_Byte;
				}
				break;
			case 'l':
				/* Long or long long */
				qualifier = PrintfQualifier_Long;
				i = nxt;
				uc = fmt[nxt++];
				if (uc == 'l') {
					i = nxt;
					uc = fmt[nxt++];
					qualifier = PrintfQualifier_LongLong;
				}
				break;
			case 'z':
			case 'Z':
				if ( fmt[nxt] == 'h' ) {
					qualifier = PrintfQualifier_SizeHumanize1000;
					nxt++;
				} else if ( fmt[nxt] == 'H' ) {
					qualifier = PrintfQualifier_SizeHumanize1024;
					nxt++;
				}
				else
					qualifier = PrintfQualifier_Size;
				if ( uc == 'Z' )
					flags |= PrintfFlag_SizeShortNotation;
				i = nxt;
				uc = fmt[nxt++];
				break;
			default:
				/* Default type */
				qualifier = PrintfQualifier_Int;
			}

			unsigned int base = 10;

			switch (uc) {
			/*
			 * String and character conversions.
			 */
			case 's':
					if ( qualifier == PrintfQualifier_Long )
						retval = print_wstr(va_arg(ap, wchar_t *), width, precision, flags, buffer);
					else
						retval = print_str(va_arg(ap, char *), width, precision, flags, buffer);

				if (retval < 0) {
					counter = -counter;
					goto out;
				}

				counter += retval;
				j = nxt;
				goto next_char;
			case 'c':
					retval = print_char(va_arg(ap, unsigned int), width, flags, buffer);

				if (retval < 0) {
					counter = -counter;
					goto out;
				};

				counter += retval;
				j = nxt;
				goto next_char;

			/*
			 * Pointer values
			 */
			case 'P':
				/* Pointer */
				flags |= PrintfFlag_UpperCharacters;
				/* fall through */
			case 'p':
				flags |= PrintfFlag_ZeroPadded | PrintfFlag_Suffix;
				base = 16;
				if ( fmt[nxt] == 'a' ) {
					switch ( fmt[++nxt]  ) {
					case 'd':
						qualifier = PrintfQualifier_DMA_Address;
						nxt++;
						break;
					case 'p':
						nxt++;
						/* fall through */
					default:
						qualifier = PrintfQualifier_Physical_Address;
						break;
					}
				} else if ( fmt[nxt] == 'S' ) {				/* Symbol */
					qualifier = PrintfQualifier_Symbol;
					nxt++;
				} else if ( fmt[nxt] == 'F' ) {				/* Function */
					qualifier = PrintfQualifier_Function;
					nxt++;
				} else if ( fmt[nxt] == 'V' ) {
					qualifier = PrintfQualifier_Virtual_Address;
					nxt++;
				} else if ( fmt[nxt] == 'B' ) {				/* Bitmap (bitmap_t) */
					qualifier = PrintfQualifier_Bitmap;
				} else if ( fmt[nxt] == 'O' ) {				/* Object */
					qualifier = PrintfQualifier_Object;
					nxt++;
				} else if ( fmt[nxt] == 'C' ) {				/* Clock (clock_t) */
					base = 10;
					flags &= ~PrintfFlag_ZeroPadded;
					qualifier = PrintfQualifier_Clock;
					nxt++;
				} else if ( fmt[nxt] == 'T' ) {				/* Time (time_t) */
					base = 10;
					flags &= ~PrintfFlag_ZeroPadded;
					qualifier = PrintfQualifier_Time;
					nxt++;
				} else if ( fmt[nxt] == 'R' ) {				/* Frequency (frequency_t) */
					base = 10;
					flags &= ~PrintfFlag_ZeroPadded;
					qualifier = PrintfQualifier_Frequency;
					nxt++;
				} else {
					qualifier = PrintfQualifier_Pointer;
				}
				if ( fmt[nxt] == 's' ) {
					flags |= PrintfFlag_Suffix;
					nxt++;
				} else {
					flags |= PrintfFlag_Prefix;
				}
				break;
			/*
			 * Integer values
			 */
			case 'b':
				base = 2;
				break;
			case 'o':
				base = 8;
				break;
			case 'd':
			case 'i':
				flags |= PrintfFlag_Signed;
			case 'u':
				break;
			case 'X':
				flags |= PrintfFlag_UpperCharacters;
				/* fall through */
			case 'x':
				base = 16;
				break;

			/* Percentile itself */
			case '%':
				j = i;
				goto next_char;

			/*
			 * Bad formatting.
			 */
			default:
				/*
				 * Unknown format. Now, j is the index of '%'
				 * so we will print whole bad format sequence.
				 */
				goto next_char;
			}

			/* Print integers */
			size_t size;
			uint64_t number = 0;
			void* ptr = NULL;

			switch (qualifier) {
			case PrintfQualifier_Byte:
				size = sizeof(unsigned char);
				PRINTF_GET_INT_ARGUMENT(int, ap, flags, number);
				break;
			case PrintfQualifier_Short:
				size = sizeof(unsigned short);
				PRINTF_GET_INT_ARGUMENT(int, ap, flags, number);
				break;
			case PrintfQualifier_Int:
				size = sizeof(unsigned int);
				PRINTF_GET_INT_ARGUMENT(int, ap, flags, number);
				break;
			case PrintfQualifier_Long:
				size = sizeof(unsigned long);
				PRINTF_GET_INT_ARGUMENT(long, ap, flags, number);
				break;
			case PrintfQualifier_LongLong:
				size = sizeof(unsigned long long);
				PRINTF_GET_INT_ARGUMENT(long long, ap, flags, number);
				break;
			case PrintfQualifier_Pointer:
				size = sizeof(void *);
				precision = size << 1;
				ptr = va_arg(ap, void *);
				number = (uint64_t) (uintptr_t) ptr;
				break;
			case PrintfQualifier_Physical_Address:
				size = sizeof(phys_addr_t);
				precision = size << 1;
				ptr = (void *) va_arg(ap, phys_addr_t);
				number = (uint64_t) (phys_addr_t) ptr;
				break;
			case PrintfQualifier_Virtual_Address:
				size = sizeof(virt_addr_t);
				precision = size << 1;
				ptr = (void *) va_arg(ap, virt_addr_t);
				number = (uint64_t) (virt_addr_t) ptr;
				break;
			case PrintfQualifier_DMA_Address:
				size = sizeof(dma_addr_t);
				precision = size << 1;
				ptr = (void *) va_arg(ap, dma_addr_t);
				number = (uint64_t) (dma_addr_t) ptr;
				break;
			case PrintfQualifier_Bitmap:
				ptr = (void *) va_arg(ap, bitmap_t*);
				size = bitmap_sizeof_inxv((bitmap_t*)ptr);
				break;
#if 0
			case PrintfQualifier_Object:
				break;
			case PrintfQualifier_Clock:
				break;
#endif
			case PrintfQualifier_Frequency:
				size = sizeof(frequency_t);
				ptr = (void *) va_arg(ap, frequency_t*);
				number = * (uint64_t *) (frequency_t *) ptr;
				break;
			case PrintfQualifier_Time:
				size = sizeof(time_t);
				ptr = (void *) va_arg(ap, time_t*);
				number = * (uint64_t *) (time_t *) ptr;
				break;
			case PrintfQualifier_Size:
			case PrintfQualifier_SizeHumanize1000:
			case PrintfQualifier_SizeHumanize1024:
				size = sizeof(size_t);
				number = (uint64_t) va_arg(ap, size_t);
				break;
			default:
				/* Unknown qualifier */
				counter = -counter;
				goto out;
			}

			if (qualifier == PrintfQualifier_Pointer && ptr == NULL) {
				retval = printf_putstr("(null)", buffer);
			} else if (qualifier == PrintfQualifier_SizeHumanize1000 || qualifier == PrintfQualifier_SizeHumanize1024) {
				char strnum[PRINT_NUMBER_BUFFER_SIZE];
				size_t len = min(sizeof(strnum), precision < 9 ? 9 : (unsigned int)precision);
				int divisor = (qualifier == PrintfQualifier_SizeHumanize1024) ? 1024 : 1000;
				const char *p = (flags & PrintfFlag_SizeShortNotation)
					? snprintf_humanize_size_short(strnum, len, number, "B", divisor, ",")
					: snprintf_humanize_size(strnum, len, number, "B", divisor, ",");
				if ( p == NULL ||
						((retval = printf_putstr(strnum, buffer)) < 0) )
				{
					counter = -counter;
					goto out;
				}
			} else if (qualifier == PrintfQualifier_Frequency) {
				char strfreq[PRINT_NUMBER_BUFFER_SIZE];
				const char *p = __snprintf_frequency_with_suffix(number, strfreq, sizeof(strfreq), true);
				if ( p == NULL ||
						((retval = printf_putstr(strfreq, buffer)) < 0) )
				{
					counter = -counter;
					goto out;
				}
			} else if (qualifier == PrintfQualifier_Bitmap) {
				assert ( ptr != NULL );
				bitmap_t *bitmap = ptr;
				retval = 0;
				for_each_long_in_bitmap(bitmap, chunk)
					retval = print_number(chunk, width, precision, 16, flags, buffer);
			} else if ((retval = print_number(number, width, precision, base, flags, buffer)) < 0) {
				counter = -counter;
				goto out;
			}

			counter += retval;
			j = nxt;
		}
next_char:
		;
	}

	if (i > j) {
		if ((retval = printf_putnchars(&fmt[j], i - j, buffer)) < 0) {
			/* Error */
			counter = -counter;
			goto out;
		}
		counter += retval;
	}

out:
	return (int) counter;
}

/** Print string.
 *
 * @param str       String to be printed.
 * @param width     Width modifier.
 * @param precision Precision modifier.
 * @param flags     Flags that modify the way the string is printed.
 *
 * @return Number of characters printed, negative value on failure.
 */

static int
print_str (const char *str, int width, unsigned int precision, uint32_t flags, printf_buffer_t* buffer)
{
	if (str == NULL)
		return printf_putstr("(null)", buffer);

	/* Print leading spaces. */
	size_t strw = str_size(str);
	if ((precision == 0) || (precision > strw))
		precision = strw;

	/* Left padding */
	size_t counter = 0;
	width -= precision;
	if (!(flags & PrintfFlag_LeftAligned)) {
		while (width-- > 0) {
			if (printf_putchar(' ', buffer) == 1)
				counter++;
		}
	}

	/* Part of @a str fitting into the alloted space. */
	int retval;
	size_t size = str_length(str, precision);
	if ((retval = printf_putnchars(str, size, buffer)) < 0)
		return -counter;

	counter += retval;

	/* Right padding */
	while (width-- > 0) {
		if (printf_putchar(' ', buffer) == 1)
			counter++;
	}

	return (int) counter;
}

/** Print wide string.
 *
 * @param str       String to be printed.
 * @param width     Width modifier.
 * @param precision Precision modifier.
 * @param flags     Flags that modify the way the string is printed.
 *
 * @return Number of characters printed, negative value on failure.
 */

static int
print_wstr (const wchar_t *str, int width, unsigned int precision, uint32_t flags, printf_buffer_t* buffer)
{
	if (str == NULL)
		return printf_putstr("(null)", buffer);

	/* Print leading spaces. */
	size_t strw = wstr_size(str);
	if ((precision == 0) || (precision > strw))
		precision = strw;

	/* Left padding */
	size_t counter = 0;
	width -= precision;
	if (!(flags & PrintfFlag_LeftAligned)) {
		while (width-- > 0) {
			if (printf_putchar(' ', buffer) == 1)
				counter++;
		}
	}

	/* Part of @a str fitting into the alloted space. */
	int retval;
	size_t size = wstr_length(str, precision);
	if ((retval = printf_putnwchars(str, size, buffer)) < 0)
		return -counter;

	counter += retval;

	/* Right padding */
	while (width-- > 0) {
		if (printf_putchar(' ', buffer) == 1)
			counter++;
	}

	return (int) counter;
}

/** Print a number in a given base.
 *
 * Print significant digits of a number in given base.
 *
 * @param num       Number to print.
 * @param width     Width modifier.
 * @param precision Precision modifier.
 * @param base      Base to print the number in (must be between 2 and 16).
 * @param flags     Flags that modify the way the number is printed.
 *
 * @return Number of characters printed.
 *
 */

static int
print_number (uint64_t num, int width, int precision, int base, uint32_t flags, printf_buffer_t* buffer)
{
	static const __cacheline_aligned char *const digits_lowercase = "0123456789abcdef";
	static const __cacheline_aligned char *const digits_uppercase = "0123456789ABCDEF";
	static const __cacheline_aligned unsigned char digits_sepsn[] = { 1, 1, 2, 2, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4 };
	static const __cacheline_aligned char digits_sepch[] = { ':', ':', ':', ':', ':', ':', ':', ':', ':', ':', ',', ':', ':', ':', ':', ':', ':' };

	const char *const digits = (flags & PrintfFlag_UpperCharacters) ? digits_uppercase : digits_lowercase;

	char data[PRINT_NUMBER_BUFFER_SIZE];
	char* ptr = &data[PRINT_NUMBER_BUFFER_SIZE - 1];

	/* Size of number with all prefixes and signs */
	int size = 0;

	/* Put NULL at end of string */
	*ptr-- = '\0';

	const unsigned int digitsepn = digits_sepsn[base];
	const char digitsepc = digits_sepch[base];

	if (num == 0) {
		*ptr-- = '0';
		size++;
	} else {
		if ( flags & PrintfFlag_DigitsGrouping ) {
			do {
				*ptr-- = digits[num % base];
				size++;
				if ( (size % digitsepn) == 0 )
					*ptr-- = digitsepc;
			} while ((num /= base) != 0);
			if ( (size % digitsepn) == 0 )
				ptr++;
		} else {
			do {
				*ptr-- = digits[num % base];
				size++;
			} while ((num /= base) != 0);
		}
	}

//	bool lwr = isupper(*(ptr + size)) || isdigit(*(ptr + size));

	/* Size of plain number */
	int number_size = size;

	/*
	 * Collect the sum of all prefixes/suffixes/signs/etc. to calculate padding and
	 * leading zeroes.
	 */

	if (flags & PrintfFlag_Prefix) {
		switch (base) {
		case 2:
			size += 2;
			break;
		case 8:
			size += 1;
			break;
		case 16:
			size += 2;
			break;
		}
	}

	if (flags & PrintfFlag_Suffix) {
		switch (base) {
		case 16:
			size += 1;
			break;
		}
	}

	char sgn = 0;
	if (flags & PrintfFlag_Signed) {
		if (flags & PrintfFlag_Negative) {
			sgn = '-';
			size++;
		} else if (flags & PrintfFlag_ShowPlus) {
			sgn = '+';
			size++;
		} else if (flags & PrintfFlag_SpaceSign) {
			sgn = ' ';
			size++;
		}
	}

	if (flags & PrintfFlag_LeftAligned)
		flags &= ~PrintfFlag_ZeroPadded;

	/*
	 * If the number is left-aligned or precision is specified then
	 * padding with zeros is ignored.
	 */
	if (flags & PrintfFlag_ZeroPadded) {
		if ((precision == 0) && (width > size))
			precision = width - size + number_size;
	}

	/* Print leading spaces */
	if (number_size > precision) {
		/* Print the whole number, not only a part */
		precision = number_size;
	}

	width -= precision + size - number_size;
	size_t counter = 0;

	if (!(flags & PrintfFlag_LeftAligned)) {
		while (width-- > 0) {
			if (printf_putchar(' ', buffer) == 1)
				counter++;
		}
	}

	/* Print sign */
	if (sgn) {
		if (printf_putchar(sgn, buffer) == 1)
			counter++;
	}

	/* Print prefix */
	if (flags & PrintfFlag_Prefix) {
		switch (base) {
		case 2:
			/* Binary formating is not standard, but useful */
			if (printf_putchar('0', buffer) == 1)
				counter++;
			if (flags & PrintfFlag_UpperCharacters) {
				if (printf_putchar('b', buffer) == 1)
					counter++;
			} else {
				if (printf_putchar('B', buffer) == 1)
					counter++;
			}
			break;
		case 8:
			if (printf_putchar('o', buffer) == 1)
				counter++;
			break;
#if 0
		case 16:
			if (printf_putchar('0', buffer) == 1)
				counter++;
			if (flags & PrintfFlag_UpperCharacters) {
				if (printf_putchar('x', buffer) == 1)
					counter++;
			} else {
				if (printf_putchar('X', buffer) == 1)
					counter++;
			}
			break;
#endif
		}
	}

	/* Print leading zeroes */
	precision -= number_size;
	if ( flags & PrintfFlag_DigitsGrouping ) {
		while (precision-- > 0) {
			if (printf_putchar('0', buffer) == 1) {
				counter++;
				if ( (counter % digitsepn) == 0 )
					printf_putchar(digitsepc, buffer);
			}
		}
	} else {
		while (precision-- > 0) {
			if (printf_putchar('0', buffer) == 1)
				counter++;
		}
	}


	/* Print the number itself */
	int retval;
	if ((retval = printf_putstr(++ptr, buffer)) > 0)
		counter += retval;

	int ch;

	/* Print suffix */
	if (flags & PrintfFlag_Suffix) {
		switch (base) {
		case 16:
			ch = 'h';
			if (printf_putchar(ch, buffer) == 1)
				counter++;
			break;
		}
	}

	/* Print trailing spaces */

	while (width-- > 0) {
		if (printf_putchar(' ', buffer) == 1)
			counter++;
	}

	return (int) counter;
}

/** Print one formatted ASCII character.
 *
 * @param ch    Character to print.
 * @param width Width modifier.
 * @param flags Flags that change the way the character is printed.
 *
 * @return Number of characters printed, negative value on failure.
 *
 */

static int
print_char (const char ch, int width, uint32_t flags, printf_buffer_t* data)
{
	size_t counter = 0;

	if (!(flags & PrintfFlag_LeftAligned)) {
		while (--width > 0) {
			/*
			 * One space is consumed by the character itself, hence
			 * the predecrement.
			 */
			if (printf_putchar(' ', data) > 0)
				counter++;
		}
	}

	if (printf_putchar(ch, data) > 0)
		counter++;

	while (--width > 0) {
		/*
		 * One space is consumed by the character itself, hence
		 * the predecrement.
		 */
		if (printf_putchar(' ', data) > 0)
			counter++;
	}

	return (int) counter;
}

/** Write string to given buffer.
 *
 * Write at most data->size plain characters including trailing zero.
 * According to C99, snprintf() has to return number of characters that
 * would have been written if enough space had been available. Hence
 * the return value is not the number of actually printed characters
 * but size of the input string.
 *
 * @param str  Source string to print.
 * @param size Number of plain characters in str.
 * @param data Structure describing destination string, counter
 *             of used space and total string size.
 *
 * @return Number of characters to print (not characters actually
 *         printed).
 *
 */

static int
printf_putnchars (const char *str, size_t size, printf_buffer_t* data)
{
	size_t left = data->size - data->length;

	if (left == 0)
		return (int) size;

	if (left == 1) {
		/* We have only one free byte left in buffer
		 * -> store trailing zero */
		data->buffer[data->size - 1] = '\0';
		data->length = data->size;
		return (int) size;
	}

	if (left <= size) {
		/* We do not have enough space for the whole string
		 * with the trailing zero => print only a part
		 * of string
		 */
		size_t index = 0;

		while (index < size)
			data->buffer[data->length++] = str[index++];

		/* Put trailing zero at end, but not count it
		 * into data->len so it could be rewritten next time
		 */
		data->buffer[data->length] = '\0';

		return (int) size;
	}

	/* Buffer is big enough to print the whole string */
	memcpy((void *)(data->buffer + data->length), (void *)str, size);
	data->length += size;

	/* Put trailing zero at end, but not count it
	 * into data->len so it could be rewritten next time
	 */
	data->buffer[data->length] = '\0';

	return (int) size;
}

static int
printf_putnwchars (const wchar_t *str, size_t size, printf_buffer_t* data)
{
	size_t left = data->size - data->length;

	if (left == 0)
		return (int) size;

	if (left == 1) {
		/* We have only one free byte left in buffer
		 * -> store trailing zero */
		data->buffer[data->size - 1] = '\0';
		data->length = data->size;
		return (int) size;
	}

	/* We do not have enough space for the whole string
	 * with the trailing zero => print only a part
	 * of string
	 */
	size_t index = 0;

	while (index < size)
		data->buffer[data->length++] = str[index++];

	/* Put trailing zero at end, but not count it
	 * into data->len so it could be rewritten next time
	 */
	data->buffer[data->length] = '\0';

	return (int) size;
}

/** Print string without adding a newline.
 *
 * @param str String to print.
 * @param ps  Write function specification and support data.
 *
 * @return Number of characters printed.
 *
 */

static inline int
printf_putstr (const char *str, printf_buffer_t* buffer)
{
	if (str == NULL) return printf_putnchars("(null)", str_size("(null)"), buffer);
	return printf_putnchars(str, str_size(str), buffer);
}

/** Print one ASCII character.
 *
 * @param c  ASCII character to be printed.
 * @param ps Output method.
 *
 * @return Number of characters printed.
 *
 */

static inline int
printf_putchar (const char ch, printf_buffer_t* buffer)
{
	return printf_putnchars(&ch, 1, buffer);
}

/** Get size of string.
 *
 * Get the number of bytes which are used by the string @a str (excluding the
 * NULL-terminator).
 *
 * @param str String to consider.
 *
 * @return Number of bytes used by the string
 *
 */

static inline size_t
str_size (const char *str)
{
	size_t size = 0;
	while (*str++ != '\0') size++;
	return size;
}

/** Get size of wide string.
 *
 * Get the number of bytes which are used by the string @a str (excluding the
 * NULL-terminator).
 *
 * @param str String to consider.
 *
 * @return Number of bytes used by the string
 *
 */

static inline size_t
wstr_size (const wchar_t *str)
{
	size_t size = 0;
	while (*str++ != '\0') size++;
	return size;
}

/** Get number of characters in a string.
 *
 * @param str NULL-terminated string.
 *
 * @return Number of characters in string.
 *
 */

static inline size_t
str_length (const char* str, size_t max_len)
{
	size_t len = 0;
	while (len < max_len && *str++ != '\0') len++;
	return len;
}

/** Get number of characters in a wide string.
 *
 * @param str NULL-terminated string.
 *
 * @return Number of characters in string.
 *
 */

static inline size_t
wstr_length (const wchar_t* str, size_t max_len)
{
	size_t len = 0;
	while (len < max_len && *str++ != L'\0') len++;
	return len;
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern int
vsnprintf (char *buffer, size_t size, const char *fmt, va_list ap)
{
	printf_buffer_t data = {
		.buffer	= buffer,
		.size		= size,
		.length	= 0,
	};

	/* Print 0 at end of string - fix the case that nothing will be printed */
	if (size > 0)
		buffer[0] = '\0';

	/* vsnprintf_write ensures that str will be terminated by zero. */
	return printf_core(fmt, &data, ap);
}

extern int
snprintf (char* buffer, size_t size, const char *fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int retval = vsnprintf(buffer, size, fmt, args);
	va_end(args);

	return retval;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
