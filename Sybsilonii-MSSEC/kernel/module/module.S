
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/module/header.S                                                          **
 **  Description: DESCRIPTION AND PURPOSE OF THIS FILE SHOULD BE PLACED HERE.                     **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the AT&T Assembly Language syntax.                         **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KMOD__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel loadable module (KMOD) and should NOT be compiled as user space program!
#endif

/* ---------------------------------------------------------------------------------------------------- */

#include <assembler.h>
#include <assembly/function_linkage.h>
#include <utilities/stringify.h>

/* ---------------------------------------------------------------------------------------------------- */

/*
 * .section syntax: .section <SECTION_NAME>, "section-directives", @nobits/@progbits/@note
 *
 * Section directives ("section-directives" above):
 *
 * a - Section is allocatable
 * e - Section is excluded from executable and shared library
 * w - Section is writable
 * x - Section is executable
 * M - Section is mergeable
 * S - Section contains zero terminated strings
 * G - Section is a member of a section group
 * T - Section is used for thread-local-storage (TLS)
 */

#ifdef KMOD_DESCRIPTION_FILE
.section .description, "S", @progbits
.incbin __stringify(KMOD_DESCRIPTION_FILE)
.byte 0x00
.byte 0x00
#endif

#ifdef KMOD_COPYRIGHT_FILE
.section .copyright, "S", @progbits
.incbin __stringify(KMOD_COPYRIGHT_FILE)
.byte 0x00
.byte 0x00
#endif

#ifdef KMOD_LICENSE_FILE
.section .license, "S", @progbits
.incbin __stringify(KMOD_LICENSE_FILE)
.byte 0x00
.byte 0x00
#endif

#ifdef KMOD_DEPENDENCIES_FILE
.section .dependencies, "S", @progbits
.incbin __stringify(KMOD_DEPENDENCIES_FILE)
.byte 0x00
.byte 0x00
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
