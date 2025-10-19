
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    progress_bar.c                                                                  **
 **  Description: A nice progress bar for providing progress feedback to user during lengthy      **
 **               operations during boot.                                                         **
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
#include <string.h>
#include <printf.h>
#include <utilities/ctype.h>
#include <boot/boot_progressbar.h>
#include <boot/boot_print.h>
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                      _                    ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes (private) ░░░▒▒▓█  |                                     //
 //  V                                                        V                   ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline int digit2ascii (int digit);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : boot_progressbar_print
 * Description   : Print initial progress bar (showing no progress).
 ******************************************************************************************/

extern void
boot_progressbar_print (boot_progressbar_ctx_t *const progressbar)
{
	function_precondition ( progressbar != NULL );
	function_precondition ( progressbar->buffer.pointer != NULL );
	function_precondition ( progressbar->buffer.length > 0 );

	char* buffer = progressbar->buffer.pointer;
	int buffi = 0, i = 0;

	if ( progressbar->features.l_bracket != '\0' ) {
		assert ( (buffi + 1) < progressbar->buffer.length );
		buffer[buffi++] = progressbar->features.l_bracket;
	}

	assert ( (buffi + progressbar->length) < progressbar->buffer.length );

	for ( i = 0; i < progressbar->length; ++i )
		buffer[buffi++] = progressbar->features.pending_slot_ch;

	if ( progressbar->features.r_bracket != '\0' ) {
		assert ( (buffi + 1) < progressbar->buffer.length );
		buffer[buffi++] = progressbar->features.r_bracket;
	}

	if ( progressbar->features.pr_percentage ) {
		assert ( (buffi + 7) < progressbar->buffer.length );
		buffer[buffi] = '\0';
		strncat(buffer, " (  0%)", progressbar->buffer.length - buffi);
		buffi += 7;
	}

	if ( progressbar->features.pr_ellipsis ) {
		assert ( (buffi + 4) < progressbar->buffer.length );
		buffer[buffi] = '\0';
		strncat(buffer, "... ", progressbar->buffer.length - buffi);
		buffi += 4;
	} else {
		buffer[buffi++] = ' ';
	}

	if ( progressbar->features.pr_heartbeat ) {
		assert ( (buffi + 2) < progressbar->buffer.length );
		progressbar->state.last_beat[0] = buffer[buffi++] = 'O';
		buffer[buffi++] = ' ';
	}

	assert ( buffi < progressbar->buffer.length );
	buffer[buffi] = '\0';

	progressbar->total_length = buffi;
	progressbar->state.last_progress = buffi;

	boot_puts(progressbar->log_level, progressbar->buffer.pointer);
}

/* ________________________________________________________________________________________ ░░░▒▒▓█ */
/**************************************************************************************************
 * Function Name : boot_progressbar_print_progress
 * Description   : Update the progress bar to reflect @percentage has been completed.
 * ------------------------------------------------------------------------------------------------
 * Notes         : This function will most probably be used in a loop, and so the use of likely()
 *                 and unlikely() is to optimize for the common case.
 **************************************************************************************************/

extern void
boot_progressbar_print_progress (boot_progressbar_ctx_t *const progressbar, int percentage)
{
	function_precondition ( progressbar != NULL );
	function_precondition ( progressbar->buffer.pointer != NULL );
	function_precondition ( progressbar->buffer.length > 0 );

	if ( percentage < 0 )	percentage = 0;
	if ( percentage > 100 ) percentage = 100;

	char* buffer = progressbar->buffer.pointer;
	int buffi = 0, i = 0;
	bool keepfwd = false;

	if ( progressbar->features.r_bracket == '\0' && progressbar->features.pending_slot_ch == ' '
			&& !(progressbar->features.pr_percentage || progressbar->features.pr_ellipsis || progressbar->features.pr_heartbeat) )
	{
		keepfwd = true;
	}

	const int backwards_n_chs =
		(keepfwd ? progressbar->state.last_progress : progressbar->total_length - (progressbar->features.l_bracket != '\0'));

	assert ( (buffi + backwards_n_chs + 2) < progressbar->buffer.length );

	for ( i = 0; i < backwards_n_chs; ++i )
		buffer[buffi++] = '\b';

	buffer[buffi] = '\0';

	boot_puts(progressbar->log_level, progressbar->buffer.pointer);
	buffi = 0;


	do {

#if 1
		const int done_n_chs = (percentage > (100 - (100 / progressbar->length)))
			? progressbar->length : (progressbar->length * percentage) / 100;
#else
		const int done_n_chs = (progressbar->length * percentage) / 100;
#endif

		assert ( (buffi + done_n_chs) < progressbar->buffer.length );

		i = 0;

		if ( progressbar->features.tail_ch != '\0' ) {

			const int min_len = 1
				+	(progressbar->features.head_ch != '\0')
				+	(progressbar->features.head_2nd_ch != '\0')
				+	(progressbar->features.head_3rd_ch != '\0');

			if ( likely ( done_n_chs > min_len ) ) {
				assert ( (buffi + 1) < progressbar->buffer.length );
				buffer[buffi++] = progressbar->features.tail_ch;
				i++;
			}
		}

		for ( ; i < done_n_chs; ++i )
			buffer[buffi++] = progressbar->features.done_slot_ch;

		if ( progressbar->features.head_ch != '\0' && likely ( i > 0 && percentage < 100 ) ) {
			assert ( buffi >= 1  && buffi < progressbar->buffer.length );
			buffer[buffi - 1] = progressbar->features.head_ch;
			if ( progressbar->features.head_2nd_ch != '\0' && likely ( i > 1 ) ) {
				assert ( buffi >= 2  && buffi < progressbar->buffer.length );
				buffer[buffi - 2] = progressbar->features.head_2nd_ch;
				if ( progressbar->features.head_3rd_ch != '\0' && likely ( i > 2 ) ) {
					assert ( buffi >= 3  && buffi < progressbar->buffer.length );
					buffer[buffi - 3] = progressbar->features.head_3rd_ch;
				}
			}
		}

		if ( keepfwd ) {
			if ( i > 0 )
				buffer[buffi++] = ' ';
			break;
		}

		const int pending_n_chs = progressbar->length - i;
		assert ( (buffi + pending_n_chs) < progressbar->buffer.length );

		for ( i = 0; i < pending_n_chs; ++i )
			buffer[buffi++] = progressbar->features.pending_slot_ch;

		if ( progressbar->features.r_bracket != '\0' ) {
			assert ( (buffi + 1) < progressbar->buffer.length );
			buffer[buffi++] = progressbar->features.r_bracket;
		}

		if ( progressbar->features.pr_percentage ) {

			assert ( (buffi + 7) < progressbar->buffer.length );

			buffer[buffi++] = ' ';
			buffer[buffi++] = '(';

			if ( percentage >= 10 && percentage < 100 ) {
				buffer[buffi++] = ' ';
				buffer[buffi++] = digit2ascii(percentage / 10);
				buffer[buffi++] = digit2ascii(percentage % 10);
			} else if ( percentage < 100 ) {
				buffer[buffi++] = ' ';
				buffer[buffi++] = ' ';
				buffer[buffi++] = digit2ascii(percentage % 10);
			} else {
				buffer[buffi++] = '1';
				buffer[buffi++] = '0';
				buffer[buffi++] = '0';
			}

			buffer[buffi++] = '%';
			buffer[buffi++] = ')';
		}

		if ( progressbar->features.pr_ellipsis ) {
			assert ( (buffi + 4) < progressbar->buffer.length );
			buffer[buffi++] = '.';
			buffer[buffi++] = '.';
			buffer[buffi++] = '.';
			buffer[buffi++] = ' ';
		} else {
			buffer[buffi++] = ' ';
		}

		if ( progressbar->features.pr_heartbeat ) {

			assert ( (buffi + 2) < progressbar->buffer.length );

			if ( progressbar->state.last_beat[0] == '.' ) {
				progressbar->state.last_beat[0] = buffer[buffi++] = 'o';
				progressbar->state.last_beat[1] = '.';
			} else if ( progressbar->state.last_beat[0] == 'O' ) {
				if ( progressbar->state.last_beat[1] == 'o' )
					progressbar->state.last_beat[0] = buffer[buffi++] = '0';
				else /* progressbar->state.last_beat[1] == '0' */
					progressbar->state.last_beat[0] = buffer[buffi++] = 'o';
				progressbar->state.last_beat[1] = '0';
			} else if ( progressbar->state.last_beat[0] == 'o' ) {
				if ( progressbar->state.last_beat[1] == '.' )
					progressbar->state.last_beat[0] = buffer[buffi++] = 'O';
				else /* progressbar->state.last_beat[1] == 'O' */
					progressbar->state.last_beat[0] = buffer[buffi++] = '.';
				progressbar->state.last_beat[1] = 'o';
			} else if ( progressbar->state.last_beat[0] == '0' ) {
				progressbar->state.last_beat[0] = buffer[buffi++] = 'o';
				progressbar->state.last_beat[1] = '0';
			} else {
				progressbar->state.last_beat[0] = buffer[buffi++] = 'O';
			}

			buffer[buffi++] = ' ';
		}

	} while (0);

	progressbar->state.last_progress = buffi;

	assert ( buffi < progressbar->buffer.length );
	buffer[buffi] = '\0';

	boot_puts(progressbar->log_level, progressbar->buffer.pointer);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : boot_progressbar_finalize
 * Description   : Reset state and optionally clear the progress bar.
 ******************************************************************************************/

extern void
boot_progressbar_finalize (boot_progressbar_ctx_t *const progressbar, bool clear)
{
	function_precondition ( progressbar != NULL );
	function_precondition ( progressbar->buffer.pointer != NULL );
	function_precondition ( progressbar->buffer.length > 0 );

	bool keepfwd = false;

	if ( progressbar->features.r_bracket == '\0' && progressbar->features.pending_slot_ch == ' '
			&& !(progressbar->features.pr_percentage && progressbar->features.pr_ellipsis && progressbar->features.pr_heartbeat ) )
	{
		keepfwd = true;
	}

	const int total_length = keepfwd ? progressbar->state.last_progress : progressbar->total_length;
	int i = 0;

	progressbar->state.last_beat[0] =
		progressbar->state.last_beat[1] = 0;
	progressbar->state.last_progress = 0;

	if ( !clear ) {
		if ( progressbar->features.pr_heartbeat )
			boot_puts(progressbar->log_level, "\b\b  \b\b");
		return;
	}

	assert ( total_length < progressbar->buffer.length );

	while ( i < total_length )
		progressbar->buffer.pointer[i++] = '\b';

	assert ( i < progressbar->buffer.length );
	progressbar->buffer.pointer[i] = '\0';

	boot_puts(progressbar->log_level, progressbar->buffer.pointer);

	i = 0;

	assert ( total_length < progressbar->buffer.length );

	while ( i < total_length )
		progressbar->buffer.pointer[i++] = ' ';

	assert ( i < progressbar->buffer.length );
	progressbar->buffer.pointer[i] = '\0';

	boot_puts(progressbar->log_level, progressbar->buffer.pointer);

	i = 0;

	assert ( total_length < progressbar->buffer.length );

	while ( i < total_length )
		progressbar->buffer.pointer[i++] = '\b';

	assert ( i < progressbar->buffer.length );
	progressbar->buffer.pointer[i] = '\0';

	boot_puts(progressbar->log_level, progressbar->buffer.pointer);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation (private) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline int digit2ascii (int digit)
{
	function_precondition ( digit >= 0 && digit <= 9 );
	return '0' + digit;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
