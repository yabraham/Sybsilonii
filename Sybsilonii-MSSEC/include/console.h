
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    console.h                                                                       **
 **  Description: Special ASCII sequences defining functions that change display graphics, contr- **
 **               ol cursor movement, and reassign keys.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  ANSI escape sequences are a standard for in-band signaling to control the cursor location,   **
 **  color, and other options on video text terminals and terminal emulators.                     **
 **  Certain sequences of bytes, most starting with ESC and '[', are embedded into the text, whi- **
 **  ch the terminal looks for and interprets as commands, not as character codes.                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

#if !defined ( __SYBSILONII_SYS_CONSOLE_H__ )
#define __SYBSILONII_SYS_CONSOLE_H__ __FILE__

#ifdef CONFIG_CONSOLE_UNIX_ENDLINE
#	define __CONSOLE_ENDL	"\n"
#elif defined CONFIG_CONSOLE_WINDOWS_ENDLINE
#	define __CONSOLE_ENDL	"\r\n"
#elif defined CONFIG_CONSOLE_MACINTOSH_ENDLINE
#	define __CONSOLE_ENDL	"\r"
#else
#	define __CONSOLE_ENDL	"\n"
#endif /* CONFIG_CONSOLE_UNIX_ENDLINE */

/*
 * ANSI Escape sequence.
 * Calls the graphics functions specified by the following values.
 * These specified functions remain active until the next occurrence of this escape sequence.
 * Graphics mode changes the colors and attributes of text (such as bold and underline) displayed on the screen.
 */
#define __CONSOLE_START_ANSI_SEQ		"\x1B"
#define __CONSOLE_ANSI_ATTRIB_SEQ	__CONSOLE_START_ANSI_SEQ "[0m"
#define __CONSOLE_ANSI_COLOR_SEQ		__CONSOLE_START_ANSI_SEQ

/*
 * ANSI attributes sequences.
 */

#define __CONSOLE_ANSI_SEQ_RESET			__CONSOLE_ANSI_ATTRIB_SEQ
#define __CONSOLE_ANSI_SEQ_NORMAL		__CONSOLE_ANSI_COLOR_SEQ "[0m"	/* Normal */
#define __CONSOLE_ANSI_SEQ_BOLD			__CONSOLE_ANSI_COLOR_SEQ "[1m"	/* Bold */
#define __CONSOLE_ANSI_SEQ_BLINK			__CONSOLE_ANSI_COLOR_SEQ "[5m"	/* Blinking */
#define __CONSOLE_ANSI_SEQ_UNDERLINE	__CONSOLE_ANSI_COLOR_SEQ "[4m"	/* Underlined */
#define __CONSOLE_ANSI_SEQ_REVERSED		__CONSOLE_ANSI_COLOR_SEQ "[7m"	/* Reversed */

/*
 * ANSI screen and line command sequences.
 */

#define __CONSOLE_ANSI_SEQ_CLRSCR			__CONSOLE_START_ANSI_SEQ "[2J"	/* Clear entire screen */
#define __CONSOLE_ANSI_SEQ_CLRSCR_CS		__CONSOLE_START_ANSI_SEQ "[1J"	/* Clear screen from cursor to start of screen */
#define __CONSOLE_ANSI_SEQ_CLRSCR_CE		__CONSOLE_START_ANSI_SEQ "[0J"	/* Clear screen form cursor to end of screen */

#define __CONSOLE_ANSI_SEQ_CLRLN			__CONSOLE_START_ANSI_SEQ "[2K"	/* Clear entire line */
#define __CONSOLE_ANSI_SEQ_CLRLN_CS		__CONSOLE_START_ANSI_SEQ "[1K"	/* Clear line from cursor to start of line */
#define __CONSOLE_ANSI_SEQ_CLRLN_CE		__CONSOLE_START_ANSI_SEQ "[0K"	/* Clear line from cursor to the end of line */

/*
 * ANSI cursor navigation sequences.
 */

#define __CONSOLE_ANSI_SEQ_CURSOR_UP(_n)	__CONSOLE_START_ANSI_SEQ "[" #_n "A"	/* Move cursor up by _n lines */
#define __CONSOLE_ANSI_SEQ_CURSOR_DN(_n)	__CONSOLE_START_ANSI_SEQ "[" #_n "B"	/* Move cursor down by _n lines */
#define __CONSOLE_ANSI_SEQ_CURSOR_RT(_n)	__CONSOLE_START_ANSI_SEQ "[" #_n "C"	/* Move cursor left by _n columns */
#define __CONSOLE_ANSI_SEQ_CURSOR_LT(_n)	__CONSOLE_START_ANSI_SEQ "[" #_n "D"	/* Move cursor right by _n columns */
#define __CONSOLE_ANSI_SEQ_CURSOR_NEXTLN(_n)	__CONSOLE_START_ANSI_SEQ "[" #_n "E"	/* Move cursor to the start of line _n lines up */
#define __CONSOLE_ANSI_SEQ_SET_CURSOR_COL(_n)	__CONSOLE_START_ANSI_SEQ "[" #_n "G"	/* Move cursor to column _n */
#define __CONSOLE_ANSI_SEQ_SET_CURSOR(_n,_m)	__CONSOLE_START_ANSI_SEQ "[" #_n ";" #_m "H"	/* Move cursor to row _n column _m */

#define __CONSOLE_ANSI_SEQ_SAVEPOS		__CONSOLE_START_ANSI_SEQ "[{s}"	/* Save the current cursor position */
#define __CONSOLE_ANSI_SEQ_RESTOREPOS	__CONSOLE_START_ANSI_SEQ "[{u}"	/* Restore the cursor position */

/*
 * ANSI color sequences according to ISO 6429 standard.
 */

#define __CONSOLE_ANSI_SEQ_C_WHITE			__CONSOLE_ANSI_COLOR_SEQ "[37m"
#define __CONSOLE_ANSI_SEQ_C_CYAN			__CONSOLE_ANSI_COLOR_SEQ "[36m"
#define __CONSOLE_ANSI_SEQ_C_MAGENTA		__CONSOLE_ANSI_COLOR_SEQ "[35m"
#define __CONSOLE_ANSI_SEQ_C_BLUE			__CONSOLE_ANSI_COLOR_SEQ "[34m"
#define __CONSOLE_ANSI_SEQ_C_YELLOW			__CONSOLE_ANSI_COLOR_SEQ "[33m"
#define __CONSOLE_ANSI_SEQ_C_GREEN			__CONSOLE_ANSI_COLOR_SEQ "[32m"
#define __CONSOLE_ANSI_SEQ_C_RED				__CONSOLE_ANSI_COLOR_SEQ "[31m"
#define __CONSOLE_ANSI_SEQ_C_BLACK			__CONSOLE_ANSI_COLOR_SEQ "[30m"

#define __CONSOLE_ANSI_SEQ_C_BRWHITE		__CONSOLE_ANSI_COLOR_SEQ "[1;37m"
#define __CONSOLE_ANSI_SEQ_C_BRCYAN			__CONSOLE_ANSI_COLOR_SEQ "[1;36m"
#define __CONSOLE_ANSI_SEQ_C_BRMAGENTA		__CONSOLE_ANSI_COLOR_SEQ "[1;35m"
#define __CONSOLE_ANSI_SEQ_C_BRBLUE			__CONSOLE_ANSI_COLOR_SEQ "[1;34m"
#define __CONSOLE_ANSI_SEQ_C_BRYELLOW		__CONSOLE_ANSI_COLOR_SEQ "[1;33m"
#define __CONSOLE_ANSI_SEQ_C_BRGREEN		__CONSOLE_ANSI_COLOR_SEQ "[1;32m"
#define __CONSOLE_ANSI_SEQ_C_BRRED			__CONSOLE_ANSI_COLOR_SEQ "[1;31m"
#define __CONSOLE_ANSI_SEQ_C_BRBLACK		__CONSOLE_ANSI_COLOR_SEQ "[1;30m"

#define __CONSOLE_ANSI_SEQ_C_BKG_WHITE		__CONSOLE_ANSI_COLOR_SEQ "[47m"
#define __CONSOLE_ANSI_SEQ_C_BKG_CYAN		__CONSOLE_ANSI_COLOR_SEQ "[46m"
#define __CONSOLE_ANSI_SEQ_C_BKG_MAGENTA	__CONSOLE_ANSI_COLOR_SEQ "[45m"
#define __CONSOLE_ANSI_SEQ_C_BKG_BLUE		__CONSOLE_ANSI_COLOR_SEQ "[44m"
#define __CONSOLE_ANSI_SEQ_C_BKG_YELLOW	__CONSOLE_ANSI_COLOR_SEQ "[43m"
#define __CONSOLE_ANSI_SEQ_C_BKG_GREEN		__CONSOLE_ANSI_COLOR_SEQ "[42m"
#define __CONSOLE_ANSI_SEQ_C_BKG_RED		__CONSOLE_ANSI_COLOR_SEQ "[41m"
#define __CONSOLE_ANSI_SEQ_C_BKG_BLACK		__CONSOLE_ANSI_COLOR_SEQ "[40m"

#define __CONSOLE_ANSI_SEQ_ERROR				__CONSOLE_ANSI_COLOR_SEQ "[1;37;41m"
#define __CONSOLE_ANSI_SEQ_WARNING			__CONSOLE_ANSI_COLOR_SEQ "[1;31m"
#define __CONSOLE_ANSI_SEQ_CRITICAL			__CONSOLE_ANSI_COLOR_SEQ "[1;37;41m"
#define __CONSOLE_ANSI_SEQ_INFO				__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_BRBLUE

/* Console and TTY&VTY */
#define __CONSOLE_ANSI_SEQ_CONSOLE_HEADER		__CONSOLE_ANSI_SEQ_C_BRGREEN
#define __CONSOLE_ANSI_SEQ_CONSOLE_TIME		__CONSOLE_ANSI_SEQ_C_GREEN
#define __CONSOLE_ANSI_SEQ_CONSOLE_ERROR		__CONSOLE_ANSI_SEQ_ERROR
#define __CONSOLE_ANSI_SEQ_CONSOLE_WARNING	__CONSOLE_ANSI_SEQ_WARNING
#define __CONSOLE_ANSI_SEQ_CONSOLE_CRITICAL	__CONSOLE_ANSI_SEQ_CRITICAL
#define __CONSOLE_ANSI_SEQ_CONSOLE_INFO		__CONSOLE_ANSI_SEQ_INFO

/* System logger */
#define __CONSOLE_ANSI_SEQ_SYSLOG_HEADER		__CONSOLE_ANSI_SEQ_CONSOLE_HEADER
#define __CONSOLE_ANSI_SEQ_SYSLOG_TIME			__CONSOLE_ANSI_SEQ_CONSOLE_TIME
#define __CONSOLE_ANSI_SEQ_SYSLOG_ERROR		__CONSOLE_ANSI_SEQ_CONSOLE_ERROR
#define __CONSOLE_ANSI_SEQ_SYSLOG_WARNING		__CONSOLE_ANSI_SEQ_CONSOLE_WARNING
#define __CONSOLE_ANSI_SEQ_SYSLOG_CRITICAL	__CONSOLE_ANSI_SEQ_CONSOLE_CRITICAL
#define __CONSOLE_ANSI_SEQ_SYSLOG_INFO			__CONSOLE_ANSI_SEQ_CONSOLE_INFO

/* Boot-specific */
#define __CONSOLE_ANSI_SEQ_BOOT_HEADER		__CONSOLE_ANSI_SEQ_CONSOLE_HEADER
#define __CONSOLE_ANSI_SEQ_BOOT_TIME		__CONSOLE_ANSI_SEQ_CONSOLE_TIME
#define __CONSOLE_ANSI_SEQ_BOOT_ERROR		__CONSOLE_ANSI_SEQ_CONSOLE_ERROR
#define __CONSOLE_ANSI_SEQ_BOOT_WARNING	__CONSOLE_ANSI_SEQ_CONSOLE_WARNING
#define __CONSOLE_ANSI_SEQ_BOOT_CRITICAL	__CONSOLE_ANSI_SEQ_CONSOLE_CRITICAL
#define __CONSOLE_ANSI_SEQ_BOOT_INFO		__CONSOLE_ANSI_SEQ_CONSOLE_INFO

#define __CONSOLE_ANSI_SEQ_EXCEPTION_HEADER		__CONSOLE_ANSI_SEQ_C_BRWHITE
#define __CONSOLE_ANSI_SEQ_EXCEPTION_TIME			__CONSOLE_ANSI_SEQ_C_GREEN

#define CONSOLE_PRF_PREFIX(sys) __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_GREEN "[" __CONSOLE_ANSI_SEQ_CONSOLE_HEADER \
	CONSOLE_PRINTF_PREFIX_ ## sys __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_GREEN "]" __CONSOLE_ANSI_SEQ_RESET " "

#define SYSLOG_PRF_PREFIX(sys) 																														\
	__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_GREEN "[" __CONSOLE_ANSI_SEQ_SYSLOG_HEADER										\
	SYSLOG_PRINTF_PREFIX_ ## sys __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ANSI_SEQ_C_GREEN "]" __CONSOLE_ANSI_SEQ_C_WHITE " "	\
	 __CONSOLE_ANSI_SEQ_RESET

#define SYSLOG_PRF_PREFIX_CONT(sys) 															\
	__CONSOLE_ANSI_SEQ_RESET " " SYSLOG_PRINTF_PREFIX_CONTINUATION_ ## sys "  "

#ifdef SYSLOG_PRINTF_PREFIX_THIS_MODULE
#	define SYSLOG_PRINTF_PREFIX_current SYSLOG_PRINTF_PREFIX_THIS_MODULE
#	define SYSLOG_PRINTF_PREFIX_THIS_MODULE SYSLOG_PRINTF_PREFIX_THIS_MODULE(current)
#endif

#define SYSLOG_PRF_CONT	" : "

/*
 * ____________________________________________________________________________
 *  Format template
 */

#ifdef DEBUG_SYSLOG_PRINT_CALLSITE
#	define SYSLOG_PRINTF_CALLSITE_FORMAT(_sys, _spc)	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED	\
																	"Callsite: " __CONSOLE_ANSI_SEQ_C_BRYELLOW "Function ‘%s’ in file ‘%s’:%u)"					\
																	__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL
#	define SYSLOG_PRINTF_CALLSITE_ARGS(_status)		, _error_function_name((_status)), _error_source_filename((_status)),	\
																_error_source_line((_status))
#else
#	define SYSLOG_PRINTF_CALLSITE_FORMAT(_sys, _spc)
#	define SYSLOG_PRINTF_CALLSITE_ARGS(_status)
#endif /* DEBUG */

#define SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, _level, _prefix, _spc, _msg, _sys, ...)																				\
	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_SYSLOG_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL	\
	SYSLOG_PRF_PREFIX(_sys) _spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "																\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: "																\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL SYSLOG_PRINTF_CALLSITE_FORMAT(_sys, _spc),									\
	__VA_ARGS__ _error_description((_status)), _error_code_name((_status)) SYSLOG_PRINTF_CALLSITE_ARGS((_status))

#define SYSLOG_PRINTF_STATUS_FORMAT0_SUBSYS(_status, _level, _prefix, _spc, _msg, _sys)	\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, _level, _prefix, _spc, _msg, _sys, )

#define SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, _level, _prefix, _spc, _msg, _note, _sys, ...)											\
	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_SYSLOG_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET "."	\
	_note __CONSOLE_ENDL SYSLOG_PRF_PREFIX(_sys) _spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "				\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: " 											\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)"__CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL SYSLOG_PRINTF_CALLSITE_FORMAT(_sys, _spc),					\
	__VA_ARGS__ _error_description((_status)), _error_code_name((_status)) SYSLOG_PRINTF_CALLSITE_ARGS((_status))

#define SYSLOG_PRINTF_STATUS_FORMAT0_SUBSYS_NOTE(_status, _level, _prefix, _spc, _msg, _note, _sys)	\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, _level, _prefix, _spc, _msg, _note, )

#define SYSLOG_PRINTF_STATUS_FORMAT(_status, _level, _prefix, _spc, _msg, ...)																\
	__CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_SYSLOG_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL	\
	_spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "																\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: " 								\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL SYSLOG_PRINTF_CALLSITE_FORMAT(_sys, _spc),	\
	_error_description((_status)), _error_code_name((_status)) SYSLOG_PRINTF_CALLSITE_ARGS((_status))

#define SYSLOG_PRINTF_STATUS_FORMAT0(_status, _level, _prefix, _spc, _msg)	\
	SYSLOG_PRINTF_STATUS_FORMAT(_status, _level, _prefix, _spc, _msg, )

#define SYSLOG_PRINTF_STATUS_FORMAT_NOTE(_status, _level, _prefix, _spc, _msg, _note, ...)												\
	__CONSOLE_ANSI_SEQ_C_BRRED _prefix __CONSOLE_ANSI_SEQ_SYSLOG_ ## _level _msg __CONSOLE_ANSI_SEQ_RESET "."						\
	_note __CONSOLE_ENDL _spc __CONSOLE_ANSI_SEQ_C_BRYELLOW "(" __CONSOLE_ANSI_SEQ_C_BRRED "Reason: "									\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "%s" __CONSOLE_ANSI_SEQ_RESET ", " __CONSOLE_ANSI_SEQ_C_BRRED "Code: " 								\
	__CONSOLE_ANSI_SEQ_C_BRYELLOW "‘%s’)" __CONSOLE_ANSI_SEQ_RESET __CONSOLE_ENDL SYSLOG_PRINTF_CALLSITE_FORMAT(_sys, _spc),	\
	__VA_ARGS__ _error_description((_status)), _error_code_name((_status)) SYSLOG_PRINTF_CALLSITE_ARGS((_status))

/*
 * ____________________________________________________________________________
 *  Error format
 */

#define SYSLOG_PRINTF_ERROR_FORMAT_SUBSYS(_msg, _sys, ...)																															\
	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED "(!) ERROR: " __CONSOLE_ANSI_SEQ_SYSLOG_ERROR _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,	\
	__VA_ARGS__

#define SYSLOG_PRINTF_ERROR_FORMAT(_msg, ...)																											\
	__CONSOLE_ANSI_SEQ_C_BRRED "(!) ERROR: " __CONSOLE_ANSI_SEQ_SYSLOG_ERROR _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,	\
	__VA_ARGS__

#define SYSLOG_PRINTF_ERROR_STATUS_FORMAT_SUBSYS(_status, _msg, _sys, ...)													\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, ERROR, "(!) ERROR: ", "           ", _msg, _sys, __VA_ARGS__)

#define SYSLOG_PRINTF_ERROR_STATUS_FORMAT0_SUBSYS(_status, _msg, _sys)										\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, ERROR, "(!) ERROR: ", "           ", _msg, _sys, )

#define SYSLOG_PRINTF_ERROR_STATUS_FORMAT(_status, _msg, ...)												\
	SYSLOG_PRINTF_STATUS_FORMAT(_status, ERROR, "(!) ERROR: ", "           ", _msg, __VA_ARGS__)

#define SYSLOG_PRINTF_ERROR_STATUS_FORMAT0(_status, _msg)										\
	SYSLOG_PRINTF_STATUS_FORMAT0(_status, ERROR, "(!) ERROR: ", "           ", _msg)

#define SYSLOG_PRINTF_ERROR_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, _note, _sys, ...)													\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, ERROR, "(!) ERROR: ", "           ", _msg, _note, _sys, __VA_ARGS__)

#define SYSLOG_PRINTF_ERROR_STATUS_FORMAT_NOTE(_status, _msg, _note, ...)													\
	SYSLOG_PRINTF_STATUS_FORMAT_NOTE(_status, ERROR, "(!) ERROR: ", "           ", _msg, _note, __VA_ARGS__)

/*
 * ____________________________________________________________________________
 *  Warning format
 */

#define SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS(_msg, _sys, ...)																									\
	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED "WARNING: " __CONSOLE_ANSI_SEQ_SYSLOG_WARNING _msg __CONSOLE_ANSI_SEQ_RESET "."	\
	__CONSOLE_ENDL, __VA_ARGS__

#define SYSLOG_PRINTF_WARNING_FORMAT0_SUBSYS(_msg, _sys)	\
	SYSLOG_PRINTF_WARNING_FORMAT_SUBSYS(_msg, _sys, )

#define SYSLOG_PRINTF_WARNING_FORMAT(_msg, ...)																																\
	__CONSOLE_ANSI_SEQ_C_BRRED "WARNING: " __CONSOLE_ANSI_SEQ_SYSLOG_WARNING _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL, __VA_ARGS__

#define SYSLOG_PRINTF_WARNING_FORMAT0(_msg)			\
	SYSLOG_PRINTF_WARNING_FORMAT(_msg, )

#define SYSLOG_PRINTF_WARNING_STATUS_FORMAT_SUBSYS(_status, _msg, _sys, ...)											\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, WARNING, "WARNING: ", "         ", _msg, _sys, __VA_ARGS__)

#define SYSLOG_PRINTF_WARNING_STATUS_FORMAT0_SUBSYS(_status, _msg, _sys)									\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, WARNING, "WARNING: ", "         ", _msg, _sys, )

#define SYSLOG_PRINTF_WARNING_STATUS_FORMAT(_status, _msg, ...)											\
	SYSLOG_PRINTF_STATUS_FORMAT(_status, WARNING, "WARNING: ", "         ", _msg, __VA_ARGS__)

#define SYSLOG_PRINTF_WARNING_STATUS_FORMAT0(_status, _msg)									\
	SYSLOG_PRINTF_STATUS_FORMAT(_status, WARNING, "WARNING: ", "         ", _msg, )

#define SYSLOG_PRINTF_WARNING_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, _note, _sys, ...)											\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, WARNING, "WARNING: ", "         ", _msg, _note, _sys, __VA_ARGS__)

#define SYSLOG_PRINTF_WARNING_STATUS_FORMAT_NOTE(_status, _msg, _note, ...)											\
	SYSLOG_PRINTF_STATUS_FORMAT_NOTE(_status, WARNING, "WARNING: ", "         ", _msg, _note, __VA_ARGS__)

/*
 * ____________________________________________________________________________
 *  Critical format
 */

#define SYSLOG_PRINTF_CRITICAL_FORMAT_SUBSYS(_msg, _sys, ...)																																	\
	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRRED "(!!!) CRITICAL " __CONSOLE_ANSI_SEQ_SYSLOG_CRITICAL _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,	\
	__VA_ARGS__

#define SYSLOG_PRINTF_CRITICAL_FORMAT(_msg, ...)																													\
	__CONSOLE_ANSI_SEQ_C_BRRED "(!!!) CRITICAL " __CONSOLE_ANSI_SEQ_SYSLOG_CRITICAL _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,	\
	__VA_ARGS__

#define SYSLOG_PRINTF_CRITICAL_STATUS_FORMAT_SUBSYS(_status, _msg, _sys, ...)																\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, _sys, __VA_ARGS__)

#define SYSLOG_PRINTF_CRITICAL_STATUS_FORMAT(_status, _msg, ...)																\
	SYSLOG_PRINTF_STATUS_FORMAT(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, __VA_ARGS__)

#define SYSLOG_PRINTF_CRITICAL_STATUS_FORMAT_SUBSYS_NOTE(_status, _msg, _note, _sys, ...)																\
	SYSLOG_PRINTF_STATUS_FORMAT_SUBSYS_NOTE(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, _note, _sys, __VA_ARGS__)

#define SYSLOG_PRINTF_CRITICAL_STATUS_FORMAT_NOTE(_status, _msg, _note, ...)																\
	SYSLOG_PRINTF_STATUS_FORMAT_NOTE(_status, CRITICAL, "(!!!) CRITICAL: ", "                ", _msg, _note, __VA_ARGS__)

/*
 * ____________________________________________________________________________
 *  Info format
 */

#define SYSLOG_PRINTF_INFO_FORMAT_SUBSYS(_msg, _sys, ...)																													\
	SYSLOG_PRF_PREFIX(_sys) __CONSOLE_ANSI_SEQ_C_BRBLUE "(i) " __CONSOLE_ANSI_SEQ_SYSLOG_INFO _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,	\
	__VA_ARGS__

#define SYSLOG_PRINTF_INFO_FORMAT(_msg, ...)																										\
	__CONSOLE_ANSI_SEQ_C_BRBLUE "(i) " __CONSOLE_ANSI_SEQ_SYSLOG_INFO _msg __CONSOLE_ANSI_SEQ_RESET "." __CONSOLE_ENDL,	\
	__VA_ARGS__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYS_CONSOLE_H__ */
