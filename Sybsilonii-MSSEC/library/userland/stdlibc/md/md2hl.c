/*	$NetBSD: md2hl.c,v 1.5 2005/06/12 05:34:34 lukem Exp $	*/

/*
 * Written by Jason R. Thorpe <thorpej@NetBSD.org>, April 29, 1997.
 * Public domain.
 */

#include <sys/cdefs.h>

#define	MDALGORITHM	MD2
#define MDINCLUDE	<md2.h>

#include "../namespace.h"
#include <md2.h>

#include "mdXhl.c"
