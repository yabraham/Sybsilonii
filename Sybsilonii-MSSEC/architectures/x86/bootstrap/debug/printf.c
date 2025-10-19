
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    string.c                                                                        **
 **  Description: String manipulation and formatting (e.g. strncpy, strncat) functions for boot.  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 64 “Architectures Software Developer's Manual”:     **
 **    Volume 1: Basic Architecture.                                                              **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
 **    Volumes 3A, 3B, 3C & 3D: System Programming Guide.                                         **
 **                                                                                               **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volume 1, describes the  **
 **  basic architecture and programming environment of Intel 64 and IA-32 processors.             **
 **  The “Intel 64 and IA-32 Architectures Software Developers Manual”, Volumes 2A, 2B, 2C & 2D,  **
 **  describe the instruction set of the processor and the opcode structure.  These volumes apply **
 **  to application programmers and to programmers who write operating systems or executives.     **
 **  The “Intel 64 and IA-32 Architectures Software Developer's Manual”, Volumes 3A, 3B, 3C & 3D, **
 **  describe the operating-system support environment of Intel 64 and IA-32 processors. These    **
 **  volumes target operating-system and BIOS designers.                                          **
 **                                                                                               **
 **  This code also follows the AMD64 Technology “Architecture Programmers Manuals”:              **
 **    Volume 1: Application Programming                                                          **
 **    Volume 2: System Programming                                                               **
 **    Volume 3: General-Purpose and System Instructions                                          **
 **                                                                                               **
 **  The AMD64 “Architecture Programmers Manuals Volume 1 (Application Programming)“ describes    **
 **  the AMD64 architecture’s resources and functions that are accessible to application software **
 **  including memory, registers, instructions, operands, I/O facilities, and application-        **
 **  software aspects of control transfers (including interrupts and exceptions) and performance  **
 **  optimization. The AMD64 “Architecture Programmers Manuals Volume 2 (System Programming)“     **
 **  describes the AMD64 architecture’s resources and functions that are managed by system        **
 **  software, including operating-mode control, memory management, interrupts and exceptions,    **
 **  task and state-change management, system-management mode (including power management),       **
 **  multiprocessor support, debugging, and processor initialization. Finally the AMD64           **
 **  “Architecture Programmers Manuals Volume Volume 3 (General-Purpose and System                **
 **  Instructions)“ describe the AMD64 architecture’s instruction set in detail. Together, they   **
 **  cover each instruction’s mnemonic syntax, opcodes, functions, affected flags, and possible   **
 **  exceptions.                                                                                  **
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
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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
#include <stdarg.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include "../include/printf.h"
#include "../include/string.h"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static int print_str (char *str, int width, unsigned int precision, uint32_t flags, printf_buffer_t* buffer);
static int print_number (uint64_t num, int width, int precision, int base, uint32_t flags, printf_buffer_t* buffer);
static int print_char (const char ch, int width, uint32_t flags, printf_buffer_t* buffer);

static int printf_putnchars (const char *buf, size_t size, printf_buffer_t* buffer);
static inline int printf_putchar (const char ch, printf_buffer_t* buffer);
static inline int printf_putstr (const char *str, printf_buffer_t* buffer);

static inline size_t str_size (const char *str);
static inline size_t str_length (const char *str, size_t max_len);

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

/** show prefixes 0x or 0 */
enum {

	__PRINTF_FLAG_PREFIX			= 0x00000001,

	/** signed / unsigned number */
	__PRINTF_FLAG_SIGNED			= 0x00000002,

	/** print leading zeroes */
	__PRINTF_FLAG_ZEROPADDED	= 0x00000004,

	/** align to left */
	__PRINTF_FLAG_LEFTALIGNED	= 0x00000010,

	/** always show + sign */
	__PRINTF_FLAG_SHOWPLUS		= 0x00000020,

	/** print space instead of plus */
	__PRINTF_FLAG_SPACESIGN		= 0x00000040,

	/** show big characters */
	__PRINTF_FLAG_BIGCHARS		= 0x00000080,

	/** number has - sign */
	__PRINTF_FLAG_NEGATIVE		= 0x00000100,

};

/**
 * Buffer big enough for 64-bit number printed in base 2, sign, prefix and 0
 * to terminate string... (last one is only for better testing end of buffer by
 * zero-filling subroutine)
 */
#define PRINT_NUMBER_BUFFER_SIZE  (64 + 5)

/** Get signed or unsigned integer argument */
#define PRINTF_GET_INT_ARGUMENT(type, ap, flags, res) \
	{ \
		if ((flags) & __PRINTF_FLAG_SIGNED) { \
			signed type arg = va_arg((ap), signed type); \
			\
			if (arg < 0) { \
				(res) = -arg; \
				(flags) |= __PRINTF_FLAG_NEGATIVE; \
			} else \
				(res) = arg; \
		} else \
			(res) = va_arg((ap), unsigned type); \
	}

/** Enumeration of possible arguments types.
 */
typedef enum {
	PrintfQualifierByte		= 0,
	PrintfQualifierShort,
	PrintfQualifierInt,
	PrintfQualifierLong,
	PrintfQualifierLongLong,
	PrintfQualifierPointer,
	PrintfQualifierPhysAddr,
	PrintfQualifierSize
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
	size_t i;        /* Index of the currently processed character from fmt */
	size_t nxt = 0;  /* Index of the next character from fmt */
	size_t j = 0;    /* Index to the first not printed nonformating character */

	size_t counter = 0;   /* Number of characters printed */
	int retval;           /* Return values from nested functions */

	while (true) {
		i = nxt;
		char uc = fmt[nxt++];

		if (uc == 0)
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
					flags |= __PRINTF_FLAG_PREFIX;
					break;
				case '-':
					flags |= __PRINTF_FLAG_LEFTALIGNED;
					break;
				case '+':
					flags |= __PRINTF_FLAG_SHOWPLUS;
					break;
				case ' ':
					flags |= __PRINTF_FLAG_SPACESIGN;
					break;
				case '0':
					flags |= __PRINTF_FLAG_ZEROPADDED;
					break;
				default:
					end = true;
				};
			} while (!end);

			/* Width & '*' operator */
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
					flags |= __PRINTF_FLAG_LEFTALIGNED;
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
					qualifier = PrintfQualifierInt;
				else
					qualifier = PrintfQualifierLongLong;
				i = nxt;
				uc = fmt[nxt++];
				break;
			case 'h':
				/* Char or short */
				qualifier = PrintfQualifierShort;
				i = nxt;
				uc = fmt[nxt++];
				if (uc == 'h') {
					i = nxt;
					uc = fmt[nxt++];
					qualifier = PrintfQualifierByte;
				}
				break;
			case 'l':
				/* Long or long long */
				qualifier = PrintfQualifierLong;
				i = nxt;
				uc = fmt[nxt++];
				if (uc == 'l') {
					i = nxt;
					uc = fmt[nxt++];
					qualifier = PrintfQualifierLongLong;
				}
				break;
			case 'z':
				qualifier = PrintfQualifierSize;
				i = nxt;
				uc = fmt[nxt++];
				break;
			default:
				/* Default type */
				qualifier = PrintfQualifierInt;
			}

			unsigned int base = 10;

			switch (uc) {
			/*
			 * String and character conversions.
			 */
			case 's':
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
			 * Integer values
			 */
			case 'P':
				/* Pointer */
				flags |= __PRINTF_FLAG_BIGCHARS;
				/* fall through */
			case 'p':
				flags |= __PRINTF_FLAG_PREFIX;
				flags |= __PRINTF_FLAG_ZEROPADDED;
				base = 16;
				if ( fmt[nxt] == 'a' ) {
					qualifier = PrintfQualifierPhysAddr;
					nxt++;
				} else {
					qualifier = PrintfQualifierPointer;
				}
				break;
			case 'b':
				base = 2;
				break;
			case 'o':
				base = 8;
				break;
			case 'd':
			case 'i':
				flags |= __PRINTF_FLAG_SIGNED;
				/* fall through */
			case 'u':
				break;
			case 'X':
				flags |= __PRINTF_FLAG_BIGCHARS;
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
			uint64_t number;

			switch (qualifier) {
			case PrintfQualifierByte:
				size = sizeof(unsigned char);
				PRINTF_GET_INT_ARGUMENT(int, ap, flags, number);
				break;
			case PrintfQualifierShort:
				size = sizeof(unsigned short);
				PRINTF_GET_INT_ARGUMENT(int, ap, flags, number);
				break;
			case PrintfQualifierInt:
				size = sizeof(unsigned int);
				PRINTF_GET_INT_ARGUMENT(int, ap, flags, number);
				break;
			case PrintfQualifierLong:
				size = sizeof(unsigned long);
				PRINTF_GET_INT_ARGUMENT(long, ap, flags, number);
				break;
			case PrintfQualifierLongLong:
				size = sizeof(unsigned long long);
				PRINTF_GET_INT_ARGUMENT(long long, ap, flags, number);
				break;
			case PrintfQualifierPointer:
				size = sizeof(void *);
				precision = size << 1;
				number = (uint64_t) (uintptr_t) va_arg(ap, void *);
				break;
			case PrintfQualifierPhysAddr:
				size = sizeof(phys_addr_t);
				precision = size << 1;
				number = (uint64_t) (phys_addr_t) va_arg(ap, phys_addr_t);
				break;
			case PrintfQualifierSize:
				size = sizeof(size_t);
				number = (uint64_t) va_arg(ap, size_t);
				break;
			default:
				/* Unknown qualifier */
				counter = -counter;
				goto out;
			}

			if ((retval = print_number(number, width, precision, base, flags, buffer)) < 0) {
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
print_str (char *str, int width, unsigned int precision, uint32_t flags, printf_buffer_t* buffer)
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
	if (!(flags & __PRINTF_FLAG_LEFTALIGNED)) {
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
	static const char *const digits_lowercase	= "0123456789abcdef";
	static const char *const digits_uppercase	= "0123456789ABCDEF";

	const char* digits;
	if (flags & __PRINTF_FLAG_BIGCHARS)
		digits = digits_uppercase;
	else
		digits = digits_lowercase;

	char data[PRINT_NUMBER_BUFFER_SIZE];
	char* ptr = &data[PRINT_NUMBER_BUFFER_SIZE - 1];

	/* Size of number with all prefixes and signs */
	int size = 0;

	/* Put zero at end of string */
	*ptr-- = 0;

	if (num == 0) {
		*ptr-- = '0';
		size++;
	} else {
		do {
			*ptr-- = digits[num % base];
			size++;
		} while ((num /= base) != 0);
	}

	/* Size of plain number */
	int number_size = size;

	/*
	 * Collect the sum of all prefixes/signs/etc. to calculate padding and
	 * leading zeroes.
	 */
	if (flags & __PRINTF_FLAG_PREFIX) {
		switch (base) {
		case 2:
			/* Binary formating is not standard, but usefull */
			size += 2;
			break;
		case 8:
			size++;
			break;
		case 16:
			size += 2;
			break;
		}
	}

	char sgn = 0;
	if (flags & __PRINTF_FLAG_SIGNED) {
		if (flags & __PRINTF_FLAG_NEGATIVE) {
			sgn = '-';
			size++;
		} else if (flags & __PRINTF_FLAG_SHOWPLUS) {
			sgn = '+';
			size++;
		} else if (flags & __PRINTF_FLAG_SPACESIGN) {
			sgn = ' ';
			size++;
		}
	}

	if (flags & __PRINTF_FLAG_LEFTALIGNED)
		flags &= ~__PRINTF_FLAG_ZEROPADDED;

	/*
	 * If the number is left-aligned or precision is specified then
	 * padding with zeros is ignored.
	 */
	if (flags & __PRINTF_FLAG_ZEROPADDED) {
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

	if (!(flags & __PRINTF_FLAG_LEFTALIGNED)) {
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
	if (flags & __PRINTF_FLAG_PREFIX) {
		switch (base) {
		case 2:
			/* Binary formating is not standard, but usefull */
			if (printf_putchar('0', buffer) == 1)
				counter++;
			if (flags & __PRINTF_FLAG_BIGCHARS) {
				if (printf_putchar('B', buffer) == 1)
					counter++;
			} else {
				if (printf_putchar('b', buffer) == 1)
					counter++;
			}
			break;
		case 8:
			if (printf_putchar('o', buffer) == 1)
				counter++;
			break;
		case 16:
			if (printf_putchar('0', buffer) == 1)
				counter++;
			if (flags & __PRINTF_FLAG_BIGCHARS) {
				if (printf_putchar('X', buffer) == 1)
					counter++;
			} else {
				if (printf_putchar('x', buffer) == 1)
					counter++;
			}
			break;
		}
	}

	/* Print leading zeroes */
	precision -= number_size;
	while (precision-- > 0) {
		if (printf_putchar('0', buffer) == 1)
			counter++;
	}

	/* Print the number itself */
	int retval;
	if ((retval = printf_putstr(++ptr, buffer)) > 0)
		counter += retval;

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

	if (!(flags & __PRINTF_FLAG_LEFTALIGNED)) {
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

extern int
vsnprintf (char *buffer, size_t size, const char *fmt, va_list ap)
{
	printf_buffer_t data = {
		.buffer	= buffer,
		.length	= 0,
		.size		= size,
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

extern int
vprintf (const char *fmt, va_list ap)
{
	char prbuffer[255];

	printf_buffer_t data = {
		.buffer	= prbuffer,
		.length	= 0,
		.size		= sizeof(prbuffer),
	};

	int retval = printf_core(fmt, &data, ap);
	puts(data.buffer);

	return retval;
}

extern int
printf (const char *fmt, ...)
{
	va_list args;

	va_start(args, fmt);
	int retval = vprintf(fmt, args);
	va_end(args);

	return retval;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
