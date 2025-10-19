	.file	"call_asm_ffi_funcs.c"
	.section	.rodata
.LC0:
	.string	"number is %lu.\n"
.LC1:
	.string	"%lu * %lu = %lu.\n"
.LC2:
	.string	"%lu / 2 = %lu.\n"
.LC3:
	.string	"%lu / 13 = %lu.\n"
.LC4:
	.string	"%lu / %lu = is %lu.\n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB2:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$16, %rsp
	movq	$96, -8(%rbp)
	movq	$7, -16(%rbp)
	call	return_the_number_3
	movq	%rax, %rdx
	movq	stdout(%rip), %rax
	movl	$.LC0, %esi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf
	movq	-8(%rbp), %rax
	movq	%rax, %rdi
	call	asm_inline_number_square
	movq	%rax, %rsi
	movq	stdout(%rip), %rax
	movq	-8(%rbp), %rcx
	movq	-8(%rbp), %rdx
	movq	%rsi, %r8
	movl	$.LC1, %esi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf
	movq	-8(%rbp), %rax
	movq	%rax, %rdi
	call	number_div_by_two
	movq	%rax, %rcx
	movq	stdout(%rip), %rax
	movq	-8(%rbp), %rdx
	call	return_the_number_3
	movl	$.LC2, %esi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf
	movq	-8(%rbp), %rax
	movq	%rax, %rdi
	call	number_div_by_13
	movq	%rax, %rcx
	movq	stdout(%rip), %rax
	movq	-8(%rbp), %rdx
	call	return_the_number_3
	movl	$.LC3, %esi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf
	movq	-16(%rbp), %rdx
	movq	-8(%rbp), %rax
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	number_div_by
	movq	%rax, %rsi
	movq	stdout(%rip), %rax
	call	return_the_number_3
	movq	-16(%rbp), %rcx
	movq	-8(%rbp), %rdx
	movq	%rsi, %r8
	movl	$.LC4, %esi
	movq	%rax, %rdi
	call	return_the_number_3
	call	return_the_number_3
	movl	$0, %eax
	call	fprintf
	movl	$0, %eax
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE2:
	.size	main, .-main
	.ident	"GCC: (GNU) 5.3.1 20151207 (Red Hat 5.3.1-2)"
	.section	.note.GNU-stack,"",@progbits
