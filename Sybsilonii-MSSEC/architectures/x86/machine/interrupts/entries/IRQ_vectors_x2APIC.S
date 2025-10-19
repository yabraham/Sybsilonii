
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    machine/interrupts/entries/IRQ_vectors_x2APIC.S                                 **
 **  Description: The (assembly) entry point for external interrupts service routines originated  **
 **               in the x2APIC interrupt controller.                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/machine/cpu.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/segment.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/interrupts/interrupt_handling.h>
#include <architecture/machine/assembly.h>
#include <architecture/kernel/segments.h>

#ifndef DEFINE_INTERRUPT_HANDLER_ENTRY
#	error Do not include this file directly. This file is included by interrupt_entry.S
#endif

/* ______________________________________________________________________________________________ ░░░▒▒▓█ */
/*********************************************************************************************************
 * Function Names : DEFINE_INTERRUPT_HANDLER_ENTRY(nn, x2APIC)
 * Description    : Entry point for general external interrupts from the x2APIC.
 *********************************************************************************************************/

DEFINE_INTERRUPT_HANDLER_ENTRY ( 32, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 33, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 34, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 35, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 36, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 37, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 38, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 39, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 40, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 41, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 42, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 43, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 44, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 45, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 46, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 47, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 48, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 49, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 50, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 51, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 52, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 53, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 54, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 55, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 56, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 57, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 58, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 59, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 60, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 61, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 62, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 63, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 64, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 65, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 66, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 67, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 68, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 69, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 70, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 71, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 72, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 73, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 74, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 75, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 76, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 77, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 78, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 79, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 80, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 81, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 82, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 83, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 84, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 85, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 86, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 87, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 88, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 89, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 90, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 91, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 92, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 93, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 94, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 95, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 96, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 97, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 98, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY ( 99, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (100, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (101, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (102, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (103, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (104, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (105, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (106, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (107, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (108, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (109, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (110, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (111, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (112, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (113, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (114, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (115, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (116, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (117, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (118, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (119, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (120, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (121, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (122, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (123, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (124, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (125, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (126, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (127, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (128, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (129, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (130, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (131, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (132, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (133, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (134, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (135, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (136, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (137, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (138, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (139, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (140, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (141, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (142, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (143, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (144, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (145, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (146, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (147, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (148, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (149, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (150, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (151, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (152, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (153, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (154, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (155, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (156, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (157, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (158, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (159, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (160, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (161, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (162, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (163, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (164, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (165, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (166, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (167, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (168, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (169, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (170, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (171, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (172, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (173, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (174, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (175, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (176, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (177, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (178, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (179, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (180, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (181, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (182, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (183, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (184, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (185, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (186, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (187, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (188, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (189, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (190, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (191, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (192, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (193, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (194, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (195, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (196, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (197, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (198, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (199, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (200, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (201, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (202, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (203, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (204, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (205, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (206, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (207, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (208, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (209, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (210, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (211, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (212, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (213, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (214, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (215, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (216, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (217, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (218, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (219, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (220, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (221, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (222, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (223, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (224, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (225, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (226, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (227, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (228, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (229, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (230, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (231, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (232, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (233, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (234, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (235, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (236, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (237, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (238, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (239, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (240, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (241, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (242, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (243, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (244, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (245, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (246, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (247, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (248, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (249, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (250, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (251, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (252, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (253, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (254, x2APIC);
DEFINE_INTERRUPT_HANDLER_ENTRY (255, x2APIC);

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
