/*	$NetBSD: div.S,v 1.2 2014/05/22 15:01:56 uebayasi Exp $	*/
/*
 * Written by Frank van der Linden (fvdl@wasabisystems.com)
 * Public domain.
 */

#include <sys/asm.h>

	.globl div
	.type	div, @function
div:
	movl	%edi, %eax
	cltd
	idivl	%esi
	salq	$32, %rdx
	orq	%rdx,%rax
	ret
	.size div, . - div
