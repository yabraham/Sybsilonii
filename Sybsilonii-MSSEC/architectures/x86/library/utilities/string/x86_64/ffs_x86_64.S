#include <assembler.h>
#include <system/configuration.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/string.h>

/*
 * Written by J.T. Conklin <jtc@NetBSD.org>.
 * Public domain.
 * Adapted for NetBSD/x86_64 by Frank van der Linden <fvdl@wasabisystems.com>
 */

/*
 * extern void* __arch_x86_ffs (long n)
 */
	.globl __arch_x86_ffs
	.type	__arch_x86_ffs, @function
__arch_x86_ffs:
	bsfl	%edi,%eax
	jz	1f	 		/* ZF is set if all bits are 0 */
	incl	%eax			/* bits numbered from 1, not 0 */
	ret

1:	xorl	%eax,%eax		/* clear result */
	ret
	.size __arch_x86_ffs, . - __arch_x86_ffs
