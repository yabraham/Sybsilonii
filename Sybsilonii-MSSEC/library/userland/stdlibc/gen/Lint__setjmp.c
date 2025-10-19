/* $NetBSD: Lint__setjmp.c,v 1.2 2000/06/14 06:49:05 cgd Exp $ */

/*
 * This file placed in the public domain.
 * Chris Demetriou, November 5, 1997.
 */

#include <setjmp.h>

int
_setjmp(jmp_buf env)
{
	return (0);
}

void
_longjmp(jmp_buf env, int val)
{
}
