
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bit_manipulation.S                                                              **
 **  Description: Intel x86 architecture bit manpulation instructions.                            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the Intel 64 and IA-32 “Architectures Software Developer's Manual”:        **
 **    Volumes 2A, 2B, 2C & 2D: Instruction Set Reference.                                        **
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
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/arithmetics/bits_manipulation.h>

	.text

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/*
 * _________________________________________________________________________________________________________
 * BSF searches the source operand (second operand) for the least significant set bit (1 bit). If a least
 * significant 1 bit is found, its bit index is stored in the destination operand (first operand). The source
 * operand can be a register or a memory location; the destination operand is a register. The bit index is an
 * unsigned offset from bit 0 of the source operand. If the content of the source operand is 0, the content of
 * the destination operand is undefined.
 */

/*
 * extern unsigned short __arch_x86_scan_bit_forward_word
 * 	(unsigned short n);
 */
	.globl __arch_x86_scan_bit_forward_word
	.type	__arch_x86_scan_bit_forward_word, @function
__arch_x86_scan_bit_forward_word:
	bsf	%di, %ax
	ret
	.size __arch_x86_scan_bit_forward_word, . - __arch_x86_scan_bit_forward_word

/*
 * extern unsigned int __arch_x86_scan_bit_forward_doubleword
 * 	(unsigned int n);
 */
	.globl __arch_x86_scan_bit_forward_doubleword
	.type	__arch_x86_scan_bit_forward_doubleword, @function
__arch_x86_scan_bit_forward_doubleword:
	bsf	%edi, %eax
	ret
	.size __arch_x86_scan_bit_forward_doubleword, . - __arch_x86_scan_bit_forward_doubleword

/*
 * extern unsigned long long __arch_x86_scan_bit_forward_quadword
 * 	(unsigned long long n);
 */
#ifdef __x86_64__
	.globl __arch_x86_scan_bit_forward_quadword
	.type	__arch_x86_scan_bit_forward_quadword, @function
__arch_x86_scan_bit_forward_quadword:
	rex bsf	%reg_di, %reg_ax
	ret
	.size __arch_x86_scan_bit_forward_quadword, . - __arch_x86_scan_bit_forward_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BSR searches the source operand (second operand) for the most significant set bit (1 bit).
 * If a most significant 1 bit is found, its bit index is stored in the destination operand (first operand).
 * The source operand can be a register or a memory location; the destination operand is a register. The bit
 * index is an unsigned offset from bit 0 of the source operand. If the content source operand is 0, the
 * content of the destination operand is undefined.
 */

/*
 * extern unsigned short __arch_x86_scan_bit_backward_word
 * 	(unsigned short n);
 */
	.globl __arch_x86_scan_bit_backward_word
	.type	__arch_x86_scan_bit_backward_word, @function
__arch_x86_scan_bit_backward_word:
	bsr	%di, %ax
	ret
	.size __arch_x86_scan_bit_backward_word, . - __arch_x86_scan_bit_backward_word

/*
 * extern unsigned int __arch_x86_scan_bit_backward_doubleword
 * 	(unsigned int n);
 */
	.globl __arch_x86_scan_bit_backward_doubleword
	.type	__arch_x86_scan_bit_backward_doubleword, @function
__arch_x86_scan_bit_backward_doubleword:
	bsr	%edi, %eax
	ret
	.size __arch_x86_scan_bit_backward_doubleword, . - __arch_x86_scan_bit_backward_doubleword

/*
 * extern unsigned long long __arch_x86_scan_bit_backward_quadword
 * 	(unsigned long long n);
 */
#ifdef __x86_64__
	.globl __arch_x86_scan_bit_backward_quadword
	.type	__arch_x86_scan_bit_backward_quadword, @function
__arch_x86_scan_bit_backward_quadword:
	rex bsr	%reg_di, %reg_ax
	ret
	.size __arch_x86_scan_bit_backward_quadword, . - __arch_x86_scan_bit_backward_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BSWAP reverses the byte order of a 32-bit or 64-bit (destination) register. This instruction is
 * provided for converting little-endian values to big-endian format and vice versa. To swap bytes
 * in a word value (16-bit register), use the XCHG instruction. When the BSWAP instruction references
 * a 16-bit register, the result is undefined.
 */

/*
 * extern unsigned int __arch_x86_byte_swap_doubleword
 * 	(unsigned int n);
 */
	.globl __arch_x86_byte_swap_doubleword
	.type	__arch_x86_byte_swap_doubleword, @function
__arch_x86_byte_swap_doubleword:
	bswap	%edi
	ret
	.size __arch_x86_byte_swap_doubleword, . - __arch_x86_byte_swap_doubleword

/*
 * extern unsigned long long __arch_x86_byte_swap_quadword
 * 	(unsigned long long n);
 */
#ifdef __x86_64__
	.globl __arch_x86_byte_swap_quadword
	.type	__arch_x86_byte_swap_quadword, @function
__arch_x86_byte_swap_quadword:
	rex bswap	%reg_di
	ret
	.size __arch_x86_byte_swap_quadword, . - __arch_x86_byte_swap_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BT selects the bit in a bit string (specified with the first operand, called the bit base) at the
 * bit-position designated by the bit offset (specified by the second operand) and stores the value of
 * the bit in the CF flag. The bit base operand can be a register or a memory location; the bit offset
 * operand can be a register or an immediate value.
 */

/*
 * extern unsigned short __arch_x86_bit_test_word
 * 	(unsigned short n, unsigned short bit);
 */
	.globl __arch_x86_bit_test_word
	.type	__arch_x86_bit_test_word, @function
__arch_x86_bit_test_word:
	bt	%si, %di
	ret
	.size __arch_x86_bit_test_word, . - __arch_x86_bit_test_word

/*
 * extern unsigned int __arch_x86_bit_test_doubleword
 * 	(unsigned long n, unsigned long bit);
 */
	.globl __arch_x86_bit_test_doubleword
	.type	__arch_x86_bit_test_doubleword, @function
__arch_x86_bit_test_doubleword:
	bt	%esi, %edi
	ret
	.size __arch_x86_bit_test_doubleword, . - __arch_x86_bit_test_doubleword

/*
 * extern unsigned long long __arch_x86_bit_test_quadword
 * 	(unsigned long long n, unsigned long long bit);
 */
#ifdef __x86_64__
	.globl __arch_x86_bit_test_quadword
	.type	__arch_x86_bit_test_quadword, @function
__arch_x86_bit_test_quadword:
	rex bt	%reg_si, %reg_di
	ret
	.size __arch_x86_bit_test_quadword, . - __arch_x86_bit_test_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BWC selects the bit in a bit string (specified with the first operand, called the bit base) at the
 * bit-position designated by the bit offset operand (second operand), stores the value of the bit in
 * the CF flag, and complements the selected bit in the bit string. The bit base operand can be a
 * register or a memory location; the bit offset operand can be a register or an immediate value.
 */

/*
 * extern unsigned short __arch_x86_bit_test_and_complement_word
 * 	(unsigned short n, unsigned short bit);
 */
	.globl __arch_x86_bit_test_and_complement_word
	.type	__arch_x86_bit_test_and_complement_word, @function
__arch_x86_bit_test_and_complement_word:
	btc	%si, %di
	ret
	.size __arch_x86_bit_test_and_complement_word, . - __arch_x86_bit_test_and_complement_word

/*
 * extern unsigned int __arch_x86_bit_test_and_complement_doubleword
 * 	(unsigned long n, unsigned long bit);
 */
	.globl __arch_x86_bit_test_and_complement_doubleword
	.type	__arch_x86_bit_test_and_complement_doubleword, @function
__arch_x86_bit_test_and_complement_doubleword:
	btc	%esi, %edi
	ret
	.size __arch_x86_bit_test_and_complement_doubleword, . - __arch_x86_bit_test_and_complement_doubleword

/*
 * extern unsigned long long __arch_x86_bit_test_and_complement_quadword
 * 	(unsigned long long n, unsigned long long bit);
 */
#ifdef __x86_64__
	.globl __arch_x86_bit_test_and_complement_quadword
	.type	__arch_x86_bit_test_and_complement_quadword, @function
__arch_x86_bit_test_and_complement_quadword:
	rex btc	%reg_si, %reg_di
	ret
	.size __arch_x86_bit_test_and_complement_quadword, . - __arch_x86_bit_test_and_complement_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BTR selects the bit in a bit string (specified with the first operand, called the bit base) at the
 * bit-position designated by the bit offset operand (second operand), stores the value of the bit in
 * the CF flag, and clears the selected bit in the bit string to 0. The bit base operand can be a
 * register or a memory location; the bit offset operand can be a register or an immediate value.
 */

/*
 * extern unsigned short __arch_x86_bit_test_and_reset_word
 * 	(unsigned short n, unsigned short bit);
 */
	.globl __arch_x86_bit_test_and_reset_word
	.type	__arch_x86_bit_test_and_reset_word, @function
__arch_x86_bit_test_and_reset_word:
	btr	%si, %di
	ret
	.size __arch_x86_bit_test_and_reset_word, . - __arch_x86_bit_test_and_reset_word

/*
 * extern unsigned int __arch_x86_bit_test_and_reset_doubleword
 * 	(unsigned long n, unsigned long bit);
 */
	.globl __arch_x86_bit_test_and_reset_doubleword
	.type	__arch_x86_bit_test_and_reset_doubleword, @function
__arch_x86_bit_test_and_reset_doubleword:
	btr	%esi, %edi
	ret
	.size __arch_x86_bit_test_and_reset_doubleword, . - __arch_x86_bit_test_and_reset_doubleword

/*
 * extern unsigned long long __arch_x86_bit_test_and_reset_quadword
 * 	(unsigned long long n, unsigned long long bit);
 */
#ifdef __x86_64__
	.globl __arch_x86_bit_test_and_reset_quadword
	.type	__arch_x86_bit_test_and_reset_quadword, @function
__arch_x86_bit_test_and_reset_quadword:
	rex btr	%reg_si, %reg_di
	ret
	.size __arch_x86_bit_test_and_reset_quadword, . - __arch_x86_bit_test_and_reset_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BTS selects the bit in a bit string (specified with the first operand, called the bit base) at the
 * bit-position designated by the bit offset operand (second operand), stores the value of the bit in the
 * CF flag, and sets the selected bit in the bit string to 1. The bit base operand can be a register or
 * a memory location; the bit offset operand can be a register or an immediate value.
 */

/*
 * extern unsigned short __arch_x86_bit_test_and_set_word
 * 	(unsigned short n, unsigned short bit);
 */
	.globl __arch_x86_bit_test_and_set_word
	.type	__arch_x86_bit_test_and_set_word, @function
__arch_x86_bit_test_and_set_word:
	bts	%si, %di
	ret
	.size __arch_x86_bit_test_and_set_word, . - __arch_x86_bit_test_and_set_word

/*
 * extern unsigned int __arch_x86_bit_test_and_set_doubleword
 * 	(unsigned long n, unsigned long bit);
 */
	.globl __arch_x86_bit_test_and_set_doubleword
	.type	__arch_x86_bit_test_and_set_doubleword, @function
__arch_x86_bit_test_and_set_doubleword:
	bts	%esi, %edi
	ret
	.size __arch_x86_bit_test_and_set_doubleword, . - __arch_x86_bit_test_and_set_doubleword

/*
 * extern unsigned long long __arch_x86_bit_test_and_set_quadword
 * 	(unsigned long long n, unsigned long long bit);
 */
#ifdef __x86_64__
	.globl __arch_x86_bit_test_and_set_quadword
	.type	__arch_x86_bit_test_and_set_quadword, @function
__arch_x86_bit_test_and_set_quadword:
	rex bts	%reg_si, %reg_di
	ret
	.size __arch_x86_bit_test_and_set_quadword, . - __arch_x86_bit_test_and_set_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BZHI copies the bits of the first source operand (the second operand) into the destination operand (the first
 * operand) and clears the higher bits in the destination accoreg_ding to the INDEX value specified by the second source
 * operand (the third operand). The INDEX is specified by bits 7:0 of the second source operand. The INDEX value is
 * saturated at the value of OperandSize -1. CF is set, if the number contained in the 8 low bits of the third operand
 * is greater than OperandSize -1.
 */

/*
 * extern unsigned long long __arch_x86_reset_high_bits_doubleword
 * 	(unsigned int n, unsigned int bit);
 */
	.globl __arch_x86_reset_high_bits_doubleword
	.type	__arch_x86_reset_high_bits_doubleword, @function
__arch_x86_reset_high_bits_doubleword:
	bzhi	%eax, %edi, %esi
	ret
	.size __arch_x86_reset_high_bits_doubleword, . - __arch_x86_reset_high_bits_doubleword

/*
 * extern unsigned long long __arch_x86_reset_high_bits_quadword
 * 	(unsigned long long n, unsigned long long bit);
 */
#ifdef __x86_64__
	.globl __arch_x86_reset_high_bits_quadword
	.type	__arch_x86_reset_high_bits_quadword, @function
__arch_x86_reset_high_bits_quadword:
	bzhi	%reg_ax, %reg_di, %reg_si
	ret
	.size __arch_x86_reset_high_bits_quadword, . - __arch_x86_reset_high_bits_quadword
#endif /* __x86_64__ */

/*
 * _________________________________________________________________________________________________________
 * BEXTR extracts contiguous bits from the first source operand (the second operand)
 * using an index value and length value specified in the second source operand
 * (the third operand). Bit 7:0 of the second source operand specifies the starting
 * bit position of bit extraction. A START value exceeding the operand size will not
 * extract any bits from the second source operand. Bit 15:8 of the second source
 * operand specifies the maximum number of bits (LENGTH) beginning at the START
 * position to extract. Only bit positions up to (OperandSize -1) of the first source
 * operand are extracted. The extracted bits are written to the destination register,
 * starting from the least significant bit. All higher order bits in the destination
 * operand (starting at bit position LENGTH) are zeroed. The destination register is
 * cleared if no bits are extracted.
 */

/*
 * Parameters:
 *  @reg_di = @n      : the source bitfield.
 *  @reg_si = @index  : the starting bit index.
 *  @reg_dx = @length : number of bits starting at @index to extract.
 */

/*
 * extern unsigned long __arch_x86_extract_bitfield_doubleword
 * 	(unsigned long n, unsigned long index, unsigned long length);
 */
	.globl __arch_x86_extract_bitfield_doubleword
	.type	__arch_x86_extract_bitfield_doubleword, @function
__arch_x86_extract_bitfield_doubleword:
	shl	$8, %edx
	and	$0xff, %esi
	or		%edx, %esi
	bextr	%edi, %esi, %eax
	ret
	.size __arch_x86_extract_bitfield_doubleword, . - __arch_x86_extract_bitfield_doubleword

/*
 * extern unsigned long long __arch_x86_extract_bitfield_quadword
 * 	(unsigned long long n, unsigned long index, unsigned long length);
 */
	.globl __arch_x86_extract_bitfield_quadword
	.type	__arch_x86_extract_bitfield_quadword, @function
__arch_x86_extract_bitfield_quadword:
	shl	$8, %reg_dx
	and	$0xff, %reg_si
	or		%reg_dx, %reg_si
	bextr	%reg_di, %reg_si, %reg_ax
	ret
	.size __arch_x86_extract_bitfield_quadword, . - __arch_x86_extract_bitfield_quadword

/*
 * _________________________________________________________________________________________________________
 * PDEP uses a mask in the second source operand (the third operand) to transfer/scatter contiguous low
 * order bits in the first source operand (the second operand) into the destination (the first operand).
 * PDEP takes the low bits from the first source operand and deposit them in the destination operand at the
 * corresponding bit locations that are set in the second source operand (mask). All other bits (bits not
 * set in mask) in destination are set to zero.
 */

/*
 * Parameters:
 *  @reg_di = @n      : the source bitfield.
 *  @reg_si = @index  : the starting bit index.
 *  @reg_dx = @length : number of bits starting at @index to extract.
 */

/*
 * extern unsigned long __arch_x86_distribute_bits_doubleword
 * 	(unsigned long n, unsigned long mask);
 */
	.globl __arch_x86_distribute_bits_doubleword
	.type	__arch_x86_distribute_bits_doubleword, @function
__arch_x86_distribute_bits_doubleword:
	pdep %edi, %esi, %eax
	ret
	.size __arch_x86_distribute_bits_doubleword, . - __arch_x86_distribute_bits_doubleword

/*
 * extern unsigned long long __arch_x86_distribute_bits_quadword
 * 	(unsigned long long n, unsigned long long mask);
 */
	.globl __arch_x86_distribute_bits_quadword
	.type	__arch_x86_distribute_bits_quadword, @function
__arch_x86_distribute_bits_quadword:
	pdep	%reg_di, %reg_si, %reg_ax
	ret
	.size __arch_x86_distribute_bits_quadword, . - __arch_x86_distribute_bits_quadword

/*
 * _________________________________________________________________________________________________________
 * PEXT uses a mask in the second source operand (the third operand) to transfer either contiguous or
 * non-contiguous bits in the first source operand (the second operand) to contiguous low order bit
 * positions in the destination (the first operand). For each bit set in the MASK, PEXT extracts the
 * corresponding bits from the first source operand and writes them into contiguous lower bits of
 * destination operand. The remaining upper bits of destination are zeroed.
 */

/*
 * Parameters:
 *  @reg_di = @n      : the source bitfield.
 *  @reg_si = @index  : the starting bit index.
 *  @reg_dx = @length : number of bits starting at @index to extract.
 */

/*
 * extern unsigned long __arch_x86_extract_bitfield_doubleword
 * 	(unsigned long n, unsigned long mask);
 */
	.globl __arch_x86_extract_bits_doubleword
	.type	__arch_x86_extract_bits_doubleword, @function
__arch_x86_extract_bits_doubleword:
	pext	%edi, %esi, %eax
	ret
	.size __arch_x86_extract_bits_doubleword, . - __arch_x86_extract_bits_doubleword

/*
 * extern unsigned long long __arch_x86_extract_bits_quadword
 * 	(unsigned long long n, unsigned long long mask);
 */
	.globl __arch_x86_extract_bits_quadword
	.type	__arch_x86_extract_bits_quadword, @function
__arch_x86_extract_bits_quadword:
	pext	%reg_di, %reg_si, %reg_ax
	ret
	.size __arch_x86_extract_bits_quadword, . - __arch_x86_extract_bits_quadword

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
