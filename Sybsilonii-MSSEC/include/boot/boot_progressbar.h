
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    boot_progressbar.h                                                              **
 **  Description: A nice progress bar for providing progress feedback to user during lengthy      **
 **               operations done during boot.                                                    **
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
#if !defined ( __SYBSILONII_BOOT_PRINT_PROGRESS_BAR_H__ )
#define __SYBSILONII_BOOT_PRINT_PROGRESS_BAR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <printf.h>
#include <utilities/function_macros.h>
#include <boot/bootlog_levels.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#ifndef __ASSEMBLY__

typedef struct boot_progressbar_ctx {

	struct {
		char	*	pointer;
		int		length;
	} buffer;

	int			length;
	int			total_length;
	int			log_level;

	struct {
		char		l_bracket;
		char		r_bracket;

		char		head_ch;
		char		head_2nd_ch;
		char		head_3rd_ch;
		char		tail_ch;

		char		done_slot_ch;
		char		pending_slot_ch;

		bool		pr_percentage;
		bool		pr_ellipsis;
		bool		pr_heartbeat;
	} features;

	struct {
		char		last_beat[2];
		int		last_progress;
	} state;

} boot_progressbar_ctx_t;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline boot_progressbar_ctx_t* boot_progressbar_create
	(boot_progressbar_ctx_t *const progressbar, char* buffer, int buffer_len, int loglevel, int length,
	 bool print_percentage, bool print_ellipsis, bool print_heartbeat);

extern void boot_progressbar_print (boot_progressbar_ctx_t *const progressbar);
extern void boot_progressbar_print_progress (boot_progressbar_ctx_t* progressbar, int percentage);
extern void boot_progressbar_finalize (boot_progressbar_ctx_t* progressbar, bool clear);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline boot_progressbar_ctx_t*
boot_progressbar_create (boot_progressbar_ctx_t *const progressbar, char* buffer, int buffer_len, int loglevel,
								 int length, bool print_percentage, bool print_ellipsis, bool print_heartbeat)
{
	debug_printf_function_trace("progressbar=%p,buffer=%p,buffer_len=%d,loglevel=%d,length=%d,print_percentage=%d,"
		"print_ellipsis=%d", progressbar, buffer, buffer_len, loglevel, length, print_percentage, print_ellipsis, print_heartbeat);

	function_precondition ( progressbar != NULL );
	function_precondition ( buffer != NULL );
	function_precondition ( length > 0 );

	int n_min = length + 1 /* l_bracket */ + 1 /* r_bracket */ + 1 /* spc */ + 1 /* NULL */;

	/* it's better to have one too many than one too few ;-) */
	if ( print_percentage )	n_min += 7; /* (100%) */
	if ( print_ellipsis )	n_min += 2; /* ... */
	if ( print_heartbeat )	n_min += 2; /* O */

	if ( buffer_len < n_min ) {
		progressbar->buffer.pointer = NULL;
		progressbar->buffer.length = 0;
		return NULL;
	}

	progressbar->buffer.pointer	= buffer;
	progressbar->buffer.length		= buffer_len;

	progressbar->features.l_bracket			= '[';
	progressbar->features.r_bracket			= ']';
	progressbar->features.head_ch				= '>';
	progressbar->features.head_2nd_ch		= ')';
	progressbar->features.head_3rd_ch		= '\0';
	progressbar->features.tail_ch				= '\0'; // '(';
	progressbar->features.done_slot_ch		= '#';
	progressbar->features.pending_slot_ch	= ' ';
	progressbar->features.pr_percentage		= print_percentage;
	progressbar->features.pr_ellipsis		= print_ellipsis;
	progressbar->features.pr_heartbeat		= print_heartbeat;

	progressbar->state.last_beat[0]		=
		progressbar->state.last_beat[1]	= 0;
	progressbar->state.last_progress		= 0;

	progressbar->length			= length;
	progressbar->total_length	= 0;
	progressbar->log_level 		= loglevel;

	return progressbar;
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BOOT_PRINT_PROGRESS_BAR_H__ */
