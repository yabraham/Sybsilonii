#include <assembler.h>
#include <system/configuration.h>
#include <assembly/assembly_macros.h>
#include <architecture/assembler.h>
#include <architecture/machine/machine_registers.h>
#include <architecture/machine/registers_accessors.h>
#include <architecture/machine/processor.h>
#include <architecture/machine/execution_contexts.h>
#include <architecture/machine/segment.h>
#include <architecture/machine/assembly.h>
#include <machine/execution_contexts.h>
#include <machine/stack.h>

	.globl bcmp
	.type	bcmp, @function
bcmp:
	xorl	%eax,%eax		/* clear return value */

	movq	%rdx,%rcx		/* compare by words */
	shrq	$3,%rcx
	repe
	cmpsq
	jne	L1

	movq	%rdx,%rcx		/* compare remainder by bytes */
	andq	$7,%rcx
	repe
	cmpsb
	je	L2

L1:	incl	%eax
L2:	ret
