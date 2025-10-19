
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_primitives_max.h                                                         **
 **  Description: The available machine vector instructions for max (x,y).                        **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_VECTOR_PRIMITIVES_MAX_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_VECTOR_PRIMITIVES_MAX_H__ __FILE__

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_4096BIT_SUPPORT)
#	if !defined(CONFIG_ARCHITECTURE_X86_SIMD_2048BIT_SUPPORT)
#		define CONFIG_ARCHITECTURE_X86_SIMD_2048BIT_SUPPORT 1
#	endif
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,512,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,256,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,128,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int64,uint64,64,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_4096BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_4096_SIMD_2048BIT */

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_2048BIT_SUPPORT)
#	if !defined(CONFIG_ARCHITECTURE_X86_SIMD_1024BIT_SUPPORT)
#		define CONFIG_ARCHITECTURE_X86_SIMD_1024BIT_SUPPORT 1
#	endif
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,256,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,128,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,64,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int64,uint64,32,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_2048BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_2048_SIMD_2048BIT */

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_1024BIT_SUPPORT)
#	if !defined(CONFIG_ARCHITECTURE_X86_SIMD_512BIT_SUPPORT)
#		define CONFIG_ARCHITECTURE_X86_SIMD_512BIT_SUPPORT 1
#	endif
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,128,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,64,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,32,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int64,uint64,16,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_1024BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_SIMD_1024BIT */

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_512BIT_SUPPORT)
#	if !defined(CONFIG_ARCHITECTURE_X86_SIMD_256BIT_SUPPORT)
#		define CONFIG_ARCHITECTURE_X86_SIMD_256BIT_SUPPORT 1
#	endif
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,64,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,32,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,16,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int64,uint64,8,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_512BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_SIMD_512BIT */

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_256BIT_SUPPORT)
#	if !defined(CONFIG_ARCHITECTURE_X86_SIMD_128BIT_SUPPORT)
#		define CONFIG_ARCHITECTURE_X86_SIMD_128BIT_SUPPORT 1
#	endif
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,32,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,16,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,8,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int64,uint64,4,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_256BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_SIMD_256BIT */

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_128BIT_SUPPORT)
#	if !defined(CONFIG_ARCHITECTURE_X86_SIMD_64BIT_SUPPORT)
#		define CONFIG_ARCHITECTURE_X86_SIMD_64BIT_SUPPORT 1
#	endif
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,16,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,8,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,4,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int64,uint64,2,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_128BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_SIMD_128BIT */

#if defined(CONFIG_ARCHITECTURE_X86_SIMD_64BIT_SUPPORT)
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,2,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,2,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int32,uint32,2,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,4,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int16,uint16,4,const,const,);
__arch_declare_vector_primitives_of_3_params(x86,max,int8,uint8,8,const,const,);
#define __ARCH_HAS_VECTORIZED_MAX_64BIT_INSTRUCTION__
#endif /* CONFIG_ARCHITECTURE_X86_SIMD_64BIT_SUPPORT */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_VECTOR_PRIMITIVES_MAX_H__ */
