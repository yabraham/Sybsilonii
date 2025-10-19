
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    intrinsics.h                                                                    **
 **  Description: The available machine instructions for various vector operations.               **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_VECTOR_INTRISICS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_VECTOR_INTRISICS_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if 0
#include <architecture/compiler/intrinsics/mmintrin.h>
#include <architecture/compiler/intrinsics/xmmintrin.h>
#include <architecture/compiler/intrinsics/emmintrin.h>
#include <architecture/compiler/intrinsics/pmmintrin.h>
#include <architecture/compiler/intrinsics/tmmintrin.h>
#include <architecture/compiler/intrinsics/smmintrin.h>
#include <architecture/compiler/intrinsics/wmmintrin.h>
#include <architecture/compiler/intrinsics/avxintrin.h>
#include <architecture/compiler/intrinsics/avx2intrin.h>
#include <architecture/compiler/intrinsics/avx512fintrin.h>
#include <architecture/compiler/intrinsics/avx512erintrin.h>
#include <architecture/compiler/intrinsics/avx512pfintrin.h>
#include <architecture/compiler/intrinsics/avx512cdintrin.h>
#include <architecture/compiler/intrinsics/avx512vlintrin.h>
#include <architecture/compiler/intrinsics/avx512bwintrin.h>
#include <architecture/compiler/intrinsics/avx512dqintrin.h>
#include <architecture/compiler/intrinsics/avx512vlbwintrin.h>
#include <architecture/compiler/intrinsics/avx512vldqintrin.h>
#include <architecture/compiler/intrinsics/avx512ifmaintrin.h>
#include <architecture/compiler/intrinsics/avx512ifmavlintrin.h>
#include <architecture/compiler/intrinsics/avx512vbmiintrin.h>
#include <architecture/compiler/intrinsics/avx512vbmivlintrin.h>
#include <architecture/compiler/intrinsics/avx5124fmapsintrin.h>
#include <architecture/compiler/intrinsics/avx5124vnniwintrin.h>
#include <architecture/compiler/intrinsics/avx512vpopcntdqintrin.h>
#include <architecture/compiler/intrinsics/avx512vbmi2intrin.h>
#include <architecture/compiler/intrinsics/avx512vbmi2vlintrin.h>
#include <architecture/compiler/intrinsics/avx512vnniintrin.h>
#include <architecture/compiler/intrinsics/avx512vnnivlintrin.h>
#include <architecture/compiler/intrinsics/avx512vpopcntdqvlintrin.h>
#include <architecture/compiler/intrinsics/avx512bitalgintrin.h>
#include <architecture/compiler/intrinsics/shaintrin.h>
#include <architecture/compiler/intrinsics/lzcntintrin.h>
#include <architecture/compiler/intrinsics/bmiintrin.h>
#include <architecture/compiler/intrinsics/bmi2intrin.h>
#include <architecture/compiler/intrinsics/fmaintrin.h>
#include <architecture/compiler/intrinsics/f16cintrin.h>
#include <architecture/compiler/intrinsics/rtmintrin.h>
#include <architecture/compiler/intrinsics/xtestintrin.h>
#include <architecture/compiler/intrinsics/cetintrin.h>
#include <architecture/compiler/intrinsics/gfniintrin.h>
#include <architecture/compiler/intrinsics/vaesintrin.h>
#include <architecture/compiler/intrinsics/vpclmulqdqintrin.h>
#include <architecture/compiler/intrinsics/movdirintrin.h>
#endif

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_VECTOR_INTRISICS_H__ */
