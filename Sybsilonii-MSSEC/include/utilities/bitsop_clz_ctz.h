
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bitsop_clz_ctz.h                                                                **
 **  Description: Defining bit clz and ctz machine primitives for counting leading zeros (clz)    **
 **               and counting trailing zeros (ctz) coded in a way to allow more efficient        **
 **               implementation by the underlying architecture and compiler.                     **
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

#if !defined ( __SYBSILONII_UTILITIES_BITSOP_CLZ_CTZ_H__ )
#define __SYBSILONII_UTILITIES_BITSOP_CLZ_CTZ_H__ __FILE__

#include <types.h>
#include <architecture/arithmetics.h>
#include <compiler/utilities/bits_n_bytes_arithmetics.h>

// The following implementations of CLZ (count leading zeros) and CTZ (count
// trailing zeros) perform a binary search for the first 1 bit from the
// beginning (resp. end) of the input. Initially, the focus is the whole input.
// Then, each iteration determines whether there are any 1 bits set in the
// upper (resp. lower) half of the current focus. If there are (resp. are not),
// then the upper half is shifted into the lower half. Either way, the lower
// half of the current focus becomes the new focus for the next iteration.
// After enough iterations (6 for 64-bit inputs, 5 for 32-bit inputs), the
// focus is reduced to a single bit, and the total number of bits shifted can
// be used to determine the number of zeros before (resp. after) the first 1
// bit.
//
// Although the details vary, the general approach is used in several library
// implementations, including in LLVM and GCC. Wikipedia has some references:
// https://en.wikipedia.org/wiki/Find_first_set
//
// The current implementation avoids branching. The test that determines
// whether the upper (resp. lower) half contains any ones directly produces a
// number which can be used for an unconditional shift. If the upper (resp.
// lower) half is all zeros, the test produces a zero, and the shift is a
// no-op. A branchless implementation has the disadvantage that it requires
// more instructions to execute than one which branches, but the advantage is
// that none will be mispredicted branches. Whether this is a good tradeoff
// depends on the branch predictability and the architecture's pipeline depth.
// The most critical use of clzl in the kernel is in the scheduler priority
// queue. In the absence of a concrete application and hardware implementation
// to evaluate the tradeoff, we somewhat arbitrarily choose a branchless
// implementation. In any case, the compiler might convert this to a branching
// binary.

// Check some assumptions made by the clzl, clzll, ctzl functions:
_Static_assert(sizeof(unsigned long) == 4 || sizeof(unsigned long) == 8);
_Static_assert(sizeof(unsigned long long) == 8);

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : clz (Count Leading Zeros)
 * Description   : Return the number of leading 0-bits.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern to return the number of leading 0s of.
 * Return        : The number of leading 0s in @x.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : None.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_CLZ_INSTRUCTIONS__
#	define clzi		__arch_clz
#	define clzl		__arch_clz_l
#	define clzll	__arch_clz_ll
#elif defined(__COMPILER_HAS_BUILTIN_CLZ_FUNCTIONS__)
#	define clzi		__compiler_builtin_clz
#	define clzl		__compiler_builtin_clz_l
#	define clzll	__compiler_builtin_clz_ll
#else
static inline int
clzi (register unsigned int x)
{
	return clzl(x);
}

static inline int
clzl (register unsigned long x)
{
	// Compiler builtins typically return int, but we use unsigned internally
	// to reduce the number of guards we see in the proofs.
	unsigned count = 32;
	uint32_t mask = ~0u;

	// Each iteration i (counting backwards) considers the least significant
	// 2^(i+1) bits of x as the current focus. At the first iteration, the
	// focus is the whole input. Each iteration assumes x contains no 1 bits
	// outside its focus. The iteration contains a test which determines
	// whether there are any 1 bits in the upper half (2^i bits) of the focus,
	// setting `bits` to 2^i if there are, or zero if not. Shifting by `bits`
	// then narrows the focus to the lower 2^i bits and satisfies the
	// assumption for the next iteration. After the final iteration, the focus
	// is just the least significant bit, and the most significsnt 1 bit of the
	// original input (if any) has been shifted into this position. The leading
	// zero count can be determined from the total shift.
	//
	// The iterations are given a very regular structure to facilitate proofs,
	// while also generating reasonably efficient binary code.

	// iteration 4
	mask >>= (1 << 4); // 0x0000ffff
	unsigned bits = ((unsigned)(mask < x)) << 4; // [0, 16]
	x >>= bits; // <= 0x0000ffff
	count -= bits; // [16, 32]

	// iteration 3
	mask >>= (1 << 3); // 0x000000ff
	unsigned bits = ((unsigned)(mask < x)) << 3; // [0, 8]
	x >>= bits; // <= 0x000000ff
	count -= bits; // [8, 16, 24, 32]

	// iteration 2
	mask >>= (1 << 2); // 0x0000000f
	unsigned bits = ((unsigned)(mask < x)) << 2; // [0, 4]
	x >>= bits; // <= 0x0000000f
	count -= bits; // [4, 8, 12, ..., 32]

	// iteration 1
	mask >>= (1 << 1); // 0x00000003
	unsigned bits = ((unsigned)(mask < x)) << 1; // [0, 2]
	x >>= bits; // <= 0x00000003
	count -= bits; // [2, 4, 6, ..., 32]

	// iteration 0
	mask >>= (1 << 0); // 0x00000001
	unsigned bits = ((unsigned)(mask < x)) << 0; // [0, 1]
	x >>= bits; // <= 0x00000001
	count -= bits; // [1, 2, 3, ..., 32]

	// If the original input was zero, there will have been no shifts, so this
	// gives a result of 32. Otherwise, x is now exactly 1, so subtracting from
	// count gives a result from [0, 1, 2, ..., 31].
	return count - x;
}

static inline int
clzll (register unsigned long long x)
{
	unsigned count = 64;
	uint64_t mask = ~0ull;

	// Although we could implement this using clz32, we spell out the
	// iterations in full for slightly better code generation at low
	// optimisation levels, and to allow us to reuse the proof machinery we
	// developed for clz32.
	// iteration 5
	mask >>= (1 << 5); // 0x00000000ffffffff
	unsigned bits = ((unsigned)(mask < x)) << 5; // [0, 32]
	x >>= bits; // <= 0x00000000ffffffff
	count -= bits; // [32, 64]

	// iteration 4
	mask >>= (1 << 4); // 0x000000000000ffff
	unsigned bits = ((unsigned)(mask < x)) << 4; // [0, 16]
	x >>= bits; // <= 0x000000000000ffff
	count -= bits; // [16, 32, 48, 64]

	// iteration 3
	mask >>= (1 << 3); // 0x00000000000000ff
	unsigned bits = ((unsigned)(mask < x)) << 3; // [0, 8]
	x >>= bits; // <= 0x00000000000000ff
	count -= bits; // [8, 16, 24, ..., 64]

	// iteration 2
	mask >>= (1 << 2); // 0x000000000000000f
	unsigned bits = ((unsigned)(mask < x)) << 2; // [0, 4]
	x >>= bits; // <= 0x000000000000000f
	count -= bits; // [4, 8, 12, ..., 64]

	// iteration 1
	mask >>= (1 << 1); // 0x0000000000000003
	unsigned bits = ((unsigned)(mask < x)) << 1; // [0, 2]
	x >>= bits; // <= 0x0000000000000003
	count -= bits; // [2, 4, 6, ..., 64]

	// iteration 0
	mask >>= (1 << 0); // 0x0000000000000001
	unsigned bits = ((unsigned)(mask < x)) << 0; // [0, 1]
	x >>= bits; // <= 0x0000000000000001
	count -= bits; // [1, 2, 3, ..., 64]

	return count - x;
}
#endif /* __ARCH_HAS_CLZ_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_CLZ_FUNCTIONS__ */

#define clz(x) \
	_Generic((x), 																														\
		char			: clzi(x),		signed char 			: clzi(x),		unsigned char			: clzi(x),		\
		short			: clzi(x),		unsigned short			: clzi(x),														\
		int			: clzi(x),		unsigned int			: clzi(x),														\
		long			: clzl(x),		unsigned long			: clzl(x),														\
		long long	: clzll(x),		unsigned long long	: clzll(x),														\
		bool			: clzi(x)																										\
	)

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : ctz (Count Trailing Zeros)
 * Description   : Return the number of trailing 0-bits.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @x - The bit pattern to return the number of trailing 0s of.
 * Return        : The number of trailing 0s in @x.
 * -----------------------------------------------------------------------------------------------------
 * Notes         : None.
 *******************************************************************************************************/

#ifdef __ARCH_HAS_CTZ_INSTRUCTIONS__
#	define ctzi		__arch_ctz
#	define ctzl		__arch_ctz_l
#	define ctzll	__arch_ctz_ll
#elif defined(__COMPILER_HAS_BUILTIN_CTZ_FUNCTIONS__)
#	define ctzi		__compiler_builtin_ctz
#	define ctzl		__compiler_builtin_ctz_l
#	define ctzll	__compiler_builtin_ctz_ll
#else
static inline int
ctzi (register unsigned int x)
{
	/* TODO: Write an implementation! */
	return 0;
}
static inline int
ctzl (register unsigned long x)
{
	unsigned count = (x == 0);
	uint32_t mask = ~0u;

	// Each iteration i (counting backwards) considers the least significant
	// 2^(i+1) bits of x as the current focus. At the first iteration, the
	// focus is the whole input. The iteration contains a test which determines
	// whether there are any 1 bits in the lower half (2^i bits) of the focus,
	// setting `bits` to zero if there are, or 2^i if not. Shifting by `bits`
	// then narrows the focus to the lower 2^i bits for the next iteration.
	// After the final iteration, the focus is just the least significant bit,
	// and the least significsnt 1 bit of the original input (if any) has been
	// shifted into this position. The trailing zero count can be determined
	// from the total shift.
	//
	// If the initial input is zero, every iteration causes a shift, for a
	// total shift count of 31, so in that case, we add one for a total count
	// of 32. In the comments, xi is the initial value of x.
	//
	// The iterations are given a very regular structure to facilitate proofs,
	// while also generating reasonably efficient binary code.

	// iteration 4
	mask >>= (1 << 4); // 0x0000ffff
	unsigned bits = ((unsigned)((x & mask) == 0)) << 4; // [0, 16]
	x >>= bits; // xi != 0 --> x & 0x0000ffff != 0
	count += bits; // if xi != 0 then [0, 16] else 17

	// iteration 3
	mask >>= (1 << 3); // 0x000000ff
	unsigned bits = ((unsigned)((x & mask) == 0)) << 3; // [0, 8]
	x >>= bits; // xi != 0 --> x & 0x000000ff != 0
	count += bits; // if xi != 0 then [0, 8, 16, 24] else 25

	// iteration 2
	mask >>= (1 << 2); // 0x0000000f
	unsigned bits = ((unsigned)((x & mask) == 0)) << 2; // [0, 4]
	x >>= bits; // xi != 0 --> x & 0x0000000f != 0
	count += bits; // if xi != 0 then [0, 4, 8, ..., 28] else 29

	// iteration 1
	mask >>= (1 << 1); // 0x00000003
	unsigned bits = ((unsigned)((x & mask) == 0)) << 1; // [0, 2]
	x >>= bits; // xi != 0 --> x & 0x00000003 != 0
	count += bits; // if xi != 0 then [0, 2, 4, ..., 30] else 31

	// iteration 0
	mask >>= (1 << 0); // 0x00000001
	unsigned bits = ((unsigned)((x & mask) == 0)) << 0; // [0, 1]
	x >>= bits; // xi != 0 --> x & 0x00000001 != 0
	count += bits; // if xi != 0 then [0, 1, 2, ..., 31] else 32

	return count;
}
static inline int
ctzll (register unsigned long long x)
{
	unsigned count = (x == 0);
	uint64_t mask = UINT64_MAX;

	// iteration 5
	mask >>= (1 << 5); // 0x00000000ffffffff
	unsigned bits = ((unsigned)((x & mask) == 0)) << 5; // [0, 32]
	x >>= bits; // xi != 0 --> x & 0x00000000ffffffff != 0
	count += bits; // if xi != 0 then [0, 32] else 33

	// iteration 4
	mask >>= (1 << 4); // 0x000000000000ffff
	unsigned bits = ((unsigned)((x & mask) == 0)) << 4; // [0, 16]
	x >>= bits; // xi != 0 --> x & 0x000000000000ffff != 0
	count += bits; // if xi != 0 then [0, 16, 32, 48] else 49

	// iteration 3
	mask >>= (1 << 3); // 0x00000000000000ff
	unsigned bits = ((unsigned)((x & mask) == 0)) << 3; // [0, 8]
	x >>= bits; // xi != 0 --> x & 0x00000000000000ff != 0
	count += bits; // if xi != 0 then [0, 8, 16, ..., 56] else 57

	// iteration 2
	mask >>= (1 << 2); // 0x000000000000000f
	unsigned bits = ((unsigned)((x & mask) == 0)) << 2; // [0, 4]
	x >>= bits; // xi != 0 --> x & 0x000000000000000f != 0
	count += bits; // if xi != 0 then [0, 4, 8, ..., 60] else 61

	// iteration 1
	mask >>= (1 << 1); // 0x0000000000000003
	unsigned bits = ((unsigned)((x & mask) == 0)) << 1; // [0, 2]
	x >>= bits; // xi != 0 --> x & 0x0000000000000003 != 0
	count += bits; // if xi != 0 then [0, 2, 4, ..., 62] else 63

	// iteration 0
	mask >>= (1 << 0); // 0x0000000000000001
	unsigned bits = ((unsigned)((x & mask) == 0)) << 0; // [0, 1]
	x >>= bits; // xi != 0 --> x & 0x0000000000000001 != 0
	count += bits; // if xi != 0 then [0, 1, 2, ..., 63] else 64

	return count;
}
#endif /* __ARCH_HAS_CTZ_INSTRUCTIONS__ / __COMPILER_HAS_BUILTIN_CTZ_FUNCTIONS__ */

#define ctz(x) \
	_Generic((x), 																														\
		char			: ctzi(x),		signed char 			: ctzi(x),		unsigned char			: ctzi(x),		\
		short			: ctzi(x),		unsigned short			: ctzi(x),														\
		int			: ctzi(x),		unsigned int			: ctzi(x),														\
		long			: ctzl(x),		unsigned long			: ctzl(x),														\
		long long	: ctzll(x),		unsigned long long	: ctzll(x),														\
		bool			: ctzi(x)																										\
	)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif	/* __SYBSILONII_UTILITIES_BITSOP_CLZ_CTZ_H__ */
