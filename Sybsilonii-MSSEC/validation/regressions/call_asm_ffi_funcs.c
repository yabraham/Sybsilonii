#include <stdlib.h>
#include <stdio.h>

extern unsigned long return_the_number_3(void);

extern unsigned long asm_inline_number_square(unsigned long);
extern unsigned long number_div_by_two(unsigned long);
extern unsigned long number_div_by_13(unsigned long);

extern unsigned long number_div_by(unsigned long x, unsigned long y);

int
main(void)
{
	unsigned long x = 96;
	unsigned long y = 7;
	fprintf(stdout, "number is %lu.\n", return_the_number_3());
	fprintf(stdout, "%lu * %lu = %lu.\n", x, x, asm_inline_number_square(x));
	fprintf(stdout, "%lu / 2 = %lu.\n", x,number_div_by_two(x));
	fprintf(stdout, "%lu / 13 = %lu.\n", x, number_div_by_13(x));
	fprintf(stdout, "%lu / %lu = is %lu.\n", x, y, number_div_by(x, y));
	return 0;
}
