/*
 * Written by J.T. Conklin <jtc@NetBSD.org>.
 * Public domain.
 * Adapted for NetBSD/x86_64 by Frank van der Linden <fvdl@wasabisystems.com>
 */

#include <assembler.h>
#include <system/configuration.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/string.h>

#ifdef __ARCH_HAS_MEMCMP_SUPPORT__

/*
 * extern void* __arch_x86_memcmp (const void *s1, const void *s2, size_t n)
 */
	.globl __arch_x86_memcmp
	.type	__arch_x86_memcmp, @function
__arch_x86_memcmp:
	movq	%rdx,%rcx		/* compare by longs */
	shrq	$3,%rcx
	repe
	cmpsq
	jne	L5			/* do we match so far? */

	movq	%rdx,%rcx		/* compare remainder by bytes */
	andq	$7,%rcx
	repe
	cmpsb
	jne	L6			/* do we match? */

	xorl	%eax,%eax		/* we match, return zero	*/
	ret

L5:	movl	$8,%ecx			/* We know that one of the next	*/
	subq	%rcx,%rdi		/* eight pairs of bytes do not	*/
	subq	%rcx,%rsi		/* match.			*/
	repe
	cmpsb
L6:	xorl	%eax,%eax		/* Perform unsigned comparison	*/
	movb	-1(%rdi),%al
	xorl	%edx,%edx
	movb	-1(%rsi),%dl
	subl    %edx,%eax
	ret
	.size __arch_x86_memcmp, . - __arch_x86_memcmp

#endif /* __ARCH_HAS_MEMCMP_SUPPORT__ */
