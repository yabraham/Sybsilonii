/*	$NetBSD: ldiv.S,v 1.3 2014/05/22 15:01:56 uebayasi Exp $	*/

/*
 * Written by gcc 3.0.
 * Copy/pasted by Frank van der Linden (fvdl@wasabisystems.com)
 */

#include <sys/asm.h>

	.globl ldiv
	.type	ldiv, @function
ldiv:
	movq    %rdi, %rax
	cqto
	idivq   %rsi
	ret
	.size ldiv, . - ldiv
