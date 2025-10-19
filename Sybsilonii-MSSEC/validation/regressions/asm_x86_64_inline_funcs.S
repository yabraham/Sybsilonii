#include <assembler.h>
#include <assembly/function_linkage.h>

.text
PROC_ENTRY_INLINE(asm_inline_number_square)
	movq	%rdi, -8(%rbp)
	movq	-8(%rbp), %rax
	imulq	-8(%rbp), %rax
END_PROC(asm_inline_number_square)

PROC_ENTRY_INLINE(number_div_by_two)
	movq	%rdi, -8(%rbp)
	movq	-8(%rbp), %rax
	shrq	%rax
END_PROC(number_div_by_two)

PROC_ENTRY_INLINE(number_div_by_13)
	movabsq	$5675921253449092805, %rdx
	mulq	%rdx
	movq	%rdx, %rax
	shrq	$2, %rax
END_PROC(number_div_by_13)


dummy_func:


PROC_ENTRY_INLINE(return_the_number_3)
	movq	$3, %rax
END_PROC(return_the_number_3)

PROC_ENTRY_INLINE(number_div_by)
	movl	$0, %edx
	divq	-16(%rbp)
END_PROC(number_div_by)


PROC_ENTRY_INLINE(asm_inline_dummy)
	movq	%rdi, -8(%rbp)
	imulq	-8(%rbp), %rax
	movq	8(%rbp), %rax
END_PROC(asm_inline_dummy)


asm_inline_number_sqrt:
	movq	%rdi, -8(%rbp)
	imulq	-8(%rbp), %rax
	movq	8(%rbp), %rax

asm_inline_else     :
	movq	%rdi, -8(%rbp)
