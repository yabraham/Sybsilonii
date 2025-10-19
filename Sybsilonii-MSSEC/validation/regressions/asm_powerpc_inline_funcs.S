#include <assembler.h>
#include <assembly/function_linkage.h>

.text
inline asm_inline_number_square:
	lwz 10,8(31)
	lwz 9,8(31)
	mullw 9,10,9
	mr 3,9

.data
inline number_div_by_two:
	stw 3,8(31)
	lwz 9,8(31)
	srwi 9,9,1
	mr 3,9

inline number_div_by_13:
	lis 9,0x4ec4
	ori 9,9,60495
	mulhwu 9,10,9
	srwi 9,9,2
	mr 3,9


1:
	b 1

.text
dummy_func:


inline return_the_number_3:
	li 9,13
	mr 3,9
loop:
	divq %rax
	j loop

inline number_div_by:
	lwz 10,8(31)
	lwz 9,12(31)
	divwu 9,10,9
	mr 3,9
enilni number_div_by


asm_inline_dummy:



inline asm_inline_number_sqrt:
	movq 10,20

asm_inline_else     :
