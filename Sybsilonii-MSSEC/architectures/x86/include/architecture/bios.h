
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    bios.h                                                                          **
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

#if !defined ( __SYBSILONII_ARCHITECTURE_X86_BIOS_H__ )
#define __SYBSILONII_ARCHITECTURE_X86_BIOS_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

typedef struct bios_service_32bit_registers {
	u32	esi;
	u32	edi;
	u32	ebp;
	u32	esp;
	u32	ebx;
	u32	edx;
	u32	ecx;
	u32	eax;
	u16	fs;
	u16	gs;
	u16	ds;
	u16	es;
	u32	eflags;
} bios_service_32bit_registers;

typedef struct bios_service_16bit_registers {
	u16	si,	si_h;
	u16	di,	di_h;
	u16	bp,	bp_h;
	u16	sp,	sp_h;
	u16	bx,	bx_h;
	u16	dx,	dx_h;
	u16	cx,	cx_h;
	u16	ax,	ax_h;
	u16	fs;
	u16	gs;
	u16	ds;
	u16	es;
	u16	flags, flags_h;
} bios_service_16bit_registers_t;

typedef struct bios_service_8bit_registers {
	u8		sil,	sih,	si_h[2];
	u8		dil,	dih,	di_h[2];
	u8		bpl,	bph,	bp_h[2];
	u8		spl,	sph,	sp_h[2];
	u8		bl,	bh,	bx_h[2];
	u8		dl,	dh,	dx_h[2];
	u8		cl,	ch,	cx_h[2];
	u8		al,	ah,	ax_h[2];
	u16	fs;
	u16	gs;
	u16	ds;
	u16	es;
	u16	flags, flags_h;
} bios_service_registers_t;

typedef union bios_service_registers {
	bios_service_32bit_registers_t	d;
	bios_service_16bit_registers_t	w;
	bios_service_8bit_registers_t		b;
} bios_service_registers_t;

#endif /* __ASSEMBLY__ */

#define BIOS_REGS_TBL_IDX_si		0
#define BIOS_REGS_TBL_IDX_di		4
#define BIOS_REGS_TBL_IDX_bp		8
#define BIOS_REGS_TBL_IDX_sp		12
#define BIOS_REGS_TBL_IDX_bx		16
#define BIOS_REGS_TBL_IDX_dx		20
#define BIOS_REGS_TBL_IDX_cx		24
#define BIOS_REGS_TBL_IDX_ax		28
#define BIOS_REGS_TBL_IDX_fs		32
#define BIOS_REGS_TBL_IDX_gs		34
#define BIOS_REGS_TBL_IDX_ds		36
#define BIOS_REGS_TBL_IDX_es		38
#define BIOS_REGS_TBL_IDX_flags	40
#define BIOS_REGS_TBL_SIZE			44

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef __ASSEMBLY__

static inline void __arch_x86_init_service_registers (bios_service_registers_t* regs);

extern asmlinkage void __arch_x86_bios_service
	(unsigned int service, const bios_service_registers_t* in, bios_service_registers_t* out) __asmlinkage;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline void
__arch_x86_init_service_registers (bios_service_registers_t* regs)
{
	memset(regs, 0, sizeof(*regs));
}

#endif /* __ASSEMBLY__ */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ARCHITECTURE_X86_BIOS_H__ */
