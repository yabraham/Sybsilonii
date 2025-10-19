/*
 * Written by J.T. Conklin <jtc@NetBSD.org>.
 * Public domain.
 */

#include <assembler.h>
#include <system/configuration.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/string.h>

#ifdef __ARCH_HAS_STRNCMP_SUPPORT__

/*
 * NOTE: I've unrolled the loop eight times: large enough to make a
 * significant difference, and small enough not to totally trash the
 * cache.
 */

/*
 * extern void* __arch_x86_strncmp (const char *s1, const char *s2, size_t n)
 */
	.globl __arch_x86_strncmp
	.type	__arch_x86_strncmp, @function
__arch_x86_strncmp:
	testq	%rdx,%rdx
	jmp	L2			/* Jump into the loop! */

L1:	incq	%rdi
	incq	%rsi
	decq	%rdx
L2:	jz	L4			/* strings are equal */
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	jne	L3

	incq	%rdi
	incq	%rsi
	decq	%rdx
	jz	L4
	movb	(%rdi),%al
	testb	%al,%al
	jz	L3
	cmpb	%al,(%rsi)
	je	L1

L3:	movzbl	(%rdi),%eax		/* unsigned comparison */
	movzbl	(%rsi),%ecx
	subl	%ecx,%eax
	ret
L4:	xorl	%eax,%eax
	ret
	.size __arch_x86_strncmp, . - __arch_x86_strncmp

#endif /* __ARCH_HAS_STRNCMP_SUPPORT__ */
